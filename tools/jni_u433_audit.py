#!/usr/bin/env python3
"""u433 / contract_jni §12: familia play (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- dynsym: play 0x58a20 (116B), startSound 0x58a94 (58B), runSound
  0x58ad0 (120B), stop 0x58b48 (28B), play2 0x58b64 (280B).
- play(id, flag): gates 0x79348→.bss 0x10673d y 0x79344→0x10673e con
  tabla de bytes 0xd8d37 (ids 0..12 = 0, 13+ = 1; en archivo, no .bss):
  gate A==0 bloquea tabla[id]==1, gate B==0 bloquea tabla[id]==0;
  luego encola: *0x11c400 = id (pending), *0x11c3fa = flag; estado
  *0x11c3f9 = 0xa (con re-encola si estado != 0xa).
- startSound(id, loop): 0x6c0da = predicado id > 12 (cmp #0xc); id>12 →
  wrapper 0x6c0e6 → 0x1c62c; id<=12 → 0x1c4e0 (si 0) → 0x6c0f6 →
  0x1c408, 0x6c134 → 0x6c114 (escribe id en *(slot 0x79E58 → .bss
  0x1ea138)) + 0x1c398,
  0x6c0fe → 0x1c470 con truco bool (subs/sbcs).
- runSound: gate *0x11c3e8 (slot 0x79C28) != 0 y *0x11c400 >= 0 →
  startSound(id, *0x11c3fa); guarda id en *0x11c3fc (slot 0x79A14),
  copia estado 0x11c3f9 → 0x11c3f8 (slot 0x79C18), loop = (*0x11c3fa==0)
  ? -1 : 1 (truco subs/sbcs/rsbs/orr) a *0x11c41c (slot 0x79A10),
  pending = -1, gate = 0.
- stop: wrapper 0x6c0ee → 0x1c69c; limpia gate *0x11c3e8 si != 0.
- play2: gates de contexto (estado *0x106758 == 2, byte 0x110f01 en
  {1,2}, tabla halfwords *(0x110954) + *0x110870*2 ∈ {0x6a,0x6b,0x6e},
  bytes 0x110953/0x110952); auto-play: structs stride 0x24 en
  *(0x79508)→0xbe2d6 (en archivo), campo short +0x12, short índice en
  *(0x79324)→0x110efe; bl play(id, 1) @0x58c10 y gate=1; luego si
  pending != -1 y nivel *0x11c408 != 0 → bl stop @0x58c30 y gate=1.
- backend: wrappers 0x6c0e6→0x1c62c, 0x6c0ee→0x1c69c, 0x6c0f6→0x1c408,
  0x6c0fe→0x1c470; 0x6c114 slot (0x6c116+4+0xdd3e)=0x79E58 →
  .bss 0x1ea138; loop de
  liberación 0x6c144 (32 iteraciones, cmp #0x20, bl 0x6c0da +
  bl 0x1c5bc)."""
import struct
import sys

sys.path.insert(0, "tools")
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

fails = []
N = 0


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


SO = "extracted/lib/armeabi/libGameNDKLIB.so"
data = open(SO, "rb").read()
segs = []
e_phoff, = struct.unpack_from("<I", data, 0x1C)
eps, epn = struct.unpack_from("<HH", data, 0x2A)
for i in range(epn):
    o = e_phoff + i * eps
    t, off, va, _, fsz, _ = struct.unpack_from("<6I", data, o)
    if t == 1:
        segs.append((va, off, fsz))


def rd(a, n=4):
    for va, off, sz in segs:
        if va <= a < va + sz:
            return data[off + a - va:off + a - va + n]
    raise ValueError(f"dirección {a:#x} fuera de segmentos")


def u16(a):
    return int.from_bytes(rd(a, 2), "little")


def u32(a):
    return int.from_bytes(rd(a, 4), "little")


DYN, DSTR = 0x114, 0x9da4


def symname(idx):
    n, = struct.unpack_from("<I", data, DYN + idx * 16)
    end = data.index(b"\0", DSTR + n)
    return data[DSTR + n:end].decode()


addr2name = {}
for i in range(0x9C90 // 16):
    val, sz = struct.unpack_from("<II", data, DYN + i * 16 + 4)
    nm = symname(i)
    if nm and val:
        addr2name[(val & ~1, sz)] = nm

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def bls(a, n):
    return [(i.address, int(i.op_str.lstrip("#"), 16))
            for i in md.disasm(rd(a, n), a) if i.mnemonic in ("bl", "blx")]


# --- 1. dynsym ---
EXPECT = {
    ("play", 116): 0x58A20,
    ("startSound", 58): 0x58A94,
    ("runSound", 120): 0x58AD0,
    ("stop", 28): 0x58B48,
    ("play2", 280): 0x58B64,
}
for (nm, sz), va in EXPECT.items():
    check(f"dynsym {nm}@{va:#x}", addr2name.get((va, sz)), nm)

# --- 2. play: slots y gates ---
check("play GOT base ADR", (0x58A26 + 4 + 0x2148A) & 0xFFFFFFFF, 0x79EB4)
PSLOTS = (
    ("gate A", 0x58A7C, 0xFFFFF494, 0x79348, 0x10673D),
    ("tabla", 0x58A80, 0xFFFFFD70, 0x79C24, 0xD8D37),
    ("gate B", 0x58A84, 0xFFFFF490, 0x79344, 0x10673E),
    ("pending", 0x58A88, 0xFFFFFD5C, 0x79C10, 0x11C400),
    ("estado", 0x58A8C, 0xFFFFFD60, 0x79C14, 0x11C3F9),
    ("flag", 0x58A90, 0xFFFFF7E4, 0x79698, 0x11C3FA),
)
for lbl, la, lit, slot, target in PSLOTS:
    check(f"play lit {lbl}", u32(la), lit & 0xFFFFFFFF)
    check(f"play slot {lbl} = {target:#x}",
          (0x79EB4 + lit) & 0xFFFFFFFF, slot)
    check(f"play *{slot:#x} = {target:#x}", u32(slot), target)
check("play tabla bytes 0xd8d37", list(rd(0xD8D37, 16)),
      [0] * 13 + [1, 1, 1])
check("play gate A==0 y tabla==1 → return", u16(0x58A38), 0xD01C)
check("play gate B==0 y tabla==0 → return", u16(0x58A4C), 0xD012)
check("play pending<0 → encola+flag", u16(0x58A5A), 0xDA04)
check("play str pending / strb flag", (u16(0x58A5C), u16(0x58A62)),
      (0x6010, 0x7019))
check("play estado!=0xa → re-encola", (u16(0x58A68), u16(0x58A6C)),
      (0x56E3, 0xD000))
check("play estado=0xa", (u16(0x58A70), u16(0x58A72)), (0x230A, 0x7023))

# --- 3. startSound ---
t = bls(0x58A94, 0x3A)
for a, x, lbl in ((0x58A9A, 0x6C0DA, "predicado id>12"),
                  (0x58AA2, 0x1C4E0, "0x1c4e0"),
                  (0x58AAA, 0x6C0F6, "0x6c0f6"),
                  (0x58AB0, 0x6C134, "0x6c134"),
                  (0x58ABA, 0x6C0FE, "0x6c0fe"),
                  (0x58AC8, 0x6C0E6, "0x6c0e6")):
    check(f"startSound bl {lbl}", [x2 for ad, x2 in t if ad == a], [x])
check("startSound truco bool (loop!=0) x2",
      (u16(0x58AB6), u16(0x58AB8), u16(0x58AC2), u16(0x58AC4)),
      (0x1E45, 0x41A8, 0x1E4D, 0x41A9))

# --- 4. runSound ---
RSLOTS = (
    ("gate cmd", 0x58B2C, 0xFFFFFD74, 0x79C28, 0x11C3E8),
    ("pending", 0x58B30, 0xFFFFFD5C, 0x79C10, 0x11C400),
    ("flag", 0x58B34, 0xFFFFF7E4, 0x79698, 0x11C3FA),
    ("id actual", 0x58B38, 0xFFFFFB60, 0x79A14, 0x11C3FC),
    ("estado src", 0x58B3C, 0xFFFFFD60, 0x79C14, 0x11C3F9),
    ("estado dst", 0x58B40, 0xFFFFFD64, 0x79C18, 0x11C3F8),
    ("loop", 0x58B44, 0xFFFFFB5C, 0x79A10, 0x11C41C),
)
for lbl, la, lit, slot, target in RSLOTS:
    check(f"runSound lit {lbl}", u32(la), lit & 0xFFFFFFFF)
    check(f"runSound slot {lbl} = {target:#x}",
          (0x79EB4 + lit) & 0xFFFFFFFF, slot)
    check(f"runSound *{slot:#x} = {target:#x}", u32(slot), target)
check("runSound bl startSound",
      [x for a, x in bls(0x58AD0, 0x78) if a == 0x58AF0], [0x58A94])
check("runSound truco loop", (u16(0x58B0A), u16(0x58B0C), u16(0x58B0E),
                              u16(0x58B10), u16(0x58B12)),
      (0x1E53, 0x419A, 0x4252, 0x2301, 0x431A))
check("runSound pending=-1", (u16(0x58B1A), u16(0x58B1C), u16(0x58B1E)),
      (0x2301, 0x425B, 0x602B))
check("runSound gate=0", u16(0x58B22), 0x703B)

# --- 5. stop ---
check("stop bl 0x6c0ee",
      [x for a, x in bls(0x58B48, 0x1C) if a == 0x58B4A], [0x6C0EE])
check("stop slot gate cmd", (0x58B50 + 4 + 0x210D4) & 0xFFFFFFFF, 0x79C28)
check("stop limpia gate", u16(0x58B5C), 0x701A)

# --- 6. play2 ---
check("play2 GOT base ADR", (0x58B6A + 4 + 0x21346) & 0xFFFFFFFF, 0x79EB4)
P2SLOTS = (
    ("gate B", 0x58C44, 0xFFFFF490, 0x79344, 0x10673E),
    ("contador", 0x58C48, 0xFFFFFB5C, 0x79A10, 0x11C41C),
    ("flag", 0x58C4C, 0xFFFFF7E4, 0x79698, 0x11C3FA),
    ("estado juego", 0x58C50, 0xFFFFF51C, 0x793D0, 0x106758),
    ("byte ctx", 0x58C54, 0xFFFFF4C0, 0x79374, 0x110F01),
    ("idx", 0x58C58, 0xFFFFF4F8, 0x793AC, 0x110870),
    ("tabla hw", 0x58C5C, 0xFFFFFB4C, 0x79A00, 0x110954),
    ("byte 1", 0x58C60, 0xFFFFF670, 0x79524, 0x110953),
    ("byte 2", 0x58C64, 0xFFFFF674, 0x79528, 0x110952),
    ("structs", 0x58C68, 0xFFFFF654, 0x79508, 0xBE2D6),
    ("short idx", 0x58C6C, 0xFFFFF470, 0x79324, 0x110EFE),
    ("gate cmd", 0x58C70, 0xFFFFFD74, 0x79C28, 0x11C3E8),
    ("pending", 0x58C74, 0xFFFFFD5C, 0x79C10, 0x11C400),
    ("nivel", 0x58C78, 0xFFFFFB1C, 0x799D0, 0x11C408),
)
for lbl, la, lit, slot, target in P2SLOTS:
    check(f"play2 lit {lbl}", u32(la), lit & 0xFFFFFFFF)
    check(f"play2 slot {lbl} = {target:#x}",
          (0x79EB4 + lit) & 0xFFFFFFFF, slot)
    check(f"play2 *{slot:#x} = {target:#x}", u32(slot), target)
check("play2 stride 0x24", u16(0x58BE2), 0x2624)
check("play2 muls idx", u16(0x58BEE), 0x4373)
check("play2 campo +0x12", (u16(0x58BF2), u16(0x58BF4)), (0x2212, 0x5E9B))
check("play2 bl play(id,1)", [x for a, x in bls(0x58BF0, 0x24)
      if a == 0x58C10], [0x58A20])
check("play2 r1=1", u16(0x58C06), 0x2101)
check("play2 muls r6,r3", u16(0x58C08), 0x435E)
check("play2 ldrsh r0,[r7,r3]", u16(0x58C0E), 0x5EF8)
check("play2 gate=1 tras play", u16(0x58C1A), 0x701A)
check("play2 cmp nivel==0", u16(0x58C2C), 0x2B00)
check("play2 bl stop", [x for a, x in bls(0x58C1C, 0x20)
      if a == 0x58C30], [0x58B48])
check("play2 gate=1 tras stop", u16(0x58C3A), 0x701A)
check("play2 cmp r3,#2", u16(0x58B98), 0x2B02)
check("play2 cmp contador 0x14", u16(0x58B8E), 0x2B14)
check("play2 subs 0x6a / cmp 1", (u16(0x58BBC), u16(0x58BC2)),
      (0x3B6A, 0x2B01))
check("play2 lsls/lsrs 0x10", (u16(0x58BBE), u16(0x58BC0)),
      (0x041B, 0x0C1B))
check("play2 cmp 0x6e", u16(0x58BC6), 0x2A6E)

# --- 7. backend ---
check("predicado cmp #0xc", u16(0x6C0DC), 0x280C)
check("predicado bgt/movs 0/1", (u16(0x6C0DE), u16(0x6C0E0)),
      (0xDC00, 0x2300))
check("predicado movs 1 @0x6c0da", u16(0x6C0DA), 0x2301)
for a, x, lbl in ((0x6C0E8, 0x1C62C, "0x6c0e6→0x1c62c"),
                  (0x6C0F0, 0x1C69C, "0x6c0ee→0x1c69c"),
                  (0x6C0F8, 0x1C408, "0x6c0f6→0x1c408"),
                  (0x6C100, 0x1C470, "0x6c0fe→0x1c470")):
    check(f"wrapper bl {lbl}", [x2 for ad, x2 in bls(a - 2, 6)
          if ad == a], [x])
check("0x6c114 slot 0x79E58", (0x6C116 + 4 + 0xDD3E) & 0xFFFFFFFF,
      0x79E58)
check("0x6c114 *(0x79E58) = .bss 0x1ea138", u32(0x79E58), 0x1EA138)
check("0x6c134 bls", [x for a, x in bls(0x6C134, 0xE)
      if a in (0x6C138, 0x6C13E)], [0x6C114, 0x1C398])
check("0x6c124 movs -1", (u16(0x6C126), u16(0x6C128)), (0x2001, 0x4240))
t = bls(0x6C144, 0x24)
check("0x6c144 loop bls", [x for a, x in t
      if a in (0x6C152, 0x6C15C)], [0x6C0DA, 0x1C5BC])
check("0x6c144 cmp #0x20", u16(0x6C162), 0x2C20)

# --- 8. .bss vs archivo ---
DATA = [s for s in segs if s[0] == 0x790C4][0]
filesz_end = DATA[0] + DATA[2]
for a in (0x10673D, 0x10673E, 0x106758, 0x110870, 0x110952, 0x110953,
          0x110954, 0x110F01, 0x11C3E8, 0x11C3F8, 0x11C3F9, 0x11C3FA,
          0x11C3FC, 0x11C400, 0x11C408, 0x11C41C, 0x1EA138):
    check(f".bss {a:#x} > filesz_end", a > filesz_end, True)
for a in (0xD8D37, 0xBE2D6):
    check(f"dato en archivo {a:#x} <= filesz_end", a <= filesz_end, True)

print(f"u433: {N} checks")
if fails:
    for f in fails:
        print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
