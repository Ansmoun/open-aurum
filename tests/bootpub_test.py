"""
Golden de drawPublishLogo @0x2a4e8 (Ghidra 0x3a4e8, u-D1) sobre el modo
CLI "bootpub <frames>".

Compara el port C contra una referencia Python independiente de la
logica verificada en ASM (insn a insn, ELF 0x2a4e8..0x2a7c8):

  - Estado: counter 0x10ede8 (mismo global del Boot), logoAlpha u16
    @0x11c5ca, tmpImg @0x11c5cc (img/tmp/logo1.png creado por
    setGameStatusGameMenu(3) @0x29f0e, que NO toca logoStatus NI
    counter; el runner fija counter = 0 como condicion inicial).
  - Siempre al entrar: GRP_SetColor(0xffffff) (lit @0x2a7c8) +
    GL_FillRect(0, 0, W, H) @0x69370 (alpha vigente = 255).
  - g <= 4: return (solo fill).
  - 4 < g <= 0x22: dibuja los records T0 (start, count) con
    GRP_DrawSubImage @0x69618(x = W/2 + dx, y = H/2 + dy, w = T2[4c],
    h = T2[4c+1], src = T2[4c+2]/T2[4c+3], align 0); dx/dy/char son s8
    de T1 @0x7ce46 (85 records x3, termina exacto en 0x7cf45); T0
    @0x7ce1c con idx2 = (g <= 0x18) ? (g-5)*2 : 0x26 y
    bound = (g <= 0x18) ? g*2-9 : 0x27. Al salir con g == 0x22:
    setProcessTime @0x61d9c (rec = now) + alpha = 0xff @0x2a65c.
  - g > 0x22: mismo loop con GRP_SetAlpha((s16)alpha) ANTES de cada
    draw (back-edge 0x2a78e b 0x2a660; el draw resetea alpha 0xff, asi
    que el re-armado por iteracion NO es inocuo). Al salir:
    getProcessTime @0x61db4 (elapsed 64-bit now - rec; (0,0) si
    negativa, verificado por bytes @0x61dc8-0x61dd0); si
    (hi > 0) || (hi == 0 && lo > 0x3e8): decay alpha = (u16)(alpha-15)
    (strh @0x2a7ae) y si el valor NUEVO (s16) <= 0 (@0x2a7b4/b6):
    freeTmpImgs @0x6066c + setGameStatusGameMenu(4) @0x29eac
    (logo2.png + alpha 0 + setLogoStatus(0)).
  - Estado 4 (tras la transicion): drawOddyArtsLogo @0x38e3c via
    handleLogo @0x38db4 (status 0: alpha += 0xf, al llegar 0xff status 1
    + rec = now; status 1: hold 2000; status 2: alpha -= 0xf).
  - Reloj: now en el frame f (0-based) = 50*(f+1); el draw ve
    counter = f y el PUB imprime counter = f+1 (tail @0x51060).
  - Tablas T0/T1/T2 volcadas del binario (PT_LOAD va 0x790c4).

El espejo replica el modelo de pixeles del port (canvas RGBA, fill
GL_FillRect y blit GL_DrawSubImage con blend src-over) y compara la
linea "PUB f counter alpha menu chk" completa (chk = checksum fold 31
de los 480x320x4 bytes del canvas).

Uso: python3 tests/bootpub_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')

FRAMES = 76
W, H = 480, 320

# T0 @0x7ce1c: 21 pares {start, count}
T0 = [0, 2, 2, 2, 4, 2, 6, 2, 8, 3, 11, 3, 14, 3, 17, 3,
      20, 4, 24, 4, 28, 4, 32, 4, 36, 5, 41, 5, 46, 5, 51, 6,
      57, 7, 64, 7, 71, 7, 78, 7, 85, 0]

# T1 @0x7ce46: 85 records x3 s8 {char, dx, dy}
T1 = [
    (0, 44, -40), (7, -60, 32), (1, 44, -40), (2, -60, 28),
    (3, 44, -40), (2, -60, 29), (4, 44, -40), (2, -60, 31),
    (5, 43, -40), (2, -60, 31), (6, -42, 32), (8, 43, -40),
    (2, -60, 31), (9, -42, 28), (10, 43, -40), (2, -60, 31),
    (9, -42, 29), (11, 43, -40), (2, -60, 31), (9, -42, 31),
    (12, 43, -40), (2, -60, 31), (9, -42, 31), (13, -24, 32),
    (14, 43, -40), (2, -60, 31), (9, -42, 31), (15, -24, 28),
    (16, 43, -40), (2, -60, 31), (9, -42, 31), (15, -24, 29),
    (17, 43, -40), (2, -60, 31), (9, -42, 31), (15, -24, 31),
    (18, 19, 31), (17, 43, -40), (2, -60, 27), (9, -42, 31),
    (15, -24, 31), (19, 6, 31), (17, 43, -40), (2, -60, 31),
    (9, -42, 27), (15, -24, 31), (19, 9, 31), (17, 43, -40),
    (2, -60, 31), (9, -42, 31), (15, -24, 27), (19, 9, 31),
    (20, -6, 33), (17, 43, -40), (2, -60, 31), (9, -42, 31),
    (15, -24, 31), (21, -90, -20), (19, 9, 31), (20, -6, 33),
    (17, 43, -40), (2, -60, 31), (9, -42, 31), (15, -24, 31),
    (19, 9, 31), (20, -6, 33), (17, 43, -40), (22, -90, -20),
    (2, -60, 31), (9, -42, 31), (15, -24, 31), (19, 9, 31),
    (20, -6, 33), (17, 43, -40), (23, -90, -20), (2, -60, 31),
    (9, -42, 31), (15, -24, 31), (19, 9, 31), (20, -6, 33),
    (17, 43, -40), (24, -90, -20), (2, -60, 31), (9, -42, 31),
    (15, -24, 31),
]

# T2 @0x7cf45: 25 entries x4 u8 {w, h, srcx, srcy} (0x7cf45..0x7cfa9)
T2 = [
    (34, 18, 46, 126), (34, 18, 0, 88), (16, 16, 174, 148),
    (34, 18, 82, 88), (34, 18, 163, 76), (46, 38, 0, 110),
    (16, 16, 197, 62), (16, 16, 190, 148), (46, 38, 151, 38),
    (16, 16, 174, 132), (46, 38, 82, 110), (46, 38, 128, 126),
    (47, 38, 164, 94), (16, 16, 197, 78), (47, 38, 151, 0),
    (16, 16, 190, 132), (47, 38, 35, 88), (47, 38, 117, 88),
    (64, 16, 64, 148), (64, 16, 0, 148), (12, 12, 151, 76),
    (151, 22, 0, 44), (151, 22, 0, 22), (151, 22, 0, 0),
    (151, 22, 0, 66),
]


def load_rgba(rel):
    with Image.open(os.path.join(ASSETS, rel)) as im:
        raw = im.convert('RGBA').tobytes()
        size = im.size
    px = [tuple(raw[i:i + 4]) for i in range(0, len(raw), 4)]
    return px, size


class Mirror:
    def __init__(self):
        self.px = [0] * (W * H * 4)
        self.g_alpha = 255
        self.counter = 0
        self.alpha = 0            # logoAlpha u16 @0x11c5ca
        self.status = 0           # logoStatus
        self.menu = 4             # boot_init locale 0
        self.now = 0
        self.proc = 0
        self.img, (self.iw, self.ih) = load_rgba('img/tmp/logo2.png')

    def set_menu(self, st):
        self.menu = st
        if st == 3:
            self.img, (self.iw, self.ih) = load_rgba('img/tmp/logo1.png')
            self.alpha = 0
        elif st == 4:
            self.img, (self.iw, self.ih) = load_rgba('img/tmp/logo2.png')
            self.alpha = 0
            self.status = 0

    def fill_box(self, color, x, y, w, h):
        a = self.g_alpha
        cr, cg, cb = (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff
        for j in range(max(y, 0), min(y + h, H)):
            for i in range(max(x, 0), min(x + w, W)):
                o = (j * W + i) * 4
                self.px[o] = (cr * a // 255 + self.px[o] * (255 - a) // 255) & 0xff
                self.px[o + 1] = (cg * a // 255 + self.px[o + 1] * (255 - a) // 255) & 0xff
                self.px[o + 2] = (cb * a // 255 + self.px[o + 2] * (255 - a) // 255) & 0xff
                self.px[o + 3] = 0xff

    def draw_subimage(self, x, y, w, h, sx, sy):
        if w <= 0 or h <= 0:
            return
        x0, y0 = max(x, 0), max(y, 0)
        x1, y1 = min(x + w, W), min(y + h, H)
        for j in range(y0, y1):
            v = min(max(sy + (j - y) * h // h, 0), self.ih - 1)
            for i in range(x0, x1):
                u = min(max(sx + (i - x) * w // w, 0), self.iw - 1)
                s = self.img[v * self.iw + u]
                a = (s[3] * self.g_alpha) // 255
                if a <= 0:
                    continue
                o = (j * W + i) * 4
                if a >= 255:
                    self.px[o], self.px[o + 1], self.px[o + 2] = s[0], s[1], s[2]
                else:
                    self.px[o] = (s[0] * a + self.px[o] * (255 - a)) // 255
                    self.px[o + 1] = (s[1] * a + self.px[o + 1] * (255 - a)) // 255
                    self.px[o + 2] = (s[2] * a + self.px[o + 2] * (255 - a)) // 255
                self.px[o + 3] = 0xff
        self.g_alpha = 255   # GL_SetAlpha(0xff) final @0x7dd00

    def glyph_loop(self, g, alpha=None):
        idx2 = (g - 5) * 2 if g <= 0x18 else 0x26
        bound = g * 2 - 9 if g <= 0x18 else 0x27
        start, n = T0[idx2], T0[bound]
        for k in range(n):
            c, dx, dy = T1[start + k]
            mw, mh, msx, msy = T2[c]
            if alpha is not None:
                self.g_alpha = 0 if alpha < 0 else min(alpha, 0xff)
            self.draw_subimage(W // 2 + dx, H // 2 + dy, mw, mh, msx, msy)

    def publish(self):
        self.fill_box(0xffffff, 0, 0, W, H)
        g = self.counter
        if g <= 4:
            return
        if g <= 0x22:
            self.glyph_loop(g)
            if g == 0x22:
                self.proc = self.now
                self.alpha = 0xff
        else:
            self.glyph_loop(g, alpha=self.alpha)
            el = self.now - self.proc
            if el >= 0 and (el >> 32) > 0 or el >= 0 and (el & 0xffffffff) > 0x3e8:
                self.alpha = (self.alpha - 0xf) & 0xffff
                if self.alpha >= 0x8000:
                    self.alpha -= 0x10000
                if self.alpha <= 0:
                    self.set_menu(4)

    def handle_logo(self, hold):
        if self.status == 1:
            if self.now - self.proc >= hold:
                self.status = 2
        elif self.status == 2:
            a = (self.alpha - 0xf) & 0xffff
            if a >= 0x8000:
                a -= 0x10000
            self.alpha = a
            if a < 1:
                self.alpha = 0
                return 1
            return 0
        elif self.status == 0:
            a = self.alpha + 0xf
            if a < 0xff:
                self.alpha = a
                return 0
            self.alpha = 0xff
            self.status = 1
            self.proc = self.now
        return 0

    def oddy_logo(self):
        self.fill_box(0xffffff, 0, 0, W, H)
        self.g_alpha = min(max(self.alpha, 0), 0xff) if self.alpha >= 0 else 0
        # GRP_DrawSubImage(x, y, w-1, h-1, ..., align 4): x -= w>>1,
        # y -= h>>1 (GRP_SetAlign @0x7ccaa sobre w/h ya escalados).
        dw, dh = self.iw - 1, self.ih - 1
        self.draw_subimage(W // 2 - (dw >> 1), H // 2 - (dh >> 1),
                           dw, dh, 0, 0)
        self.handle_logo(2000)

    def frame(self):
        self.now += 50
        if self.menu == 3:
            self.publish()
        elif self.menu == 4:
            self.oddy_logo()
        self.counter += 1

    def checksum(self):
        chk = 0
        for b in self.px:
            chk = (chk * 31 + b) & 0xffffffff
        return chk


def ref_run(frames):
    m = Mirror()
    m.set_menu(3)
    m.counter = 0
    out = []
    for f in range(frames):
        m.frame()
        out.append('PUB %d %d %d %d %u' % (f, m.counter, m.alpha, m.menu,
                                           m.checksum()))
    return out


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    r = subprocess.run([BIN, ASSETS, 'bootpub', str(FRAMES)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print('bootpub: FAIL exit %d (%s)' % (r.returncode, r.stderr.strip()))
        return 1
    got = [l for l in r.stdout.splitlines() if l.startswith('PUB ')]
    exp = ref_run(FRAMES)
    fallos = 0
    for f, (g, e) in enumerate(zip(got, exp)):
        if g != e:
            print('bootpub f%d: FAIL\n  got %s\n  exp %s' % (f, g, e))
            fallos += 1
    if len(got) != len(exp):
        print('bootpub: FAIL lineas got %d exp %d' % (len(got), len(exp)))
        fallos += 1
    print('bootpub %d frames: %s' % (FRAMES, 'OK' if fallos == 0
                                     else '%d fallos' % fallos))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
