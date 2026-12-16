#!/usr/bin/env python3
"""u434 / contract_jni §13: puente JNI de audio hacia Java (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so y
extracted/classes.dex:

- El "mixer" 0x1c3xx-0x1c6xx NO es un mixer nativo: son 8 wrappers JNI
  a métodos estáticos de com.oddyarts.AurumBladeEXNative.Natives.
  Patrón común por función: slot JavaVM* (GOT) 0x1062d8, jclass en
  *(0x1062dc), slot JNIEnv* 0x791ec → .bss 0x202620, slot jmethodID
  0x791f0 → .bss 0x202624; AttachCurrentThread vía [vtbl+0x10] (JavaVM idx 4),
  GetStaticMethodID vía [env+0x1C4] (idx 113; movs r7,#0xe2 + lsls #1),
  CallStaticVoidMethod vía [env+0x234] (idx 141; movs r3,#0x8d +
  lsls #2).
- Mapa función → método Java (name/sig ADR resuelto byte-crudo):
  0x1c398(id)→loadBGMResource (I)V | 0x1c408→releaseBGMResource ()V |
  0x1c470(bool)→startBGMSound (Z)V | 0x1c4e0→isPlayingBGM ()Z |
  0x1c554→stopBGMSound ()V | 0x1c5bc(id)→loadEffectSound (I)V |
  0x1c62c(id,.)→playEffectSound (I)V | 0x1c69c→stopAllEffectSound ()V.
- Clase 'com/oddyarts/AurumBladeEXNative/Natives' en 0x74ab8/0x74af6.
- dex: la clase existe y TODOS los métodos puente están con shorty
  esperado (estáticos).
- isPlayingBGM (0x1c4e0) devuelve el jboolean (guard de startSound);
  el resto son void. Error path: strings 'JNI-NOVM:%s\\n'."""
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


def cstr(a, mx=96):
    out = b""
    for _ in range(mx):
        c = rd(a + len(out), 1)
        if c == b"\0":
            return out.decode()
        out += c
    return out.decode(errors="replace")


# --- 1. slots comunes ---
check("env out slot 0x791ec → .bss 0x202620", u32(0x791EC), 0x202620)
check("jmethodID cache 0x791f0 → .bss 0x202624", u32(0x791F0), 0x202624)
DATA = [s for s in segs if s[0] == 0x790C4][0]
filesz_end = DATA[0] + DATA[2]
for a in (0x1062D8, 0x1062DC, 0x202620, 0x202624):
    check(f".bss {a:#x} > filesz_end", a > filesz_end, True)

# --- 2. offsets JNI ---
check("Attach vtbl+0x10 (ldr r3,[r3,#0x10])", u16(0x1C3B0), 0x691B)
check("GetStaticMethodID movs r7,#0xe2", u16(0x1C3C0), 0x27E2)
check("GetStaticMethodID lsls #1 → 0x1C4", u16(0x1C3C4), 0x007F)
check("CallStaticVoid movs r3,#0x8d", u16(0x1C3E4), 0x238D)
check("CallStaticVoid lsls #2 → 0x234", u16(0x1C3E6), 0x009B)

# --- 3. mapa función → método Java ---
BRIDGE = (
    (0x1C398, 0x1C3F4, 0x1C39E, 0x1C3F8, 0x1C3AC, 0x1C3FC, 0x1C3C6,
     0x74857, "loadBGMResource", 0x1C400, 0x1C3D0, 0x74867, "(I)V",
     0x1C404, 0x1C3D8),
    (0x1C408, 0x1C45C, 0x1C40C, 0x1C460, 0x1C41A, 0x1C464, 0x1C436,
     0x7486C, "releaseBGMResource", 0x1C468, 0x1C438, 0x7487F, "()V",
     0x1C46C, 0x1C442),
    (0x1C470, 0x1C4CC, 0x1C476, 0x1C4D0, 0x1C484, 0x1C4D4, 0x1C49E,
     0x74883, "startBGMSound", 0x1C4D8, 0x1C4A8, 0x74891, "(Z)V",
     0x1C4DC, 0x1C4B0),
    (0x1C4E0, 0x1C540, 0x1C4E4, 0x1C544, 0x1C4F2, 0x1C548, 0x1C50E,
     0x74896, "isPlayingBGM", 0x1C54C, 0x1C512, 0x748A3, "()Z",
     0x1C550, 0x1C522),
    (0x1C554, 0x1C5A8, 0x1C558, 0x1C5AC, 0x1C566, 0x1C5B0, 0x1C582,
     0x748A7, "stopBGMSound", 0x1C5B4, 0x1C584, 0x7487F, "()V",
     0x1C5B8, 0x1C58E),
    (0x1C5BC, 0x1C618, 0x1C5C2, 0x1C61C, 0x1C5D0, 0x1C620, 0x1C5EA,
     0x748B4, "loadEffectSound", 0x1C624, 0x1C5F4, 0x74867, "(I)V",
     0x1C628, 0x1C5FC),
    (0x1C62C, 0x1C688, 0x1C632, 0x1C68C, 0x1C640, 0x1C690, 0x1C65A,
     0x748C4, "playEffectSound", 0x1C694, 0x1C664, 0x74867, "(I)V",
     0x1C698, 0x1C66C),
    (0x1C69C, 0x1C6F0, 0x1C6A0, 0x1C6F4, 0x1C6AE, 0x1C6F8, 0x1C6CA,
     0x748D4, "stopAllEffectSound", 0x1C6FC, 0x1C6CC, 0x7487F, "()V",
     0x1C700, 0x1C6D6),
)
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def add_pc_target(a):
    for i in md.disasm(rd(a, 2), a):
        if i.mnemonic == "add" and ", pc" in i.op_str:
            return (a + 4) & 0xFFFFFFFF
    return None


for (f, vla, va_add, ela, ea_add, nla, na_add, naddr, nm, sla,
     sa_add, saddr, sg, mla, ma_add) in BRIDGE:
    check(f"{nm}: lit vm", u32(vla), 0x1062D8 - ((va_add + 4) & 0xFFFFFFFF))
    check(f"{nm}: add pc vm", add_pc_target(va_add) is not None, True)
    check(f"{nm}: slot vm = 0x1062d8", (add_pc_target(va_add) + u32(vla))
          & 0xFFFFFFFF, 0x1062D8)
    check(f"{nm}: slot env = 0x791ec", (add_pc_target(ea_add) + u32(ela))
          & 0xFFFFFFFF, 0x791EC)
    check(f"{nm}: name @ {naddr:#x}",
          (add_pc_target(na_add) + u32(nla)) & 0xFFFFFFFF, naddr)
    check(f"{nm}: string name", cstr(naddr), nm)
    check(f"{nm}: sig @ {saddr:#x}",
          (add_pc_target(sa_add) + u32(sla)) & 0xFFFFFFFF, saddr)
    check(f"{nm}: string sig", cstr(saddr), sg)
    check(f"{nm}: slot mid = 0x791f0", (add_pc_target(ma_add) + u32(mla))
          & 0xFFFFFFFF, 0x791F0)

# --- 4. clase y error path ---
check("clase @0x74ab8", cstr(0x74AB8),
      "com/oddyarts/AurumBladeEXNative/Natives")
check("msg clase @0x74ae0", cstr(0x74AE0),
      "Unable to find class: com/oddyarts/AurumBladeEXNative/Natives\n")
check("error path string", cstr(0x747A5), "JNI-NOVM:%s\n")

# --- 5. dex: métodos presentes con shorty ---
import dexread
CLS = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
check("dex: clase existe", CLS in dexread.CLASSES, True)
DEX = {
    "loadBGMResource": "VI", "releaseBGMResource": "V",
    "startBGMSound": "VZ", "isPlayingBGM": "Z", "stopBGMSound": "V",
    "loadEffectSound": "VI", "playEffectSound": "VI",
    "stopAllEffectSound": "V", "checkNetworkStatus": "I",
    "setSecurityKey": "VL",
}
methods = {}
for idx, nm, shorty, acc, off, kind in dexread.class_methods(CLS):
    methods[nm] = (shorty, acc)
for nm, shorty in DEX.items():
    check(f"dex: {nm}{shorty} estático",
          methods.get(nm, (None, None)), (shorty, 9))

print(f"u434: {N} checks")
if fails:
    for f in fails:
        print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
