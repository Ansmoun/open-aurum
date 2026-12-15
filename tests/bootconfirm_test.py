"""
Golden de boot_confirm (gameTitleKey @0x2a4ac / gameTitleTouch @0x2a4d0,
boot.c) sobre el modo CLI "bootrun <lt> <frames> [confirm_at]".

Compara el port C contra una referencia Python independiente de la
maquina de estados verificada en ASM:

  - gameTitleKey @0x2a4ac: if (*(u8*)global_0x1066f8 (GOT 0x79254) != 0) {
    play(0x1c, 0) @0x58a20 + setGameStatusGameMenu(7) @0x29eac; }
  - gameTitleTouch @0x2a4d0: if (readyTouchPress @0x22d60() == 0) {
    play(0x1c) + setGameStatusGameMenu(7); } — el helper lee byte[0x10]
    del record 0x1066d0 (GOT 0x7932c) y devuelve (byte != 0)
    (subs r3,r0,#1 + sbcs r0,r0,r3 @0x22d68..c; correccion u97, el
    observable del golden no cambia: == 0 solo con byte 0).
    Sin callers por bl a 0x2a4ac/0x2a4d0 (bl-scan): entrada via capa
    Android/JNI; en el port, rayapp.c + boot_confirm.
  - Ventana del llamador (documentada en openPaint @0x50ccc, comentario
    boot.h): solo estado 6 con counter > 0x2d -> boot_confirm la integra:
    if (menu == 6 && counter > 0x2d) { sfx 0x1c; setGameStatusGameMenu(7); }.
  - setGameStatusGameMenu(7) @0x29eac: menuStatus = 7, popupType = -1;
    en el port, finished = 1 (handover al menu principal).
  - Tail comun de openPaint @0x51060: counter += 1 en TODOS los estados;
    clamp @0x50d5e: estado 6 y counter > 0x64 -> counter = 0x64.
    counter arranca en 0 @0x39eac (case 6 de setGameStatusGameMenu).
  - Disparo automatico (RAYAPP_BOOT_CONFIRM_AT / confirm_at CLI): el
    boot_frame dispara boot_confirm en paint_counter == confirm_at
    (paint_counter 1-based, ++ al inicio de cada frame), ANTES del
    updateLoad/openPaint del frame.
  - updateLoad @0x32b90 (reutilizado de bootload_test u69): lt0 paso 8 ->
    setGameStatusGameMenu(6) + setGamePlayStatus(1) (menu primero, orden
    @0x22c5c); lt3 paso 6 -> playStatus 1 y luego menu 6 (@0x22cbc).

Cronometria del titulo (lt0): load ocupa frames 0..7 (paso 1..8); en el
frame 7 menu=6 y play=1, y openPaint corre en ese mismo frame
(counter 0 -> 1). En el frame f (0-based) el counter vale f-6; la ventana
counter > 0x2d abre en f = 52 (counter 46).

Uso: python3 tests/bootconfirm_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')

# (load_type, frames, confirm_at) — confirm_at -1 = sin disparo.
CASES = [
    (0, 60, 53),    # ventana abierta: counter 46 > 0x2d en f52 -> menu 7, finished 1
    (0, 60, 31),    # f30, counter 24 <= 0x2d -> sin efecto; menu 6 hasta el final
    (0, 20, 4),     # f3 en plena carga (menu 4, play 3) -> sin efecto
    (0, 75, 74),    # f73, counter 67 > 0x2d -> dispara
    (0, 120, -1),   # sin confirm: clamp del counter a 0x64 en estado 6
    (1, 10, 5),     # lt1 sin pantalla de carga (play 2, menu 4) -> sin efecto
    (3, 15, 11),    # lt3: f10 carga, f11 menu 6 con counter 1 -> sin efecto
]


def ref_run(load_type, frames, confirm_at):
    # boot_init (locale 0) + setLoadType; counter 0 @0x39eac al entrar a estado 6.
    play, menu, paso, total, counter, finished = 1, 4, 0, 0, 0, 0
    if load_type == 0:
        total, play = 8, 3
    elif load_type == 3:
        total, play = 6, 3
    elif load_type in (1, 2):
        total, play = 7, 2
    out = []
    for f in range(frames):
        pc = f + 1
        # boot_frame: confirm automatico ANTES de update/paint (paint_counter 1-based)
        if confirm_at >= 0 and pc == confirm_at and menu == 6 and counter > 0x2d:
            finished = 1          # play(0x1c) + setGameStatusGameMenu(7) @0x29eac
            menu = 7
        if play == 3:             # updateLoad @0x32b90
            if load_type == 0 and 1 <= paso <= 8:
                if paso == 8:     # @0x22c5c: menu primero
                    menu, play = 6, 1
            elif load_type == 3 and 1 <= paso <= 6:
                if paso == 6:     # @0x22cbc: play primero
                    play, menu = 1, 6
            paso += 1             # tail @0x22cc8, en TODOS los frames de carga
        else:                     # openPaint @0x50ccc
            counter += 1          # tail comun @0x51060
            if menu == 6 and counter > 0x64:
                counter = 0x64    # clamp @0x50d5e
        out.append((f, play, menu, paso, total, finished))
    return out


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    fallos = 0
    for (lt, frames, confirm_at) in CASES:
        r = subprocess.run([BIN, ASSETS, 'bootrun', str(lt), str(frames), str(confirm_at)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('bootrun lt%d cf%d: FAIL exit %d (%s)'
                  % (lt, confirm_at, r.returncode, r.stderr.strip()))
            fallos += 1
            continue
        got = []
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 7 and p[0] == 'STATE':      # con confirm: + finished
                got.append(tuple(int(x) for x in p[1:7]))
            elif len(p) == 6 and p[0] == 'STATE':    # sin confirm: finished 0
                got.append(tuple(int(x) for x in p[1:6]) + (0,))
        exp = ref_run(lt, frames, confirm_at)
        ok = got == exp
        bad = next((i for i, (g, e) in enumerate(zip(got, exp)) if g != e), None)
        print('bootrun lt%d cf%d: %d/%d STATE%s'
              % (lt, confirm_at, len(got), len(exp),
                 ' OK' if ok else ' FAIL primera dif frame %s: got %s exp %s'
                 % (bad, got[bad] if bad is not None else '-',
                    exp[bad] if bad is not None else '-')))
        if not ok:
            fallos += 1
    print('bootconfirm_test: %d/%d OK' % (len(CASES) - fallos, len(CASES)))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
