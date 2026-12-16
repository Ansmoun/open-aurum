"""
Golden test del blit con tinte (drawUnitImg @0x60730 modos 4/5/6).

Cadena verificada insn a insn (u-BM5.45/u-BM5.47/u-BM5.48):
  drawUnitImg(mode 4/5/6) -> GRP_SetColor(color) @0x69228
    -> draw EX 0x69668 (style 1/4/5 por stack, flag u8 = mode != 0)
    -> 0x6dd00: glEnable(TEXTURE_2D|BLEND), glBindTexture,
       glBlendFunc(GL_SRC_ALPHA 0x302, GL_ONE) [flag != 0]
    -> quad 0x6d288, caso comun style 1/4/5 @0x6d69e:
       glColor4f(*(GOT-0xB4/-0xB8/-0xBC/-0xC0)) = color GRP_SetColor
    -> glDrawArrays.

Semantica port: GL_MODULATE (frag = tex*tinte, alpha = tex.a*tinte.a)
+ blend (SRC_ALPHA, ONE) -> aditivo modulado:
  fa      = round8(tex.a * ta)
  out.rgb = min(255, dst.rgb + round8(round8(tex.rgb*tinte.rgb) * fa))
  out.a   = min(255, dst.a   + round8(fa * fa))
La convencion entera (redondeo +127/255) es la misma en C y en Python
(GL en punto fijo no especifica redondeo identico; se fija en ambos lados,
misma aproximacion que canvas_blit vs PIL).

Uso: python3 tests/blittint_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
BG = (46, 46, 54)

CASES = [
    # (tr, tg, tb, ta) — tintes tipicos: blanco (sin cambio de matiz),
    # rojo puro, azul, gris 50%, alpha media, negro (no-op aditivo)
    (255, 255, 255, 255),
    (255, 0, 0, 255),
    (64, 128, 255, 255),
    (128, 128, 128, 255),
    (255, 255, 255, 128),
    (0, 0, 0, 255),
    (200, 80, 30, 200),
]

CW, CH, SW, SH, DX, DY = 96, 72, 32, 32, 24, 18


def make_sprite():
    px = bytearray(SW * SH * 4)
    for y in range(SH):
        for x in range(SW):
            i = (y * SW + x) * 4
            px[i + 0] = (x * 13 + y * 7 + 3) & 0xff
            px[i + 1] = (x * 29 + y * 5 + 11) & 0xff
            px[i + 2] = (x * 7 + y * 31 + 19) & 0xff
            px[i + 3] = 0 if (x < 4 and y < 4) else (x * 11 + y * 17 + 40) & 0xff
    return px


def mul8(a, b):
    return (a * b + 127) // 255


def ref_render(tr, tg, tb, ta):
    sprite = make_sprite()
    out = [list(BG) + [255] for _ in range(CW * CH)]
    for sy in range(SH):
        dy = DY + sy
        if dy < 0 or dy >= CH:
            continue
        for sx in range(SW):
            dx = DX + sx
            if dx < 0 or dx >= CW:
                continue
            i = (sy * SW + sx) * 4
            fa = mul8(sprite[i + 3], ta)
            if fa == 0:
                continue
            dp = out[dy * CW + dx]
            for ch in range(3):
                frag = mul8(sprite[i + ch], (tr, tg, tb)[ch])
                dp[ch] = min(255, dp[ch] + mul8(frag, fa))
            dp[3] = min(255, dp[3] + mul8(fa, fa))
    # PPM compone sobre bg (canvas opaco -> rgb directo)
    return bytes(b for px in out for b in px[:3])


def read_ppm(path):
    with open(path, 'rb') as f:
        data = f.read()
    assert data[:2] == b'P6', 'PPM invalido'
    parts = data.split(b'\n', 3)
    w, h = map(int, parts[1].split())
    return w, h, parts[3]


def main():
    if not os.path.exists(BIN):
        print('BLITTINT SKIP: no existe', BIN)
        return 2
    ok = fail = 0
    for tr, tg, tb, ta in CASES:
        outp = '/tmp/blittint_out.ppm'
        r = subprocess.run(
            [BIN, 'x', 'blittint', outp, str(CW), str(CH),
             str(tr), str(tg), str(tb), str(ta),
             str(DX), str(DY), str(SW), str(SH)],
            capture_output=True, text=True)
        if r.returncode != 0:
            print('BLITTINT FAIL rc=%d (%d,%d,%d,%d): %s' %
                  (r.returncode, tr, tg, tb, ta, r.stderr.strip()[:120]))
            fail += 1
            continue
        w, h, raw = read_ppm(outp)
        if (w, h) != (CW, CH):
            print('BLITTINT FAIL dims %dx%d' % (w, h))
            fail += 1
            continue
        exp = ref_render(tr, tg, tb, ta)
        if raw == exp:
            ok += 1
        else:
            diff = sum(1 for a, b in zip(raw, exp) if a != b)
            print('BLITTINT FAIL tinte=(%d,%d,%d,%d): %d bytes difieren' %
                  (tr, tg, tb, ta, diff))
            fail += 1
    print('BLITTINT PASS=%d FAIL=%d' % (ok, fail))
    return 0 if fail == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
