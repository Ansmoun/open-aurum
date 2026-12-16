"""
Golden de la pantalla de carga: drawLoadStatus @0x32a00 (boot.c).

Compara el render C (modo CLI "loadstatus") contra una referencia Python
independiente que replica el pipeline GRP 1:1:

  - limpia el viewport: GRP_FillBox(0,0,w,h,0,0) con color 0 (grp.c,
    GRP_FillBox @0x79370)
  - GRP_SetScale(10) @0x79240: factor = 10*0.1f + 1.0f = 2.0 (exacto en
    float: 10*0.1f redondea a 1.0f)
  - GL_DrawImageEX(base_24, -0x3c, screenH-0x3c, 3) via grp_draw_subimage_ex
    (GL_DrawSubImageEX @0x7dd00): dw = (int)(w*f), align 3 (y -= dh>>1),
    muestreo nearest u = clamp(sx + (i-x)*w/dw, 0, iw-1). Convencion de
    muestreo fijada en ambos lados (el filtrado GL real no es reproducible
    offline; mismo precedente que tests/scaled_test.py).
  - GRP_DrawBox(xc-0x60, screenH-0x18, 0xb4, 8, align 0, mode 1) @0x69468,
    color 0x413a2f (pool @ELF 0x22b00): mode 1 = helper 0x68f50, borde 1px
    con esquinas vacias (bl @0x22a6a; errata de la cita vieja 0x32a00)
  - GRP_FillBox modo 1 (@0x79370, caso FUN_00078f9e) con color 0xcf680d
    (pool @ELF 0x22b04) y
    fill_w = (signed char)paso * 0xb0 / (signed char)total
    (division con trunc hacia 0, puede ser negativa: fill_rect_alpha con
    w<=0 no dibuja)
  - el tip va a la lista de texto (front-end raylib): se compara la linea
    TEXT del stdout (x, y, align, color y literal TIP_TEXT_0).

La imagen es la real del APK: img/base/base_24.png (elem 24 de loadBaseImg
@0x70288), 116x116.

Casos: (paso,total) tipico (3,8), barra vacia (0,8), llena (8,8),
paso>total (8,6) (sin clamp: fill_w 234 > 0xb0), (signed char)200 en paso
(s8 = -56: fill_w negativo -> no dibuja), (signed char)200 en total
(s8 = -56: fill_w negativo), y viewports menores (320x240, 240x160) para
el recorte del engranaje.

Uso: python3 tests/loadstatus_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

from PIL import Image, ImageChops

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')
BASE24 = os.path.join(ASSETS, 'img', 'base', 'base_24.png')
TIP = "Put potions and skills on Quick slots to use them instantly!"

CASES = [
    (480, 320, 3, 8),
    (480, 320, 0, 8),
    (480, 320, 8, 8),
    (480, 320, 8, 6),
    (480, 320, 200, 8),
    (480, 320, 5, 200),
    (320, 240, 3, 8),
    (240, 160, 3, 8),
]


def c_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def s8(v):
    return v - 256 if v & 0x80 else v


def set_align(x, y, w, h, align):
    if align - 1 >= 8 or align < 0:
        return x, y
    if align in (1, 4, 5, 7):
        x -= w >> 1
    elif align in (2, 8):
        x -= w
    if align in (4, 5):
        y -= h >> 1
    elif align == 3:
        y -= h >> 1
    elif align in (6, 7):
        y -= h
    elif align == 8:
        y -= h
    return x, y


class Canvas:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = bytearray(w * h * 4)

    def fill_rect_alpha(self, x, y, w, h, color):
        if w <= 0 or h <= 0:
            return
        cr, cg, cb = (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff
        for j in range(h):
            yy = y + j
            if yy < 0 or yy >= self.h:
                continue
            for i in range(w):
                xx = x + i
                if xx < 0 or xx >= self.w:
                    continue
                o = (yy * self.w + xx) * 4
                self.px[o] = (cr * 255 + self.px[o] * 0) // 255
                self.px[o + 1] = (cg * 255 + self.px[o + 1] * 0) // 255
                self.px[o + 2] = (cb * 255 + self.px[o + 2] * 0) // 255
                self.px[o + 3] = 0xff

    def fill_box(self, x, y, w, h, align, mode, color):
        x, y = set_align(x, y, w, h, align)
        if mode == 1:
            self.fill_rect_alpha(x + 1, y, w - 2, 1, color)
            self.fill_rect_alpha(x, y + 1, w, h - 2, color)
            self.fill_rect_alpha(x + 1, y + h - 1, w - 2, 1, color)
        else:
            self.fill_rect_alpha(x, y, w, h, color)

    def draw_box(self, x, y, w, h, align, color):
        x, y = set_align(x, y, w, h, align)
        self.fill_rect_alpha(x + 1, y, w - 2, 1, color)
        self.fill_rect_alpha(x + 1, y + h - 1, w - 2, 1, color)
        self.fill_rect_alpha(x, y + 1, 1, h - 2, color)
        self.fill_rect_alpha(x + w - 1, y + 1, 1, h - 2, color)

    def draw_subimage_ex(self, img, iw, ih, x, y, w, h, sx, sy, align, f):
        if w <= 0 or h <= 0:
            return
        dw = int(w * f)
        dh = int(h * f)
        x, y = set_align(x, y, dw, dh, align)
        x0, y0 = max(x, 0), max(y, 0)
        x1, y1 = min(x + dw, self.w), min(y + dh, self.h)
        for j in range(y0, y1):
            v = min(max(sy + c_div((j - y) * h, dh), 0), ih - 1)
            row = v * iw
            for i in range(x0, x1):
                u = min(max(sx + c_div((i - x) * w, dw), 0), iw - 1)
                s = img[(row + u) * 4:(row + u) * 4 + 4]
                a = s[3]
                if a <= 0:
                    continue
                o = (j * self.w + i) * 4
                if a >= 255:
                    self.px[o] = s[0]
                    self.px[o + 1] = s[1]
                    self.px[o + 2] = s[2]
                else:
                    self.px[o] = (s[0] * a + self.px[o] * (255 - a)) // 255
                    self.px[o + 1] = (s[1] * a + self.px[o + 1] * (255 - a)) // 255
                    self.px[o + 2] = (s[2] * a + self.px[o + 2] * (255 - a)) // 255
                self.px[o + 3] = 0xff

    def draw_image_ex(self, img, iw, ih, x, y, align, f):
        self.draw_subimage_ex(img, iw, ih, x, y, iw, ih, 0, 0, align, f)


def ref_render(w, h, paso, total):
    im = Image.open(BASE24).convert('RGBA')
    img = im.tobytes()
    iw, ih = im.size
    c = Canvas(w, h)
    c.fill_box(0, 0, w, h, 0, 0, 0x000000)
    f = 2.0
    c.draw_image_ex(img, iw, ih, -0x3c, h - 0x3c, 3, f)
    c.draw_box(w // 2 - 0x60, h - 0x18, 0xb4, 8, 0, 0x413a2f)
    fill_w = c_div(s8(paso) * 0xb0, s8(total))
    c.fill_box(w // 2 - 0x5e, h - 0x16, fill_w, 4, 0, 1, 0xcf680d)
    text = (w // 2, h // 2 - 0x19, 1, 0xe7ad60)
    return c, text


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    if not os.path.exists(BASE24):
        print('no existe %s' % BASE24)
        return 2
    fallos = 0
    for (w, h, paso, total) in CASES:
        out = '/tmp/loadstatus_%dx%d_%d_%d.ppm' % (w, h, paso, total)
        r = subprocess.run([BIN, ASSETS, 'loadstatus', str(w), str(h),
                            str(paso), str(total), out],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('loadstatus %dx%d paso%d/%d: FAIL exit %d (%s)'
                  % (w, h, paso, total, r.returncode, r.stderr.strip()))
            fallos += 1
            continue
        texts = [l for l in r.stdout.splitlines() if l.startswith('TEXT ')]
        exp = (w // 2, h // 2 - 0x19, 1, 0xe7ad60)
        ok_text = (len(texts) == 1
                   and texts[0] == 'TEXT %d %d %d %d %s' % (exp[0], exp[1], exp[2], exp[3], TIP))
        c, _ = ref_render(w, h, paso, total)
        ref = Image.frombytes('RGBA', (w, h), bytes(c.px)).convert('RGB')
        got = Image.open(out).convert('RGB')
        diff = ImageChops.difference(got, ref)
        maxdiff = max(e[1] for e in diff.getextrema())
        bad = sum(diff.convert('L').histogram()[2:])
        print('loadstatus %dx%d paso%d/%d: maxdiff=%d, pix diff>1: %d/%d, text %s'
              % (w, h, paso, total, maxdiff, bad, w * h, 'OK' if ok_text else 'FAIL'))
        if maxdiff > 1 or not ok_text:
            fallos += 1
    print('loadstatus_test: %d/%d OK' % (len(CASES) - fallos, len(CASES)))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
