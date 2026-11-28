#!/usr/bin/env python3
"""Test del spawn de NPCs/enemigos desde capa3 (loadMap @0x35b6c, loop de
spawns + tabla de triples; docs/contract_npc.md) via el modo CLI `npc`:

    paperdoll <assets_root> npc <mapId>

Referencia independiente en Python: parsea mapData_N.dat (capa3, u16 LE
column-major) y la tabla de triples del ELF (0x101 records @ELF 0xc2f5c,
Ghidra 0xd2f5c, .data; puntero via GOT slot 0x7951c R_ARM_RELATIVE) y
reimplementa el loop de loadMap. Invariantes:
  - numero de unidades spawneadas y spawn points 0xb7 exactos por mapa;
  - u[0xa6] = 2 (NPC) / 1 (enemigo), charIdx y kind u[0x12] de CHAR_DATA;
  - posiciones en centro de tile (px % 18 == 9) en el tile capa3 correcto;
  - cobertura: los ids capa3 >= 0x91 de los 278 mapas menos 0xb4/0xb5/0xb6/
    0xb7/0xffff existen todos en la tabla (sin spawn fantasma);
  - setUnitImageNumber @0x69290 (visual): u[4] = arch de charImageDefine,
    u[6..0x10] = traje por slot ((orig,variante) -> indice en pairs[slot]),
    rama monstruo checkMonsterCostumeStatus @0x68d1c (mask 0x7bf):
    head/sword/shield = byte bajo de CHAR_DATA rec+0x14/0x16/0x18.
"""
import glob
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

TRIPLES_ELF = 0xC2F5C
TRIPLES_COUNT = 0x101

CID_ELF = 0x7A00C        # charImageDefine, records de 22 B (u16 LE)
SPD_ELF = 0x7B8F8        # setPartyDefine, records de 20 B (10 x u16)
CHARD_ELF = 0x10049C     # CHAR_DATA, records de 0x1a
MONSTER_MASK = 0x7BF     # literal @ELF 0x58d44 (kind 2 exento)

# pairs por slot (setUnitImageNumber): (addr ELF, count, stride bytes)
PAIRS = [
    (0x7CC75, 40, 2),    # helmet
    (0x7CBF9, 55, 2),    # head
    (0x7C912, 172, 4),   # body (u16)
    (0x7C824, 61, 2),    # sword
    (0x7C789, 47, 2),    # shield
    (0x7C6B4, 83, 2),    # armor
    (0x7C5FF, 63, 2),    # righthand
    (0x7C586, 48, 2),    # lefthand
    (0x7C516, 46, 2),    # boots
    (0x7C4AC, 44, 2),    # etclayer
]


def load_triples():
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    from elfread import Elf
    e = Elf()
    data = e.read(TRIPLES_ELF, TRIPLES_COUNT * 6)
    return [struct.unpack_from("<hhh", data, i * 6) for i in range(TRIPLES_COUNT)]


def map_capa3(path):
    d = open(path, "rb").read()
    w, h = d[1], d[2]
    wh = w * h
    p = 14 + 2 * wh
    return [[d[p + 2 * (x * h + y)] | (d[p + 2 * (x * h + y) + 1] << 8)
             for y in range(h)] for x in range(w)]


def expect_spawns(capa3, triples, spawn_units=True):
    """Reimplementacion del loop de loadMap (param_3 = spawn_units)."""
    w, h = len(capa3), len(capa3[0])
    units, points = [], []
    for x in range(w):
        for y in range(h):
            v = capa3[x][y]
            sv = v - 0x10000 if v >= 0x8000 else v
            if sv == -1:
                continue
            if v == 0xB7:
                if len(points) < 20:
                    points.append((x, y))
                continue
            if sv < 0x91 or not spawn_units:
                continue
            for (rid, ch, ty) in triples:
                if rid != sv:
                    continue
                if ch >= 0:
                    units.append((x, y, ch, ty))
                break
    return units, points


def run_cli(map_id):
    """(spawn_points, unidades). Unidad = dict {pool, ty, ch, px, py, vis}
    con vis = [helmet, head, body, sword, shield, armor, righthand,
    lefthand, boots, etclayer, arch] (lineas NPC + NP en orden de aparicion)."""
    out = subprocess.run([BIN, ASSETS, "npc", str(map_id)],
                         capture_output=True, text=True)
    if out.returncode != 0:
        raise SystemExit("npc fallo: %s %s" % (out.stdout, out.stderr))
    sps, units, cur = [], [], None
    for line in out.stdout.splitlines():
        f = line.split()
        if f[0] == "SP":
            sps.append((int(f[1]), int(f[2])))
        elif f[0] == "NPC":
            cur = {"pool": int(f[1]), "ty": int(f[2]), "ch": int(f[3]),
                   "px": int(f[5]), "py": int(f[6]), "vis": None}
            units.append(cur)
        elif f[0] == "NP" and cur is not None:
            cur["vis"] = [int(x) for x in f[2:]]
    return sps, units


def s16(v):
    return v - 0x10000 if v >= 0x8000 else v


def s8(v):
    return v - 256 if v >= 128 else v


def resolve_parts(elf, char_idx):
    """setUnitImageNumber @0x69290: (arch, parts[10]) con rama monstruo."""
    cid = elf.read(CID_ELF + char_idx * 22, 22)
    arch = s16(cid[0] | cid[1] << 8)
    parts = []
    for s in range(10):
        addr, cnt, stride = PAIRS[s]
        raw = elf.read(SPD_ELF + arch * 20 + s * 2, 2)
        orig = s16(raw[0] | raw[1] << 8)
        var = s16(cid[2 + s * 2] | cid[3 + s * 2] << 8)
        resolved = orig
        for i in range(cnt):
            p = elf.read(addr + i * stride, stride)
            a = s16(p[0] | p[1] << 8) if stride == 4 else p[0]
            b = s16(p[2] | p[3] << 8) if stride == 4 else s8(p[1])
            if a == orig and b == var:
                resolved = i
                break
        parts.append(resolved)
    rec = elf.read(CHARD_ELF + char_idx * 0x1A, 0x1A)
    kind = rec[0] | rec[1] << 8
    if kind <= 10 and (1 << kind) & MONSTER_MASK:
        parts[1] = s8(rec[0x14])
        parts[3] = s8(rec[0x16])
        parts[4] = s8(rec[0x18])
    return arch, parts


def monster_status(elf, char_idx):
    rec = elf.read(CHARD_ELF + char_idx * 0x1A, 2)
    kind = rec[0] | rec[1] << 8
    return 1 if kind <= 10 and (1 << kind) & MONSTER_MASK else 0


def char_kind(char_idx):
    sys.path.insert(0, os.path.join(ROOT, "port", "src"))
    import re
    txt = open(os.path.join(ROOT, "port", "src", "gamedata.h")).read()
    i = txt.index("CHAR_DATA")
    body = txt[i:txt.index("};", i)]
    vals = [int(t, 16) for t in re.findall(r"0x[0-9a-fA-F]+", body)]
    return vals[char_idx * 0x1A] & 0xFF


fails = []


def check(name, cond, detail=""):
    if cond:
        print("ok  %s" % name)
    else:
        fails.append(name)
        print("FALLO %s %s" % (name, detail))


triples = load_triples()

# 1) cobertura de la tabla contra los 278 mapas
tbl_ids = {r[0] for r in triples if r[0] >= 0x91}
used = set()
for path in glob.glob(os.path.join(ASSETS, "mapData", "mapData_*.dat")):
    for col in map_capa3(path):
        for v in col:
            if 0x91 <= v <= 0x7FFF:
                used.add(v)
missing = sorted(used - tbl_ids - {0xB4, 0xB5, 0xB6, 0xB7})
check("cobertura tabla 278 mapas", not missing, str(missing[:8]))

# 2) spawn exacto por mapa contra la referencia Python
from elfread import Elf as _Elf
_elf = _Elf()

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf as _Elf
_elf = _Elf()

for map_id in (0, 1, 5, 19, 227):
    capa3 = map_capa3(os.path.join(ASSETS, "mapData", "mapData_%d.dat" % map_id))
    exp_units, exp_points = expect_spawns(capa3, triples)
    sps, units = run_cli(map_id)
    npcs = [(u["px"], u["py"], u["ch"], u["ty"]) for u in units]
    check("map %d spawn points" % map_id, sps == exp_points,
          "%s != %s" % (sps, exp_points))
    check("map %d num NPCs" % map_id, len(npcs) == len(exp_units),
          "%d != %d" % (len(npcs), len(exp_units)))
    exp_sorted = sorted(exp_units)
    got_sorted = sorted(npcs)
    ok = True
    for (ex, ey, ech, ety), (gx, gy, gch, gty) in zip(exp_sorted, got_sorted):
        kind = char_kind(ech)
        epx, epy = ex * 18 + 9, ey * 18 + 9
        if (gx, gy, gch, gty) != (epx, epy, ech, ety):
            ok = False
            print("  mismatch exp=(%d,%d,char %d,tipo %d) got=(%d,%d,char %d,tipo %d)"
                  % (epx, epy, ech, ety, gx, gy, gch, gty))
            break
    check("map %d detalle NPCs (pos px, charIdx, tipo)" % map_id, ok)
    check("map %d tipos validos" % map_id,
          all(t in (0, 1, 2) for _, _, _, t in npcs))
    check("map %d px centro de tile" % map_id,
          all(px % 18 == 9 and py % 18 == 9 for px, py, _, _ in npcs))

    # setUnitImageNumber @0x69290: arch + trajes por slot de cada unidad
    ok = True
    for u in units:
        earch, eparts = resolve_parts(_elf, u["ch"])
        got = u["vis"]
        if got is None:
            ok = False
            print("  NP ausente para char %d" % u["ch"])
            break
        if got[10] != earch or got[:10] != eparts:
            ok = False
            print("  char %d: exp arch=%d parts=%s got arch=%d parts=%s"
                  % (u["ch"], earch, eparts, got[10], got[:10]))
            break
    check("map %d visual setUnitImageNumber (arch + 10 slots)" % map_id, ok)

# 3) mapa 0: el pueblo tiene NPCs estaticos (tipo 2) y sin enemigos
sps0, units0 = run_cli(0)
check("map 0 todo tipo 2", all(u["ty"] == 2 for u in units0),
      str([u["ty"] for u in units0]))
# mapa 5: los ids 188/189/190 (tabla: char 117/118/119, tipo 1 = enemigos)
capa3_5 = map_capa3(os.path.join(ASSETS, "mapData", "mapData_5.dat"))
exp5, _ = expect_spawns(capa3_5, triples)
check("map 5 tiene enemigos tipo 1", any(ty == 1 for _, _, _, ty in exp5),
      str(exp5))

# 4) rama monstruo (checkMonsterCostumeStatus @0x68d1c): los enemigos del
# mapa 5 (chars 117/118/119, kind 0xa) tienen head/sword/shield = 255 ->
# slots ocultos via byte bajo de CHAR_DATA, sin lookup de pares.
_, units5 = run_cli(5)
mon = [u for u in units5 if monster_status(_elf, u["ch"])]
check("map 5 ejercita rama monstruo", len(mon) > 0,
      str([(u["ch"], u["ty"]) for u in units5]))
for u in mon:
    rec = _elf.read(CHARD_ELF + u["ch"] * 0x1A, 0x1A)
    check("monstruo char %d head/sword/shield = byte CHAR_DATA" % u["ch"],
          u["vis"] is not None and u["vis"][1] == s8(rec[0x14])
          and u["vis"][3] == s8(rec[0x16]) and u["vis"][4] == s8(rec[0x18]),
          "got=%s exp head=%d sword=%d shield=%d"
          % (u["vis"], s8(rec[0x14]), s8(rec[0x16]), s8(rec[0x18])))
# los NPCs del pueblo (mapa 0) usan la rama normal (kind 0xffff)
check("map 0 rama normal (sin monstruo)",
      all(monster_status(_elf, u["ch"]) == 0 for u in units0))

print()
if fails:
    print("%d fallos" % len(fails))
    sys.exit(1)
print("todo verde")
