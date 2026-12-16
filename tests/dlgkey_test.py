#!/usr/bin/env python3
"""Golden de la maquina de dialogo (status 2 de updateGamePlaying).

El espejo python re-deriva las constantes criticas del ELF original con
capstone (llaves de dialogKeyPressed @0x4abac ELF, close_timer 0x14 de la
rama status 2 @0x55cfc ELF, close_timer 0x28 de loadDialogBuffer
@0x4a77c ELF) y modela la maquina de forma independiente; luego compara
la traza completa del binario C (tests/dlgkey_golden.c + port/src/dialog.c).
El modelo imita tambien el conductor: los hooks check imprimen su linea,
close/status imprimen "hook.*", y n_calls cuenta SOLO los marks
(clearAllEmoticon, freeHeadImg), igual que el C.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/dlgkey_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
checks = 0

# ---------------------------------------------- constantes desde el ELF
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.skipdata = True


def imm_set(addr, nbytes):
    """cmp/movs inmediatos en la funcion ELF dada (thumb, inicio par)."""
    code = elf.read(addr, nbytes)
    out = []
    for ins in md.disasm(code, addr):
        if ins.mnemonic in ("cmp", "movs") and "#" in ins.op_str:
            try:
                out.append((ins.mnemonic, int(ins.op_str.split("#")[1], 0)))
            except ValueError:
                pass
    return out


# dialogKeyPressed @ELF 0x4abac (Ghidra 0x5abac): llaves aceptadas.
keys = [v for m, v in imm_set(0x4ABAC, 0x84) if m == "cmp"]
assert 0x23 in keys, f"0x23 no hallado en dialogKeyPressed: {keys}"
assert 0x35 in keys and 0x84 in keys, f"llaves altas ausentes: {keys}"
# -5 se detecta por 'adds r3,#5; bne' (key + 5 == 0).
adds5 = False
for ins in md.disasm(elf.read(0x4ABAC, 0x84), 0x4ABAC):
    if ins.mnemonic == "adds" and ins.op_str.replace(" ", "") == "r3,#5":
        adds5 = True
assert adds5, "patron adds r3,#5 (llave -5) no hallado"
checks += 1

# rama status 2 @ELF 0x55cfc: dlg_type==2 -> close_timer = 0x14.
sts = [v for m, v in imm_set(0x55CFC, 0x24) if m in ("cmp", "movs")]
assert 2 in sts and 0x14 in sts, f"rama status2 sin cmp 2 / movs 0x14: {sts}"
checks += 1

# loadDialogBuffer @ELF 0x4a77c: close_timer = 0x28 (escenas 0x6a/0x6b/0x6e).
assert 0x28 in [v for _, v in imm_set(0x4A77C, 0x120)], "0x28 ausente en loadDialogBuffer"
checks += 1

# clearAllDialogEmoticon @ELF 0x4a68c (re-trazado u327): loop for (i =
# *currentDialogNum 0x110870; i < (s8)*currentTotalLineNum 0x110868; i++)
# checkDialogHeadAndEmoticon(i) @0x4a100. Fijamos la forma: un unico bl a
# 0x4a100, carga GOT de 0x110870/0x110868 y el par cmp/blt del bucle.
clear_emo = list(md.disasm(elf.read(0x4A68C, 0x22), 0x4A68C))
bls = [i.op_str for i in clear_emo if i.mnemonic == "bl"]
assert bls == ["#0x4a100"], f"clearAllDialogEmoticon: bl inesperado {bls}"
# literales GOT: 0x4a6b0 = 0x2ed16 (-> 0x793ac = currentDialogNum
# 0x110870), 0x4a6b4 = 0x2ed0e (-> 0x793a8 = currentTotalLineNum 0x110868).
assert struct.unpack_from("<I", elf.read(0x4A6B0, 4), 0)[0] == 0x2ED16
assert struct.unpack_from("<I", elf.read(0x4A6B4, 4), 0)[0] == 0x2ED0E
mnems = [i.mnemonic for i in clear_emo]
assert "ldrsb" in mnems and "blt" in mnems, f"bucle ausente: {mnems}"
checks += 1


# --------------------------------------------------------- modelo python
class Env:
    def __init__(self):
        self.entry_idx = 0
        self.line_idx = 0
        self.count = 0
        self.stride = 0
        self.close_timer = 0
        self.close_timer2 = 0
        self.dlg_type = 0
        self.mode2 = 0
        self.mode3 = 0
        self.entries_total = 0
        self.saved_status = 0
        self.store = 0
        self.head_flag = 0
        self.visible = 0
        self.calls = 0
        self.marks = []

    def mark(self, out, name):
        self.marks.append(name)
        self.calls += 1


def next_setting(e, out, hook):
    while True:
        v = e.line_idx + e.stride
        if v < e.count:
            e.line_idx = v
            return 0
        e.entry_idx += 1
        if e.entry_idx >= e.entries_total:
            return 1
        if hook(e.entry_idx) == 0:
            return 0


def do_close(e, out):
    out.append(f"hook.close store={e.store}")
    out.append(f"hook.status st={e.saved_status}")
    e.calls += 0  # on_close/set_status no son marks en el conductor C


def key_pressed(e, key, out, hook):
    if not e.visible:
        return
    if e.close_timer2 > 0:
        return
    if (e.mode3 or e.mode2) and key != 0x23:
        return
    if key == 0x23:
        e.mark(out, "clearAllEmoticon")
    else:
        if key not in (-5, 0x35, 0x84):
            return
        if not next_setting(e, out, hook):
            return
    e.mark(out, "freeHeadImg")
    do_close(e, out)
    e.entries_total = 0
    e.head_flag = 0xFF


def status2_tick(e, out, hook):
    if e.dlg_type == 2:
        e.close_timer = 0x14
    t = e.close_timer
    if t > 0:
        t = (t - 1) & 0xFF
        e.close_timer = t
        if t == 0 and next_setting(e, out, hook):
            do_close(e, out)
    if e.close_timer2 > 0:
        e.close_timer2 -= 1
        if e.close_timer2 == 0 and next_setting(e, out, hook):
            do_close(e, out)


def clear_buffer(e, out):
    e.mark(out, "freeHeadImg")
    e.entries_total = 0
    e.head_flag = 0xFF


def clear_variable(e):
    e.entry_idx = -1
    e.line_idx = 0
    e.count = 0
    e.stride = 0
    e.close_timer = 0
    e.close_timer2 = 0
    e.mode2 = 0
    e.mode3 = 0
    e.dlg_type = 0
    e.head_flag = 0


# El hook del conductor imprime y devuelve 1 solo para la entry 2 (comando).
def mk_hook(out):
    return lambda i: (out.append(f"hook.check entry={i}") or (i == 2))

# --------------------------------------------- compilacion y comparacion
subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                "-I", SRC,
                os.path.join(ROOT, "tests", "dlgkey_golden.c"),
                os.path.join(SRC, "dialog.c"),
                "-o", BIN], check=True)
lines = subprocess.run([BIN], capture_output=True, text=True,
                       check=True).stdout.splitlines()

expect = []

# S1: clearDialogVariable.
e = Env()
e.entry_idx = 7; e.line_idx = 9; e.count = 9; e.stride = 9
e.close_timer = 9; e.close_timer2 = 9; e.mode2 = 9; e.mode3 = 9
e.dlg_type = 9; e.head_flag = 9
clear_variable(e)
expect.append(f"S1 entry={e.entry_idx} line={e.line_idx} count={e.count} "
              f"stride={e.stride} total=0 saved=0 head={e.head_flag}")
expect.append(f"S1 misc860=0 ct2={e.close_timer2} ct={e.close_timer} "
              f"m3={e.mode3} m2={e.mode2} type={e.dlg_type} emo=0,0,0")

# S2: paginacion + salto de comando + agotamiento (el hook no toca estado).
e = Env()
e.entries_total = 3
e.count = 2; e.stride = 1; e.line_idx = 0; e.entry_idx = 0
hook = mk_hook(expect)
for i in range(1, 5):
    r = next_setting(e, expect, hook)
    expect.append(f"S2 next{i} line={e.line_idx} entry={e.entry_idx} ret={r}")

# S3: gates y llaves.
e = Env()
e.entries_total = 1; e.saved_status = 1; e.store = 7
hook = mk_hook(expect)
e.visible = 0
key_pressed(e, 0x23, expect, hook)
expect.append(f"S3 calls_invisible={e.calls}")
e.visible = 1
e.close_timer2 = 5
key_pressed(e, 0x23, expect, hook)
expect.append(f"S3 calls_timer2={e.calls}")
e.close_timer2 = 0
e.mode3 = 1
key_pressed(e, -5, expect, hook)
expect.append(f"S3 calls_mode3={e.calls}")
key_pressed(e, 7, expect, hook)
expect.append(f"S3 calls_badkey={e.calls}")
n_marks = e.calls
key_pressed(e, 0x23, expect, hook)
expect.append(f"S3 calls_0x23={e.calls} calls_after={e.calls}")

for k, l in enumerate(e.marks):
    expect.append(f"S3 call[{k}]={l}")
expect.append(f"S3 entry={e.entry_idx} line={e.line_idx} count={e.count} "
              f"stride={e.stride} total={e.entries_total} "
              f"saved={e.saved_status} head={e.head_flag}")

# S4: 0x84 avanza pagina; 0x35 agota la unica entry y cierra.
e = Env()
e.visible = 1; e.entries_total = 1
e.count = 2; e.stride = 1
e.saved_status = 3; e.store = 9
e.calls = 0; e.marks = []
hook = mk_hook(expect)
key_pressed(e, 0x84, expect, hook)
expect.append(f"S4 line={e.line_idx} calls={e.calls}")
key_pressed(e, 0x35, expect, hook)
expect.append(f"S4 calls_close={e.calls}")

for k, l in enumerate(e.marks):
    expect.append(f"S4 call[{k}]={l}")

# S5: dlg_type=2 recarga close_timer=0x14 cada tick (no cuenta atras).
e = Env()
e.visible = 1; e.entries_total = 1
e.dlg_type = 2; e.saved_status = 1; e.store = 5
hook = mk_hook(expect)
for i in range(1, 22):
    status2_tick(e, expect, hook)
    expect.append(f"S5 tick{i} ct={e.close_timer} calls={e.calls}")

# S6: timer2=2 cierra en el tick 2 (ct=0: la seccion 1 no corre).
e = Env()
e.visible = 1; e.entries_total = 1
e.close_timer = 0; e.close_timer2 = 2
e.saved_status = 6; e.store = 11
hook = mk_hook(expect)
for i in range(1, 4):
    status2_tick(e, expect, hook)
    expect.append(f"S6 tick{i} ct2={e.close_timer2} calls={e.calls}")

# S7: clearDialogBuffer.
e = Env()
e.entries_total = 4; e.head_flag = 3
clear_buffer(e, expect)
expect.append(f"S7 total={e.entries_total} head={e.head_flag} calls={e.calls}")

# S8: clearAllDialogEmoticon @0x4a68c: for (i = entry_idx 0x110870;
# i < (s8)count 0x110868; i++) check(i). El conductor C imprime
# "hook.check entry=i" por llamada (rec_check_head), sin marks.
def s8(entry_idx, count):
    return [f"hook.check entry={i}" for i in range(entry_idx, count)]

expect += s8(1, 3)
expect.append("S8 mid entry=1 count=3")
expect += s8(-1, 2)
expect.append("S8 neg entry=-1 count=2")

fails = 0
n = max(len(expect), len(lines))
for i in range(n):
    a = expect[i] if i < len(expect) else "<falta>"
    b = lines[i] if i < len(lines) else "<sobra>"
    if a != b:
        print(f"DIFF linea {i}:\n  modelo : {a!r}\n  binario: {b!r}")
        fails += 1

checks += len(expect)
if fails:
    sys.exit(1)
print(f"dlgkey_golden OK ({checks} checks)")
