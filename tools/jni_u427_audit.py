#!/usr/bin/env python3
"""u427 / contract_jni §6: oráculo del contrato touch→pantalla (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so y extracted/classes.dex:

- Bloque .bss 0x1ec180..0x1ec1a3 (escala touch + dims de pantalla) con sus
  9 slots GOT (0x791f4..0x79214) y targets R_ARM_GLOB_DAT re-verificados:
    0x1ec184 H/2, 0x1ec188 W/2, 0x1ec18c SCREEN_H, 0x1ec190 SCREEN_W,
    0x1ec194 YM, 0x1ec198 XM, 0x1ec19c YD, 0x1ec1a0 XD, 0x1ec180 gate.
- Wrappers JNI (dynsym): ndkTouchPress 0x1b3bb -> bl 0x23104
  (pressTouchEvent 0x23105), ndkTouchRelease 0x1b3c7 -> 0x2318c,
  ndkTouchDrag 0x1b3d3 -> 0x23204; args r0=r3(x), r1=[sp,8](y).
- pressTouchEvent: patrón de insn EXACTO (ldr r4[pc]; add r4,pc; bl gate
  0x60b88; ldrb gate vía slot 0x7920c; muls; blx 0x6e9b8 __aeabi_idiv x2;
  bl 0x22d60 getS1; bl 0x22d75 pressGameTouchEvent; bl 0x6c090; dispatch
  gamePlayingPressTouch4iPad 0x5092d / gamePlayingPressTouch 0x5053d).
- releaseTouchEvent 0x2318d y dragTouchEvent 0x23205: mismo cuarteto de
  escalado (slots 0x79204/0x791f4/0x79208/0x791fc) y sus setters/dispatch
  (releaseGameTouchEvent 0x22ded -> 0x50c85/0x50855; dragGameTouchEvent
  0x22db9 -> 0x2325c con r2=1).
- Escritor de escala 0x1b1f4 (caller único bl@0x1c876 en método C++
  0x1c81c, r2=0): str arg0->[XD], arg1->[YD], copias a SCREEN_W/H,
  mitades >>1 a 0x1ec188/0x1ec184, GATE=1; rama landscape (ratio>1.5,
  contra 0x3FC00000=1.5f): XM=320*W/H (idiv) y YM=0x140=320;
  rama else: XM=0x1E0=480 y YM=480*H/W (idiv).
- ndkSurfaceChanged 0x1b339 (dynsym): log + bl GL_Init 0x6c7b0 +
  bl 0x6cce8 (re-escalador que lee XD/XM/YD/YM).
- Lado Java (dex): w.a/b/c(VIII) invoke-virtual method ids 0xe38/0xe39/
  0xe37 = Natives.ndkTouchPress/Release/Drag; campo del receptor
  field@0x0e94 (instancia Natives); únicos callers: y.onTouch.
  w es GLSurfaceView.Renderer: onDrawFrame->ndkOpenGLDraw,
  onSurfaceChanged->ndkSurfaceChanged, onSurfaceCreated->ndkOpenGLInit."""
import struct
import sys

sys.path.insert(0, "tools")
import dexread as dx
from elftools.elf.elffile import ELFFile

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
    raise ValueError(f"dirección {a:#x} fuera de segmentos")


def u16(a):
    return int.from_bytes(read(a, 2), "little")


def u32(a):
    return int.from_bytes(read(a, 4), "little")


R4 = 0x79EB4
SLOT2GOT = {0x791f4: 0x1ec1a0, 0x791f8: 0x1ec190, 0x791fc: 0x1ec19c,
            0x79200: 0x1ec18c, 0x79204: 0x1ec198, 0x79208: 0x1ec194,
            0x7920c: 0x1ec180, 0x79210: 0x1ec188, 0x79214: 0x1ec184}

# --- 1. bloque .bss y slots GOT ---
for slot, got in SLOT2GOT.items():
    check(f"GOT slot {slot:#x}", u32(slot), got)

# reubicaciones R_ARM_GLOB_DAT (tipo 23) sobre los 9 slots
from elftools.elf.relocation import RelocationSection
relocs = {}
for sec in elf.iter_sections():
    if isinstance(sec, RelocationSection):
        for r in sec.iter_relocations():
            off = r["r_offset"]
            if off in SLOT2GOT:
                relocs[off] = r["r_info_type"]
check("relocs en 9 slots", sorted(relocs), sorted(SLOT2GOT))
check("tipo reloc GLOB_DAT", set(relocs.values()), {23})

# --- 2. wrappers JNI: dynsym y bl interno ---
DYN = {}
from elftools.elf.sections import SymbolTableSection
for sec in elf.iter_sections():
    if isinstance(sec, SymbolTableSection):
        for sym in sec.iter_symbols():
            if sym.name:
                DYN[sym.name] = sym["st_value"] & ~1
check("ndkTouchPress", DYN["Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchPress"], 0x1b3ba)
check("ndkTouchRelease", DYN["Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchRelease"], 0x1b3c6)
check("ndkTouchDrag", DYN["Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchDrag"], 0x1b3d2)
check("pressTouchEvent", DYN["pressTouchEvent"], 0x23104)
check("releaseTouchEvent", DYN["releaseTouchEvent"], 0x2318c)
check("dragTouchEvent", DYN["dragTouchEvent"], 0x23204)
check("pressGameTouchEvent", DYN["pressGameTouchEvent"], 0x22d74)
check("dragGameTouchEvent", DYN["dragGameTouchEvent"], 0x22db8)
check("releaseGameTouchEvent", DYN["releaseGameTouchEvent"], 0x22dec)
check("gamePlayingPressTouch", DYN["gamePlayingPressTouch"], 0x5053c)
check("gamePlayingPressTouch4iPad", DYN["gamePlayingPressTouch4iPad"], 0x5092c)
check("gamePlayingReleaseTouch", DYN["gamePlayingReleaseTouch"], 0x50854)
check("gamePlayingReleaseTouch4iPad", DYN["gamePlayingReleaseTouch4iPad"], 0x50c84)
check("ndkSurfaceChanged", DYN["Java_com_oddyarts_AurumBladeEXNative_Natives_ndkSurfaceChanged"], 0x1b338)
check("GL_Init", DYN["GL_Init"], 0x6c7b0)
check("GL_GraphicInit", DYN["GL_GraphicInit"], 0x6c820)

# desensamblador de referencia (capstone), como fase0_dis.py
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
INSN = {}


def _insns(a, n=1):
    # ventana local: los pools cortan el desensamblado lineal
    got = []
    for i in md.disasm(read(a, 4 * n + 16), a):
        got.append(i)
        if len(got) >= n:
            break
    return got


def call(a):
    return f"{_insns(a)[0].mnemonic} {_insns(a)[0].op_str}"


def bltgt(a):
    t = call(a).split("#")[-1]
    return int(t, 16)


# wrappers: bl -> handler
check("ndkTouchPress -> pressTouchEvent", bltgt(0x1b3c0), 0x23104)
check("ndkTouchRelease -> releaseTouchEvent", bltgt(0x1b3cc), 0x2318c)
check("ndkTouchDrag -> dragTouchEvent", bltgt(0x1b3d8), 0x23204)
# wrappers: args r0=r3(x), r1=[sp,8](y)
check("press wrapper adds", call(0x1b3bc), "adds r0, r3, #0")
check("press wrapper ldr y", call(0x1b3be), "ldr r1, [sp, #8]")

# --- 3. pressTouchEvent 0x23104 ---
check("press prologue", call(0x23104), "push {r4, r5, r6, lr}")
check("press gate bl", bltgt(0x2310e), 0x60B88)
check("press gate ldrb", call(0x2311a), "ldrb r3, [r3]")
check("press muls x", call(0x23128), "muls r0, r5, r0")
check("press idiv x", bltgt(0x2312e), 0x6E9B8)
check("press idiv y", bltgt(0x23142), 0x6E9B8)
check("press getS1", bltgt(0x23148), 0x22D60)
check("press setter", bltgt(0x23154), 0x22D74)
check("press pre-dispatch", bltgt(0x23158), 0x6C090)
check("press dispatch iPad", bltgt(0x23168), 0x5092C)
check("press dispatch", bltgt(0x2316e), 0x5053C)
check("press movs r2,#0", call(0x23166), "movs r2, #0")
# pools de press -> slots (offsets negativos respecto a r4=0x79eb4)
for a, slot in ((0x23178, 0x7920C), (0x2317C, 0x79204), (0x23180, 0x791F4),
                (0x23184, 0x79208), (0x23188, 0x791FC)):
    check(f"press pool @{a:#x}", (R4 + (u32(a) - 0x100000000)), slot)

# --- 4. release 0x2318c / drag 0x23204 ---
check("release setter", bltgt(0x231CC), 0x22DEC)
check("release dispatch iPad", bltgt(0x231DC), 0x50C84)
check("release dispatch", bltgt(0x231E6), 0x50854)
for a, slot in ((0x231F4, 0x79204), (0x231F8, 0x791F4), (0x231FC, 0x79208),
                (0x23200, 0x791FC)):
    check(f"release pool @{a:#x}", (R4 + (u32(a) - 0x100000000)), slot)
check("drag setter", bltgt(0x2324C), 0x22DB8)
for a, slot in ((0x2327C, 0x791F4), (0x23280, 0x79208), (0x23284, 0x791FC)):
    check(f"drag pool @{a:#x}", (R4 + (u32(a) - 0x100000000)), slot)
check("drag movs r2,#1", call(0x2325C), "movs r2, #1")

# --- 5. escritor de escala 0x1b1f4 ---
check("writer prologue", call(0x1b1f4), "push {r4, r5, r6, r7, lr}")
check("writer str XD", call(0x1b206), "str r0, [r3]")
check("writer str SCREEN_W", call(0x1b20e), "str r7, [r0]")
check("writer str YD", call(0x1b214), "str r4, [r1]")
check("writer str SCREEN_H", call(0x1b21c), "str r4, [r3]")
check("writer rama directa XM", call(0x1b234), "str r7, [r6]")
check("writer rama directa YM", call(0x1b236), "str r1, [r4]")
check("writer rama directa GATE0", call(0x1b238), "str r2, [r3]")
check("writer rama landscape 320W/H", call(0x1b25e), "lsls r0, r7, #2")
check("writer *5", call(0x1b260), "adds r0, r0, r7")
check("writer <<6", call(0x1b262), "lsls r0, r0, #6")
check("writer idiv landscape", bltgt(0x1b266), 0x6E9B8)
check("writer const 320", call(0x1b26a) + " " + call(0x1b26c),
      "movs r3, #0xa0 lsls r3, r3, #1")
check("writer str XM320", call(0x1b26e), "str r0, [r6]")
check("writer str YM320", call(0x1b270), "str r3, [r4]")
check("writer const 480", call(0x1b276) + " " + call(0x1b278),
      "movs r3, #0xf0 lsls r3, r3, #1")
check("writer str XM480", call(0x1b27e), "str r3, [r6]")
check("writer *15 <<5", (call(0x1b27a), call(0x1b27c), call(0x1b280)),
      ("lsls r0, r2, #4", "subs r0, r0, r2", "lsls r0, r0, #5"))
check("writer idiv portrait", bltgt(0x1b284), 0x6E9B8)
check("writer str YM480H/W", call(0x1b288), "str r0, [r4]")
check("writer GATE1", call(0x1b2a0), "str r1, [r2]")
check("writer mitad XM asr", call(0x1b2b6), "asrs r2, r2, #1")
check("writer mitad YM asr", call(0x1b2c2), "asrs r2, r2, #1")
check("writer cmp 1.5f carga", (call(0x1b252), call(0x1b254), call(0x1b256)),
      ("movs r1, #0xff", "lsls r1, r1, #0x16", "blx #0x6f9ac"))
# pools del escritor -> 9 slots
for a, slot in ((0x1B2CC, 0x791F4), (0x1B2D0, 0x791F8), (0x1B2D4, 0x791FC),
                (0x1B2D8, 0x79200), (0x1B2DC, 0x79204), (0x1B2E0, 0x79208),
                (0x1B2E4, 0x7920C), (0x1B2E8, 0x79210), (0x1B2EC, 0x79214)):
    check(f"writer pool @{a:#x}", (R4 + (u32(a) - 0x100000000)), slot)
# caller único: bl@0x1c876 -> 0x1b1f4, r2=0
check("caller bl 0x1b1f4", bltgt(0x1C876), 0x1B1F4)
check("caller movs r2,#0", call(0x1C874), "movs r2, #0")

# --- 6. ndkSurfaceChanged 0x1b338 ---
check("surface bl log", bltgt(0x1B34A), 0x1ACC8)
check("surface bl GL_Init", bltgt(0x1B36E), 0x6C7B0)
check("surface bl reescala", bltgt(0x1B37A), 0x6CCE8)

# --- 7. barrido PC-rel: conteo de clusters en handlers (patrón B) ---
def pattern_b_sites(slots):
    hits = set()
    for a in range(0x10000, 0x72000, 2):
        hw = u16(a)
        if (hw & 0xF800) != 0x4800:
            continue
        Rt = (hw >> 8) & 7
        pool = ((a + 4) & ~3) + (hw & 0xFF) * 4
        w = u32(pool)
        ws = w - 0x100000000 if w >= 0x80000000 else w
        slot = (R4 + ws) & 0xFFFFFFFF
        if slot not in slots:
            continue
        for k in range(1, 9):
            b = a + 2 * k
            hw2 = u16(b)
            if (hw2 & 0xFE00) == 0x5800 and ((hw2 >> 6) & 7) == Rt:
                hits.add((a, slot))
    return hits


S = set(SLOT2GOT)
press_g = {(0x23116, 0x7920C), (0x23120, 0x79204), (0x23126, 0x791F4),
           (0x23132, 0x79208), (0x2313A, 0x791FC)}
rel_g = {(0x23190, 0x7920C), (0x231A0, 0x79204), (0x231A6, 0x791F4),
         (0x231B2, 0x79208), (0x231BA, 0x791FC)}
drag_g = {(0x23216, 0x7920C), (0x23220, 0x79204), (0x23226, 0x791F4),
          (0x23232, 0x79208), (0x2323A, 0x791FC)}
writer_g = {(0x1B1F8, 0x791F4), (0x1B220, 0x79204), (0x1B224, 0x79208),
            (0x1B22C, 0x7920C), (0x1B2AE, 0x79210), (0x1B2BA, 0x79214)}
got = pattern_b_sites(S)
check("press: 5 sitios pattern-B", press_g <= got, True)
check("release: 5 sitios pattern-B", rel_g <= got, True)
check("drag: 5 sitios pattern-B", drag_g <= got, True)
check("writer: sitios pattern-B", writer_g <= got, True)
check("GL_GraphicInit lee XD", (0x6C866, 0x791F4) in got, True)
check("GL_Init-adjacente 0x6ccf0 lee XD/XM/YD/YM",
      {(0x6CCF0, 0x791F4), (0x6CCFC, 0x79204), (0x6CD0C, 0x791FC),
       (0x6CD14, 0x79208)} <= got, True)

# --- 8. lado Java ---
NAT = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
WCLS = "Lcom/oddyarts/AurumBladeEXNative/w;"
YCLS = "Lcom/oddyarts/AurumBladeEXNative/y;"
ids = {}
for i in range(dx.N_METH):
    cls, nm, _ = dx.get_meth(i)
    if cls == NAT and nm in ("ndkTouchPress", "ndkTouchRelease", "ndkTouchDrag"):
        ids[nm] = i
check("ndkTouchPress id", ids["ndkTouchPress"], 3640)
check("ndkTouchRelease id", ids["ndkTouchRelease"], 3641)
check("ndkTouchDrag id", ids["ndkTouchDrag"], 3639)


def invokes(cls, name):
    out = []
    for midx, nm, shorty, acc, code, kind in dx.class_methods(cls):
        if nm != name or not code:
            continue
        size = dx.u32(code + 12)
        b = dx.D[code + 16:code + 16 + size * 2]
        for o in range(0, len(b) - 3, 2):
            if 0x6E <= b[o] <= 0x72:
                out.append((b[o], b[o + 2] | (b[o + 3] << 8)))
    return out


for m, want_id in (("a", ids["ndkTouchPress"]), ("b", ids["ndkTouchRelease"]),
                   ("c", ids["ndkTouchDrag"])):
    inv = [i for op, i in invokes(WCLS, m) if i in ids.values()]
    check(f"w.{m} -> ndkTouch* id {want_id}", inv, [want_id])

wabc = {}
for i in range(dx.N_METH):
    cls, nm, shorty = dx.get_meth(i)
    if cls == WCLS and nm in "abc" and shorty == "VIII":
        wabc[i] = nm
callers = {nm: set() for nm in wabc.values()}
for cls in dx.CLASSES:
    for midx, nm, shorty, acc, code, kind in dx.class_methods(cls):
        if not code:
            continue
        size = dx.u32(code + 12)
        b = dx.D[code + 16:code + 16 + size * 2]
        for o in range(0, len(b) - 3, 2):
            if 0x6E <= b[o] <= 0x72:
                mi = b[o + 2] | (b[o + 3] << 8)
                if mi in wabc:
                    callers[wabc[mi]].add(f"{cls}->{nm}")
for nm in callers:
    check(f"callers de w.{nm}", sorted(callers[nm]), [f"{YCLS}->onTouch"])

ndkmap = {}
for i in range(dx.N_METH):
    cls, nm, _ = dx.get_meth(i)
    if cls == NAT and nm.startswith("ndk"):
        ndkmap[i] = nm
for m, want in (("onDrawFrame", "ndkOpenGLDraw"),
                ("onSurfaceChanged", "ndkSurfaceChanged"),
                ("onSurfaceCreated", "ndkOpenGLInit")):
    got_j = {ndkmap[i] for op, i in invokes(WCLS, m) if i in ndkmap}
    check(f"w.{m}", sorted(got_j), [want])

# --- resultado ---
print(f"checks: {N}, fallos: {len(fails)}")
if fails:
    for f in fails:
        print("FALLO:", f)
    sys.exit(1)
print("TODO CONFORME")
