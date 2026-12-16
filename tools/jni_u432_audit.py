#!/usr/bin/env python3
"""u432 / contract_jni §11: oráculo de audio nativo (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- dynsym: soundSetting 0x58948 (128B), volumeDown 0x589c8 (44B),
  volumeUp 0x589f4 (44B), play 0x58a20 (116B), __aeabi_idiv/__divsi3
  0x6e9b8.
- soundSetting: GOT base ADR (insn 0x5894e+4, lit 0x21562 → 0x79EB4);
  slots con sus targets .bss: 0x799D0→0x11c408 (nivel), 0x799D4→0x11c418
  (flag ON/OFF), 0x79C08→0x11c414 (volumen efectivo), 0x79C0C→0x11c404
  (selector divisor), 0x79C1C→0x11c410 (divisor B) / 0x79C20→0x11c40c
  (divisor A, MISMO slot que el máx de niveles de volumeUp/Down),
  0x79698→0x11c3fa (byte mute), 0x79C10→0x11c400 (int -1 si mudo);
  rama nivel>0: strb 1, idiv(100, [div]) vía blx 0x6e9b8, muls, clamp
  ≤100; rama nivel≤0: strb 0 flag, strb 0 mute, rsbs → -1, vol = 0.
- volumeDown 0x589c8: (*0x11c408)-1, wrap a *(*(0x79C20)) si <0, bl
  soundSetting @0x589e4.
- volumeUp 0x589f4: (*0x11c408)+1, wrap a 0 si > *(*(0x79C20)), bl
  soundSetting @0x58a12.
- Helper presets 0x4f0a0 (sin dynsym): subs #1, cmp #4 bhi, switch por
  tabla de BYTES {0b,09,07,05,03} @0x4f0b2 vía veneer libgcc
  __gnu_thumb1_case_uqi 0x6e990 (bl F01F/FC6F @0x4f0ae), casos escriben
  strh {70,55,40,25,10} (0x46/0x37/0x28/0x19/0xa) a *(slot 0x7933C →
  .bss 0x106744).
- Caller init 0x4f0d4+: bl 0x49a94, bl 0x49c38, bl soundSetting
  @0x4f122, bl 0x49a2c ×2.
- .bss: 0x106744 y 0x11c3f8..0x11c418 fuera de PT_LOAD filesz (memsz los
  cubre); veneer 0x6e990 halfwords (push {r1}, mov r1,lr, lsrs #1,
  lsls #1)."""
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
    ("soundSetting", 128): 0x58948,
    ("volumeDown", 44): 0x589C8,
    ("volumeUp", 44): 0x589F4,
    ("play", 116): 0x58A20,
    ("__aeabi_idiv", 0): 0x6E9B8,
    ("__divsi3", 220): 0x6E9B8,
}
for (nm, sz), va in EXPECT.items():
    check(f"dynsym {nm}@{va:#x}", addr2name.get((va, sz)), nm)

# --- 2. soundSetting: GOT base y slots ---
check("GOT base ADR", (0x5894E + 4 + 0x21562) & 0xFFFFFFFF, 0x79EB4)
SLOTS = (
    ("nivel", 0x589A8, 0xFFFFFB1C, 0x799D0, 0x11C408),
    ("flag", 0x589AC, 0xFFFFFB20, 0x799D4, 0x11C418),
    ("vol efectivo", 0x589B0, 0xFFFFFD54, 0x79C08, 0x11C414),
    ("selector divisor", 0x589B4, 0xFFFFFD58, 0x79C0C, 0x11C404),
    ("divisor B", 0x589B8, 0xFFFFFD68, 0x79C1C, 0x11C410),
    ("divisor A / max niveles", 0x589BC, 0xFFFFFD6C, 0x79C20, 0x11C40C),
    ("byte mute", 0x589C0, 0xFFFFF7E4, 0x79698, 0x11C3FA),
    ("int -1", 0x589C4, 0xFFFFFD5C, 0x79C10, 0x11C400),
)
for lbl, la, lit, slot, target in SLOTS:
    check(f"soundSetting lit {lbl}", u32(la), lit & 0xFFFFFFFF)
    check(f"soundSetting slot {lbl} = {target:#x}",
          (0x79EB4 + lit) & 0xFFFFFFFF, slot)
    check(f"soundSetting *{slot:#x} = {target:#x}", u32(slot), target)

# --- 3. soundSetting: flujo byte-crudo ---
t = bls(0x58948, 0x80)
check("soundSetting blx idiv 0x6e9b8",
      [x for a, x in t if a == 0x5897A], [0x6E9B8])
check("soundSetting idiv arg 100", u16(0x58976), 0x2064)
check("soundSetting muls r5,r0,r5", u16(0x5897E), 0x4345)
check("soundSetting cmp r5,#0 ble 0x5898c", u16(0x5895E), 0xDD15)
check("soundSetting strb 1 flag", u16(0x58962), 0x700A)
check("soundSetting ldrb selector", u16(0x58968), 0x7812)
check("soundSetting beq selector==0", u16(0x5896C), 0xD001)
check("soundSetting clamp cmp #100", u16(0x58982), 0x2D64)
check("soundSetting clamp ble", u16(0x58984), 0xDD0D)
check("soundSetting strb 0 flag (rama mute)", u16(0x5898E), 0x700A)
check("soundSetting strb 0 mute byte", u16(0x58994), 0x700A)
check("soundSetting movs 1 + rsbs = -1", (u16(0x5899A), u16(0x5899C)),
      (0x2101, 0x4249))
check("soundSetting str -1", u16(0x5899E), 0x6019)
check("soundSetting vol=0 (rama mute)", u16(0x589A0), 0x6022)
check("soundSetting no other calls",
      [x for a, x in t if a != 0x5897A], [])

# --- 4. volumeDown 0x589c8 ---
check("volumeDown slot nivel", u32(0x799D0), 0x11C408)
check("volumeDown ldr/subs/str contador", (u16(0x589D0), u16(0x589D2),
                                           u16(0x589D4)),
      (0x681A, 0x3A01, 0x601A))
check("volumeDown cmp 0 bge", u16(0x589D8), 0xDA04)
check("volumeDown wrap slot 0x79C20",
      (0x589E0 + 0x21240) & 0xFFFFFFFF, 0x79C20)
check("volumeDown doble deref + str", (u16(0x589DE), u16(0x589E0),
                                       u16(0x589E2)), (0x6812, 0x6812,
                                                       0x601A))
check("volumeDown bl soundSetting",
      [x for a, x in bls(0x589C8, 0x2C) if a == 0x589E4], [0x58948])

# --- 5. volumeUp 0x589f4 ---
check("volumeUp slots", ((0x589FE + 0x20FD2) & 0xFFFFFFFF,
                         (0x58A02 + 0x2121E) & 0xFFFFFFFF),
      (0x799D0, 0x79C20))
check("volumeUp adds #1 + str", (u16(0x58A06), u16(0x58A08)),
      (0x3101, 0x6019))
check("volumeUp cmp r1,r2 ble", (u16(0x58A0A), u16(0x58A0C)),
      (0x4291, 0xDD01))
check("volumeUp wrap a 0", (u16(0x58A0E), u16(0x58A10)), (0x2200, 0x601A))
check("volumeUp bl soundSetting",
      [x for a, x in bls(0x589F4, 0x2C) if a == 0x58A12], [0x58948])

# --- 6. helper presets 0x4f0a0 ---
check("presets subs #1 / cmp #4", (u16(0x4F0A2), u16(0x4F0A4)),
      (0x3801, 0x2804))
check("presets bhi", u16(0x4F0A6), 0xD811)
check("presets bl veneer 0x6e990",
      (u16(0x4F0AE), u16(0x4F0B0)), (0xF01F, 0xFC6F))
check("presets veneer target",
      [x for a, x in bls(0x4F0AE, 4) if a == 0x4F0AE], [0x6E990])
check("presets tabla bytes @0x4f0b2", list(rd(0x4F0B2, 5)),
      [0x0B, 0x09, 0x07, 0x05, 0x03])
check("presets slot 0x7933C",
      (0x4F0AA + 4 + 0x2A28E) & 0xFFFFFFFF, 0x7933C)
check("presets *(0x7933C) = .bss 0x106744", u32(0x7933C), 0x106744)
check("presets strh r2,[r3]", u16(0x4F0CA), 0x801A)
CASOS = (
    (0x4F0B2, 0x4F0C8, 0x2246, 70), (0x4F0B3, 0x4F0C4, 0x2237, 55),
    (0x4F0B4, 0x4F0C0, 0x2228, 40), (0x4F0B5, 0x4F0BC, 0x2219, 25),
    (0x4F0B6, 0x4F0B8, 0x220A, 10),
)
for i, (tba, ia, hw, val) in enumerate(CASOS):
    check(f"presets caso {i}: tabla[{tba:#x}]·2 → {ia:#x} = {val}",
          (rd(tba, 1)[0] * 2, u16(ia)), (ia - 0x4F0B2, hw))

# --- 7. caller init 0x4f0d4+ ---
t = bls(0x4F0D4, 0x70)
for a, x, lbl in ((0x4F10A, 0x6C220, "0x6c220"), (0x4F10E, 0x49A94,
                                                  "0x49a94"),
                  (0x4F118, 0x49C38, "0x49c38"),
                  (0x4F122, 0x58948, "soundSetting"),
                  (0x4F126, 0x49A2C, "0x49a2c 1"),
                  (0x4F130, 0x49A2C, "0x49a2c 2")):
    check(f"init bl {lbl}", [x2 for ad, x2 in t if ad == a], [x])
check("init malloc 0x100", [a for a, x in bls(0x4F0D4, 0x20)
      if x == 0x1ACB0], [0x4F0EC])

# --- 8. veneer __gnu_thumb1_case_uqi 0x6e990 ---
check("veneer halfwords", (u16(0x6E990), u16(0x6E992), u16(0x6E994),
                           u16(0x6E996)), (0xB402, 0x4671, 0x0849, 0x0049))
check("veneer ldrb+lsls+add lr", (u16(0x6E998), u16(0x6E99A),
                                  u16(0x6E99C)), (0x5C09, 0x0049, 0x448E))

# --- 9. .bss: fuera de filesz del PT_LOAD de datos ---
DATA = [s for s in segs if s[0] == 0x790C4][0]
filesz_end = DATA[0] + DATA[2]
for a in (0x106744, 0x11C3FA, 0x11C400, 0x11C404, 0x11C408,
          0x11C40C, 0x11C410, 0x11C414, 0x11C418):
    check(f".bss {a:#x} > filesz_end {filesz_end:#x}", a > filesz_end, True)

print(f"u432: {N} checks")
if fails:
    for f in fails:
        print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
