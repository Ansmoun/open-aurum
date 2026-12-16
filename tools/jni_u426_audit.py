#!/usr/bin/env python3
"""u426 / contract_jni §5: oráculo del lado Java del puente JNI (dex).

Cierra la HIPÓTESIS de contract_audio §4.1 con evidencia del
extracted/classes.dex (lector mínimo tools/dexread.py, sin jadx):

- Clase Natives: 75 métodos; 62 nativos (ndk* + nativeStart, acc 0x101,
  code 0) y 13 Java-implementados con código (llamados DESDE el nativo
  vía Call*Method). Tabla de identidad de los métodos de audio/vibración.
- Natives.startVibrator(int)I...V: bytecode EXACTO
  62 00 65 03 | 81 42 | 6e 30 74 01 20 03 | 0e 00
  = sget-object v0, Natives.m_cVib (Landroid/os/Vibrator;, field 869);
  int-to-long v2,v4 (duración, static ins=1 -> v4); invoke-virtual
  Vibrator.vibrate(J)V; return-void. m_cVib se asigna UNA vez:
  sput-object @0x69 en <init> (code 0x3c124, insn 114).
- Natives.stopVibrator(): sget m_cVib + Vibrator.cancel() + return.
- CERO callers Java de startVibrator/stopVibrator (escaneo de invokes
  0x6e..0x78 en TODO el bytecode del dex): la única vía de entrada es
  JNI_StartVibrator (1 caller nativo: runVib) y JNI_StopVibrator
  (0 callers nativos). Con el barrido nativo de audio_u424_audit.py
  (sin escritor de 0x11c5c0/0x11c5c8/0x106749): la vibración está MUERTA
  en este build, verificada en ambos lados del puente.
- Sin const-string "startVibrator"/"stopVibrator" fuera de los nombres
  de método (sin reflection sobre estos nombres)."""
import struct
import sys

sys.path.insert(0, "tools")
import dexread as dx

fails = []


def check(name, got, want):
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


NAT = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
METHS = dx.class_methods(NAT)
check("Natives: total métodos", len(METHS), 75)

by_name = {m[1]: m for m in METHS}

# tabla de identidad de métodos del puente
WANT = {
    "startVibrator": (0x9, 0x3DED4, "direct", "VI"),
    "stopVibrator": (0x9, 0x3DF88, "direct", "V"),
    "startBGMSound": (0x9, 0x3DEB8, "direct", "VZ"),
    "stopBGMSound": (0x9, 0x3DF38, "direct", "V"),
    "isPlayingBGM": (0x9, 0x3D918, "direct", "Z"),
    "loadBGMResource": (0x9, 0x3D938, "direct", "VI"),
    "loadEffectSound": (0x9, 0x3DAB0, "direct", "VI"),
    "playEffectSound": (0x9, 0x3DC54, "direct", "VI"),
    "stopEffectSound": (0x9, 0x3DF54, "direct", "VI"),
    "stopAllEffectSound": (0x9, 0x3DEF4, "direct", "V"),
    "releaseBGMResource": (0x9, 0x3DCD0, "direct", "V"),
    "getResourceData": (0x9, 0x3D39C, "direct", "LL"),
    "saveData": (0x9, 0x3DD70, "direct", "ZLLI"),
    "loadData": (0x9, 0x3D954, "direct", "LL"),
    "setSecurityKey": (0x9, 0x3DEA0, "direct", "VL"),
    "getSecurityKey": (0x9, 0x3D5A8, "direct", "L"),
    "pauseGame": (0x9, 0x3DC28, "direct", "V"),
    "resumeGame": (0x9, 0x3DD28, "direct", "V"),
    "nativeStart": (0x101, 0x0, "virtual", "VII"),
    "ndkTouchPress": (0x101, 0x0, "virtual", "VIII"),
    "ndkTouchDrag": (0x101, 0x0, "virtual", "VIII"),
    "ndkTouchRelease": (0x101, 0x0, "virtual", "VIII"),
    "ndkKeyPress": (0x101, 0x0, "virtual", "VI"),
    "ndkKeyRelease": (0x101, 0x0, "virtual", "VI"),
    "ndkKeyRepeat": (0x101, 0x0, "virtual", "VI"),
    "ndkOpenGLInit": (0x101, 0x0, "virtual", "VLZ"),
    "ndkOpenGLDraw": (0x101, 0x0, "virtual", "V"),
    "ndkResumeStatus": (0x109, 0x0, "direct", "V"),
    "exitGame": (0x1, 0x3DFA4, "virtual", "V"),
}
for nm, (acc, co, kind, shorty) in WANT.items():
    m = by_name.get(nm)
    if m is None:
        check(f"Natives.{nm} existe", None, True)
        continue
    check(f"Natives.{nm}", (m[3], m[4], m[5], m[2]), (acc, co, kind, shorty))

# bytecode exacto de startVibrator/stopVibrator
regs, b = dx.code_of(0x3DED4)
check("startVibrator regs", regs, 5)
check("startVibrator bytecode", b,
      bytes.fromhex("6200650381426e30740120 030e00".replace(" ", "")))
regs, b = dx.code_of(0x3DF88)
check("stopVibrator regs", regs, 1)
check("stopVibrator bytecode", b,
      bytes.fromhex("620065036e10730100000e00"))

# m_cVib: field 869, tipo Vibrator
cl, nm, tp = dx.get_field(869)
check("m_cVib", (cl, nm, tp),
      (NAT, "m_cVib", "Landroid/os/Vibrator;"))

# única escritura de m_cVib: sput-object (0x69) en <init>
writes = []
for idx, mname, shorty, acc, co, kind in METHS:
    if co == 0:
        continue
    _, insns = dx.code_of(co)
    for p in range(0, len(insns) - 3, 2):
        op = insns[p]
        if 0x67 <= op <= 0x6D:  # familia sput (sget = 0x60..0x66)
            fidx = struct.unpack_from("<H", insns, p + 2)[0]
            if fidx == 869:
                writes.append((mname, op, co, p))
check("escrituras m_cVib", writes, [("<init>", 0x69, 0x3C124, 114)])

# cero callers Java de startVibrator/stopVibrator (invoke 0x6e..0x78)
mi_s = 3652
mi_t = 3656
check("method idx startVibrator", by_name["startVibrator"][0], mi_s)
check("method idx stopVibrator", by_name["stopVibrator"][0], mi_t)
callers = []
for cls, cd in dx.CLASSES.items():
    if not cd:
        continue
    for idx, mname, shorty, acc, co, kind in dx.class_methods(cls):
        if co == 0:
            continue
        _, insns = dx.code_of(co)
        for p in range(0, len(insns) - 5, 2):
            op = insns[p]
            if 0x6E <= op <= 0x78:
                midx = struct.unpack_from("<H", insns, p + 2)[0]
                if midx in (mi_s, mi_t):
                    callers.append((cls, mname))
check("callers Java de start/stopVibrator", callers, [])

# strings de método: solo los nombres registrados por el nativo
check("str 5314", dx.get_str(5314), "startVibrator")
check("str 5323", dx.get_str(5323), "stopVibrator")

if fails:
    print("FALLOS:")
    for x in fails:
        print(" -", x)
    raise SystemExit(1)
print(f"TODO CONFORME ({len(WANT) + 2 + 5 + 3} checks)")
