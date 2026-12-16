#!/usr/bin/env python3
"""Golden del driver: jumptables de updateGamePlaying @ELF 0x55718 (M4, u-BM4).

Espejo Python INDEPENDIENTE del port: re-decodifica el binario
(extracted/lib/armeabi/libGameNDKLIB.so) y compara contra los valores dorados
de docs/fase0_updategameplaying_jt.md. Nada se asume: cada check se mide con
lectura directa del ELF.

Checks:
  1. helper 0x6e9a4 = __gnu_thumb1_case_uhi (firma insn-a-insn).
  2. gate A: ldrsb modo; cmp #6; bls; default 0x55df4 (bytes exactos).
  3. tabla A u16 x7 cruda + 7 destinos.
  4. slots GOT A/B: 0x79374 -> 0x110f01 (modo), 0x793d8 -> 0x10674c (paso).
  5. gate B: ldrsb paso; subs #1; cmp #7; default 0x55b40 (cola).
  6. tabla B u16 x8 cruda + 8 destinos.
  7. cola @0x55b40: ldrb/adds #1/strb/b 0x55df4 (paso++).
  8. epilogo @0x55df4: add sp,#0x1c; pop {r4-r7,pc}.
  9. fingerprints: primera bl de cada handler B1..B8 y de A1/A2/A5/A6.
"""
import struct
import sys

sys.path.insert(0, "tools")
from elfread import Elf  # noqa: E402

SO = "extracted/lib/armeabi/libGameNDKLIB.so"
e = Elf(SO)
fails = []
oks = 0


def check(name, got, want):
    global oks
    if got == want:
        oks += 1
    else:
        fails.append("%s: got %r want %r" % (name, got, want))


def halfwords(vaddr, n):
    return [struct.unpack("<H", e.read(vaddr + 2 * i, 2))[0] for i in range(n)]


def words(vaddr, n):
    return [e.word(vaddr + 4 * i) for i in range(n)]


# 1. helpers __gnu_thumb1_case_uhi @0x6e9a4 (size 20) y case_uqi @0x6e990
#    (nombres+size via dynsym, bytes exactos del ELF)
helper = e.read(0x6E9A4, 20)
check("helper case_uhi bytes", helper.hex(),
      "03b47146490840004900095a49008e4403bc7047")
check("helper case_uqi bytes", e.read(0x6E990, 18).hex(),
      "02b4714649084900095c49008e4402bc7047")

# 2. gate A: cmp #6 (0x2e28) @0x5572a; bls (d900) @0x5572c; b 0x55df4 @0x5572e
check("gate A cmp #6", e.read(0x5572A, 2).hex(), "0628")
check("gate A bls +6", e.read(0x5572C, 2).hex(), "00d9")
# b 0x55df4: 0xe361 (offset (0x55df4-(0x5572e+4))/2)
off = (0x55DF4 - (0x5572E + 4)) // 2
check("gate A default -> 0x55df4", e.read(0x5572E, 2).hex(), struct.pack("<H", 0xE000 | (off & 0x7FF)).hex())

# 3. tabla A
TA = [0x0007, 0x020B, 0x02E4, 0x0360, 0x0360, 0x025C, 0x0335]
check("tabla A cruda", halfwords(0x55734, 7), TA)
destA = [0x55734 + 2 * v for v in TA]
check("destinos A", [hex(x) for x in destA],
      ["0x55742", "0x55b4a", "0x55cfc", "0x55df4", "0x55df4", "0x55bec", "0x55d9e"])

# 4. slots GOT
check("pool A base (0x5597c)", e.word(0x5597C), 0x24790)
got_base = e.word(0x5597C) + 0x55724
check("GOT base", hex(got_base), "0x79eb4")
slotA = got_base + struct.unpack("<i", struct.pack("<I", e.word(0x55980)))[0]
slotB = got_base + struct.unpack("<i", struct.pack("<I", e.word(0x55984)))[0]
check("GOT slot A", hex(slotA), "0x79374")
check("GOT slot A -> modo", hex(e.word(slotA)), "0x110f01")
check("GOT slot B", hex(slotB), "0x793d8")
check("GOT slot B -> paso", hex(e.word(slotB)), "0x10674c")

# 5. gate B: subs #1 (0x3801) @0x5574c; cmp #7 (0x0728) @0x5574e;
#    bls +6 (d900) @0x55750; b 0x55b40 @0x55752
check("gate B subs #1", e.read(0x5574C, 2).hex(), "0138")
check("gate B cmp #7", e.read(0x5574E, 2).hex(), "0728")
check("gate B bls +6", e.read(0x55750, 2).hex(), "00d9")
off = (0x55B40 - (0x55752 + 4)) // 2
check("gate B default -> cola 0x55b40", e.read(0x55752, 2).hex(),
      struct.pack("<H", 0xE000 | (off & 0x7FF)).hex())

# 6. tabla B
TB = [0x0008, 0x002A, 0x0037, 0x003F, 0x0045, 0x0052, 0x005A, 0x0139]
check("tabla B cruda", halfwords(0x5575A, 8), TB)
destB = [0x5575A + 2 * v for v in TB]
check("destinos B", [hex(x) for x in destB],
      ["0x5576a", "0x557ae", "0x557c8", "0x557d8",
       "0x557e4", "0x557fe", "0x5580e", "0x559cc"])

# 7. cola @0x55b40: ldr r4,[sp,#0xc]; ldrb r3,[r4]; adds r3,#1; strb; b 0x55df4
check("cola ldr r4,[sp,#0xc]", e.read(0x55B40, 2).hex(), "039c")
check("cola ldrb r3,[r4]", e.read(0x55B42, 2).hex(), "2378")
check("cola adds r3,#1", e.read(0x55B44, 2).hex(), "0133")
check("cola strb r3,[r4]", e.read(0x55B46, 2).hex(), "2370")
off = (0x55DF4 - (0x55B48 + 4)) // 2
check("cola b epilogo", e.read(0x55B48, 2).hex(),
      struct.pack("<H", 0xE000 | (off & 0x7FF)).hex())

# 8. epilogo
check("epilogo add sp,#0x1c", e.read(0x55DF4, 2).hex(), "07b0")
check("epilogo pop {r4-r7,pc}", e.read(0x55DF6, 2).hex(), "f0bd")

# 9. fingerprints (primera bl de cada handler): bytes exactos de la bl
#    (codificacion Thumb-2 BL: S/I1/I2 + imm10/imm11, target = pc+4+off)
def bl_bytes(addr, target):
    off = target - (addr + 4)
    S = 1 if off < 0 else 0
    if off < 0:
        off += 1 << 25
    imm10 = (off >> 12) & 0x3FF
    imm11 = (off >> 1) & 0x7FF
    I1 = (off >> 23) & 1
    I2 = (off >> 22) & 1
    J1 = (~(I1 ^ S)) & 1
    J2 = (~(I2 ^ S)) & 1
    hi = 0xF000 | (S << 10) | imm10
    lo = 0xF000 | (J1 << 13) | (J2 << 11) | imm11
    return struct.pack("<HH", hi, lo).hex()


fps = [
    ("B1 clearAllUiEffects", 0x5576A, 0x4B4B4),
    ("B2 loadMap", 0x557C2, 0x25B6C),
    ("B3 loadTile", 0x557D2, 0x23358),
    ("B4 loadGamePlayingImgs", 0x557DE, 0x606A0),
    ("B5 loadObject", 0x557F2, 0x472A4),
    ("B6 loadFieldEnemy", 0x55808, 0x47AB8),
    ("B7 setAllUnitPosition", 0x55814, 0x474A0),
    ("B8 checkAutoLootItem", 0x559D4, 0x4F070),
    ("A1 isAlert", 0x55B4A, 0x4B30C),
    ("A2 nextDialogSetting(rama1)", 0x55D24, 0x4A6B8),
    ("A5 searchItemFromInven", 0x55C0A, 0x6295C),
    ("A6 updateUnitActionCount", 0x55DB2, 0x58ECC),
    ("cierre A1 updateAllEffectObject", 0x55DF0, 0x67060),
]
for name, site, target in fps:
    check("bl %s @%s" % (name, hex(site)), e.read(site, 4).hex(), bl_bytes(site, target))

# dynsym: updateGamePlaying 0x55719 size 1804
data = e.data
e_shoff, = struct.unpack_from("<I", data, 0x20)
e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
secs = [struct.unpack_from("<10I", data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
shstr = secs[e_shstrndx]


def sname(n):
    s = data[shstr[4] + n:]
    return s[:s.index(b"\0")].decode()


named = {sname(s[0]): s for s in secs}
dynsym = named[".dynsym"]
dynstr = named[".dynstr"]


def symname(n):
    s = data[dynstr[4] + n:]
    return s[:s.index(b"\0")].decode()


dynfuncs = {}
for i in range(dynsym[5] // 16):
    off = dynsym[4] + i * 16
    st_name, st_value, st_size, st_info = struct.unpack_from("<IIIB", data, off)
    if st_info & 0xF == 2 and st_value:
        dynfuncs[st_value & ~1] = (symname(st_name), st_size)

check("dynsym case_uhi", dynfuncs.get(0x6E9A4, ("?",))[0], "__gnu_thumb1_case_uhi")
check("dynsym case_uhi size", dynfuncs.get(0x6E9A4, (0, 0))[1], 20)
check("dynsym case_uqi", dynfuncs.get(0x6E990, ("?",))[0], "__gnu_thumb1_case_uqi")
for name_, site, target in fps:
    check("dynsym %s" % name_, dynfuncs.get(target, ("?",))[0],
          {"B1 clearAllUiEffects": "clearAllUiEffects",
           "B2 loadMap": "loadMap",
           "B3 loadTile": "loadTile",
           "B4 loadGamePlayingImgs": "loadGamePlayingImgs",
           "B5 loadObject": "loadObject",
           "B6 loadFieldEnemy": "loadFieldEnemy",
           "B7 setAllUnitPosition": "setAllUnitPosition",
           "B8 checkAutoLootItem": "checkAutoLootItem",
           "A1 isAlert": "isAlert",
           "A2 nextDialogSetting(rama1)": "nextDialogSetting",
           "A5 searchItemFromInven": "searchItemFromInven",
           "A6 updateUnitActionCount": "updateUnitActionCount",
           "cierre A1 updateAllEffectObject": "updateAllEffectObject"}[name_])

found = False
for i in range(dynsym[5] // 16):
    off = dynsym[4] + i * 16
    st_name, st_value, st_size, st_info = struct.unpack_from("<IIIB", data, off)
    if (st_value & ~1) == 0x55718 and st_info & 0xF == 2:
        check("dynsym updateGamePlaying nombre", symname(st_name), "updateGamePlaying")
        check("dynsym updateGamePlaying size", st_size, 1804)
        found = True
check("dynsym updateGamePlaying existe", found, True)

print("updategameplaying_jt: %d/%d OK" % (oks, oks + len(fails)))
for f in fails:
    print("  FALLA:", f)
sys.exit(1 if fails else 0)
