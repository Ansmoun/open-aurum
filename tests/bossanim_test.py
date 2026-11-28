#!/usr/bin/env python3
"""Golden test del subsistema BOSS/SKILL (resolucion de animaciones).

Referencia independiente en Python que re-deriva TODAS las tablas del ELF
(literal pools + slots .data.rel.ro R_ARM_RELATIVE) y replica:

  getBossDataValue              @ELF 0x5becc
  getBossSkillReadyMotionAnim.. @ELF 0x5c0bc
  getBossSkillMotionAnimNumber  @ELF 0x5c184
  getHeroSkillMotionAnimNumber  @ELF 0x58d68
  useBossSkill (duraciones)     @ELF 0x5cd00

contra el port C (modos CLI `bossanim` y `heroskill`).

Nota de direcciones: el pseudocodigo de extracted/pdc (Ghidra) usa base
0x10000; aqui trabajamos en direcciones ELF (Ghidra - 0x10000).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")

data = open(SO, "rb").read()
_phoff = struct.unpack_from("<I", data, 0x1C)[0]
_phentsize, _phnum = struct.unpack_from("<HH", data, 0x2A)
_segs = []
for _i in range(_phnum):
    _o = _phoff + _i * _phentsize
    _t, _off, _va, _, _fsz, _msz = struct.unpack_from("<6I", data, _o)
    if _t == 1:
        _segs.append((_off, _va, _fsz, _msz))


def _v2o(v):
    for off, va, fsz, msz in _segs:
        if va <= v < va + fsz:
            return off + (v - va)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % v)


def rd(v, n):
    o = _v2o(v)
    return data[o:o + n]


def word(v):
    return struct.unpack("<I", rd(v, 4))[0]


def sword(v):
    return struct.unpack("<i", rd(v, 4))[0]


def sbyte(v):
    return struct.unpack("<b", rd(v, 1))[0]


# .dynamic -> .rel.dyn (R_ARM_RELATIVE: valor en reposo del slot)
_dyn = None
for _i in range(_phnum):
    _o = _phoff + _i * _phentsize
    _t, _off, _va = struct.unpack_from("<3I", data, _o)
    if _t == 2:
        _dyn = _off
_o = _dyn
_tags = {}
while True:
    _tag, _val = struct.unpack_from("<iI", data, _o)
    if _tag == 0:
        break
    _tags.setdefault(_tag, _val)
    _o += 8
_rel, _relsz = _tags[17], _tags[18]
_REL = {}
for _i in range(_relsz // 8):
    _off, _info = struct.unpack_from("<II", data, _v2o(_rel) + _i * 8)
    if (_info & 0xFF) == 23:
        _REL[_off] = word(_off)


def ptr(slot):
    return _REL[slot]


BOSSES = [0x6F, 0x70, 0x71, 0x72, 0x73, 0x74]


def ref_tables():
    hero = ptr(word(0x58D90) + 0x58D82)
    got_bv = word(0x5BF1C) + 0x5BED4
    bossdata = {b: ptr(got_bv + sword(p)) for b, p in {
        0x6F: 0x5BF24, 0x70: 0x5BF28, 0x71: 0x5BF2C,
        0x72: 0x5BF30, 0x74: 0x5BF34, 0x73: 0x5BF38}.items()}
    base_m = word(0x5C220) + 0x5C190
    motion = {b: (ptr(base_m + sword(pa)), ptr(base_m + sword(pc)), s)
              for b, (pa, pc, s) in {
                  0x6F: (0x5C228, 0x5C22C, 10), 0x70: (0x5C230, 0x5C234, 10),
                  0x71: (0x5C238, 0x5C23C, 0), 0x72: (0x5C240, 0x5C244, 10),
                  0x73: (0x5C250, 0x5C254, 14), 0x74: (0x5C248, 0x5C24C, 30)}.items()}
    base_r = word(0x5C14C) + 0x5C0C8
    ready = {b: (ptr(base_r + sword(pa)), ptr(base_r + sword(pc)), s)
             for b, (pa, pc, s) in {
                 0x6F: (0x5C154, 0x5C158, 20), 0x70: (0x5C15C, 0x5C160, 20),
                 0x71: (0x5C164, 0x5C168, 0), 0x72: (0x5C16C, 0x5C170, 10),
                 0x73: (0x5C17C, 0x5C180, 20), 0x74: (0x5C174, 0x5C178, 20)}.items()}
    sd = ptr(word(0x5CD64) + 0x5CD48)
    return hero, bossdata, motion, ready, sd


HERO_BASE, BOSSDATA, MOTION, READY, SKILLDESC = ref_tables()


def ref_boss_data(boss, phase, idx):
    if idx < 0 or boss not in BOSSES:
        return -1
    return sbyte(BOSSDATA[boss] + phase * 19 + idx)


def ref_anim(tables, boss, phase, atk_pat, frame):
    if boss not in BOSSES or frame < 0:
        return -1
    animT, cntT, stride = tables[boss]
    row = sbyte(BOSSDATA[boss] + phase * 19 + atk_pat * 3 + 9)
    cnt = sbyte(cntT + row)
    if cnt <= 0:
        return -1
    q, r = divmod(frame, cnt)
    # original: animT[stride*q + r]; boss 0x71 usa stride 4*q (iVar1 << 2)
    # pero el indice NO vuelve a multiplicar por q (es 4*q + r, no 4*q*q + r)
    idx = (4 * q if stride == 0 else stride * q) + r
    if idx >= 0x200:
        # fuera del volcado: estado inalcanzable en el juego real (frame > dur).
        # El port C tambien devuelve -1 aqui (convencion compartida).
        return -1
    v = sbyte(animT + idx)
    return v if v >= 0 else -1


def ref_hero(u98, skill):
    if u98 >= 0x3F or skill >= 0x23:
        return -1
    return sbyte(HERO_BASE + u98 * 0x23 + skill)


def ref_dur(skill_set):
    if skill_set == 0x78:
        return 10
    if skill_set < 0:
        return -1
    return struct.unpack("<h", rd(SKILLDESC + skill_set * 0x12, 2))[0]


def c_bossanim(boss, phase, pat, frames):
    r = subprocess.run([BIN, ASSETS, "bossanim", hex(boss), str(phase),
                        str(pat), str(frames)], capture_output=True, timeout=30)
    assert r.returncode == 0, r.stderr.decode()
    lines = r.stdout.decode().strip().splitlines()
    data_vals = [int(x) for x in lines[0].split()[1:]]
    seq = []
    for ln in lines[1:]:
        if not ln or ln.startswith("dur "):
            break
        f, mo, re_ = (int(x) for x in ln.split())
        seq.append((f, mo, re_))
    durline = [l for l in lines if l.startswith("dur ")][0]
    return data_vals, seq, durline


def c_heroskill(u98, n):
    r = subprocess.run([BIN, ASSETS, "heroskill", str(u98), str(n)],
                       capture_output=True, timeout=30)
    assert r.returncode == 0, r.stderr.decode()
    out = {}
    for ln in r.stdout.decode().strip().splitlines():
        s, v = (int(x) for x in ln.split())
        out[s] = v
    return out


def main():
    ok = fail = 0

    def check(name, cond):
        nonlocal ok, fail
        if cond:
            ok += 1
        else:
            fail += 1
            print("FALLA: %s" % name)

    FRAMES = 160
    for boss in BOSSES:
        for phase in (0, 1, 2):
            data_vals, seq, _ = c_bossanim(boss, phase, 0, FRAMES)
            for idx in range(19):
                check("boss 0x%02x fase %d data[%d]" % (boss, phase, idx),
                      data_vals[idx] == ref_boss_data(boss, phase, idx))
            for pat in (0, 1, 2, 3):
                if pat:
                    _, seq, _ = c_bossanim(boss, phase, pat, FRAMES)
                for f, mo, re_ in seq:
                    check("boss 0x%02x fase %d pat %d frame %d motion"
                          % (boss, phase, pat, f),
                          mo == ref_anim(MOTION, boss, phase, pat, f))
                    check("boss 0x%02x fase %d pat %d frame %d ready"
                          % (boss, phase, pat, f),
                          re_ == ref_anim(READY, boss, phase, pat, f))
            _, _, durline = c_bossanim(boss, phase, 0, 1)
            durs = [int(x.split("=")[1]) for x in durline.split()[1:]]
            exp = [ref_dur(ref_boss_data(boss, phase, i)) for i in (7, 10, 13, 16, 8, 11)]
            check("boss 0x%02x fase %d duraciones %s vs %s"
                  % (boss, phase, durs, exp), durs == exp)

    for u98 in range(0x40):
        got = c_heroskill(u98, 0x23)
        for s in range(0x23):
            check("hero %d skill %d" % (u98, s), got[s] == ref_hero(u98, s))

    print("bossanim_test: %d ok, %d fallas" % (ok, fail))
    return 1 if fail else 0


if __name__ == "__main__":
    sys.exit(main())
