#!/usr/bin/env python3
"""u506 / contract_jni §59: censo de strings JNI en el binario.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- 31 nombres de funciones helper "JNI_*" consecutivos en 0xa2a2-0xa5a6
  (tabla de tags del motor: CreateImage, SaveData/LoadData/RemoveData/
  GetDataSize, BGM, EffectSound, Vibrator, GetPhoneNumber, ...).
- 13 strings de log "JNI-NOVM" en 0x74351-0x74bb7 (incluida
  getLocalizedString() - JNI-NOVM:%s @0x74bb7, verificada en u483).
  Total de strings que empiezan por "JNI_": 41 = 31 helpers del bloque
  0xa2a2-0xa5a6 + 10 logs de imagen 0x74351-0x74728.
- 1 string "libjnigraphics.so" @0x14879 (dependencia para Bitmap)."""
import re
import sys

fails = []
N = 0


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


data = open("extracted/lib/armeabi/libGameNDKLIB.so", "rb").read()
strings = [(m.start(), m.group().decode()) for m in
           re.finditer(rb"[\x20-\x7e]{8,}", data)]

jnifn = [(a, s) for a, s in strings
         if s.startswith("JNI_") and a < 0xA600]
check("31 helpers JNI_* en el bloque", len(jnifn), 31)
check("41 strings que empiezan por JNI_ (31 + 10 logs)",
      len([1 for a, s in strings if s.startswith("JNI_")]), 41)
check("primer helper JNI_CreateImage @0xa2a2", jnifn[0], (0xA2A2,
      "JNI_CreateImage"))
check("bloque consecutivo 0xa2a2-0xa5a6",
      jnifn[0][0] == 0xA2A2 and jnifn[-1] == (0xA59E,
      "JNI_CreateBitmapImage"), True)
esperados = {"JNI_SaveData", "JNI_LoadData", "JNI_RemoveData",
             "JNI_GetDataSize", "JNI_StartBGMSound", "JNI_StopBGMSound",
             "JNI_StartVibrator", "JNI_StopVibrator", "JNI_GetResourceData",
             "JNI_CreateANSITextImage"}
check("helpers clave presentes", sorted(set(n for _, n in jnifn)
                                        & esperados), sorted(esperados))

novm = [(a, s) for a, s in strings if "JNI-NOVM" in s]
check("13 logs JNI-NOVM", len(novm), 13)
check("getLocalizedString log @0x74bb7", (0x74BB7,
      "getLocalizedString() - JNI-NOVM:%s") in novm, True)

gfx = [(a, s) for a, s in strings if s == "libjnigraphics.so"]
check("libjnigraphics.so @0x14879", gfx, [(0x14879, "libjnigraphics.so")])

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u506: {N} checks")
print("TODO CONFORME")
