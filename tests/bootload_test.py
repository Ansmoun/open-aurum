"""
Golden de la secuencia de carga del boot: setLoadType @0x32884 +
updateLoad @0x32b90 (boot.c).

Compara el modo CLI "bootrun" contra una referencia Python independiente
de la maquina de estados verificada en ASM (ELF 0x22b90..0x22cc8):

  - setLoadType @0x32884 (jumptable 4 casos + tail setGamePlayStatus(3)):
    lt0 -> total=8, lt3 -> total=6, lt1/lt2 -> total=7 + setGamePlayStatus(2)
    SIN setGamePlayStatus(3) (no pasan por la pantalla de carga; en el port
    ese handover es el puente world_setup de rayapp.c, fallo #10).
    En todos: paso=0, loadType=lt.
  - updateLoad @0x32b90: DOS jumptables TBB segun loadType
    (getLoadType @0x22840), tail comun @0x22cc8 paso += 1:
      lt0 -> ELF 0x22bba pasos 1..8 (tabla 04 10 36 3b 3e 7e 7b 51):
        paso 6 @0x22cb6 -> loadOpenImgs @0x70354;
        paso 8 @0x22c5c -> setGameStatusGameMenu(6) + setGamePlayStatus(1);
        pasos 1-5,7: cargas de datos (p1 createTempBuffer @0x7e280 0x384 +
        @0x33510, p2 globals, p3 @0x5f0d4+@0x59acc, p4 loadBaseImg
        @0x70288, p5 bucle 40 items @0x68c80/@0x56d64, p7 @0x636c8) -> en
        el port, world_setup (adaptacion documentada).
      lt3 -> ELF 0x22c74 pasos 1..6 (tabla 03 0e 17 1c 1f 22):
        paso 5 @0x22cb6 -> loadOpenImgs @0x70354;
        paso 6 @0x22cbc -> setGamePlayStatus(1) + setGameStatusGameMenu(6)
        (orden INVERTIDO respecto a lt0);
        pasos 1-4: @0x76e84+@0x669a0, @0x566a4+@0x57088+@0x33300,
        @0x57330+@0x706b8, @0x636c8 -> world_setup.
  - boot_frame: updateLoad solo corre con playStatus 3; el paint no toca
    STATE observable (open_paint estados 4/6 solo mueven counter/logo
    internals; la salida del logo lt1/lt2 a setLoadType(0) cae en el frame
    ~74, fuera de la ventana de 8 frames).

Hallazgo del golden (u69): el port solo tenia la jumptable lt0; la ruta
lt3 (pantalla de carga tipo 3) faltaba entera y lt1/lt2 entraban a la
pantalla de carga con total=0 (div/0) en vez de playStatus 2.

Uso: python3 tests/bootload_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')

CASES = [
    (0, 12),   # logo OddyArts -> pantalla de carga 8 pasos -> titulo
    (3, 12),   # pantalla de carga tipo 3: 6 pasos, transicion en frame 6
    (1, 8),    # seleccion de heroe: sin pantalla de carga (playStatus 2)
    (2, 8),    # continuar partida: sin pantalla de carga (playStatus 2)
]


def ref_run(load_type, frames):
    # boot_init (locale 0): menu 4, playStatus 1, paso 0, total 0.
    play, menu, paso, total = 1, 4, 0, 0
    paso = 0                          # setLoadType: paso = 0
    if load_type == 0:
        total = 8
        play = 3                      # tail setGamePlayStatus(3)
    elif load_type == 3:
        total = 6
        play = 3
    elif load_type in (1, 2):
        total = 7
        play = 2                      # sin setGamePlayStatus(3)
        return [(f, play, menu, paso, total) for f in range(frames)]
    out = []
    for f in range(frames):
        if play == 3:                 # boot_frame: updateLoad solo en playStatus 3
            if load_type == 0 and 1 <= paso <= 8:
                if paso == 8:         # @0x22c5c
                    menu = 6          # setGameStatusGameMenu(6)
                    play = 1          # setGamePlayStatus(1)
            elif load_type == 3 and 1 <= paso <= 6:
                if paso == 6:         # @0x22cbc
                    play = 1          # setGamePlayStatus(1) PRIMERO
                    menu = 6          # setGameStatusGameMenu(6)
            paso += 1                 # tail @0x22cc8
        out.append((f, play, menu, paso, total))
    return out


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    fallos = 0
    for (lt, frames) in CASES:
        r = subprocess.run([BIN, ASSETS, 'bootrun', str(lt), str(frames)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('bootrun lt%d: FAIL exit %d (%s)'
                  % (lt, r.returncode, r.stderr.strip()))
            fallos += 1
            continue
        got = []
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 6 and p[0] == 'STATE':
                got.append((int(p[1]), int(p[2]), int(p[3]), int(p[4]), int(p[5])))
        exp = ref_run(lt, frames)
        ok = got == exp
        bad = next((i for i, (g, e) in enumerate(zip(got, exp)) if g != e), None)
        print('bootrun lt%d frames%d: %d/%d STATE%s'
              % (lt, frames, len(got), len(exp),
                 ' OK' if ok else ' FAIL primera dif frame %s: got %s exp %s'
                 % (bad, got[bad] if bad is not None else '-',
                    exp[bad] if bad is not None else '-')))
        if not ok:
            fallos += 1
    print('bootload_test: %d/%d OK' % (len(CASES) - fallos, len(CASES)))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
