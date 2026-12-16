"""
Test de wiring del tinte en drawNormalSizeUnit (u-BM5.49/u-BM5.50).

El golden PIXEL del blit tinted vive en blittint_test.py (determinista,
sin assets); este test cubre el wiring paperdoll-level verificado:
  - drawNormalSizeUnit @0x44d50 pasa mode=(s8)u[0xc9] y color=u[0xcc] a
    drawUnitImg @0x60730 en sus 14 call sites (censo u-BM5.49);
  - modos 4/5/6 -> canvas_blit_tinted; otros modos -> -1 (el juego solo
    llega a 4/5/6 tintados via drawUnitImg; 1/2/9 van por
    drawScalingUnit, mascara 0x206 en DAT_0006ca48).

Checks (contra el binario via CLI frametint):
  1. mode 4 tinte rojo: render OK, hay pixeles no-fondo (slots dibujados).
  2. mode 5 tinte azul: render OK y distinto pixel a pixel del mode 4.
  3. mode 6: render OK.
  4. mode 7 (fuera de 4/5/6): rc != 0 (contract: -1).
  5. determinismo: mode 4 dos ejecuciones -> PPM identico.

Uso: python3 tests/frametint_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
RES = os.path.join(ROOT, 'extracted', 'assets', 'res')
BG = (46, 46, 54)


def read_ppm(path):
    with open(path, 'rb') as f:
        data = f.read()
    parts = data.split(b'\n', 3)
    w, h = map(int, parts[1].split())
    return w, h, parts[3]


def run(estado, mode, tr, tg, tb, ta, out):
    return subprocess.run([BIN, RES, 'frametint', estado, out,
                           str(mode), str(tr), str(tg), str(tb), str(ta)],
                          capture_output=True, text=True)


def main():
    if not os.path.exists(BIN):
        print('FRAMETINT SKIP: no existe', BIN)
        return 2
    oks = fails = 0

    r4 = run('idle', 4, 255, 0, 0, 255, '/tmp/ft4.ppm')
    if r4.returncode != 0:
        print('FRAMETINT FAIL mode4 rc=%d %s' % (r4.returncode, r4.stderr.strip()[:100]))
        fails += 1
    else:
        _, _, raw = read_ppm('/tmp/ft4.ppm')
        nonbg = sum(1 for i in range(0, len(raw), 3)
                    if (raw[i], raw[i+1], raw[i+2]) != BG)
        if nonbg > 0:
            oks += 1
        else:
            print('FRAMETINT FAIL mode4: todo fondo')
            fails += 1

    r5 = run('idle', 5, 64, 128, 255, 200, '/tmp/ft5.ppm')
    if r5.returncode != 0:
        print('FRAMETINT FAIL mode5 rc=%d' % r5.returncode)
        fails += 1
    else:
        _, _, raw5 = read_ppm('/tmp/ft5.ppm')
        _, _, raw4 = read_ppm('/tmp/ft4.ppm')
        if raw5 != raw4:
            oks += 1
        else:
            print('FRAMETINT FAIL: mode5 == mode4')
            fails += 1

    r6 = run('idle', 6, 255, 255, 64, 255, '/tmp/ft6.ppm')
    if r6.returncode == 0:
        oks += 1
    else:
        print('FRAMETINT FAIL mode6 rc=%d' % r6.returncode)
        fails += 1

    r7 = run('idle', 7, 1, 2, 3, 4, '/tmp/ft7.ppm')
    if r7.returncode != 0:
        oks += 1
    else:
        print('FRAMETINT FAIL: mode 7 aceptado (contract: -1)')
        fails += 1

    r4b = run('idle', 4, 255, 0, 0, 255, '/tmp/ft4b.ppm')
    if r4b.returncode == 0 and read_ppm('/tmp/ft4b.ppm')[2] == read_ppm('/tmp/ft4.ppm')[2]:
        oks += 1
    else:
        print('FRAMETINT FAIL: mode4 no determinista')
        fails += 1

    print('FRAMETINT PASS=%d FAIL=%d' % (oks, fails))
    return 0 if fails == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
