#!/usr/bin/env python3
"""u436 / contract_jni §15: opciones de audio (gates A/B) — ciclo completo
(byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Bloque de opciones de audio (slots GOT sobre base 0x79EB4):
  0x79338, 0x7933C (volumen efectivo strh, el mismo del preset de
  §11.4), 0x79340, 0x79344 (gate B música), 0x79348 (gate A sfx),
  0x7934C, 0x79350, 0x79354, 0x79358, 0x7935C, 0x799D8.
- Reset a defaults 0x225f0+: strb args a 0x79338/0x79340/0x79344/
  0x79348/0x79354, strh 0xa (movs r1,#0xa) al volumen 0x7933C, strb 0
  a 0x7934C/0x79350/0x79358.
- Init carga opciones 0x4f142+: intercalado bl 0x49a2c (getter entero)
  / bl 0x49c38 (getter byte) con strb a 0x79340, 0x79344 (B), 0x79348
  (A), 0x7934C, 0x79350, 0x799D8, 0x79354, 0x7935C; y bl 0x1d32c
  @0x4f18c.
- Persistencia 0x49950+: ldrsb/ldrb del bloque → bl 0x49404 (set
  entero) / bl 0x498ec (set byte): 0x79338, 0x79340 (ldrsb), 0x79344
  (ldrb), 0x79348 (ldrb), 0x7934C (ldrb), 0x79350 (ldrsb), 0x799D8
  (ldrb), 0x79354."""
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


def slot_of(lit):
    return (0x79EB4 + lit) & 0xFFFFFFFF


md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def bls(a, n):
    return [(i.address, int(i.op_str.lstrip("#"), 16))
            for i in md.disasm(rd(a, n), a) if i.mnemonic in ("bl", "blx")]


# --- 1. reset a defaults 0x225f0+ ---
RESET = (
    (0x225F0, 0x227A0, 0xFFFFF484, 0x79338, 0x7011, 4),
    (0x225F6, 0x227A4, 0xFFFFF488, 0x7933C, None, 0),
    (0x225FE, 0x227A8, 0xFFFFF48C, 0x79340, 0x7013, 8),
    (0x22608, 0x227AC, 0xFFFFF490, 0x79344, 0x7013, 4),
    (0x2260E, 0x227B0, 0xFFFFF494, 0x79348, 0x7013, 4),
    (0x22614, 0x227B4, 0xFFFFF498, 0x7934C, 0x7010, 4),
    (0x2261A, 0x227B8, 0xFFFFF49C, 0x79350, 0x7010, 4),
    (0x22620, 0x227BC, 0xFFFFF4A0, 0x79354, 0x7013, 4),
    (0x22626, 0x227C0, 0xFFFFF4A4, 0x79358, 0x7018, 4),
)
for la, lita, lit, slot, strb, off in RESET:
    check(f"reset lit {slot:#x}", u32(lita), lit & 0xFFFFFFFF)
    check(f"reset slot = {slot:#x}", slot_of(lit), slot)
    if strb is not None:
        check(f"reset strb {strb:#x} → {slot:#x} @ +{off}",
              u16(la + off), strb)
check("reset strh 0xa al volumen (movs r1,#0xa)", u16(0x225F8), 0x210A)
check("reset vol strh r1,[r2]", u16(0x225FC), 0x8011)

# --- 2. init carga opciones 0x4f142+ ---
INIT = (
    (0x4F142, 0x49A2C, 0x4F146, 0x4F1DC, 0xFFFFF48C, 0x79340),
    (0x4F14C, 0x49C38, 0x4F150, 0x4F1E0, 0xFFFFF490, 0x79344),
    (0x4F156, 0x49C38, 0x4F15A, 0x4F1E4, 0xFFFFF494, 0x79348),
    (0x4F160, 0x49C38, 0x4F164, 0x4F1E8, 0xFFFFF498, 0x7934C),
    (0x4F16A, 0x49A2C, 0x4F16E, 0x4F1EC, 0xFFFFF49C, 0x79350),
    (0x4F174, 0x49C38, 0x4F178, 0x4F1F0, 0xFFFFFB24, 0x799D8),
    (0x4F17E, 0x49C38, 0x4F182, 0x4F1F4, 0xFFFFF4A0, 0x79354),
)
t = bls(0x4F0D4, 0x130)
for ba, tgt, la, lita, lit, slot in INIT:
    check(f"init bl {tgt:#x} @ {ba:#x}", [x for a, x in t if a == ba],
          [tgt])
    check(f"init lit {slot:#x}", u32(lita), lit & 0xFFFFFFFF)
    check(f"init slot = {slot:#x}", slot_of(lit), slot)
    check(f"init strb a {slot:#x}", u16(la + 4) & 0xFF00, 0x7000)
    check(f"init ldr r3,[r4,r3] @ {la+2:#x}", u16(la + 2), 0x58E3)
check("init bl 0x1d32c @0x4f18c", [x for a, x in t if a == 0x4F18C],
      [0x1D32C])
check("init vol efectivo lit @0x4f1f8", u32(0x4F1F8), 0xFFFFF514)
check("init slot 0x793C8", slot_of(0xFFFFF514), 0x793C8)

# --- 3. persistencia 0x49950+ ---
PERSIST = (
    (0x49958, 0x49404, 0x49950, 0x499FC, 0xFFFFF484, 0x79338, 0x5618),
    (0x49964, 0x49404, 0x4995C, 0x49A00, 0xFFFFF48C, 0x79340, 0x5618),
    (0x4996E, 0x498EC, 0x49968, 0x49A04, 0xFFFFF490, 0x79344, 0x7818),
    (0x49978, 0x498EC, 0x49972, 0x49A08, 0xFFFFF494, 0x79348, 0x7818),
    (0x49982, 0x498EC, 0x4997C, 0x49A0C, 0xFFFFF498, 0x7934C, 0x7818),
    (0x4998E, 0x49404, 0x49986, 0x49A10, 0xFFFFF49C, 0x79350, 0x5618),
    (0x49998, 0x498EC, 0x49992, 0x49A14, 0xFFFFFB24, 0x799D8, 0x7818),
)
t = bls(0x49940, 0x90)
for ba, tgt, la, lita, lit, slot, ldhw in PERSIST:
    check(f"persist bl {tgt:#x} @ {ba:#x}", [x for a, x in t if a == ba],
          [tgt])
    check(f"persist lit {slot:#x}", u32(lita), lit & 0xFFFFFFFF)
    check(f"persist slot = {slot:#x}", slot_of(lit), slot)
    if ldhw == 0x5618:
        check(f"persist ldrsb {ldhw:#x} @ {la+6:#x}", u16(la + 6), ldhw)
    else:
        check(f"persist ldr r3,[r4,r3] @ {la+2:#x}", u16(la + 2), 0x58E3)
        check(f"persist ldrb {ldhw:#x} @ {la+4:#x}", u16(la + 4), ldhw)

print(f"u436: {N} checks")
if fails:
    for f in fails:
        print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
