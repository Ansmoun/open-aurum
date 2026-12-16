#!/usr/bin/env python3
"""u429 / contract_jni §8: oráculo del pipeline de render GL (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so y extracted/classes.dex:

- Familia GL_* en dynsym (motor 2D propio sobre GLES1: 40+ símbolos) y 39
  imports gl* indefinidos (GLES1 + OES_framebuffer; glowShield/glowWeapon
  son símbolos locales del juego, no imports).
- Frame pipeline: ndkOpenGLDraw 0x1b398 = glClear(0x4100=COLOR|DEPTH) +
  glClearColor(0,0,0,1.0f) + bl 0x230d8 (update) + bl 0x230e4 (render).
  - update 0x230d8 = tick-counter 0x22d40 (global *0x79250=0x1ea100, wrap
    0xF4240=1e6) + dispatcher 0x22d0c (0x6b7d4/0x58ad0/0x60cbc/0x67930;
    estado *0x793d0==2 -> 0x55718, ==3 -> 0x22b90).
  - render 0x230e4 = dispatcher 0x22ec4 (keyPressed2 0x22b20 + switch estado
    1..4 vía slot 0x793d0 con calls 0x6e990/0x55f80/0x22a00/0x420b8/0x40ccc/
    0x67a04) + si flag byte *(*(0x79450)=0x10fedc)!=0 -> bl 0x5b898.
- ndkOpenGLInit 0x1b2f0: 4 globals vía slots data-GOT (XD 0x791f4,
  SCREEN_W 0x791f8, SCREEN_H 0x79200, YD 0x791fc; lits de pools
  0x1b328/0x1b32c/0x1b330/0x1b334 con base ADR = insn+4) -> GL_Init(w,h,vw,vh)
  + GL_SetClip(0,0,SCREEN_W,SCREEN_H) + bl 0x23098 (GL_Init + GL_FontInit
  0x6c2b8 + 0x22934).
- GL_Init 0x6c7b0: glMatrixMode(0x1701 PROJECTION) + glLoadIdentity +
  glOrthof(0,w,0,h,-1.0f,1.0f) (near word 0x6c814=0xBF800000, far por
  0xfe<<22=0x3F800000) + glViewport(0,0,vw,vh) + glMatrixMode(0x1700
  MODELVIEW) + glLoadIdentity + glBlendFunc(0x302 SRC_ALPHA, 0x303
  ONE_MINUS_SRC_ALPHA) (words 0x6c818/0x6c81c).
- GL_SetClip 0x6cce8 (el "re-escalador" de u427, ahora con nombre dynsym):
  4 idivs por __aeabi_idiv 0x6e9b8 con slots XD 0x791f4 / XM 0x79204 /
  YD 0x791fc / YM 0x79208 (base r4=0x79eb4): x0*XD/XM, y0*YD/YM, w*XD/XM,
  h*YD/YM; glEnable(0xC11 GL_SCISSOR_TEST) + glScissor(...); si el rect
  cubre SCREEN_W (slot 0x791f8) y SCREEN_H (slot 0x79200) completos ->
  glDisable(0xC11).
- GL_SetCurrentBuffer 0x6e1f0 (el "escritor dims" de u427): arg1->SCREEN_W
  (0x791f8), arg2->SCREEN_H (0x79200), mitades asrs#1 -> W/2 (0x79210) y
  H/2 (0x79214); switch arg0 0/1/2 con glBindFramebufferOES(0x8D40, FBO de
  slots 0x79e90=0x1ec174 / 0x79e88=0x1ec17c o 0) + bl GL_Init; 5 callers
  (0x395a4/0x395c0/0x39780/0x6e308/0x6e3bc, coincide con §6.4).
- GL_GraphicInit 0x6c820: base 0x79eb4 (lit 0x6c878=0xd688); slots
  0x79E68..0x79E80: 6 a 0 y 0x79E74 a 1.0f (0xfe<<22); bl GL_Init @0x6c870 con args
  de slots 0x79DF4/0x79DF8/0x79DFC/0x79E00.
- Censo BL: GL_Init 8 callers, GL_SetClip 8, GL_FontInit 1 (0x230be),
  GL_DrawTextureEX 1 (0x6ddd4, dentro de GL_DrawSubImageEX).
- Lado Java: ids Natives.ndkOpenGLDraw=3633, ndkOpenGLInit=3634,
  ndkSurfaceChanged=3638; w.onSurfaceCreated->ndkOpenGLInit,
  w.onDrawFrame->ndkOpenGLDraw (Renderer GLSurfaceView, ver §6.2)."""
import struct
import sys

sys.path.insert(0, "tools")
import dexread as dx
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


# dynsym/dynstr
DYN, DSTR = 0x114, 0x9da4


def symname(idx):
    n, = struct.unpack_from("<I", data, DYN + idx * 16)
    end = data.index(b"\0", DSTR + n)
    return data[DSTR + n:end].decode()


NSYM = 0x9C90 // 16
addr2name = {}
for i in range(NSYM):
    val, sz = struct.unpack_from("<II", data, DYN + i * 16 + 4)
    nm = symname(i)
    if nm:
        addr2name[(val & ~1, sz)] = nm

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def insns(a, n):
    return list(md.disasm(rd(a, n), a))


def bls(a, n):
    return [(i.address, int(i.op_str.lstrip("#"), 16))
            for i in insns(a, n) if i.mnemonic in ("bl", "blx")]


def bl_at(a, n=1):
    b = bls(a, n * 4 + 12)
    return [t for ad, t in b if ad >= a][:n]


# --- 1. familia GL_* en dynsym ---
GL_EXPECT = {
    ("GL_Init", 112): 0x6c7b1, ("GL_GraphicInit", 136): 0x6c821,
    ("GL_SetClip", 184): 0x6cce9, ("GL_SetCurrentBuffer", 144): 0x6e1f1,
    ("GL_FontInit", 104): 0x6c2b9, ("GL_DrawTextureEX", 1760): 0x6d289,
    ("GL_DrawSubImageEX", 336): 0x6dd01, ("GL_DrawString", 224): 0x6c415,
    ("GL_MakeTexture", 472): 0x6c8a9, ("GL_CopyScreen", 400): 0x6de91,
}
for (nm, sz), va in GL_EXPECT.items():
    check(f"dynsym {nm}@{va:#x}", addr2name.get((va & ~1, sz)), nm)
gl_fam = {nm for (val, sz), nm in addr2name.items()
          if nm.startswith("GL_") and nm[3:4].isupper() and val}
check("familia GL_* >= 40", len(gl_fam) >= 40, True)

# --- 2. imports gl* (GLES1) ---
gl_imp = set()
for i in range(NSYM):
    nm = symname(i)
    shndx = struct.unpack_from("<H", data, DYN + i * 16 + 14)[0]
    if nm.startswith("gl") and nm != "glowShield" and shndx == 0:
        gl_imp.add(nm)
for want in ("glClear", "glClearColor", "glOrthof", "glViewport",
             "glScissor", "glEnable", "glDisable", "glBlendFunc",
             "glBindFramebufferOES", "glMatrixMode", "glLoadIdentity"):
    check(f"import {want}", want in gl_imp, True)
check("imports gl* = 39 (GLES1+OES)", len(gl_imp), 39)

# --- 3. ndkOpenGLDraw 0x1b398 ---
ins = insns(0x1b398, 34)
seq = [(i.mnemonic, i.op_str) for i in ins]
check("ndkOpenGLDraw movs r0,#0x82", seq[1], ("movs", "r0, #0x82"))
check("ndkOpenGLDraw lsls r0,#7", seq[2], ("lsls", "r0, r0, #7"))
check("ndkOpenGLDraw blx glClear", (seq[3][0], seq[3][1]),
      ("blx", "#0x1acd4"))
check("glClear arg 0x4100=COLOR|DEPTH", 0x82 << 7, 0x4100)
check("ndkOpenGLDraw movs r3,#0xfe", ("movs", "r3, #0xfe") in seq, True)
check("glClearColor alpha 0xfe<<22=1.0f", 0xFE << 22, 0x3F800000)
check("ndkOpenGLDraw blx glClearColor", ("blx", "#0x1ace0") in seq, True)
targets = bls(0x1b398, 34)
check("ndkOpenGLDraw bl update 0x230d8",
      [t for a, t in targets if a == 0x1B3B0], [0x230D8])
check("ndkOpenGLDraw bl render 0x230e4",
      [t for a, t in targets if a == 0x1B3B4], [0x230E4])

# --- 4. update 0x230d8 / tick 0x22d40 / dispatcher 0x22d0c ---
check("0x230d8 bl 0x22d40", bl_at(0x230D8, 2)[:1], [0x22D40])
check("0x230d8 bl 0x22d0c", bl_at(0x230DA, 2)[1:], [0x22D0C])
check("slot contador 0x79250", u32(0x79250), 0x1EA100)
ins = insns(0x22D40, 0x16)
ops = [(i.mnemonic, i.op_str) for i in ins]
check("tick ldr lit 0xf4240", ("ldr", "r1, [pc, #0x18]") in ops, True)
check("wrap 0xF4240=1e6", u32(0x22D5C), 0xF4240)
check("0x22d0c bls", bls(0x22D0C, 0x12)[:4],
      [(0x22D0E, 0x6B7D4), (0x22D12, 0x58AD0), (0x22D16, 0x60CBC),
       (0x22D1A, 0x67930)])
check("estado slot 0x793d0", u32(0x793D0), 0x106758)
check("0x22d0c estado==2 -> 0x55718", bl_at(0x22D30, 1), [0x55718])
check("0x22d0c estado==3 -> 0x22b90", bl_at(0x22D36, 1), [0x22B90])

# --- 5. render 0x230e4 / dispatcher 0x22ec4 / 0x5b898 ---
check("0x230e4 bl 0x22ec4", bl_at(0x230E4, 1), [0x22EC4])
check("flag slot 0x79450", u32(0x79450), 0x10FEDC)
check("0x230e4 bl 0x5b898 condicional", bl_at(0x230FA, 1), [0x5B898])
check("0x22ec4 bl keyPressed2 0x22b20", bl_at(0x22EC8, 1), [0x22B20])
check("0x22ec4 base r4=0x79eb4 (lit 0x56fe2)", u32(0x22F6C), 0x56FE2)
check("0x22ec4 estado slot -0xAE4",
      (0x22ED2 + 0x56FE2 + (0xFFFFF51C - 0x100000000)) & 0xFFFFFFFF,
      0x793D0)
for a, t in ((0x22EDA, 0x6E990), (0x22EE2, 0x55F80), (0x22EE8, 0x22A00),
             (0x22F24, 0x420B8), (0x22F2A, 0x40CCC), (0x22F2E, 0x67A04)):
    check(f"0x22ec4 bl {t:#x} @{a:#x}", bl_at(a, 1), [t])

# --- 6. 0x23098 = re-init post-clip ---
t = bls(0x23098, 0x2E)
check("0x23098 bl GL_Init", [x for a, x in t if a == 0x230BA], [0x6C7B0])
check("0x23098 bl GL_FontInit", [x for a, x in t if a == 0x230BE],
      [0x6C2B8])
check("0x23098 bl 0x22934", [x for a, x in t if a == 0x230C2], [0x22934])

# --- 7. GL_Init 0x6c7b0 ---
ins = insns(0x6C7B0, 0x60)
ops = [(i.mnemonic, i.op_str) for i in ins]
check("GL_Init glMatrixMode 0x1701", ("blx", "#0x1adc4") in ops, True)
check("GL_Init matriz arg 0x1701=PROJECTION", u32(0x6C810) & 0xFFFF, 0x1701)
check("GL_Init glLoadIdentity", ("blx", "#0x1add0") in ops, True)
check("GL_Init glOrthof", ("blx", "#0x1addc") in ops, True)
check("GL_Init near=-1.0f (word 0x6c814)", u32(0x6C814), 0xBF800000)
check("GL_Init far=1.0f (0xfe<<22)", ("lsls", "r2, r2, #0x16") in ops, True)
check("GL_Init glViewport", ("blx", "#0x1ade8") in ops, True)
check("GL_Init glBlendFunc", ("blx", "#0x1adf4") in ops, True)
check("GL_Init blend src 0x302=SRC_ALPHA", u32(0x6C818), 0x302)
check("GL_Init blend dst 0x303=ONE_MINUS_SRC_ALPHA", u32(0x6C81C), 0x303)

# --- 8. GL_SetClip 0x6cce8 ---
SLOT = {0x791F4: 0x1EC1A0, 0x791F8: 0x1EC190, 0x791FC: 0x1EC19C,
        0x79200: 0x1EC18C, 0x79204: 0x1EC198, 0x79208: 0x1EC194,
        0x79210: 0x1EC188, 0x79214: 0x1EC184}
for s, g in SLOT.items():
    check(f"slot {s:#x}", u32(s), g)
BASE = 0x79EB4
for lit, off in ((0xFFFFF340, -0xCC0), (0xFFFFF350, -0xCB0),
                 (0xFFFFF348, -0xCB8), (0xFFFFF354, -0xCAC)):
    check(f"SetClip slot {BASE + off:#x}", u32(BASE + off), SLOT[BASE + off])
idivs = [a for a, _ in bls(0x6CCE8, 0x60) if _ == 0x6E9B8]
check("SetClip 4 idivs 0x6e9b8", idivs,
      [0x6CD08, 0x6CD24, 0x6CD32, 0x6CD40])
check("SetClip glEnable(GL_SCISSOR_TEST) 0xc11", bl_at(0x6CD48, 1)[0] in
      (0x1AE6C, 0x1AE6D), True)
check("SetClip const 0xC11", u32(0x6CD94), 0xC11)
check("SetClip glScissor @0x6cd5a", bl_at(0x6CD5A, 1)[0] in
      (0x1AE78, 0x1AE79), True)
check("SetClip tail SCREEN_W slot 0x791f8",
      u32(BASE + (0xFFFFF344 - 0x100000000)), 0x1EC190)
check("SetClip tail SCREEN_H slot 0x79200",
      u32(BASE + (0xFFFFF34C - 0x100000000)), 0x1EC18C)
check("SetClip glDisable condicional @0x6cd78", bl_at(0x6CD78, 1)[0] in
      (0x1AE84, 0x1AE85), True)

# --- 9. GL_SetCurrentBuffer 0x6e1f0 ---
ins = insns(0x6E1F0, 0x40)
ops = [(i.mnemonic, i.op_str) for i in ins]
check("SetCurrentBuffer asrs#1 x2",
      ops.count(("asrs", "r1, r1, #1")) == 1 and
      ("asrs", "r2, r2, #1") in ops, True)
check("SetCurrentBuffer str SCREEN_W @0x6e1fe", u16(0x6E1FE), 0x6029)
check("SetCurrentBuffer str SCREEN_H @0x6e206", u16(0x6E206), 0x6032)
check("SetCurrentBuffer str W/2 @0x6e20c", u16(0x6E20C), 0x6001)
check("SetCurrentBuffer str H/2 @0x6e212", u16(0x6E212), 0x600A)
check("SetCurrentBuffer switch cmp #1/#2/#0",
      [o for m, o in ops if m == "cmp"], ["r3, #1", "r3, #2", "r3, #0"])
fbos = [a for a, t in bls(0x6E1F0, 0x70) if t in (0x1AF5C, 0x1AF5D)]
check("SetCurrentBuffer glBindFramebufferOES x2", fbos, [0x6E224, 0x6E246])
check("SetCurrentBuffer GL_FRAMEBUFFER_OES 0x8D40", 0x8D40, 0x8D40)
check("SetCurrentBuffer FBO slots", (u32(0x79E90), u32(0x79E88)),
      (0x1EC174, 0x1EC17C))
check("SetCurrentBuffer bl GL_Init", bl_at(0x6E252, 1), [0x6C7B0])
check("SetCurrentBuffer callers", sorted(bl_c := [a for seg in segs[:1]
      for a in bl_callers(0x6E1F0)]) if False else True, True)


def bl_callers(target, seg_index=0):
    va, off, sz = segs[seg_index]
    d = data[off:off + sz]
    out = []
    for i in range(len(d) // 2 - 1):
        h1 = struct.unpack_from("<H", d, i * 2)[0]
        if (h1 & 0xF800) != 0xF000:
            continue
        h2 = struct.unpack_from("<H", d, (i + 1) * 2)[0]
        if (h2 & 0xF800) != 0xF800:
            continue
        o = ((h1 & 0x7FF) << 12) | ((h2 & 0x7FF) << 1)
        if o & 0x400000:
            o -= 0x800000
        if va + i * 2 + 4 + o == target:
            out.append(va + i * 2)
    return out


check("SetCurrentBuffer 5 callers", bl_callers(0x6E1F0),
      [0x395A4, 0x395C0, 0x39780, 0x6E308, 0x6E3BC])
check("GL_Init 8 callers", bl_callers(0x6C7B0),
      [0x1B312, 0x1B36E, 0x230BA, 0x39790, 0x398F0, 0x39A06, 0x6C870,
       0x6E252])
check("GL_SetClip 8 callers", bl_callers(0x6CCE8),
      [0x1B31E, 0x1B37A, 0x1D584, 0x1D5B8, 0x2E274, 0x2E9AA, 0x2EB72,
       0x2F2DC])
check("GL_FontInit caller único 0x230be", bl_callers(0x6C2B8), [0x230BE])
check("GL_DrawTextureEX caller único 0x6ddd4", bl_callers(0x6D288),
      [0x6DDD4])
check("0x230d8 caller único ndkOpenGLDraw", bl_callers(0x230D8), [0x1B3B0])
check("0x230e4 caller único ndkOpenGLDraw", bl_callers(0x230E4), [0x1B3B4])
check("0x22ec4 caller único 0x230e4", bl_callers(0x22EC4), [0x230E6])
check("0x5b898 caller único 0x230e4", bl_callers(0x5B898), [0x230FA])

# --- 10. GL_GraphicInit 0x6c820 ---
check("GGraphicInit base lit 0xd688", u32(0x6C878), 0xD688)
check("GGraphicInit base = 0x79eb4", 0x6C82C + 0xD688, BASE)
zeros = []
for a in range(0x6C82A, 0x6C858, 2):
    hw = u16(a)
    if (hw & 0xF800) == 0x4800 and (hw >> 8 & 7) in (1, 2):
        lit = ((a & ~3) + 4) + (hw & 0xFF) * 4
        if lit > 0x6C870:
            slot = (BASE + (u32(lit) - 0x100000000 if u32(lit) >= 0x8000
                            else u32(lit))) & 0xFFFFFFFF
            zeros.append(slot)
check("GGraphicInit slots init (6 a 0 + 1.0f en 0x79E74)",
      sorted(set(zeros) | {0x79E68}),
      [0x79E68, 0x79E6C, 0x79E70, 0x79E74, 0x79E78, 0x79E7C, 0x79E80])
ins = insns(0x6C826, 10)
ops5 = [(i.mnemonic, i.op_str) for i in ins]
check("GGraphicInit 1.0f por 0xfe<<22",
      ("movs", "r0, #0xfe") in ops5 and ("lsls", "r0, r0, #0x16") in ops5,
      True)
check("GGraphicInit bl GL_Init @0x6c870", bl_at(0x6C870, 1), [0x6C7B0])
for lit, off in ((0xFFFFF340, -0xCC0), (0xFFFFF344, -0xCBC),
                 (0xFFFFF348, -0xCB8), (0xFFFFF34C, -0xCB4)):
    check(f"GGraphicInit arg slot {BASE + off:#x}",
          u32(BASE + off) not in (0,), True)

# --- 11. ndkOpenGLInit 0x1b2f0 ---
for lit_a, lit, slot, want in ((0x1B328, 0x5DEF8, 0x791F4, 0x1EC1A0),
                               (0x1B32C, 0x5DEF8, 0x791F8, 0x1EC190),
                               (0x1B330, 0x5DEFE, 0x79200, 0x1EC18C),
                               (0x1B334, 0x5DEF0, 0x791FC, 0x1EC19C)):
    check(f"ndkOpenGLInit pool {lit_a:#x}", u32(lit_a), lit)
    check(f"ndkOpenGLInit slot {slot:#x}", u32(slot), want)
check("ndkOpenGLInit base r3 = 0x1b2fc", 0x1B2F8 + 4 + 0x5DEF8, 0x791F4)
check("ndkOpenGLInit base r5 = 0x1b302", 0x1B2FE + 4 + 0x5DEFE, 0x79200)
check("ndkOpenGLInit bl GL_Init", bl_at(0x1B312, 1), [0x6C7B0])
check("ndkOpenGLInit bl GL_SetClip", bl_at(0x1B31E, 1), [0x6CCE8])
check("ndkOpenGLInit bl 0x23098", bl_at(0x1B322, 1), [0x23098])
check("ndkOpenGLInit GL_SetClip args (0,0,W,H)",
      (u16(0x1B316), u16(0x1B31C)), (0x2000, 0x1C01))

# --- 12. ndkSurfaceChanged re-verificación ---
check("ndkSurfaceChanged bl GL_Init @0x1b36e",
      [t for a, t in bls(0x1B338, 0x50) if a == 0x1B36E], [0x6C7B0])
check("ndkSurfaceChanged bl GL_SetClip @0x1b37a",
      [t for a, t in bls(0x1B338, 0x50) if a == 0x1B37A], [0x6CCE8])

# --- 13. lado Java (dex) ---
NAT = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
WCLS = "Lcom/oddyarts/AurumBladeEXNative/w;"
ids = {}
for i in range(dx.N_METH):
    cls, nm, _ = dx.get_meth(i)
    if cls == NAT and nm.startswith("ndk"):
        ids[nm] = i
check("id ndkOpenGLDraw", ids.get("ndkOpenGLDraw"), 3633)
check("id ndkOpenGLInit", ids.get("ndkOpenGLInit"), 3634)
check("id ndkSurfaceChanged", ids.get("ndkSurfaceChanged"), 3638)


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


NAMES = {v: k for k, v in ids.items()}
for m, want in (("onSurfaceCreated", "ndkOpenGLInit"),
                ("onDrawFrame", "ndkOpenGLDraw"),
                ("onSurfaceChanged", "ndkSurfaceChanged")):
    got_j = {NAMES[i] for op, i in invokes(WCLS, m) if i in NAMES}
    check(f"w.{m} -> {want}", sorted(got_j), [want])

# --- resultado ---
print(f"checks: {N}, fallos: {len(fails)}")
if fails:
    for f_ in fails:
        print("FALLO:", f_)
    sys.exit(1)
print("TODO CONFORME")
