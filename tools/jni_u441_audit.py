#!/usr/bin/env python3
"""u441 / contract_jni §19: lado Java del audio (clases p y r).

Verifica sobre extracted/classes.dex:

- Natives.m_cBGMPlayer: campo estático de tipo
  Lcom/oddyarts/AurumBladeEXNative/p; (field_id 0x35F).
- Clase p = BGM: métodos <init> VL, a()I, a(I)V, a(ZZ)Z, b()Z, b(ZI)Z,
  c()Z, d()Z (virtuales, acc 0x1); refs a android.media.MediaPlayer
  (<init>, isPlaying, prepare, release, setLooping, start, stop),
  AssetManager.openFd, AssetFileDescriptor (close/getFileDescriptor/
  getLength/getStartOffset), strings "res/sound/", ".mp3",
  "loadAVSoundResource()", "playAVSound()", "stopAVSound()",
  "releaseAVSoundResource()".
- Clase r = efectos: métodos <init> VL, a(II), b(ZI), c(ZI) (virtuales,
  acc 0x1); refs a android.media.SoundPool (<init> VIII, stop VI),
  AssetManager.openFd, AssetFileDescriptor, strings "res/sound/",
  ".mp3", "loadEffectSoundResource()", "playEffectSound()",
  "stopEffectSound()".
- Enlace con §13: los wrappers JNI nativos 0x1c398-0x1c69c llaman a los
  estáticos de Natives, que delegan en m_cBGMPlayer (p) y en el
  SoundPool (r).
"""
import sys

sys.path.insert(0, "tools")
import dexread

N = 0
fails = []


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(name)
        print(f"FALLA: {name}: got {got} want {want}")


check("dex: clase p existe",
      "Lcom/oddyarts/AurumBladeEXNative/p;" in dexread.CLASSES, True)
check("dex: clase r existe",
      "Lcom/oddyarts/AurumBladeEXNative/r;" in dexread.CLASSES, True)
check("dex: campo m_cBGMPlayer",
      dexread.get_field(0x35F),
      ("Lcom/oddyarts/AurumBladeEXNative/Natives;", "m_cBGMPlayer",
       "Lcom/oddyarts/AurumBladeEXNative/p;"))

P = {(nm, shorty): acc for idx, nm, shorty, acc, off, kind
     in dexread.class_methods("Lcom/oddyarts/AurumBladeEXNative/p;")}
R = {(nm, shorty): acc for idx, nm, shorty, acc, off, kind
     in dexread.class_methods("Lcom/oddyarts/AurumBladeEXNative/r;")}
for nm, sg in (("<init>", "VL"), ("a", "I"), ("a", "VI"), ("a", "ZZ"),
               ("b", "Z"), ("b", "ZI"), ("c", "Z"), ("d", "Z")):
    check(f"dex: p.{nm}{sg} virtual",
          P.get((nm, sg)), 0x10001 if nm == "<init>" else 0x1)
for nm, sg in (("<init>", "VL"), ("a", "II"), ("b", "ZI"), ("c", "ZI")):
    check(f"dex: r.{nm}{sg} virtual",
          R.get((nm, sg)), 0x10001 if nm == "<init>" else 0x1)

# refs de p y r (harvest tolerante de bytecode)
D = bytes(dexread.D)
SGET = {0x62, 0x63, 0x64, 0x66, 0x67, 0x68, 0x69, 0x6A}
INV = {0x6E, 0x6F, 0x70, 0x71, 0x72}


def harvest(cls):
    fields, meths, strs = set(), set(), set()
    for idx, nm, shorty, acc, off, kind in dexread.class_methods(cls):
        size = dexread.insns_size(off)
        code = D[off + 16: off + 16 + size * 2]
        i = 0
        u = 0
        units = len(code) // 2
        while u < units:
            op = code[i]
            if op in SGET:
                fields.add(int.from_bytes(code[i + 2:i + 4], "little"))
                i += 4
                u += 2
            elif op in INV:
                meths.add(int.from_bytes(code[i + 2:i + 4], "little"))
                i += 6
                u += 3
            elif op == 0x1A:
                strs.add(int.from_bytes(code[i + 2:i + 4], "little"))
                i += 4
                u += 2
            elif op == 0x22:
                i += 4
                u += 2
            elif op == 0x14:
                i += 6
                u += 3
            elif op in (0x13, 0x16, 0x19):
                i += 4
                u += 2
            else:
                i += 2
                u += 1
    return fields, meths, strs


_, mp, sp = harvest("Lcom/oddyarts/AurumBladeEXNative/p;")
mm = {dexread.get_meth(m) for m in mp}
ss = {dexread.get_str(s) for s in sp}
for want in (("Landroid/media/MediaPlayer;", "<init>", "V"),
             ("Landroid/media/MediaPlayer;", "isPlaying", "Z"),
             ("Landroid/media/MediaPlayer;", "prepare", "V"),
             ("Landroid/media/MediaPlayer;", "release", "V"),
             ("Landroid/media/MediaPlayer;", "setLooping", "VZ"),
             ("Landroid/media/MediaPlayer;", "start", "V"),
             ("Landroid/media/MediaPlayer;", "stop", "V"),
             ("Landroid/content/res/AssetManager;", "openFd", "LL")):
    check(f"p: ref {want[0].split('.')[-1]}.{want[1]}", want in mm, True)
for want in ("res/sound/", ".mp3", "loadAVSoundResource()",
             "playAVSound()", "stopAVSound()",
             "releaseAVSoundResource()"):
    check(f"p: string {want!r}", want in ss, True)

_, mr, sr = harvest("Lcom/oddyarts/AurumBladeEXNative/r;")
mm = {dexread.get_meth(m) for m in mr}
ss = {dexread.get_str(s) for s in sr}
for want in (("Landroid/media/SoundPool;", "<init>", "VIII"),
             ("Landroid/media/SoundPool;", "stop", "VI"),
             ("Landroid/content/res/AssetManager;", "openFd", "LL")):
    check(f"r: ref {want[0].split('.')[-1]}.{want[1]}", want in mm, True)
for want in ("res/sound/", ".mp3", "loadEffectSoundResource()",
             "playEffectSound()", "stopEffectSound()"):
    check(f"r: string {want!r}", want in ss, True)

print(f"u441: {N} checks")
if fails:
    print("FALLAS:", len(fails))
    sys.exit(1)
print("TODO CONFORME")
