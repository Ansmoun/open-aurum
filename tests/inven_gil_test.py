#!/usr/bin/env python3
"""Golden de getItemList @ELF 0x643b4..0x64a12 (u141). Espejo Python
INDEPENDIENTE del port port/src/shop.c (shop_get_item_list). Cada caso
corre el CLI `shop gil n=CASE [cnt=] [card=] [flag=] [sk42=] [sk44=]
[rec=...]` y compara las 2 lineas de salida (a4f cnt size / list=).

Fuente: desensamblado capstone (tabla inline del switch @0x64412,
dest = 0x64412 + 2*entry, verificado caso a caso).

Prologo @0x643ba-0x64402: bl freeTmpItemInven 0x638dc; *0x10ea4f = 0
(GOT 0x79638); *0x11c941 = 0 (GOT 0x796d8); *0x11c940 = 0x70 (GOT
0x796dc); malloc(0x70) blx 0x1acb0 -> MISMO ptr en *0x11c93c (GOT
0x79608) y *0x11c948 (GOT 0x796e0); fill buf[i] = 0xff para
i < (s8)*0x11c940 @0x643ee-0x64402. Selector: cmp #0xe unsigned; > 0xe
-> return @0x64406-0a. Caso 9 SIN main-inven (loop @0x644f8-0x6450a):
buf[k] = k para k < (s8)*(GOT 0x794b0 -> 0x120645) @0x644e2-0x64508.
Casos main-inven (count byte = (s8)*(GOT 0x792e4 -> 0x123b49), records
0x123b4a stride 0x6a, id = (s16)rec[0], type = ITEM_DATA[id*9] via GOT
0x792e0; el asm tiene UN loop por caso, el port lo hoistea):
  0: (s8)type == 0xe @0x64520; 1: == 0xb @0x6455c; 2: (u8)type - 0xf
  <= 1 @0x64596-9c; 3: getWeaponItemType(id) bl 0x63894 == 0 @0x645e4
  Y flag = (s8)*0x11c5a1 @0x645ce (GOT 0x794a4): flag==2 -> (u8)type
  ∈ {7,8} @0x645fa-600, otro -> ∉ {7,8} @0x6464c-e; 4: flag = (u8)
  *0x11c5a1 @0x646ac: 0 -> sl = (s8)mySkillLevel[0x42] @0x646c0-c4
  (GOT 0x795ec -> 0x11c37f): sl>0 -> (u8)type <= 9 Y (1<<(s8)type) &
  0x20f (literal @0x64978) @0x646d8-e8, sl<=0 -> (s8)type == 9
  @0x646f6-fa; 1 -> sl = (s8)mySkillLevel[0x44] @0x6473a-e: sl>0 ->
  mask 0x9c<<2 = 0x270 @0x6475a-62, sl<=0 -> type == 9 @0x64772-6;
  2 -> type == 9 (loop @0x647b0-c6); otro -> return @0x64726-a2;
  5: == 0xa @0x6483c; 6: == 0xc @0x64878; 7: == 0xd @0x64800;
  8: checkEquipItem((s8)type) bl 0x63b3c != 0 @0x644ae-b4;
  10: checkBlockSocketItem(&rec) bl 0x642d0 != 0 @0x648ae-b4;
  11: checkEmptySocketItem(&rec) bl 0x64320 != 0 @0x648fa-900;
  12: getCrystalSocketCount(&rec) bl 0x6436c > 0 @0x6494a-c;
  13: (s8)rec[0xc] <= 0xe @0x6499e-a2 Y (u8)type <= 0x10 @0x649b6-ba;
  14: (u16)((u16)rec[0] - 0x31b) <= 1 (ldr r6 constante @0x649e2-6)
  @0x649e6-ec. Match comun: buf[(s8)*0x11c941] = (u8)i;
  *0x11c941 = (u8)(*0x11c941 + 1) @0x644b8-c4 y similares.

Los helpers 0x642d0/0x64320/0x6436c usan la tabla real (ITEM_DATA /
ITEM_OPTION_DATA @0xeeaf0 / 0xe7bc2), leida del ELF con tools/elfread;
el CLI sin db= usa la MISMA tabla (inv_itemdb = ITEM_DATA de
gamedata.h), asi que el espejo y el port comparan sobre datos reales.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
DB = elf.read(0xEEAF0, 868 * 9)
OPT = elf.read(0xE7BC2, 868 * 0x1A)

checks = 0
FAILS = []


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v > 0x7FFF else v


def find_ids(pred, k=1):
    out = []
    for item_id in range(868):
        if pred(item_id):
            out.append(item_id)
            if len(out) == k:
                return out
    raise AssertionError("no hay ids para el predicado")


def rec_bytes(item_id, sock=0, xc=0, gems=()):
    b = bytearray(0x6A)
    b[0] = item_id & 0xFF
    b[1] = (item_id >> 8) & 0xFF
    b[4] = sock & 0xFF
    b[0xC] = xc & 0xFF
    for k, g in enumerate(gems):
        b[6 + 2 * k] = g & 0xFF
        b[7 + 2 * k] = (g >> 8) & 0xFF
    return b


def expand(recs):
    out = []
    for r in recs:
        b = bytearray(0x6A)
        b[0] = r[0] & 0xFF
        b[1] = (r[0] >> 8) & 0xFF
        if len(r) > 1:
            b[4] = r[1] & 0xFF
        if len(r) > 2:
            b[0xC] = r[2] & 0xFF
        for k, g in enumerate(r[3:]):
            b[6 + 2 * k] = g & 0xFF
            b[7 + 2 * k] = (g >> 8) & 0xFF
        out.append(bytes(b))
    return out


def run_cli(case, cnt=0, card=0, flag=None, sk42=None, sk44=None,
            recs=()):
    args = [f"n={case}", f"cnt={cnt}", f"card={card}"]
    if flag is not None:
        args.append(f"flag={flag}")
    if sk42 is not None:
        args.append(f"sk42={sk42}")
    if sk44 is not None:
        args.append(f"sk44={sk44}")
    if recs:
        args.append("rec=" + ";".join(
            ",".join(str(x) for x in r) for r in recs))
    out = subprocess.run([BIN, "x", "shop", "gil"] + args,
                         capture_output=True, text=True).stdout
    lines = [ln for ln in out.strip().split("\n") if ln]
    head = lines[0].split()
    a4f = int(head[0].split("=")[1])
    cnt_out = int(head[1].split("=")[1])
    size = int(head[2].split("=")[1])
    lst = [int(x) for x in lines[1].split("=")[1].split(",")]
    return a4f, cnt_out, size, lst


def mirror(case, cnt=0, card=0, flag=None, sk42=0, sk44=0, recs=()):
    buf = [0xFF] * 0x70
    g = 0
    a4f = 0
    if not (0 <= case <= 14):
        return a4f, g, buf
    if case == 9:
        for k in range(card):
            buf[g] = k
            g = (g + 1) & 0xFF
        return a4f, g, buf
    recs = expand(recs)
    if flag is not None and case == 3:
        flagv = s8(flag)
    elif flag is not None and case == 4:
        flagv = flag & 0xFF
        if flagv not in (0, 1, 2):
            return a4f, g, buf
    else:
        flagv = None

    def wtype(item_id):
        if item_id < 0:
            return -1
        t = DB[item_id * 9]
        if t > 0x10:
            return -1
        return 0 if t <= 8 else 1

    def ceq(item_id):
        return 1 if DB[item_id * 9] <= 0x10 else 0

    def cbs(rec):
        item_id = s16(rec[0] | (rec[1] << 8))
        if ceq(item_id) == 0:
            return 0
        lim = s16(OPT[item_id * 0x1A + 0x18] |
                  (OPT[item_id * 0x1A + 0x19] << 8))
        return 1 if s8(rec[4]) < lim else 0

    def ces(rec):
        item_id = s16(rec[0] | (rec[1] << 8))
        if item_id < 0 or ceq(item_id) == 0:
            return 0
        n = s8(rec[4])
        for k in range(n):
            slot = s16(rec[6 + 2 * k] | (rec[7 + 2 * k] << 8))
            if slot < 0:
                return 1
        return 0

    def gcsc(rec):
        item_id = s16(rec[0] | (rec[1] << 8))
        if DB[item_id * 9] > 0x10:
            return -1
        n = s8(rec[4])
        return sum(1 for k in range(n)
                   if s16(rec[6 + 2 * k] | (rec[7 + 2 * k] << 8)) >= 0)

    for i in range(cnt):
        rec = recs[i]
        item_id = s16(rec[0] | (rec[1] << 8))
        t = DB[item_id * 9]
        add = False
        if case == 0:
            add = s8(t) == 0xE
        elif case == 1:
            add = s8(t) == 0xB
        elif case == 2:
            add = t >= 0xF and (t - 0xF) <= 1
        elif case == 3:
            if wtype(item_id) == 0:
                if flagv == 2:
                    add = 7 <= t <= 8
                else:
                    add = t < 7
        elif case == 4:
            if flagv == 0:
                sl = s8(sk42)
                if sl > 0:
                    add = t <= 9 and ((1 << t) & 0x20F) != 0
                else:
                    add = s8(t) == 9
            elif flagv == 1:
                sl = s8(sk44)
                if sl > 0:
                    add = t <= 9 and ((1 << t) & 0x270) != 0
                else:
                    add = s8(t) == 9
            else:
                add = s8(t) == 9
        elif case == 5:
            add = s8(t) == 0xA
        elif case == 6:
            add = s8(t) == 0xC
        elif case == 7:
            add = s8(t) == 0xD
        elif case == 8:
            add = ceq(item_id) != 0
        elif case == 10:
            add = cbs(rec) != 0
        elif case == 11:
            add = ces(rec) != 0
        elif case == 12:
            add = gcsc(rec) > 0
        elif case == 13:
            add = s8(rec[0xC]) <= 0xE and t <= 0x10
        elif case == 14:
            add = ((rec[0] | (rec[1] << 8)) - 0x31B) & 0xFFFF <= 1
        if add:
            buf[g] = i
            g = (g + 1) & 0xFF
    return a4f, g, buf


def check(name, case, **kw):
    exp_recs = kw.pop("recs", ())
    a4f, cnt_out, size, lst = run_cli(case, recs=exp_recs, **kw)
    ea, eg, ebuf = mirror(case, recs=exp_recs, **kw)
    eq(f"{name} a4f", ea, a4f)
    eq(f"{name} cnt", eg, cnt_out)
    eq(f"{name} size", 0x70, size)
    eq(f"{name} list", ebuf, lst)
    return cnt_out


id_e = find_ids(lambda i: s8(DB[i * 9]) == 0xE)[0]
id_b = find_ids(lambda i: s8(DB[i * 9]) == 0xB)[0]
id_f = find_ids(lambda i: DB[i * 9] == 0xF)[0]
id_10 = find_ids(lambda i: DB[i * 9] == 0x10)[0]
id_9 = find_ids(lambda i: DB[i * 9] == 9)[0]
id_4 = find_ids(lambda i: DB[i * 9] == 4)[0]
id_a = find_ids(lambda i: s8(DB[i * 9]) == 0xA)[0]
id_c = find_ids(lambda i: s8(DB[i * 9]) == 0xC)[0]
id_d = find_ids(lambda i: s8(DB[i * 9]) == 0xD)[0]
id_7 = find_ids(lambda i: DB[i * 9] == 7)[0]
id_8 = find_ids(lambda i: DB[i * 9] == 8)[0]
id_5 = find_ids(lambda i: DB[i * 9] == 5)[0]
id_0 = find_ids(lambda i: DB[i * 9] == 0)[0]
id_18 = find_ids(lambda i: DB[i * 9] == 0x12)[0]
id_2 = find_ids(lambda i: DB[i * 9] == 2)[0]
id_3 = find_ids(lambda i: DB[i * 9] == 3)[0]
id_6 = find_ids(lambda i: DB[i * 9] == 6)[0]
id_1 = find_ids(lambda i: DB[i * 9] == 1)[0]
id_31b = 0x31B
id_31c = 0x31C

check("c0", 0, cnt=3,
      recs=[(id_e,), (id_2,), (id_e,)])
check("c1", 1, cnt=2, recs=[(id_b,), (id_e,)])
check("c2", 2, cnt=3, recs=[(id_f,), (id_10,), (id_9,)])
check("c3f2", 3, flag=2, cnt=4,
      recs=[(id_7,), (id_8,), (id_0,), (id_5,)])
check("c3f0", 3, flag=0, cnt=4,
      recs=[(id_7,), (id_5,), (id_9,), (id_0,)])
check("c4m0", 4, flag=0, sk42=5, cnt=4,
      recs=[(id_0,), (id_1,), (id_2,), (id_4,)])
check("c4m0z", 4, flag=0, sk42=0, cnt=3,
      recs=[(id_9,), (id_4,), (id_0,)])
check("c4m1", 4, flag=1, sk44=5, cnt=4,
      recs=[(id_4,), (id_5,), (id_6,), (id_0,)])
check("c4m1z", 4, flag=1, sk44=-3, cnt=3,
      recs=[(id_9,), (id_4,), (id_6,)])
check("c4f2", 4, flag=2, cnt=3,
      recs=[(id_9,), (id_4,), (id_1,)])
check("c5", 5, cnt=2, recs=[(id_a,), (id_b,)])
check("c6", 6, cnt=2, recs=[(id_c,), (id_a,)])
check("c7", 7, cnt=2, recs=[(id_d,), (id_c,)])
check("c8", 8, cnt=3, recs=[(id_e,), (id_18,), (id_10,)])
check("c9", 9, card=5)
check("c9z", 9, card=0)
check("c13", 13, cnt=4,
      recs=[(id_0, 0, 5), (id_0, 0, 0xF), (id_18, 0, 0), (id_10, 0, 0)])
check("c14", 14, cnt=4,
      recs=[(id_31b,), (id_31c,), (0x31A,), (0x31D,)])
check("c15", 15, cnt=1, recs=[(id_e,)])
check("cneg", -1, cnt=1, recs=[(id_e,)])

lim_id = find_ids(lambda i: DB[i * 9] <= 0x10 and s8(
    OPT[i * 0x1A + 0x18] | (OPT[i * 0x1A + 0x19] << 8)) > 1)[0]
lim = s8(OPT[lim_id * 0x1A + 0x18] | (OPT[lim_id * 0x1A + 0x19] << 8))
check("c10", 10, cnt=3,
      recs=[(lim_id, lim - 1), (lim_id, lim), (id_18, 0)])
neq = find_ids(lambda i: DB[i * 9] > 0x10)[0]
check("c11", 11, cnt=3,
      recs=[(id_0, 2, 0, -1, 5), (id_0, 2, 0, 5, 5),
            (neq, 1, 0, -1)])
check("c12", 12, cnt=3,
      recs=[(id_0, 2, 0, -1, 5), (id_0, 2, 0, 5, 5),
            (neq, 2, 0, -1, -1)])

print(f"inven_gil {checks} checks {len(FAILS)} fallos")
for f in FAILS:
    print(" FALLO:", f)
sys.exit(1 if FAILS else 0)
