"""
Golden del logo del boot (u95): handleLogo @0x38db4 via drawViolence
@0x3a7f0 (estado 1, hold 3000 ms) y drawOddyArtsLogo @0x38e3c (estado 4,
hold 2000 ms + setLoadType(0) al completar el fade-out), sobre el modo
CLI "bootlogo <lt> <frames>".

Compara el port C contra una referencia Python independiente de la
maquina de estados verificada en ASM:

  - handleLogo @0x38db4 sobre logoStatus @0x28d90/0x28da0 (u88) y
    logoAlpha (short @0x11c5ca):
      status 1: if (getProcessTime @0x61db4 (now - rec) cumplido)
        setLogoStatus(2);
      status 2: alpha = (short)(alpha - 0xf); if (alpha < 1)
        { alpha = 0; freeTmpImgs @0x6066c; return 1; } else return 0;
      status 0: alpha = (short)(alpha + 0xf); if (alpha < 0xff)
        return 0; else { alpha = 0xff; setLogoStatus(1);
        setProcessTime @0x61d9c (rec = now); return 0; }
      otro status: return 0.
  - drawOddyArtsLogo (estado 4): if (handleLogo(2000)) setLoadType(0)
    (@0xfa << 3 = 2000; asm 0x2b0c movs r0,#0xfa; lsls r0,#3).
  - drawViolence (estado 1, solo locale ko): if (handleLogo(3000))
    setGameStatusGameMenu(4) (pool @ELF 0x2a870 = 3000 ms).
  - setLoadType(0) @0x32884: paso=0, total=8, setGamePlayStatus(3);
    updateLoad @0x32b90 lt0: paso 8 @0x22c5c -> setGameStatusGameMenu(6)
    + setGamePlayStatus(1) (menu primero), tail paso++ @0x22cc8 en todos
    los frames de carga.
  - Reloj: boot_frame suma 50 ms por frame (GLSurfaceView sleep 50ms);
    now en el frame f (0-based) = 50*(f+1).
  - boot_init (locale 0): menu 4 (logo OddyArts), playStatus 1,
    logoAlpha 0, logoStatus 0; setLoadType fija playStatus.

Cronometria lt1/lt2 (hold 2000): fade-in 17 frames (alpha 15..255 en
f0..f16; en f16 alpha=255, status 1, rec=now=850); hold: now-850 >= 2000
en f56 (status 2); fade-out f57..f73 (alpha 240..15); f73: alpha 0 ->
return 1 -> setLoadType(0) (play 3); carga lt0 f74..f81 (paso 8 en f81 ->
menu 6, play 1). Uso: python3 tests/bootlogo_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')

# (load_type, frames)
CASES = [
    (1, 100),   # logo completo: fade-in, hold 2000, fade-out, setLoadType(0), carga, titulo
    (2, 100),   # mismo camino (estado 4 compartido)
    (1, 20),    # solo fade-in y principio del hold
    (0, 12),    # sin logo: carga directa a titulo (logoStatus/alpha quietos)
    (3, 12),    # carga tipo 3: sin logo, menu 6 en f5
]


def ref_run(load_type, frames):
    # boot_init (locale 0): menu 4, play 1, alpha 0, status 0, now 0, rec 0.
    play, menu = 1, 4
    paso, total = 0, 0
    alpha, status, rec = 0, 0, 0
    now = 0
    cur_lt = load_type             # setLoadType fija el loadType del Boot
    # setLoadType @0x32884
    if load_type == 0:
        total, play = 8, 3
    elif load_type == 3:
        total, play = 6, 3
    elif load_type in (1, 2):
        total, play = 7, 2
    out = []
    for f in range(frames):
        now += 50                    # boot_frame: reloj virtual 20fps
        if play == 3:                # updateLoad @0x32b90 (sin logo: no openPaint)
            if cur_lt == 0 and 1 <= paso <= 8:
                if paso == 8:        # @0x22c5c: menu primero
                    menu, play = 6, 1
            elif cur_lt == 3 and 1 <= paso <= 6:
                if paso == 6:        # @0x22cbc: play primero
                    play, menu = 1, 6
            paso += 1                # tail @0x22cc8
        else:                        # openPaint @0x50ccc -> case 4 (estado 1 ko fuera de alcance)
            if menu == 4:            # drawOddyArtsLogo @0x38e3c
                done = 0
                if status == 1:              # hold (getProcessTime @0x61db4)
                    if now - rec >= 2000:    # 0xfa << 3
                        status = 2
                elif status == 2:            # fade-out -0xf
                    alpha = (alpha - 15) & 0xffff
                    if alpha >= 0x8000:      # (short) negativo
                        alpha |= -0x10000
                    if alpha < 1:
                        alpha = 0
                        done = 1             # freeTmpImgs + return 1
                elif status == 0:            # fade-in +0xf
                    alpha = (alpha + 15) & 0xffff
                    if alpha < 0xff:
                        pass
                    else:
                        alpha = 0xff
                        status = 1
                        rec = now            # setProcessTime @0x61d9c
                if done:
                    paso, total = 0, 8       # setLoadType(0) @0x32884
                    play = 3                 # setGamePlayStatus(3)
                    cur_lt = 0               # 0x106750 = 0
        out.append((f, play, menu, paso, total, status, alpha))
    return out


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    fallos = 0
    for (lt, frames) in CASES:
        r = subprocess.run([BIN, ASSETS, 'bootlogo', str(lt), str(frames)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('bootlogo lt%d: FAIL exit %d (%s)'
                  % (lt, r.returncode, r.stderr.strip()))
            fallos += 1
            continue
        got = []
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 8 and p[0] == 'LOGO':
                got.append(tuple(int(x) for x in p[1:]))
        exp = ref_run(lt, frames)
        ok = got == exp
        bad = next((i for i, (g, e) in enumerate(zip(got, exp)) if g != e), None)
        print('bootlogo lt%d frames%d: %d/%d LOGO%s'
              % (lt, frames, len(got), len(exp),
                 ' OK' if ok else ' FAIL primera dif frame %s: got %s exp %s'
                 % (bad, got[bad] if bad is not None else '-',
                    exp[bad] if bad is not None else '-')))
        if not ok:
            fallos += 1
    print('bootlogo_test: %d/%d OK' % (len(CASES) - fallos, len(CASES)))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
