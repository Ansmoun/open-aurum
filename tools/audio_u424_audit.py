#!/usr/bin/env python3
"""u424 / contract_audio §4: oráculo del cluster vibración + subsistemas
vecinos (mensajes 0x11c8b4, feedback 0x1066d0) contra el .so crudo.

Cierra los 3 PENDIENTES de contract_audio §2:
  #1/#2 barrido EXHAUSTIVO de xrefs PC-relativas (ldr literal T1 + add
     Rd,pc con el mismo registro, k=1..8; los pools guardan offsets
     w, resueltos como w + add_addr + 4): 19 sites en todo .text. Los
     únicos accesos nativos a los globals de vibración 0x11c5c0/0x11c5c8/
     0x106749 son stopVib 0x60ca0 y runVib 0x60cbc -> sin escritor nativo
     del nivel/counter/flag (HIPÓTESIS: los arma el lado Java vía JNI).
  #3 JNI_StopVibrator 0x1c9d9 existe (dynsym, nombres Java en .rodata)
     pero tiene 0 callers BL (código muerto, como los stubs BGM).
Hallazgos nuevos (insns verificadas): subsistema MENSAJES con struct
@0x11c8b4 (init memset 0x2c @0x60e90, ctors 0x61670/0x617a4/0x61814/
0x618ac/0x61964, render 0x60ea8) y subsistema FEEDBACK con struct
@0x1066d0 (getS1 0x22d60 con 67 callers, setters 0x22d74/0x22db8/
0x22dec, tick 0x22e30, handler 0x22e6c, contenedor 0x22ec4 que encadena
play2 0x58b64)."""
from elftools.elf.elffile import ELFFile
from capstone import *

SO = "extracted/lib/armeabi/libGameNDKLIB.so"
f = open(SO, "rb")
elf = ELFFile(f)
segs = [(s["p_vaddr"], s["p_filesz"], s.data())
        for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"]


def read(a, n):
    for b, sz, d in segs:
        if b <= a < b + sz:
            return d[a - b:a - b + n]
    raise ValueError(hex(a))


def u16(a):
    return int.from_bytes(read(a, 2), "little")


def u32(a):
    return int.from_bytes(read(a, 4), "little")


def bl_target(a):
    hw1, hw2 = u16(a), u16(a + 2)
    if (hw1 & 0xF800) != 0xF000 or (hw2 & 0xD000) != 0xD000:
        return None
    off = ((hw1 & 0x7FF) << 11) | (hw2 & 0x7FF)
    if off & 0x200000:
        off -= 0x400000
    return a + 4 + off * 2


fails = []


def check(name, got, want):
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


# ---- 1. dynsym/rodata: JNI de vibración ----
syms = {}
for sec in elf.iter_sections():
    if sec.name == ".dynsym":
        for sym in sec.iter_symbols():
            syms[sym.name] = (sym["st_value"], sym["st_size"])
check("JNI_StartVibrator", syms.get("JNI_StartVibrator"), (0x1C969, 112))
check("JNI_StopVibrator", syms.get("JNI_StopVibrator"), (0x1C9D9, 104))
rodata = [s for s in elf.iter_sections() if s.name == ".rodata"][0].data()
check("rodata startVibrator/stopVibrator (Java)",
      b"startVibrator\x00stopVibrator" in rodata, True)

# ---- 2. slots GOT (R_ARM_RELATIVE = 23) ----
rel = {}
for sec in elf.iter_sections():
    if sec.header["sh_type"] == "SHT_REL":
        for r in sec.iter_relocations():
            rel[r["r_offset"]] = r["r_info_type"]
SLOTS = [(0x79D2C, 0x11C5C8), (0x79D28, 0x11C5C0), (0x79330, 0x106749),
         (0x79D30, 0x11C8B4), (0x7932C, 0x1066D0)]
for slot, glob in SLOTS:
    check(f"slot {slot:#x} tipo", rel.get(slot), 23)
    check(f"slot {slot:#x} addend", u32(slot), glob)

# ---- 3. barrido PC-relativo exhaustivo (T1 + add Rd,pc, k=1..8) ----
text = [s for s in elf.iter_sections() if s.name == ".text"][0]
tbase = text.header["sh_addr"]
tdata = text.data()
WANT = {0x79D2C: "flag", 0x79D28: "counter", 0x79330: "level",
        0x79D30: "msgs", 0x7932C: "fb"}


def add_rd_pc(hw):
    # ADD (register) T2: [15:9]=0100010, bit8=0, bit7=D, [6:3]=Rm, [2:0]=Rdn
    if (hw & 0xFE00) == 0x4400 and ((hw >> 3) & 0xF) == 15:
        return ((hw >> 7) & 1) << 3 | (hw & 7)
    return None


hits = set()
for off in range(0, len(tdata) - 1, 2):
    a = tbase + off
    hw = int.from_bytes(tdata[off:off + 2], "little")
    if not (0x4800 <= hw <= 0x4FFF):
        continue
    rt = (hw >> 8) & 7
    pool = ((a + 4) & ~3) + (hw & 0xFF) * 4
    try:
        w = u32(pool)
    except ValueError:
        continue
    for k in range(1, 9):
        rd = add_rd_pc(u16(a + 2 * k))
        if rd is not None:
            if rd == rt:
                r = (w + a + 2 * k + 4) & 0xFFFFFFFF
                if r in WANT:
                    hits.add((a, r))
            break

EXPECTED_HITS = {
    (0x22D60, 0x7932C), (0x22D7E, 0x7932C), (0x22DCA, 0x7932C),
    (0x22DFE, 0x7932C), (0x22E24, 0x7932C), (0x22E30, 0x7932C),
    (0x22E56, 0x7932C), (0x22E7A, 0x7932C),
    (0x60CA0, 0x79D2C), (0x60CAA, 0x79D28), (0x60CBE, 0x79D2C),
    (0x60CCA, 0x79330), (0x60CDA, 0x79D28),
    (0x60E92, 0x79D30), (0x61676, 0x79D30), (0x617BE, 0x79D30),
    (0x6181A, 0x79D30), (0x618B2, 0x79D30), (0x61990, 0x79D30),
}
check("xrefs PC-rel (exactas, 19 sites)", hits, EXPECTED_HITS)
VIB = {(0x60CA0, 0x79D2C), (0x60CAA, 0x79D28), (0x60CBE, 0x79D2C),
       (0x60CCA, 0x79330), (0x60CDA, 0x79D28)}
check("globals de vibración: solo stopVib/runVib (sin escritores)",
      {h for h in hits if h[1] in (0x79D2C, 0x79D28, 0x79330)}, VIB)

# ---- 4. blsweep de callers ----


def blsweep(target):
    out = []
    for off in range(0, len(tdata) - 3, 2):
        a = tbase + off
        if bl_target(a) == target:
            out.append(a)
    return out


check("callers JNI_StartVibrator", blsweep(0x1C968), [0x60CEC])
check("callers JNI_StopVibrator (muerto)", blsweep(0x1C9D8), [])
for tgt, want in [(0x60E90, [0x22742]), (0x22D74, [0x23154]),
                  (0x22DEC, [0x231CC]), (0x22DB8, [0x2324C]),
                  (0x60EA8, [0x61766, 0x61802, 0x61874]),
                  (0x22E6C, [0x22F5E]), (0x22E50, [0x22F62]),
                  (0x22E30, [0x22E52]), (0x22EC4, [0x230E6]),
                  (0x61670, None), (0x617A4, None), (0x61814, []),
                  (0x618AC, [0x4AE48]), (0x61964, None)]:
    got = blsweep(tgt)
    if want is None:
        check(f"callers {tgt:#x} no vacios", len(got) > 0, True)
    else:
        check(f"callers {tgt:#x}", got, want)
got_get = blsweep(0x22D60)
check("callers getS1 0x22d60 (count)", len(got_get), 67)
check("getS1 primer caller", got_get[0], 0x1D620)
check("getS1 ultimo caller", got_get[-1], 0x50252)

# ---- 5. insns clave por (mnemónico, op_str) ----
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def insn_at(a):
    for i in md.disasm(read(a, 4), a):
        return i.mnemonic, i.op_str.replace("#", "")
    return None, None


KEY = [
    (0x60E90, "push", "{r3, lr}"), (0x60E94, "movs", "r1, 0"),
    (0x60E96, "movs", "r2, 0x2c"), (0x60E9C, "blx", "0x1ad10"),
    (0x22D66, "ldrb", "r0, [r3, 0x10]"), (0x22D6A, "sbcs", "r0, r3"),
    (0x22D6C, "bx", "lr"),
    (0x22D88, "strb", "r2, [r3, 0x10]"),
    (0x22DA2, "strb", "r2, [r3, 0x11]"),
    (0x22DAC, "str", "r2, [r3, 0x14]"),
    (0x22DD0, "str", "r2, [r3]"), (0x22DE0, "str", "r4, [r3, 4]"),
    (0x22E04, "str", "r2, [r3]"), (0x22E18, "strb", "r2, [r3, 0x11]"),
    (0x22E36, "ldr", "r2, [r3, 0x14]"), (0x22E40, "adds", "r2, 1"),
    (0x22E48, "str", "r2, [r3, 0x14]"),
    (0x22E80, "ldr", "r0, [r5, 0x14]"), (0x22E8E, "bl", "0x6e990"),
    (0x61694, "str", "r3, [r4, 0x10]"), (0x616C2, "bl", "0x6e990"),
    (0x616BE, "bhi", "0x61752"), (0x616E6, "movs", "r2, 0x3c"),
    (0x6172E, "movs", "r2, 0x87"), (0x61730, "lsls", "r2, r2, 1"),
    (0x61746, "movs", "r2, 0xa5"),
    (0x60EAA, "sub", "sp, 0x3c"),
    (0x60CA0, "ldr", "r3, [pc, 0x10]"), (0x60CA8, "strb", "r2, [r3]"),
    (0x60CB0, "str", "r2, [r3]"), (0x60CCA, "ldr", "r3, [pc, 0x30]"),
    (0x60CEC, "bl", "0x1c968"), (0x60CF2, "strb", "r3, [r4]"),
    (0x22742, "bl", "0x60e90"), (0x23148, "bl", "0x22d60"),
    (0x23154, "bl", "0x22d74"), (0x231CC, "bl", "0x22dec"),
    (0x2324C, "bl", "0x22db8"), (0x22F5E, "bl", "0x22e6c"),
    (0x22F62, "bl", "0x22e50"), (0x22F66, "bl", "0x58b64"),
]
for a, mn, op in KEY:
    check(f"insn @{a:#x}", insn_at(a), (mn, op))

# ---- 6. 0x1ad10 es stub de PLT ----
plt_sec = [s for s in elf.iter_sections() if s.name == ".plt"]
check(".plt existe", len(plt_sec), 1)
if plt_sec:
    b, sz = plt_sec[0].header["sh_addr"], plt_sec[0].header["sh_size"]
    check("0x1ad10 en .plt", b <= 0x1AD10 < b + sz, True)
    check("0x1acb0 (malloc u298) en .plt", b <= 0x1ACB0 < b + sz, True)

if fails:
    print("FALLOS:")
    for x in fails:
        print(" -", x)
    raise SystemExit(1)
print(f"TODO CONFORME ({len(KEY) + 2 * len(SLOTS) + 3 + 18 + 2} checks)")
