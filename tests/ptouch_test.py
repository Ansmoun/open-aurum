"""
Golden de la cadena touch del popup base (u97): totalPopupTouch @0x27a78
(popupdraw.c) sobre el modo CLI "ptouch <ready> <tx> <ty> <zx> <zy>
<zw> <zh> [flag] [arg]".

Compara el port C contra una referencia Python independiente de la
logica verificada en ASM:

  - totalPopupTouch @0x27a78 (llamada del tail @0x2b322 de drawBasePopup):
      r5 = getTouchRecord @0x22e24 (*(GOT 0x7932c) = 0x1066d0);
      r4 = getPopupArea @0x277bc;
      if (readyTouchPress @0x22d60 != 0) -> salir (bne @0x27a8a..8c);
      tx = record[0], ty = record[4] (ldm r5!,{r0,r1} @0x27a8e);
      if (hit @0x22fac(tx, ty, area[0x18], area[0x1c], area[0x30],
        area[0x34]) != 0) pressTouchKeyEvent(-5) @0x22f88
        (movs r0,#5; rsbs @0x27aa4..a8).
  - readyTouchPress @0x22d60: (record[0x10] != 0) — subs r3,r0,#1 +
    sbcs r0,r0,r3 @0x22d68..c (0 -> 0, cualquier otro -> 1).
  - hit @0x22fac: punto en rect INCLUSIVO con semantica con signo:
    rx <= x <= rx+w && ry <= y <= ry+h (cmp/bgt x3 @0x22fb2..c0 +
    lsrs/asrs/adcs @0x22fc4..cc para el borde inferior con signo).
  - pressTouchKeyEvent @0x22f88: if (*flag == 0) { *flag = 1; *arg =
    key; } — flag *(GOT 0x79248) = 0x1066b4 (ldrb/cmp/bne/strb @0x22f8e..96),
    arg *(GOT 0x7925c) = 0x10edf1 (str @0x22f9e). Si flag ya es 1, NO
    toca arg (el evento pendiente previo gana).

Uso: python3 tests/ptouch_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')

# (ready, tx, ty, zx, zy, zw, zh, flag_in, arg_in)
CASES = [
    (0, 5, 5, 0, 0, 10, 10, 0, 0),      # centro: hit -> flag 1, arg -5
    (1, 5, 5, 0, 0, 10, 10, 0, 0),      # ready: sin efecto
    (0, -1, 5, 0, 0, 10, 10, 0, 0),     # x < zx: fuera
    (0, 11, 5, 0, 0, 10, 10, 0, 0),     # x > zx+w: fuera
    (0, 5, -1, 0, 0, 10, 10, 0, 0),     # y < zy: fuera
    (0, 5, 11, 0, 0, 10, 10, 0, 0),     # y > zy+h: fuera
    (0, 0, 5, 0, 0, 10, 10, 0, 0),      # borde x == zx: dentro (inclusivo)
    (0, 10, 5, 0, 0, 10, 10, 0, 0),     # borde x == zx+w: dentro
    (0, 5, 0, 0, 0, 10, 10, 0, 0),      # borde y == zy: dentro
    (0, 5, 10, 0, 0, 10, 10, 0, 0),     # borde y == zy+h: dentro
    (0, -7, -5, -10, -10, 5, 5, 0, 0),  # rect con signo negativo: dentro
    (0, -6, -5, -10, -10, 5, 5, 0, 0),  # x < zx (negativo): fuera
    (0, 5, 5, 0, 0, 10, 10, 1, 42),     # flag ya 1: arg NO se toca
    (0, 5, 5, 0, 0, 10, 10, 2, 42),     # flag != 0 (cualquier valor): sin efecto
]


def ref_run(ready, tx, ty, zx, zy, zw, zh, flag_in, arg_in):
    # totalPopupTouch @0x27a78
    if ready != 0:                       # readyTouchPress @0x22d60
        return (flag_in, arg_in)
    hit = (zx <= tx <= zx + zw) and (zy <= ty <= zy + zh)   # @0x22fac
    if not hit:
        return (flag_in, arg_in)
    if flag_in == 0:                     # pressTouchKeyEvent @0x22f88
        return (1, -5)
    return (flag_in, arg_in)


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    fallos = 0
    for (ready, tx, ty, zx, zy, zw, zh, fi, ai) in CASES:
        r = subprocess.run([BIN, ASSETS, 'ptouch', str(ready), str(tx), str(ty),
                            str(zx), str(zy), str(zw), str(zh), str(fi), str(ai)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('ptouch %s: FAIL exit %d (%s)'
                  % ((ready, tx, ty, zx, zy, zw, zh, fi, ai), r.returncode, r.stderr.strip()))
            fallos += 1
            continue
        got = None
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 3 and p[0] == 'PTOUCH':
                got = (int(p[1].split('=')[1]), int(p[2].split('=')[1]))
        exp = ref_run(ready, tx, ty, zx, zy, zw, zh, fi, ai)
        ok = got == exp
        print('ptouch r%d (%d,%d) z(%d,%d,%d,%d) f%d a%d: PTOUCH%s'
              % (ready, tx, ty, zx, zy, zw, zh, fi, ai,
                 ' OK' if ok else ' FAIL got %s exp %s' % (got, exp)))
        if not ok:
            fallos += 1
    print('ptouch_test: %d/%d OK' % (len(CASES) - fallos, len(CASES)))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
