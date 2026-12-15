#!/usr/bin/env python3
"""Golden de getFoodGroupItemId @ELF 0x63a44..0x63b3a (u142). Espejo
Python INDEPENDIENTE del port port/src/inventory.c
(inven_get_food_group_item_id). Compila tests/inventory_golden.c +
port/src (inventory/item/question/rng) con el modo fgi.

Fuente: desensamblado capstone (re-verificado u142; CORRIGE el trazado
u138 de SUBSISTEMAS.md en 3 puntos: (1) el mapData se lee de la var
@0xbe2d6 via GOT 0x79508 (ldr r3,[pc] @0x63a48 + add r3,pc @0x63a50 +
ldr r3,[r3] @0x63a52), NO via GOT 0x79308/0x106480; (2) el barrido 2
filtra tipo 0x19 (cmp #0x19 @0x63ad4), NO el mismo 0x12 del barrido 1;
(3) fuera de rango de group el match es (s8)item[2] != -1 (adds #1 +
beq @0x63aa2-a8: beq salta al avance), no == -1).

@0x63a44-0x63b26: idx = (s16)*cur_map (ldrsh @0x63a56, GOT 0x79324 ->
0x110efe); entry = map_data + 0x24*idx (movs r1,#0x24 + muls @0x63a58-5c
+ adds @0x63a5e); group = (u16)ldrh [entry+0xc] @0x63a60, (s16) en r2
@0x63a68-72; r6 = group & 1 (ands @0x63a6a). Barrido 1 @0x63a76-0x63ab4
(ITEM_DATA .. +0x1e84 = 868*9, literal @0x63b34): t = (s8)item[0]
@0x63a78; t == 0x12 @0x63a7a-c -> g = (s16)group - 1 @0x63a7e;
(unsigned)g <= 0xe (cmp/bhi @0x63a80-2): (group&1)==1 -> match v ==
(s16)group @0x63a8a-90; resto -> match v == g @0x63a94-9a; fuera:
(s16)group < 0 -> return -1 (cmp/blt @0x63a9e-a0 -> 0x63b20, literal
0xffff @0x63b38); group >= 0 -> match v != -1. match -> count++ u16
@0x63aaa-ae. count == 0 -> -1 @0x63ab6-b8. n = (s16)count @0x63aba-c;
pick = getRandom(n) + 1 (bl 0x6baf4 @0x63abe-c2 + adds @0x63ac8).
Barrido 2 @0x63ac4-0x63b1e: tipo 0x19 @0x63ad4-6, mismo predicado sobre
(s8)item[2] PERO sin el check group<0; match -> ord++ u16 @0x63afe-802;
tras el predicado de cada 0x19 (match o no), pick == (s16)ord
(lsls/asrs + cmp/beq @0x63b04-0a) -> return (s16)id @0x63b22-4 (id =
contador u16 de items @0x63b0c-10); los no-0x19 saltan al avance
(bne 0x63b0c) sin check de ordinal. Limite: (s16)id != 0xd9*4 = 868
(movs r7,#0xd9 + lsls #2 @0x63b14-1a). Agotado -> -1.

La eleccion aleatoria (rng real, sembrado con time()) no es observada
directamente: el espejo enumera pick in [1, n] y exige que el retorno
del golden este en el conjunto de resultados posibles; con un solo
candidato el conjunto es un unico valor (check exacto).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/inven_fgi_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
DB = elf.read(0xEEAF0, 868 * 9)

checks = 0
FAILS = []

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(TESTS, "inventory_golden.c"),
                     os.path.join(SRC, "inventory.c"),
                     os.path.join(SRC, "item.c"),
                     os.path.join(SRC, "question.c"),
                     os.path.join(SRC, "rng.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
if cc.stderr.strip():
    print("WARNINGS:", cc.stderr)
    sys.exit(1)


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def s8(v):
    return v - 256 if v > 127 else v


def run_c(idx, group):
    out = subprocess.run(
        [BIN, "fgi", str(idx), str(group & 0xFF), str((group >> 8) & 0xFF)],
        capture_output=True, text=True)
    return int(out.stdout.strip())


def run_x(idx, group, ents):
    args = [BIN, "fgix", str(idx), str(group & 0xFF),
            str((group >> 8) & 0xFF)]
    args += [f"{t}:{i}:{v}" for (t, i, v) in ents]
    out = subprocess.run(args, capture_output=True, text=True)
    return int(out.stdout.strip())


def sweep1(group, db=None):
    db = DB if db is None else db
    count = 0
    g16 = group & 0xFFFF
    gs = g16 - 0x10000 if g16 > 0x7FFF else g16
    for i in range(868):
        if s8(db[i * 9]) != 0x12:
            continue
        v = s8(db[i * 9 + 2])
        g = gs - 1
        if (g & 0xFFFFFFFF) <= 0xE:
            if (g16 & 1) == 1:
                if v != gs:
                    continue
            else:
                if v != g:
                    continue
        else:
            if gs < 0:
                return -2
            if v == -1:
                continue
        count += 1
    return count


def sweep2_pick(group, pick, db=None):
    db = DB if db is None else db
    ordn = 0
    g16 = group & 0xFFFF
    gs = g16 - 0x10000 if g16 > 0x7FFF else g16
    for i in range(868):
        if s8(db[i * 9]) != 0x19:
            continue
        v = s8(db[i * 9 + 2])
        g = gs - 1
        match = False
        if (g & 0xFFFFFFFF) <= 0xE:
            if (g16 & 1) == 1:
                match = v == gs
            else:
                match = v == g
        else:
            match = v != -1
        if match:
            ordn += 1
        if pick == (ordn & 0xFFFF if ordn < 0x8000 else ordn - 0x10000):
            return i
    return None


def mirror(idx, group, db=None):
    count = sweep1(group, db)
    if count == -2 or count == 0:
        return {-1}
    n = count - 0x10000 if count > 0x7FFF else count
    out = set()
    for pick in range(1, n + 1):
        r = sweep2_pick(group, pick, db)
        out.add(-1 if r is None else r)
    return out


def check(name, idx, group):
    got = run_c(idx, group)
    poss = mirror(idx, group)
    global checks
    checks += 1
    if got not in poss:
        FAILS.append(f"{name}: {got} fuera de lo posible {sorted(poss)}")
    if len(poss) == 1:
        checks += 1
        if got != next(iter(poss)):
            FAILS.append(f"{name}: esperado {next(iter(poss))} "
                         f"obtenido {got}")


def check_x(name, idx, group, ents, expected):
    """Caso con db sintetica (modo fgix): resultado determinista, el
    espejo reconstruye la db y exige el valor exacto (o la union de
    posibles si hay mas de un candidato)."""
    xdb = bytearray(868 * 9)
    for (t, i, v) in ents:
        xdb[i * 9] = t
        xdb[i * 9 + 2] = v & 0xFF
    poss = mirror(idx, group, bytes(xdb))
    got = run_x(idx, group, ents)
    global checks
    checks += 1
    if got not in poss:
        FAILS.append(f"{name}: {got} fuera de lo posible {sorted(poss)}")
    for e in (expected if isinstance(expected, (set, frozenset))
              else {expected}):
        checks += 1
        if e not in poss:
            FAILS.append(f"{name}: esperado {e} no en posibles "
                         f"{sorted(poss)}")


t12 = [i for i in range(868) if s8(DB[i * 9]) == 0x12]
t19 = [i for i in range(868) if s8(DB[i * 9]) == 0x19]
print(f"info: items tipo 0x12 = {len(t12)}, tipo 0x19 = {len(t19)}")

if not t12:
    print("FALLO: no hay items tipo 0x12 en la tabla real")
    sys.exit(1)

# --- tabla real (modo fgi): sin items 0x19, el barrido 2 se agota
# siempre -> el retorno real es -1 en todos los caminos con datos
# reales (hallazgo u142: la funcion devuelve -1 en el juego real).
poss = mirror(0, 0xFFFF)
eq("real grupo_neg", {-1}, poss)
eq("real grupo_neg golden", -1, run_c(0, 0xFFFF))
eq("real grupo_0x20", -1, run_c(1, 0x20))
eq("real grupo_par", -1, run_c(0, 6))
eq("real grupo_impar", -1, run_c(2, 5))
eq("real grupo_0", -1, run_c(0, 0))
eq("real idx_otro", -1, run_c(3, 9))

# --- db sintetica (modo fgix): cubre el barrido 2 (tipo 0x19).
# par/impar de group decide el comparando: (group&1)==1 -> v == group;
# resto -> v == group-1.
check_x("syn_exacto", 0, 5,
        [(0x12, 10, 5), (0x19, 20, 5)], {20})
check_x("syn_par", 0, 6,
        [(0x12, 10, 5), (0x19, 20, 5)], {20})
check_x("syn_multi", 0, 5,
        [(0x12, 10, 5), (0x12, 11, 5), (0x19, 20, 5), (0x19, 21, 5)],
        {20, 21})
check_x("syn_fuera_rango", 0, 0x20,
        [(0x12, 10, 0), (0x19, 20, 0)], {20})
check_x("syn_v_menos1", 0, 0x20,
        [(0x12, 10, 0xFF), (0x19, 20, 0)], {-1})
check_x("syn_no_match", 0, 5,
        [(0x12, 10, 4), (0x19, 20, 5)], {-1})
check_x("syn_solo12", 0, 5,
        [(0x12, 10, 5)], {-1})
check_x("syn_solo19", 0, 5,
        [(0x19, 20, 5)], {-1})
check_x("syn_idx3", 3, 5,
        [(0x12, 10, 5), (0x19, 20, 5)], {20})
check_x("syn_grupo_neg", 0, 0xFFFF,
        [(0x12, 10, 5), (0x19, 20, 5)], {-1})
check_x("syn_multi_par", 1, 8,
        [(0x12, 10, 7), (0x12, 11, 7), (0x19, 20, 7), (0x19, 21, 7)],
        {20, 21})

print(f"inven_fgi {checks} checks {len(FAILS)} fallos")
for f in FAILS:
    print(" FALLO:", f)
sys.exit(1 if FAILS else 0)
