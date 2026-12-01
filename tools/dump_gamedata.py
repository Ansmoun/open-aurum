#!/usr/bin/env python3
"""Extrae TODAS las tablas de datos exportadas (simbolos *DATA*/*NAME* y
afines de .dynsym) del ELF a port/src/gamedata.h, con direccion y tamano
de cada una. Los records (strides) se documentan aparte conforme se
portean los accesores (getItemSellPrice, checkEquipItem, ...).

Uso: python3 tools/dump_gamedata.py   (desde la raiz del repo)
"""
import os
import struct

HERE = os.path.dirname(os.path.abspath(__file__))
SO = os.path.join(HERE, '..', 'extracted', 'lib', 'armeabi', 'libGameNDKLIB.so')
OUT = os.path.join(HERE, '..', 'port', 'src', 'gamedata.h')

INTERESTING = (
    "CLASS_BASE_STAT_DATA", "CLASS_LEVEL_UP_STAT_DATA", "CLASS_BASE_ITEM_DATA",
    "CHAR_DATA", "CHAR_NAME", "BLADE_DATA", "BLADE_NAME", "BLADE_SKILL_NAME",
    "BLADE_SKILL_EXP", "BLADE_SUMMON_DATA", "BLADE_DUNGEON_DATA",
    "BLADE_EXP_NAME", "ACTIVE_SKILL_DETAIL_DATA", "ACTIVE_SKILL_TREE_DATA",
    "BASIC_COMBO_DATA", "COMBO_ATTACK_DATA", "COMBO_MOVE_DATA",
    "COMBO_COUNT_DATA", "COMBO_TOTAL_COUNT_DATA", "COMBO_EFFECT_DATA",
    "GATLING_COMBO_HIT_DATA", "HEAVY_DUAL_WEAPON_COMBO_HIT_DATA",
    "LAUNCHER_COMBO_HIT_DATA", "REVOLVER_COMBO_HIT_DATA",
    "SHOTGUN_COMBO_HIT_DATA", "MAX_BASIC_COMBO_DATA",
    "DUAL_WEAPON_PENALTY_DATA", "ITEM_DATA", "ITEM_PRICE_DATA",
    "KAPRA_SERVICE_DATA",
    "PACKAGE_ITEM_DATA", "SET_ITEM_DATA", "SET_BONUS_DATA",
    "PASSIVE_SKILL_DETAIL_DATA", "currentWeaponType", "EQUIP_RECIPE_DATA",
    "EQUIP_RECIPE_NAME", "EQUIP_NAME_100_BLADE", "EQUIP_NAME_100_NORMAL",
    "EQUIP_NAME_100_POWER", "EQUIP_NAME_100_SUB",
    "EQUIP_ITEM_DROPRATE_FOR_BLADE_DUNGEON",
    "EQUIP_ITEM_DROPRATE_FOR_EXP_DUNGEON", "EQUIP_ITEM_DROPRATE_FOR_NORMAL",
    "EQUIP_ITEM_DROPRATE_FOR_POWER_DUNGEON",
    "EQUIP_ITEM_DROPRATE_FOR_SUB_DUNGEON", "ARMOR_TYPE_OPTION_DATA",
    "CRYSTAL_DUNGEON_DATA", "CRYSTAL_OPTION_DATA", "CRYSTAL_RECIPE_DATA",
    "ALCHEMY_RESEARCH_TITLE", "ALCHEMY_RESEARCH_EXPLANATION",
    "BOSS_PATTERN_CHAOSGOLEM", "BOSS_PATTERN_FAKE_MARDUK",
    "BOSS_PATTERN_GOBLINLORD", "BOSS_PATTERN_MARDUK", "BOSS_PATTERN_SIREN",
    "BOSS_PATTERN_WOODENDESTRUCTOR", "DISTANCE_ENEMY_UNIT_SEARCH_DISTANCE",
    "MAP_DATA", "WEAPON_DETAIL_ABILITY_DATA", "ITEM_EQUIP_DETAIL_DATA",
    "ITEM_NAME",
)

# Tablas de strings (records C terminados en NUL): nombre -> (records, stride).
# El asm las consume via strcpy (setItem @0x74230 copia ITEM_NAME[id*0x2d]),
# asi que solo importa el string hasta NUL; el resto del record es 0.
STRING_TABLES = {
    "ITEM_NAME": (868, 0x2d),
}

# Tablas de bytes con record/stride conocido que NO estan en .dynsym
# (MAP_NAME @ELF 0xbad9f: 278 records x 0x31; termina justo antes de
# MAP_DATA @0xbe2d6. Clave getLocalizedString (KEY_STR_n) o texto crudo
# UTF-8 en el ultimo record; por eso no puede ir como C string).
BYTE_TABLES = (
    ("MAP_NAME", 0xbad9f, 13622),
    # 868 records x 0x1a (GOT 0x795f0; stride confirmado: 0x5828 = 868*0x1a,
    # campo +6 consumido por setItemLevel @0x73bb0 y setDropItem @0x4e7e8).
    ("ITEM_OPTION_DATA", 0xe7bc2, 868 * 0x1a),
    # Pre-pad para lecturas con offset negativo: setDropItem @0x4e6ec con
    # id = -2 (camino legitimo del asm, guarda del strcpy en 0x4e796) lee
    # ITEM_DATA[-17] @0xeeadf y ITEM_OPTION_DATA[-0x2e] @0xe7b94.
    ("ITEM_DATA_PRE", 0xeead0, 32),
    ("ITEM_OPTION_DATA_PRE", 0xe7b92, 48),
    # Tablas de misiones y drops de getRewardFromTarget @0x50d9c (GOT-only):
    # QUEST_TABLE 73 x 8 (el asm itera offsets 0..0x240 hasta 0x248=584;
    # termina justo antes de DROP_TABLE): entry[+0] id (indice de la tabla
    # de tipos @0x110dae), +2 grupo enemigo (u[+2]), +4 indice de la tabla
    # de kills @0x110c6e, +6 cantidad requerida.
    # DROP_TABLE 13 x 10 (offsets 0..0x78 hasta 0x82=130): entry[+0] id,
    # +2 grupo, +4 item id, +6 poseer-suficiente para saltar, +8 tasa
    # (decideRunByRandomRate @0x6bb80).
    ("QUEST_TABLE", 0xcb904, 584),
    ("DROP_TABLE", 0xcbb4c, 130),
    # Subsistema cash dungeon (addKill @0x5af28 + initCashDungeonMonsterCount
    # @0x25afc): 22 entradas x 0x18 @0xc357e (GOT 0x79500). entry[+0] (s16)
    # id de mapa (getCashDungeonMapIndex @0x25ad0 compara con ldrsh),
    # entry[+2] (u8) count inicial de monstruos (0x0f; ultima 0x01),
    # entry[+4..] 10 x (s16) ids de monstruo del mapa.
    ("CASH_DUNGEON_TABLE", 0xc357e, 22 * 0x18),
    # Segunda mitad de getRewardFromTarget @0x50d9c (tail @0x51152..0x515e8):
    # REWARD_B4_ITEMS: tabla u16[8] leida en la rama B==4 @0x51194 (base
    #   0x77840 lit 0x266a4 + PC 0x5119c, +0x4e); ids de item 0x284..0x2b5.
    # REWARD_B2_ITEMS: tabla u16[10] leida en la rama *P<0 && B==2 @0x51200
    #   (base 0x77840 lit 0x26638 + PC 0x51208, +0x5e); ids 0x310..0x31f.
    ("REWARD_B4_ITEMS", 0x7788e, 16),
    ("REWARD_B2_ITEMS", 0x7789e, 20),
    # Tabla de pesos del loop multi-drop @0x512dc: 4 ventanas CONTIGUAS de
    # 4 filas x 6 u16 (stride fila 12 bytes), cada fila suma 100. La fila la
    # elige (s8)[sp+0x24] (= tipo de enemigo; tipos 1/4 -> fila 1) y la
    # columna el jumptable @0x512e8: B'0 -> +0x90 (0x7ee16), B'1 -> +0x30
    # (0x7edb6), B'2 -> +0x60 (0x7ede6), B'3 -> +0x00 (0x7ed86).
    ("REWARD_WEIGHTS", 0x7ed86, 0xc0),
    # kindTable @0x7ed80 (6 u8, via GOT 0x79b3c): convierte la columna
    # elegida en kind 0..5 del switch @0x51338.
    ("REWARD_KIND_TAB", 0x7ed80, 6),
    # Opciones de equip del kind 2 @0x51344: optBase u16[8] (4 filas x 2:
    # p1 tasa directa, p2 rescate p2*100/(100-p1) con __aeabi_uidiv SIN
    # signo @0x6e9b8; byte-offset de fila = (s8)[sp+0x24]*4) y optKind
    # u8[2] (0 -> path A @0x5144c, 1 -> path B @0x5148c).
    ("REWARD_OPT_KIND", 0x7ed6e, 2),
    ("REWARD_OPT_BASE", 0x7ed70, 16),
    # Tabla de stats por grupo enemigo @0xd91c8 (GOT 0x79bb8), filas de
    # 0x1a indexadas por (s16)u[+2]: +0 (u16) V del ajuste kind 2
    # (@0x514ce: V-3<=2 o V==7 -> +1; V==6 -> +2), +0xc (u16) item del
    # kind 5 @0x5153c, +0xe (u16) item del kind 3 @0x513d6. Se dumpan 258
    # filas: el maximo id de grupo en QUEST/DROP/CASH_DUNGEON es 257.
    ("GRP_TABLE", 0xd91c8, 258 * 0x1a),
)


def load_symbols(data):
    e_shoff, = struct.unpack_from("<I", data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    secs = []
    for i in range(e_shnum):
        o = e_shoff + i * e_shentsize
        sh = struct.unpack_from("<10I", data, o)
        secs.append(sh)
    shstr = secs[e_shstrndx]

    def sname(n):
        s = data[shstr[4] + n:]
        return s[:s.index(b"\0")].decode("latin-1")

    named = {sname(sh[0]): sh for sh in secs}
    syms = {}
    for secname in (".dynsym", ".symtab"):
        s = named.get(secname)
        if not s:
            continue
        sh_offset, sh_size, entsz = s[4], s[5], s[9] or 16
        n = sh_size // entsz
        strtab = secs[s[6]]
        for i in range(n):
            off = sh_offset + i * entsz
            st_name, st_value, st_size, st_info = struct.unpack_from(
                "<IIIB", data, off)
            raw = data[strtab[4] + st_name:]
            nm = raw[:raw.index(b"\0")].decode("latin-1")
            if st_size and nm not in syms:
                syms[nm] = (st_value, st_size)
    return syms


def vaddr_to_off(data, vaddr):
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, _, p_filesz, _ = struct.unpack_from(
            "<6I", data, o)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % vaddr)


def ident(name):
    return name.replace(".", "_")


def main():
    data = open(SO, "rb").read()
    syms = load_symbols(data)
    found = []
    for nm in INTERESTING:
        if nm in syms:
            found.append((nm, syms[nm][0], syms[nm][1]))
    found.sort(key=lambda t: t[1])
    missing = [nm for nm in INTERESTING if nm not in syms]
    lines = []
    lines.append("/* Tablas de datos de juego exportadas por el ELF original")
    lines.append(" * (generado por tools/dump_gamedata.py — NO editar a mano).")
    lines.append(" * Cada array lleva su direccion ELF y tamano de origen.")
    lines.append(" * Los strides por record se documentan en docs/contract_unit.md")
    lines.append(" * y docs/hallazgos.md conforme se portan los accesores. */")
    lines.append("#ifndef GAMEDATA_H")
    lines.append("#define GAMEDATA_H")
    lines.append("")
    extra = []
    for nm, va, sz in BYTE_TABLES:
        extra.append((nm, va, sz))
    found = sorted(found + extra, key=lambda t: t[1])
    for nm, va, sz in found:
        off = vaddr_to_off(data, va)
        raw = data[off:off + sz]
        if nm == "MAP_NAME":
            lines.append("/* %s @ELF 0x%x (%d bytes) */" % (nm, va, sz))
            lines.append("/* 278 records x 0x31; termina justo antes de MAP_DATA @0xbe2d6. "
                         "Clave getLocalizedString (KEY_STR_n) o texto crudo UTF-8 "
                         "en el ultimo record; stride 0x31. */")
        else:
            lines.append("/* %s @ELF 0x%x (%d bytes) */" % (nm, va, sz))
        if nm in STRING_TABLES:
            nrec, stride = STRING_TABLES[nm]
            assert nrec * stride == sz, (nm, nrec, stride, sz)
            lines.append("static const char %s[%d][%d] = {" % (ident(nm), nrec, stride))
            for i in range(nrec):
                rec = raw[i * stride:(i + 1) * stride]
                s = rec.split(b"\0")[0]
                assert all(32 <= c < 127 for c in s), (nm, i, s)
                lines.append('    "%s",' % s.decode("ascii"))
            lines.append("};")
            lines.append("")
            continue
        lines.append("static const unsigned char %s[%d] = {" % (ident(nm), sz))
        for i in range(0, sz, 16):
            chunk = raw[i:i + 16]
            lines.append("    " + ",".join("0x%02x" % b for b in chunk) + ",")
        lines.append("};")
        lines.append("")
    lines.append("#endif")
    open(OUT, "w").write("\n".join(lines) + "\n")
    print("escritas %d tablas -> port/src/gamedata.h" % len(found))
    if missing:
        print("no encontradas: %s" % ", ".join(missing))


if __name__ == "__main__":
    main()
