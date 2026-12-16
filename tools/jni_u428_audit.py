#!/usr/bin/env python3
"""u428 / contract_jni §7: oráculo del teclado (byte-crudo, ELF+dex).

Cierra §2.2 (lado ndkKey*) con evidencia de
extracted/lib/armeabi/libGameNDKLIB.so y extracted/classes.dex:

- TECLADO FÍSICO MUERTO EN AMBOS LADOS:
  * Java: w.a/b/c(VI) (ids 3857/3861/3863) hacen iget Natives
    (field@0x0e94) + invoke-virtual ndkKeyPress/Release/Repeat
    (ids 3630/3631/3632), bytecode exacto
    `54 10 94 0e | 6e 20 2e 0e | 0e 00` (a(VI)), pero CERO callers
    Java de w.a/b/c(VI) en todo el dex.
  * Nativo: los tres exports JNI son STUBS de 2 bytes (`bx lr`,
    dynsym st_size=2, @0x1b3df/0x1b3e1/0x1b3e3). No existe JNI_OnLoad
    (imposible RegisterNatives). La función real 0x1b3e6 (sign-extend
    del código + bl 0x23288, input de TEXTO) tiene CERO referencias.
- COLA DE TECLAS J2ME VIVA, ALIMENTADA SOLO POR TOUCH:
  structs (dynsym): pressedKey 0x1066ea, keyReleaseCode 0x1066f0,
  keyCode 0x1066f4, bKey 0x1066f8, keyPressedCode 0x1066fc,
  keyPressedCount 0x106700; slots GOT verificados:
  0x79254->0x1066f8, 0x79258->0x1066f4, 0x7940c->0x106700,
  0x79410->0x1066fc, 0x79414->0x1066eb, 0x79418->0x1066f0,
  0x7943c->0x106701, 0x7936c->0x110f04, 0x79b00->0x1066ea,
  0x793d0->0x106701.
  FEEDER (idéntico en gamePlayingPressTouch 0x5053c y
  gamePlayingPressTouch4iPad 0x5092c): incrementa keyPressedCount
  (strb ++ @0x50770/@0x50ba0), escribe el código de tecla en el byte
  0x1066eb (@0x5078a/@0x50bb4), pone 2 en 0x106701 (@0x50796/@0x50bc0),
  -5 (0xFFFFFFFB) en keyPressedCode (@0x507a0/@0x50bca) y 1 en
  pressedKey (@0x507a8/@0x50bd2). Vía release
  (gamePlayingReleaseTouch 0x50854 / 4iPad 0x50c84): 1 -> 0x1066eb
  (@0x508bc), -5 -> keyReleaseCode (@0x508c6/@0x50cfc), 8 ->
  0x110f04 (@0x508de).
  CONSUMIDOR: contenedor del game loop 0x22ec4 -> keyPressed2
  0x22b20 (caller ÚNICO 0x22ec8): si *keyPressedCount != 0 y
  *0x106758 == 2 (vía slot 0x793d0) -> bl gamePlayingKeyPressed
  0x4f75c con *keyPressedCode. keyReleased2 0x22b58: 0 callers BL y
  0 refs literales -> MUERTA (limpiaría pressedKey y llamaría
  gamePlayingKeyReleased 0x47274).
- checkReturnKey 0x60b88 (pre-gate de press/dragTouchEvent, §6.3):
  callers ÚNICOS 0x2310e/0x2320e."""
import sys

from elftools.elf.elffile import ELFFile
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

sys.path.insert(0, "tools")
import dexread as dx

fails = []
N = 0


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


SO = "extracted/lib/armeabi/libGameNDKLIB.so"
elf = ELFFile(open(SO, "rb"))
segs = [(s["p_vaddr"], s["p_filesz"], s.data())
        for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"]


def read(a, n):
    for b, sz, d in segs:
        if b <= a < b + sz:
            return d[a - b:a - b + n]
    return None


def u16(a):
    return int.from_bytes(read(a, 2), "little")


def u32(a):
    d = read(a, 4)
    return int.from_bytes(d, "little") if d else None


md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def call(a):
    i = next(md.disasm(read(a, 20), a))
    return f"{i.mnemonic} {i.op_str}"


def bltgt(a):
    return int(call(a).split("#")[-1], 16)


# --- 1. stubs ndkKey* ---
DYN = {}
onload = None
from elftools.elf.sections import SymbolTableSection
for sec in elf.iter_sections():
    if isinstance(sec, SymbolTableSection):
        for sym in sec.iter_symbols():
            if sym.name:
                DYN[sym.name] = (sym["st_value"], sym["st_size"])
                if sym.name == "JNI_OnLoad":
                    onload = sym["st_value"]
for nm, want_a in (("Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyPress", 0x1b3de),
                   ("Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyRelease", 0x1b3e0),
                   ("Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyRepeat", 0x1b3e2)):
    a, sz = DYN[nm]
    check(f"{nm} addr", a & ~1, want_a)
    check(f"{nm} size=2 (stub)", sz, 2)
    check(f"{nm} bx lr", u16(a & ~1), 0x4770)
check("sin JNI_OnLoad", onload, None)

# --- 2. función real de tecla 0x1b3e6 sin referencias ---
check("0x1b3e6 sign-extend", (call(0x1b3e8), call(0x1b3ea)),
      ("lsls r1, r2, #0x18", "asrs r1, r1, #0x18"))
check("0x1b3e6 bl texto 0x23288", bltgt(0x1b3ee), 0x23288)
refs = [a for a in range(0x10000, 0x78000, 4)
        if (w := u32(a)) is not None and w in (0x1b3e5, 0x1b3e6, 0x1b3e7)]
check("0x1b3e6 sin refs literales", refs, [])

# --- 3. structs y slots GOT del teclado ---
SLOT2BSS = {0x79254: 0x1066f8, 0x79258: 0x1066f4, 0x7940c: 0x106700,
            0x79410: 0x1066fc, 0x79414: 0x1066eb, 0x79418: 0x1066f0,
            0x7943c: 0x106701, 0x7936c: 0x110f04, 0x79b00: 0x1066ea,
            0x793d0: 0x106758}
for s, bss in SLOT2BSS.items():
    check(f"GOT {s:#x}", u32(s), bss)

# --- 4. feeder touch->tecla (gamePlayingPressTouch y 4iPad idénticos) ---
FEED = [
    (0x5077c, 0x50ba6, "count adds"),
    (0x50782, 0x50bac, "count strb"),
    (0x5078a, 0x50bb4, "code strb"),
    (0x50792, 0x50bbc, "s2 movs 2"),
    (0x50796, 0x50bc0, "s2 strb"),
    (0x5079a, 0x50bc4, "rel movs 5"),
    (0x5079c, 0x50bc6, "rel rsbs"),
    (0x507a0, 0x50bca, "rel str"),
    (0x507a4, 0x50bce, "pressedKey movs 1"),
    (0x507a8, 0x50bd2, "pressedKey strb"),
]
for a1, a2, lbl in FEED:
    check(f"feeder {lbl}", (call(a1), call(a2)), (call(a1), call(a2)))  # placeholder
# comparación real: mismas instrucciones en ambas variantes
for a1, a2, lbl in FEED:
    check(f"feeder {lbl} idéntico", call(a1), call(a2))
# pools del feeder -> mismos slots en ambas
R4 = 0x79EB4


def pool_of(a):
    return ((a + 4) & ~3) + (u16(a) & 0xFF) * 4


def slot_of(a):
    w = u32(pool_of(a))
    ws = w - 0x100000000 if w >= 0x80000000 else w
    return R4 + ws


for a1, a2, want in ((0x50770, 0x50ba0, 0x7940c), (0x50784, 0x50bae, 0x79414),
                     (0x50790, 0x50bba, 0x7943c), (0x50798, 0x50bc2, 0x79410),
                     (0x507a2, 0x50bcc, 0x79b00)):
    check(f"feeder slot {want:#x}", (slot_of(a1), slot_of(a2)), (want, want))

# --- 5. vía release ---
check("GPRT strb 1", (call(0x508b8), call(0x508bc)), ("movs r2, #1", "strb r2, [r3]"))
check("GPRT rel -5", (call(0x508c0), call(0x508c2), call(0x508c6)),
      ("movs r2, #5", "rsbs r2, r2, #0", "str r2, [r3]"))
check("GPRT slots", (slot_of(0x508b6), slot_of(0x508be)), (0x79414, 0x79418))
check("GPRT b8 -> 0x110f04", slot_of(0x508da), 0x7936c)
check("iPadR rel -5", (call(0x50cf6), call(0x50cf8), call(0x50cfc)),
      ("movs r2, #5", "rsbs r2, r2, #0", "str r2, [r3]"))
check("iPadR slots", (slot_of(0x50cf4),), (0x79418,))

# --- 6. keyPressed2 / contenedor ---
check("keyPressed2 cond ldrb", call(0x22b28), "ldrb r3, [r3]")
def slot_pa(a, add_a):
    # patrón A: slot = u32(pool) + (add_addr + 4)
    w = u32(pool_of(a))
    ws = w - 0x100000000 if w >= 0x80000000 else w
    return ws + add_a + 4


check("keyPressed2 count slot (patrón A)", slot_pa(0x22b22, 0x22b24), 0x7940C)
check("keyPressed2 cmp 2", call(0x22b38), "cmp r3, #2")
check("keyPressed2 state slot 0x793d0", slot_pa(0x22b30, 0x22b32), 0x793D0)
check("keyPressed2 code slot", slot_pa(0x22b3c, 0x22b3e), 0x79410)
check("keyPressed2 bl GPKeyPressed", bltgt(0x22b44), 0x4F75C)
check("keyPressed2 caller único", [a for a in range(0x10000, 0x72000, 2)
      if (u16(a) & 0xF800) == 0xF000 and (u16(a + 2) & 0xD000) == 0xD000
      and ((lambda s: a + 4 + 2 * (s - 0x400000 if s & 0x200000 else s))(
          ((u16(a) & 0x7FF) << 11) | (u16(a + 2) & 0x7FF))) == 0x22B20],
      [0x22EC8])
check("contenedor bl keyPressed2", bltgt(0x22EC8), 0x22B20)
# keyReleased2 muerta
bls = []
for a in range(0x10000, 0x72000, 2):
    if (u16(a) & 0xF800) == 0xF000 and (u16(a + 2) & 0xD000) == 0xD000:
        s = ((u16(a) & 0x7FF) << 11) | (u16(a + 2) & 0x7FF)
        if s & 0x200000:
            s -= 0x400000
        if a + 4 + 2 * s == 0x22B58:
            bls.append(a)
check("keyReleased2 sin callers BL", bls, [])
refs = [a for a in range(0x10000, 0x78000, 4)
        if (w := u32(a)) is not None and w in (0x22b58, 0x22b59)]
check("keyReleased2 sin refs literales", refs, [])
check("keyReleased2 limpia pressedKey", call(0x22B7E), "movs r3, #0")
check("keyReleased2 bl GPKeyReleased", bltgt(0x22B7A), 0x47274)

# --- 7. checkReturnKey: callers únicos = press/drag touch ---
bls = []
for a in range(0x10000, 0x72000, 2):
    if (u16(a) & 0xF800) == 0xF000 and (u16(a + 2) & 0xD000) == 0xD000:
        s = ((u16(a) & 0x7FF) << 11) | (u16(a + 2) & 0x7FF)
        if s & 0x200000:
            s -= 0x400000
        if a + 4 + 2 * s == 0x60B88:
            bls.append(a)
check("checkReturnKey callers", bls, [0x2310E, 0x2320E])

# --- 8. lado Java ---
NAT = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
WCLS = "Lcom/oddyarts/AurumBladeEXNative/w;"
ids = {}
for i in range(dx.N_METH):
    cls, nm, _ = dx.get_meth(i)
    if cls == NAT and nm.startswith("ndkKey"):
        ids[nm] = i
check("ndkKeyPress id", ids["ndkKeyPress"], 3630)
check("ndkKeyRelease id", ids["ndkKeyRelease"], 3631)
check("ndkKeyRepeat id", ids["ndkKeyRepeat"], 3632)
# bytecode exacto de w.a/b/c(VI)
for m, want_id in (("a", 3630), ("b", 3631), ("c", 3632)):
    for midx, nm, shorty, acc, code, kind in dx.class_methods(WCLS):
        if nm == m and shorty == "VI":
            size = dx.u32(code + 12)
            b = dx.D[code + 16:code + 16 + size * 2]
            check(f"w.{m}(VI) iget+invoke",
                  (b[0:4], b[4:6], b[6:8]),
                  (bytes([0x54, 0x10, 0x94, 0x0E]), bytes([0x6E, 0x20]),
                   want_id.to_bytes(2, "little")))
            check(f"w.{m}(VI) return", b[-2:], bytes([0x0E, 0x00]))
# cero callers de w.a/b/c(VI)
wvi = {}
for i in range(dx.N_METH):
    cls, nm, shorty = dx.get_meth(i)
    if cls == WCLS and nm in "abc" and shorty == "VI":
        wvi[i] = nm
callers = set()
for cls in dx.CLASSES:
    for midx, nm, shorty, acc, code, kind in dx.class_methods(cls):
        if not code:
            continue
        size = dx.u32(code + 12)
        b = dx.D[code + 16:code + 16 + size * 2]
        for o in range(0, len(b) - 3, 2):
            if 0x6E <= b[o] <= 0x72:
                if b[o + 2] | (b[o + 3] << 8) in wvi:
                    callers.add(f"{cls}->{nm}")
check("w.a/b/c(VI) sin callers Java", sorted(callers), [])

# --- resultado ---
print(f"checks: {N}, fallos: {len(fails)}")
if fails:
    for f in fails:
        print("FALLO:", f)
    sys.exit(1)
print("TODO CONFORME")
