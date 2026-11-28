#!/usr/bin/env python3
"""Extrae las tablas del subsistema BOSS/SKILL de libGameNDKLIB.so y genera
port/src/bossanim_tables.h.

Todo se resuelve del propio ELF (literal pools + slots .data.rel.ro
R_ARM_RELATIVE), sin inferencia:

  getBossDataValue             @Ghidra 0x6becc (ELF 0x5becc)
  getBossSkillReadyMotion..    @Ghidra 0x6c0bc (ELF 0x5c0bc)
  getBossSkillMotionAnimNumber @Ghidra 0x6c184 (ELF 0x5c184)
  getHeroSkillMotionAnimNumber @Ghidra 0x68d68 (ELF 0x58d68)
  useBossSkill                 @Ghidra 0x6cd00 (ELF 0x5cd00)
  setBossNextPattern           @Ghidra 0x6cb88 (ELF 0x5cb88)
  setBossDifficultiy           @Ghidra 0x6c078 (ELF 0x5c078)

Ojo: las direcciones de extracted/pdc/ (Ghidra) = ELF + 0x10000 (image base
por defecto de Ghidra para ET_DYN). Este script trabaja en direcciones ELF.

Uso: python3 tools/bossdump.py   (escribe port/src/bossanim_tables.h)
"""
import os
import struct
import sys

SO = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..",
                  "extracted/lib/armeabi/libGameNDKLIB.so")
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..",
                   "port/src/bossanim_tables.h")

data = open(SO, "rb").read()
e_phoff = struct.unpack_from("<I", data, 0x1C)[0]
e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
segs = []
for i in range(e_phnum):
    o = e_phoff + i * e_phentsize
    t, off, va, _, fsz, msz = struct.unpack_from("<6I", data, o)
    if t == 1:
        segs.append((off, va, fsz, msz))


def v2o(v):
    for off, va, fsz, msz in segs:
        if va <= v < va + fsz:
            return off + (v - va)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % v)


def rd(v, n):
    o = v2o(v)
    return data[o:o + n]


def word(v):
    return struct.unpack("<I", rd(v, 4))[0]


def sword(v):
    return struct.unpack("<i", rd(v, 4))[0]


def sbyte(v):
    return struct.unpack("<b", rd(v, 1))[0]


# ---- relocations R_ARM_RELATIVE (valor en reposo de cada slot) ------------
dyn_off = None
for i in range(e_phnum):
    o = e_phoff + i * e_phentsize
    t, off, va = struct.unpack_from("<3I", data, o)
    if t == 2:
        dyn_off = off
o = dyn_off
tags = {}
while True:
    tag, val = struct.unpack_from("<iI", data, o)
    if tag == 0:
        break
    tags.setdefault(tag, val)
    o += 8
rel, relsz = tags[17], tags[18]
relocated = {}
for i in range(relsz // 8):
    off, info = struct.unpack_from("<II", data, v2o(rel) + i * 8)
    if (info & 0xFF) == 23:  # R_ARM_RELATIVE
        relocated[off] = word(off)


def ptr(slot):
    if slot not in relocated:
        raise ValueError("slot 0x%x sin R_ARM_RELATIVE" % slot)
    return relocated[slot]


BOSSES = [0x6F, 0x70, 0x71, 0x72, 0x73, 0x74]
BOSS_ROW = 0x13     # 19 B por fase
BOSS_PHASES = 6     # fases 0-2 reales; se vuelca margen x2 por seguridad
HERO_ROWS = 0x3F
HERO_COLS = 0x23
BOSS_ANIM_N = 0x200  # bytes volcados de cada tabla de anim
BOSS_CNT_N = 8      # bytes volcados de cada tabla de counts
SKILLDESC_N = 0x79  # ids 0..0x78 (0x78 = caso especial spawnBossMonster)


def boss_tables_motion():
    """(animT, cntT, stride) por boss para getBossSkillMotionAnimNumber."""
    base = word(0x5C220) + 0x5C190
    return {boss: (ptr(base + sword(pa)), ptr(base + sword(pc)), stride)
            for boss, (pa, pc, stride) in {
                0x6F: (0x5C228, 0x5C22C, 10),
                0x70: (0x5C230, 0x5C234, 10),
                0x71: (0x5C238, 0x5C23C, 0),
                0x72: (0x5C240, 0x5C244, 10),
                0x73: (0x5C250, 0x5C254, 14),
                0x74: (0x5C248, 0x5C24C, 30),
            }.items()}


def boss_tables_ready():
    """(animT, cntT, stride) por boss para getBossSkillReadyMotionAnimNumber."""
    base = word(0x5C14C) + 0x5C0C8
    return {boss: (ptr(base + sword(pa)), ptr(base + sword(pc)), stride)
            for boss, (pa, pc, stride) in {
                0x6F: (0x5C154, 0x5C158, 20),
                0x70: (0x5C15C, 0x5C160, 20),
                0x71: (0x5C164, 0x5C168, 0),
                0x72: (0x5C16C, 0x5C170, 10),
                0x73: (0x5C17C, 0x5C180, 20),
                0x74: (0x5C174, 0x5C178, 20),
            }.items()}


def boss_data_tables():
    """Tabla por fase (19 B) de cada boss: getBossDataValue @0x5becc."""
    got = word(0x5BF1C) + 0x5BED4
    type_global = ptr(got + sword(0x5BF20))
    # el caso 0x73 usa el pool 0x5bf38 y el 0x74 el 0x5bf34
    # (dispatch __gnu_thumb1_case_uqi, jumptable en 0x5beea)
    out = {boss: ptr(got + sword(pool)) for boss, pool in {
        0x6F: 0x5BF24, 0x70: 0x5BF28, 0x71: 0x5BF2C,
        0x72: 0x5BF30, 0x74: 0x5BF34, 0x73: 0x5BF38}.items()}
    return type_global, out


def pattern_globals():
    """setBossNextPattern: g1 (movimiento), g2 (ataque) y el timer/duracion.
    g1 = *(0x5cc24)+0x5cb9e; g2 = *(0x5cc28)+0x5cbc6; dur = *(0x5cc2c)+0x5cc1e."""
    g1 = ptr(word(0x5CC24) + 0x5CB9E)
    g2 = ptr(word(0x5CC28) + 0x5CBC6)
    dur = ptr(word(0x5CC2C) + 0x5CC1E)
    return g1, g2, dur


TYPE_GLOBAL, BOSSDATA = boss_data_tables()
MOTION = boss_tables_motion()
READY = boss_tables_ready()
HERO = ptr(word(0x58D90) + 0x58D82)
SKILLDESC = ptr(word(0x5CD64) + 0x5CD48)
PAT1, PAT2, PATDUR = pattern_globals()


def s8(v):
    return v - 256 if v > 127 else v


def emit_c(f):
    f.write(
        "/* Generado por tools/bossdump.py — NO editar a mano.\n"
        "   Tablas .rodata de libGameNDKLIB.so (direcciones ELF).\n"
        "   Regenerar: python3 tools/bossdump.py\n"
        "   Nota: dirs Ghidra (extracted/pdc) = ELF + 0x10000.\n*/\n"
        "#ifndef BOSSANIM_TABLES_H\n#define BOSSANIM_TABLES_H\n\n"
        "#include <stdint.h>\n\n")

    f.write(
        "#define BOSS_ANIM_N %d\n#define BOSS_CNT_N %d\n\n"
        "typedef struct { const int8_t *anim; const int8_t *cnt; int stride; } "
        "boss_anim_tab_t;\n\n" % (BOSS_ANIM_N, BOSS_CNT_N))
    f.write(
        "/* Tabla de skills de heroe: getHeroSkillMotionAnimNumber @ELF 0x58d68.\n"
        "   base = *(int*)0x79bb8 = 0x%x; valor = t[unit[0x98]][skillIdx] (s8);\n"
        "   guardas: unit[0x98] < 0x3f && skillIdx < 0x23 (0x23 = 35 slots).\n"
        "   Resultado: numero de anim de skill (bloques 16-19 de setNameDefine);\n"
        "   -1 (0xff) = el skill no tiene animacion. */\n" % HERO)
    hb = rd(HERO, HERO_ROWS * HERO_COLS)
    f.write("static const int8_t hero_skill_anim[%d][%d] = {\n" % (HERO_ROWS, HERO_COLS))
    for r in range(HERO_ROWS):
        row = hb[r * HERO_COLS:(r + 1) * HERO_COLS]
        f.write("{" + ",".join("%d" % s8(v) for v in row) + "},\n")
    f.write("};\n\n")

    f.write(
        "/* Datos por fase de boss: getBossDataValue @ELF 0x5becc.\n"
        "   boss_data[boss-0x6f][fase*19 + idx]; fase = faseDeHP(unit)\n"
        "   (setBossDifficultiy @0x5c078: hp<=30%max -> 2, <=70%max -> 1, si no 0).\n"
        "   idx: 0 -> unit[0x83] (setBossNextPattern); 1 -> unit[0x83] (useBossSkill);\n"
        "   2 -> duracion global; 3/4 -> timers (llegada/tinte); 5/6 -> flag patron\n"
        "   aleatorio; 7,10,13,16 -> skill-set por patron 0-3; 8,11,14,17 -> ready-set;\n"
        "   9,12,15,18 -> motion-set. */\n"
        "#define BOSS_ID_BASE 0x6f\n"
        "#define BOSS_PHASE_ROW 19\n"
        "#define BOSS_N_PATTERN 4\n")
    f.write("static const int8_t boss_data[6][%d * BOSS_PHASE_ROW] = {\n" % BOSS_PHASES)
    for boss in BOSSES:
        a = BOSSDATA[boss]
        f.write("/* boss 0x%02x @ELF 0x%x */\n{" % (boss, a))
        f.write(",".join("%d" % sbyte(a + i) for i in range(BOSS_PHASES * BOSS_ROW)))
        f.write("},\n")
    f.write("};\n\n")

    for tag, tables, fn in (("motion", MOTION, 0x5C184), ("ready", READY, 0x5C0BC)):
        f.write("/* Numeros de animacion de skill (%s) por boss id:\n" % tag)
        for boss in BOSSES:
            a, c, s = tables[boss]
            f.write("   0x%02x: anim@0x%x cnt@0x%x stride %s\n"
                    % (boss, a, c, "4*patron" if s == 0 else str(s)))
        f.write(
            "   getBossSkill%sMotionAnimNumber @ELF 0x%x:\n"
            "   row = boss_data[boss][fase*19 + %d]; cnt = cntT[row];\n"
            "   q,r = divmod(frame, cnt); anim = animT[%s*q + r].\n*/\n"
            % ("Boss" if tag == "motion" else "Ready", fn,
               9 if tag == "motion" else 8,
               "stride" if True else ""))
        for boss in BOSSES:
            a, c, s = tables[boss]
            f.write("static const int8_t boss_%s_anim_%02x[%d] = {" % (tag, boss, BOSS_ANIM_N))
            f.write(",".join("%d" % sbyte(a + i) for i in range(BOSS_ANIM_N)))
            f.write("};\n")
            f.write("static const int8_t boss_%s_cnt_%02x[%d] = {" % (tag, boss, BOSS_CNT_N))
            f.write(",".join("%d" % sbyte(c + i) for i in range(BOSS_CNT_N)))
            f.write("};\n")
        f.write("static const boss_anim_tab_t boss_%s_tab[6] = {\n" % tag)
        for boss in BOSSES:
            a, c, s = tables[boss]
            f.write("{boss_%s_anim_%02x, boss_%s_cnt_%02x, %d},\n"
                    % (tag, boss, tag, boss, 4 if s == 0 else s))
        f.write("};\n\n")

    f.write(
        "/* useBossSkill @ELF 0x5cd00: tabla de anim-sets (18 B por entrada),\n"
        "   campo 0 = duracion (i16, frames); ids 0..0x78; 0x78 = caso especial\n"
        "   spawnBossMonster (duracion fija 10). base = *(int*)0x79bf8 = 0x%x. */\n"
        % SKILLDESC)
    f.write("typedef struct { int16_t dur; uint8_t raw[16]; } skill_desc_t;\n")
    f.write("static const skill_desc_t skill_desc[%d] = {\n" % SKILLDESC_N)
    for i in range(SKILLDESC_N):
        b = rd(SKILLDESC + i * 0x12, 0x12)
        dur, = struct.unpack("<h", b[0:2])
        f.write("{%d,{%s}},\n" % (dur, ",".join("0x%02x" % x for x in b[2:])))
    f.write("};\n\n")
    f.write("#endif\n")


def main():
    print("hero table @0x%x" % HERO, file=sys.stderr)
    print("bossType global @0x%x" % TYPE_GLOBAL, file=sys.stderr)
    print("skillDesc @0x%x" % SKILLDESC, file=sys.stderr)
    print("pattern globals: g1=0x%x g2=0x%x dur=0x%x" % (PAT1, PAT2, PATDUR), file=sys.stderr)
    for boss in BOSSES:
        a = BOSSDATA[boss]
        print("boss 0x%02x data@0x%x: %s" % (boss, a, [sbyte(a + i) for i in range(BOSS_ROW)]),
              file=sys.stderr)
        ma, mc, ms = MOTION[boss]
        ra, rc, rs = READY[boss]
        print("   motion anim@0x%x cnt@0x%x stride %s | ready anim@0x%x cnt@0x%x stride %s"
              % (ma, mc, ms, ra, rc, rs), file=sys.stderr)
        print("   motion cnt[0..2]=%s ready cnt[0..2]=%s"
              % ([sbyte(mc + i) for i in range(3)], [sbyte(rc + i) for i in range(3)]),
              file=sys.stderr)
    with open(OUT, "w") as f:
        emit_c(f)
    print("escrito %s" % OUT, file=sys.stderr)


if __name__ == "__main__":
    main()
