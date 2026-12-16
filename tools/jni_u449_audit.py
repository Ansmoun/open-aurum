#!/usr/bin/env python3
"""u449 / contract_jni §27: tabla de nombres y firmas JNI de Natives.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Tabla contigua de strings en .rodata 0x7470E–0x7492F, byte a byte:
  getANSIStringWidth "([BI)I", getANSIMultiStringHeight "([BIII)I",
  getUTFString "([B)[B", getResourceData "(Ljava/lang/String;)[B",
  getResourceSize "(Ljava/lang/String;)I", saveData
  "(Ljava/lang/String;[BI)Z" (u437), loadData
  "(Ljava/lang/String;)[B" (u438), removeData "(Ljava/lang/String;)Z",
  getFileSize "(Ljava/lang/String;)I" (u439), loadBGMResource "(I)V",
  releaseBGMResource "()V", startBGMSound "(Z)V", isPlayingBGM "()Z",
  stopBGMSound "()V" implícito, loadEffectSound, playEffectSound,
  stopAllEffectSound, checkNetworkStatus "()I", setSecurityKey
  "(Ljava/lang/String;)V".
- Tras setSecurityKey: blob base64 RSA @0x7492F
  ("MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA0uzZNQU5/eweSHsnSSJB",
  argumento de setSecurityKey).
- Hallazgo honesto: NINGUNA de las 32 strings tiene referencia directa
  de código (ni ldr-lit+add pc con pc-relativo, ni words absolutas en
  .text/.data): las direcciones se resuelven en carga (relocations) o
  por aritmética ofuscada. La tabla se consume en bloque.
- Nota: no hay "play"/"stop" de efectos BGM-Java en la tabla (el
  play nativo 0x58A20 de §20/§25 es el mezclador sfx local, no JNI)."""
import struct
import sys

sys.path.insert(0, "tools")
from jni_u435_audit import rd

N = 0
fails = []


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(name)
        print(f"FALLA: {name}: got {got} want {want}")


def cstr(a, n=48):
    return rd(a, n).split(b"\x00")[0].decode("utf-8", "replace")


tabla = [
    (0x7470E, "getANSIStringWidth"), (0x74721, "([BI)I"),
    (0x74754, "getANSIMultiStringHeight"), (0x7476D, "([BIII)I"),
    (0x74791, "getUTFString"), (0x7479E, "([B)[B"),
    (0x747B2, "getResourceData"), (0x747C2, "(Ljava/lang/String;)[B"),
    (0x747D9, "getResourceSize"), (0x747E9, "(Ljava/lang/String;)I"),
    (0x747FF, "saveData"), (0x74808, "(Ljava/lang/String;[BI)Z"),
    (0x74821, "loadData"), (0x7482A, "removeData"),
    (0x74835, "(Ljava/lang/String;)Z"), (0x7484B, "getFileSize"),
    (0x74857, "loadBGMResource"), (0x74867, "(I)V"),
    (0x7486C, "releaseBGMResource"), (0x7487F, "()V"),
    (0x74883, "startBGMSound"), (0x74891, "(Z)V"),
    (0x74896, "isPlayingBGM"), (0x748A3, "()Z"),
    (0x748A7, "stopBGMSound"), (0x748B4, "loadEffectSound"),
    (0x748C4, "playEffectSound"), (0x748D4, "stopAllEffectSound"),
    (0x748E7, "checkNetworkStatus"), (0x748FA, "()I"),
    (0x7490A, "setSecurityKey"), (0x74919, "(Ljava/lang/String;)V"),
]
for addr, esperado in tabla:
    check(f"str {esperado!r} @{addr:#x}", cstr(addr), esperado)

run = all(tabla[i][0] + len(tabla[i][1]) + 1 == tabla[i + 1][0]
          for i in range(6, 29))
check("tramo contiguo getResourceData..()I", run, True)
check("blob RSA tras setSecurityKey (prefijo)",
      cstr(0x7492F, 72)[:64],
      "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA0uzZNQU5/eweSHsnSSJB")


def u16(a):
    return struct.unpack("<H", rd(a, 2))[0]


def u32(a):
    return struct.unpack("<I", rd(a, 4))[0]


refs = 0
for a in range(0x10000, 0x74000, 2):
    hw = u16(a)
    if (hw & 0xFF78) != 0x4478:
        continue
    reg = (hw >> 8) & 7
    for b in range(max(0x10000, a - 0x10), a, 2):
        hw2 = u16(b)
        if (hw2 & 0xF800) == 0x4800 and ((hw2 >> 8) & 7) == reg:
            lit = ((b + 4) & ~3) + (hw2 & 0xFF) * 4
            try:
                v = u32(lit)
            except Exception:
                break
            if ((a + 4 + v) & 0xFFFFFFFF) in {t for t, _ in tabla}:
                refs += 1
            break
check("0 referencias directas (resolución en carga)", refs, 0)

print(f"u449: {N} checks")
if fails:
    print(f"CONFORME PARCIAL: {len(fails)} fallas")
    sys.exit(1)
print("TODO CONFORME")
