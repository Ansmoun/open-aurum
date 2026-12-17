#!/usr/bin/env python3
"""Test del sistema de misiles (M2b unidad 3; docs/contract_combat.md 11)
via el modo CLI `skill`:

    paperdoll <assets_root> skill <fn> [k=v ...]

Referencia independiente en Python: reimplementa searchMissileSlot
@0x5b4d0, clearMissile @0x5b494, putMissile @0x5b4f8 (quirk: el indice
de search se ignora, siempre slot 0), getTargetDirection @0x70da2 y
updateMissile @0x63bb8 (recto con dir_tbl, teledirigido con umbral de
impacto, -50 = impacto en curso 3 ticks), y compara linea a linea con
el binario (hooks DMGP/ESTATUS/DELU/GS/POPUP/SOUND/DEFENSE/PARTICLE/
FLY/NHIT + volcado MS de los 15 slots).

La rama boss del impacto (mapa tipo 6 + 0x112 + a6==1) no es alcanzable
en el golden: el CLI no engancha cur_map_id/map_data (documentado).
"""
import os
import subprocess
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

SLOTS, STRIDE = 15, 10


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


def s8s(v):
    return v - 0x100 if v >= 0x80 else v


def hexwrap(spec, size):
    b = bytearray(size)
    raw = bytes.fromhex(spec)
    b[:len(raw)] = raw
    return b


def u16rd(rec, off):
    return int.from_bytes(rec[off:off + 2], "little")


class SkillEnv:
    def __init__(self):
        self.slots = [[-100] + [0] * (STRIDE - 1) for _ in range(SLOTS)]
        self.units = [bytearray(0x1e0) for _ in range(4)]
        self.dt = bytearray(16)
        self.lines = []

    def get_target_direction(self, x1, y1, x2, y2):
        dy = y2 - y1
        if x2 == x1:
            # u548: el ASM usa lsrs (logico) -> +4 si dy < 0 (antes -4).
            return 4 if dy < 0 else 0
        if x2 - x1 < 1:
            if dy < 1:
                return 3 - (1 if dy == 0 else 0)
            return 1
        if dy < 1:
            return 6 - (1 if dy != 0 else 0)
        return 7

    def search(self):
        for i in range(SLOTS):
            if s16(self.slots[i][0]) == -100:
                return i
        return -1

    def clear(self):
        for i in range(SLOTS):
            self.slots[i][0] = -100

    def put(self, mid, p2, tgt, src, p5):
        self.search()
        m = self.slots[0]
        sh = self.units[src]
        m[0] = mid & 0xFFFF
        m[3] = (p2 * 2 if p5 else p2) & 0xFFFF
        m[1] = u16rd(sh, 0x92)
        m[2] = u16rd(sh, 0x94)
        m[4] = (tgt[0] if tgt else -1) & 0xFFFF
        m[5] = s8s(sh[0]) & 0xFFFF
        if s16(m[0]) == -1:
            m[6] = 0xB4 if p5 else u16rd(sh, 0x18)
        else:
            m[6] = 1000
        m[7] = 0xE
        if s16(m[4]) == -1:
            m[8] = s8s(sh[0x97]) & 0xFFFF
        else:
            m[8] = self.get_target_direction(
                m[1], m[2], u16rd(tgt, 0x92), u16rd(tgt, 0x94)) & 0xFFFF
        m[9] = 0

    def hit(self, m):
        sh = self.units[s16(m[5])]
        t = self.units[s16(m[4])]
        if s16(m[0]) != -1:
            self.lines.append("NHIT %d %d" % (sh[0], t[0]))
            return
        self.lines.append("NHIT %d %d" % (sh[0], t[0]))
        r = 1
        if r == 0:
            m[0] = -100
            return
        if s16(u16rd(sh, 0xa6)) == 0:
            m[0] = -50
            m[1] = u16rd(t, 0x92)
            m[2] = u16rd(t, 0x94)
            self.lines.append("FLY %d %d" % (t[0], 0x12))
        else:
            m[0] = -100
        m[9] = 0

    def update(self):
        for i in range(SLOTS):
            m = self.slots[i]
            if s16(m[0]) == -50:
                m[9] += 1
                if s16(m[9]) > 2:
                    m[0] = -100
            elif s16(m[0]) != -100:
                m[9] += 1
                if s16(m[4]) == -1:
                    speed = s16(m[7])
                    ttl = s16(m[6])
                    step = speed if speed <= ttl else ttl - speed
                    m[6] = (ttl - speed) & 0xFFFF
                    if s16(ttl - speed) < 1:
                        m[0] = -100
                        continue
                    d = s16(m[8])
                    m[1] = (m[1] + s8s(self.dt[d * 2]) * step) & 0xFFFF
                    m[2] = (m[2] + s8s(self.dt[d * 2 + 1]) * step) & 0xFFFF
                else:
                    t = self.units[s16(m[4])]
                    sh = self.units[s16(m[5])]
                    dx = s16(u16rd(t, 0x92)) - s16(m[1])
                    dy = s16(u16rd(t, 0x94)) - s16(m[2])
                    speed = s16(m[7])
                    ady = abs(dy)
                    if speed < abs(dx):
                        m[1] = (m[1] + (-speed if dx < 1 else speed)) & 0xFFFF
                    elif ady <= speed:
                        self.hit(m)
                        continue
                    if speed < ady:
                        m[2] = (m[2] + (-speed if dy < 1 else speed)) & 0xFFFF
                    m[6] = (s16(m[6]) - speed) & 0xFFFF
                    if s16(m[6]) < 1:
                        m[0] = -100

    def dump(self):
        for i in range(SLOTS):
            m = self.slots[i]
            self.lines.append("MS %d %s" % (i, " ".join(
                str(s16(v)) for v in m)))


def run_cli(fn, args):
    p = subprocess.run([BIN, ASSETS, "skill", fn] + args,
                       capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError("skill %s rc=%d: %s" % (fn, p.returncode,
                                                   p.stderr.strip()))
    return p.stdout.splitlines()


FAILS = []


def check(name, fn, env, extra=None):
    extra = dict(extra or {})
    args = []
    for k, v in extra.items():
        if k.startswith("u"):
            args.append("u=%d:%s:%d:%d" % (v[0], v[1], v[2], v[3]))
        elif k == "gtd":
            args.append("gtd=%d,%d,%d,%d" % v)
        else:
            args.append("%s=%s" % (k, v))
    for k, v in extra.items():
        if k.startswith("u"):
            ui, off, val, w = v
            rec = env.units[ui]
            offi = int(off, 0)
            if w == 2:
                rec[offi:offi + 2] = (val & 0xFFFF).to_bytes(2, "little")
            else:
                rec[offi] = val & 0xFF
    got = run_cli(fn, args)
    if fn == "put":
        tgt = None
        ti = extra.get("tgt", -1)
        if 0 <= ti < 4:
            tgt = env.units[ti]
        env.put(extra.get("id", -1), extra.get("p2", 1), tgt,
                extra.get("src", 0), extra.get("p5", 0))
    elif fn == "update":
        for _ in range(extra.get("n", 1)):
            env.update()
    elif fn == "clear":
        env.clear()
    elif fn == "search":
        env.lines.append("SLOT %d" % env.search())
    elif fn == "gtd":
        env.lines.append("GTD %d" % env.get_target_direction(
            *extra["gtd"]))
    env.dump()
    expected = env.lines
    if got != expected:
        FAILS.append(name)
        print("FALLA %s" % name)
        print("  cmd: %s skill %s %s" % (BIN, fn, " ".join(args)))
        for i in range(max(len(got), len(expected))):
            g = got[i] if i < len(got) else "<falta>"
            e = expected[i] if i < len(expected) else "<sobra>"
            if g != e:
                print("  linea %d: esperado '%s' obtenido '%s'" % (i, e, g))
    else:
        print("OK %s" % name)


def seed_ms(env):
    raw = b"".join(
        b"".join(int(v & 0xFFFF).to_bytes(2, "little") for v in slot)
        for slot in env.slots)
    return raw.hex()


def seeded(name, env, ticks=1, units=()):
    extra = {"ms": seed_ms(env), "dt": bytes(env.dt).hex(), "n": ticks}
    for i, (ui, off, val, w) in enumerate(units):
        extra["u%d" % i if i else "u"] = (ui, off, val, w)
    check(name, "update", env, extra)


class SkillObj:
    """Espejo del pool de objetos de skill (A3).
    Pool: 50 records de 0x5c; dword 0 = idx o -1. Counts: u32 por record.
    initSkillObject @0x6b838 hace memset + dword0=-1; release @0x6b928 es
    init SIN memset; getSkillObject @0x6b88c devuelve el primer record
    con dword0 < 0 y lo marca con su indice. checkCanUseSkillMap @0x4f440
    devuelve el byte *(0x11018c)."""

    SLOTS = 50
    STRIDE = 0x5C

    def __init__(self):
        self.pool = bytearray(self.SLOTS * self.STRIDE)
        self.counts = [0] * self.SLOTS
        self.active = 0
        self.flag = 0
        self.canuse = 0
        self._f = []
        self._c = []
        self.lines = []

    def seed(self, f=(), c=(), a=0, b=0, cu=0):
        for i, v in f:
            struct.pack_into("<i", self.pool, i * self.STRIDE, s32(v))
        for i, v in c:
            self.counts[i] = v & 0xFFFFFFFF
        self.active = a
        self.flag = b & 0xFF
        self.canuse = cu & 0xFF

    def init(self):
        self.pool = bytearray(self.SLOTS * self.STRIDE)
        for i in range(self.SLOTS):
            struct.pack_into("<i", self.pool, i * self.STRIDE, -1)
            self.counts[i] = 0
        self.active = 0
        self.flag = 0

    def get(self):
        for i in range(self.SLOTS):
            v = struct.unpack_from("<i", self.pool, i * self.STRIDE)[0]
            if v < 0:
                struct.pack_into("<i", self.pool, i * self.STRIDE, i)
                return i
        return -1

    def release(self):
        for i in range(self.SLOTS):
            struct.pack_into("<i", self.pool, i * self.STRIDE, -1)
            self.counts[i] = 0
        self.active = 0
        self.flag = 0


def run_skobj(fn, args):
    p = subprocess.run([BIN, ASSETS, "skobj", fn] + args,
                       capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError("skobj %s rc=%d: %s" % (fn, p.returncode,
                                                   p.stderr.strip()))
    return p.stdout.splitlines()


SKOBJ_FAILS = []


def so_check(name, fn, so):
    args = []
    for i, v in so._f:
        args.append("f=%d:%d" % (i, v))
    for i, v in so._c:
        args.append("c=%d:%d" % (i, v))
    if so.active:
        args.append("a=%d" % so.active)
    if so.flag:
        args.append("b=%d" % so.flag)
    if so.canuse:
        args.append("cu=%d" % so.canuse)
    so.seed(so._f, so._c, so.active, so.flag, so.canuse)

    if fn == "init":
        so.init()
    elif fn == "rel":
        so.release()
    elif fn == "get":
        r = so.get()
        so.lines = ["OBJ %d" % r]
    elif fn == "cnt":
        so.lines = ["CNT2 %d" % so.active]
    elif fn == "pst":
        so.lines = ["PST 1"]
    elif fn == "cu":
        so.lines = ["CANUSE %d" % so.canuse]
    if fn in ("init", "rel"):
        so.lines = []
    got = run_skobj(fn, args)
    want = list(so.lines)
    for i in range(SkillObj.SLOTS):
        first = struct.unpack_from("<i", so.pool, i * SkillObj.STRIDE)[0]
        want.append("R %d %d %d" % (i, first, so.counts[i]))
    want.append("CNT %d" % so.active)
    want.append("FL %d" % so.flag)
    if got != want:
        SKOBJ_FAILS.append(name)
        print("FALLA %s" % name)
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<sobra>"
            if g != w:
                print("  linea %d: esperado '%s' obtenido '%s'" % (i, w, g))
    else:
        print("OK %s" % name)


class Htl:
    """Espejo de hitTargetByLauncher @0x62560 (A3).
    unitIndex (0x11181c): dword 0 = pool-idx del atacante (lider);
    +0xa0 = lista de pool-idx de enemigos. unitIndexCount (0x111818):
    byte 1 = numero de enemigos (s8). Por cada enemigo vivo
    ((s8)u[0] != -1, u[0x96] != 4) con withinRange(px,py,u) <= r2:
    normalHitUnit(att, u) + flyMeToTheMoon(att, u, fly)."""

    def __init__(self):
        self.units = [bytearray(0x1e0) for _ in range(4)]
        self.counts = bytearray(4)
        self.index = bytearray(0x1e0)
        self.px = 0
        self.py = 0
        self.r2 = 0
        self.fly = 0
        self.writes = []

    @staticmethod
    def within_range(x1, y1, x2, y2):
        return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)

    def run(self):
        lines = []
        n = s8s(self.counts[1])
        att = self.units[struct.unpack_from("<I", self.index, 0)[0]]
        for i in range(n):
            pi = struct.unpack_from("<I", self.index, 0xa0 + i * 4)[0]
            u = self.units[pi]
            if s8s(u[0]) == -1 or u[0x96] == 4:
                continue
            if self.within_range(self.px, self.py,
                                 s16(u16rd(u, 0x92)),
                                 s16(u16rd(u, 0x94))) > self.r2:
                continue
            lines.append("NHIT %d %d" % (s8s(att[0]), s8s(u[0])))
            lines.append("FLY %d %d" % (s8s(u[0]), self.fly))
        return lines


HTL_FAILS = []


def htl_check(name, h):
    args = ["cu=%d" % h.counts[1], "ui=0:%d"
            % struct.unpack_from("<I", h.index, 0)[0],
            "px=%d" % h.px, "py=%d" % h.py, "r2=%d" % h.r2,
            "fly=%d" % h.fly]
    for i in range(16):
        pi = struct.unpack_from("<I", h.index, 0xa0 + i * 4)[0]
        if pi:
            args.append("ui=%d:%d" % (40 + i, pi))
    for ui, off, val, w in h.writes:
        args.append("u=%d:%s:%d:%d" % (ui, off, val, w))
        rec = h.units[ui]
        offi = int(off, 0)
        if w == 2:
            rec[offi:offi + 2] = (val & 0xFFFF).to_bytes(2, "little")
        else:
            rec[offi] = val & 0xFF
    got = run_cli("htl", args)
    want = h.run()
    slots = [[-100] + [0] * 9 for _ in range(SLOTS)]
    for i, m in enumerate(slots):
        want.append("MS %d %s" % (i, " ".join(str(s16(v)) for v in m)))
    if got != want:
        HTL_FAILS.append(name)
        print("FALLA %s" % name)
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<sobra>"
            if g != w:
                print("  linea %d: esperado '%s' obtenido '%s'" % (i, w, g))
    else:
        print("OK %s" % name)


def main():
    # 1. getTargetDirection @0x70da2 (casos: 7, 3, 4, 5).
    e = SkillEnv()
    check("gtd_diag", "gtd", e, {"gtd": (10, 10, 19, 19)})
    e = SkillEnv()
    check("gtd_izq", "gtd", e, {"gtd": (19, 19, 10, 10)})
    e = SkillEnv()
    check("gtd_arr", "gtd", e, {"gtd": (10, 19, 10, 10)})
    e = SkillEnv()
    check("gtd_abaj", "gtd", e, {"gtd": (10, 19, 19, 10)})

    # 2. put recto (tgt -1): ttl = u16@0x18 del shooter (id == -1, p5 = 0),
    #    dir = s8 u[0x97] del shooter.
    e = SkillEnv()
    check("put_recto", "put", e,
          {"id": -1, "p2": 1, "tgt": -1, "src": 0,
           "u": (0, "0x92", 189, 2), "u2": (0, "0x94", 189, 2),
           "u3": (0, "0x18", 200, 2)})

    # 3. put teledirigido: dir = getTargetDirection(shooter->target).
    e = SkillEnv()
    check("put_homing", "put", e,
          {"id": -1, "p2": 1, "tgt": 1, "src": 0,
           "u": (0, "0x92", 189, 2), "u2": (0, "0x94", 189, 2),
           "u3": (1, "0x92", 300, 2), "u4": (1, "0x94", 260, 2),
           "u5": (1, "0", 1, 1)})

    # 4. put con p5 = 1: p2 << 1 y ttl 0xb4.
    e = SkillEnv()
    check("put_p5", "put", e,
          {"id": -1, "p2": 3, "p5": 1, "tgt": -1, "src": 0,
           "u": (0, "0x92", 100, 2), "u2": (0, "0x94", 100, 2),
           "u3": (0, "0x18", 200, 2)})

    # 5. update recto: dir 1 = (+1, 0) x 14 px/tick; ttl baja de a 14.
    e = SkillEnv()
    e.dt = hexwrap("0000010000ff0000", 16)
    e.slots[0] = [-1, 100, 100, 0, -1, 0, 100, 14, 1, 0]
    seeded("update_recto", e, 2)

    # 6. update recto con ttl agotado: ttl 10 < paso 14 -> libre en 1 tick.
    e = SkillEnv()
    e.dt = hexwrap("0000010000ff0000", 16)
    e.slots[0] = [-1, 100, 100, 0, -1, 0, 10, 14, 1, 0]
    seeded("update_ttl", e, 1)

    # 7. update teledirigido: |dx| <= speed -> NHIT + rama a6==0 (-50,
    #    snap a px/py del target, FLY 0x12) y cnt a 0.
    e = SkillEnv()
    e.slots[0] = [-1, 100, 100, 0, 1, 0, 500, 14, 0, 0]
    e.units[1][0] = 1
    e.units[1][0x92:0x94] = (104).to_bytes(2, "little")
    e.units[1][0x94:0x96] = (100).to_bytes(2, "little")
    seeded("update_homing_hit", e, 1,
           units=[(1, "0x92", 104, 2), (1, "0x94", 100, 2),
                  (1, "0", 1, 1)])

    # 8. update teledirigido lejos: acerca 14 px por eje dominante.
    e = SkillEnv()
    e.slots[0] = [-1, 100, 100, 0, 1, 0, 500, 14, 0, 0]
    e.units[1][0] = 1
    e.units[1][0x92:0x94] = (200).to_bytes(2, "little")
    e.units[1][0x94:0x96] = (100).to_bytes(2, "little")
    seeded("update_homing_far", e, 1,
           units=[(1, "0x92", 200, 2), (1, "0x94", 100, 2),
                  (1, "0", 1, 1)])

    # 9. impacto en curso (-50): cnt 2 -> 1 tick lo libera (>2).
    e = SkillEnv()
    e.slots[0] = [-50, 100, 100, 0, -1, 0, 0, 14, 0, 2]
    seeded("update_m50", e, 1)

    # 10. teledirigido con ttl que llega a 0: libre.
    e = SkillEnv()
    e.slots[0] = [-1, 100, 100, 0, 1, 0, 14, 14, 0, 0]
    e.units[1][0] = 1
    e.units[1][0x92:0x94] = (400).to_bytes(2, "little")
    e.units[1][0x94:0x96] = (400).to_bytes(2, "little")
    seeded("update_ttl0", e, 1,
           units=[(1, "0x92", 400, 2), (1, "0x94", 400, 2),
                  (1, "0", 1, 1)])

    # 11. search: slot 0 ocupado -> SLOT 1; clear libera los 15.
    e = SkillEnv()
    e.slots[0][0] = -1
    check("search", "search", e, {"ms": seed_ms(e)})
    e = SkillEnv()
    e.slots[3][0] = -1
    e.slots[7][0] = -1
    check("clear", "clear", e)

    # 12. objetos de skill (A3): init/get/rel/cnt/pst/cu.
    so_check("so_get_sin_libres", "get", SkillObj())
    so = SkillObj()
    so._f = [(0, -1)]
    so_check("so_get_primero", "get", so)
    so = SkillObj()
    so._f = [(0, 0), (1, -1)]
    so_check("so_get_segundo", "get", so)
    so = SkillObj()
    so._f = [(49, -1)]
    so_check("so_get_ultimo", "get", so)
    so = SkillObj()
    so._f = [(0, 5)]
    so._c = [(1, 9)]
    so.active = 7
    so.flag = 3
    so_check("so_init_limpia", "init", so)
    so = SkillObj()
    so._f = [(0, 5)]
    so._c = [(1, 9)]
    so.active = 7
    so.flag = 3
    so_check("so_rel_limpia", "rel", so)
    so = SkillObj()
    so.active = 42
    so_check("so_cnt", "cnt", so)
    so_check("so_pst", "pst", SkillObj())
    so = SkillObj()
    so.canuse = 5
    so_check("so_cu", "cu", so)

    # 13. hitTargetByLauncher @0x62560 (A3): 2 enemigos en radio.
    h = Htl()
    h.counts[1] = 2
    struct.pack_into("<I", h.index, 0, 0)
    struct.pack_into("<I", h.index, 0xa0, 1)
    struct.pack_into("<I", h.index, 0xa4, 2)
    h.px, h.py, h.r2, h.fly = 100, 100, 40000, 7
    h.writes = [(1, "0", 1, 1), (1, "0x92", 110, 2), (1, "0x94", 100, 2),
                (2, "0", 2, 1), (2, "0x92", 140, 2), (2, "0x94", 100, 2)]
    htl_check("htl_en_radio", h)

    # 14. fuera de radio: solo el primero (dist2 900) recibe.
    h = Htl()
    h.counts[1] = 2
    struct.pack_into("<I", h.index, 0, 0)
    struct.pack_into("<I", h.index, 0xa0, 1)
    struct.pack_into("<I", h.index, 0xa4, 2)
    h.px, h.py, h.r2, h.fly = 100, 100, 1000, 3
    h.writes = [(1, "0", 1, 1), (1, "0x92", 130, 2), (1, "0x94", 100, 2),
                (2, "0", 2, 1), (2, "0x92", 200, 2), (2, "0x94", 100, 2)]
    htl_check("htl_fuera_radio", h)

    # 15. status 4 (muerto) se salta.
    h = Htl()
    h.counts[1] = 2
    struct.pack_into("<I", h.index, 0, 0)
    struct.pack_into("<I", h.index, 0xa0, 1)
    struct.pack_into("<I", h.index, 0xa4, 2)
    h.px, h.py, h.r2, h.fly = 0, 0, 0xf4240, 1
    h.writes = [(1, "0", 1, 1), (1, "0x96", 4, 1),
                (2, "0", 2, 1), (2, "0x92", 5, 2), (2, "0x94", 5, 2)]
    htl_check("htl_status4", h)

    # 16. slot vacio ((s8)u[0] == -1) se salta; count 0 no itera.
    h = Htl()
    h.counts[1] = 1
    struct.pack_into("<I", h.index, 0, 0)
    struct.pack_into("<I", h.index, 0xa0, 1)
    h.px, h.py, h.r2, h.fly = 0, 0, 0xf4240, 1
    h.writes = [(1, "0", 0xff, 1)]
    htl_check("htl_vacio", h)
    h = Htl()
    h.counts[1] = 0
    htl_check("htl_count0", h)

    # 17. getRotateDirection @0x70dfe: (dir+delta) s8 normalizado 0..7.
    def run_rdir(d, n):
        p = subprocess.run([BIN, ASSETS, "skill", "rdir",
                            "rd=%d" % d, "rn=%d" % n],
                           capture_output=True, text=True)
        if p.returncode != 0:
            raise RuntimeError("rdir rc=%d" % p.returncode)
        return p.stdout.splitlines()

    rdir_cases = [(5, 4, 1), (7, 2, 1), (0, -1, 7), (0, 1, 1),
                  (6, 4, 2), (2, -3, 7), (8, 0, 0), (-1, 1, 0),
                  (125, 6, 3), (3, -7, 4)]
    for d, n, want in rdir_cases:
        r = run_rdir(d, n)
        exp = ["RDIR %d" % want]
        if r != exp:
            HTL_FAILS.append("rdir_%d_%d" % (d, n))
            print("FALLA rdir %d %+d: esperado %s obtenido %s"
                  % (d, n, exp, r))
        else:
            print("OK rdir_%d_%+d" % (d, n))

    # 18. buffs de unidad (A3): initBuffStruct @0x7ba6c,
    #     updateBuffStruct @0x7ba7a, updateSkillBuff @0x67dd8.
    def run_buff(fn, seeds=(), n=1):
        args = []
        for off, val, w in seeds:
            args.append("b=%s:%d:%d" % (off, val, w))
        if n != 1:
            args.append("n=%d" % n)
        p = subprocess.run([BIN, ASSETS, "buff", fn] + args,
                           capture_output=True, text=True)
        if p.returncode != 0:
            raise RuntimeError("buff %s rc=%d: %s" % (fn, p.returncode,
                                                      p.stderr.strip()))
        return p.stdout.splitlines()

    def dump_want(recs, dels=()):
        lines = ["DELPET %d" % i for i in dels]
        for g, (base, cnt) in enumerate(((0xdc, 11), (0x160, 6),
                                         (0x1a8, 4))):
            for i in range(cnt):
                r = recs[base + i * 0xc:base + i * 0xc + 0xc]
                lines.append("B %d %d %d %d" % (
                    g * 100 + i, r[0],
                    int.from_bytes(r[4:8], "little", signed=True),
                    int.from_bytes(r[8:12], "little", signed=True)))
        return lines

    def buff_tick(recs, base, cnt):
        for i in range(cnt):
            b = base + i * 0xc
            if recs[b] != 0:
                c = int.from_bytes(recs[b + 4:b + 8], "little",
                                   signed=True) + 1
                recs[b + 4:b + 8] = (c & 0xffffffff).to_bytes(4, "little")
                if c >= int.from_bytes(recs[b + 8:b + 12], "little",
                                       signed=True):
                    buff_init_rec(recs, b)

    def buff_init_rec(recs, b):
        recs[b:b + 0xc] = bytes([0]) + bytes(3) + b"\xff\xff\xff\xff" \
            + bytes(4)

    def buff_check(name, fn, seeds=(), n=1):
        recs = bytearray(0x1e0)
        for off, val, w in seeds:
            offi = int(off, 0)
            recs[offi:offi + w] = (val & ((1 << (8 * w)) - 1)) \
                .to_bytes(w, "little", signed=(w == 4))
        dels = []
        if fn == "init":
            buff_init_rec(recs, 0xdc)
        elif fn == "upd":
            buff_tick(recs, 0xdc, 1)
            for _ in range(n - 1):
                buff_tick(recs, 0xdc, 1)
        elif fn == "unit":
            for _ in range(n):
                buff_tick(recs, 0xdc, 11)
                for i in range(6):
                    b = 0x160 + i * 0xc
                    if recs[b] != 0:
                        c = int.from_bytes(recs[b + 4:b + 8], "little",
                                           signed=True)
                        m = int.from_bytes(recs[b + 8:b + 12], "little",
                                           signed=True)
                        if c == m - 1:
                            dels.append(i)
                for i in range(6):
                    b = 0x160 + i * 0xc
                    if recs[b] != 0:
                        c = int.from_bytes(recs[b + 4:b + 8], "little",
                                           signed=True) + 1
                        recs[b + 4:b + 8] = (c & 0xffffffff)\
                            .to_bytes(4, "little")
                        if c >= int.from_bytes(recs[b + 8:b + 12],
                                               "little", signed=True):
                            buff_init_rec(recs, b)
                buff_tick(recs, 0x1a8, 4)
        got = run_buff(fn, seeds, n)
        want = dump_want(recs, dels)
        if got != want:
            HTL_FAILS.append(name)
            print("FALLA %s" % name)
            for i in range(max(len(got), len(want))):
                g = got[i] if i < len(got) else "<falta>"
                w = want[i] if i < len(want) else "<sobra>"
                if g != w:
                    print("  linea %d: esperado '%s' obtenido '%s'"
                          % (i, w, g))
        else:
            print("OK %s" % name)

    buff_check("buff_init", "init",
               seeds=[("0xdc", 1, 1), ("0xe0", 5, 4), ("0xe4", 8, 4)])
    buff_check("buff_upd", "upd",
               seeds=[("0xdc", 1, 1), ("0xe0", 5, 4), ("0xe4", 8, 4)])
    buff_check("buff_upd_expira", "upd",
               seeds=[("0xdc", 1, 1), ("0xe0", 6, 4), ("0xe4", 8, 4)],
               n=2)
    buff_check("buff_upd_inactivo", "upd",
               seeds=[("0xe0", 5, 4), ("0xe4", 8, 4)])
    buff_check("buff_unit_delpet", "unit",
               seeds=[("0x160", 1, 1), ("0x164", 2, 4),
                      ("0x168", 3, 4), ("0x16c", 1, 1),
                      ("0x170", 0, 4), ("0x174", 5, 4),
                      ("0xdc", 1, 1), ("0xe0", 0, 4), ("0xe4", 2, 4),
                      ("0x1a8", 1, 1), ("0x1ac", 1, 4),
                      ("0x1b0", 2, 4)])

    print("---")
    if FAILS or SKOBJ_FAILS or HTL_FAILS:
        print("FALLAS: %d -> %s" % (len(FAILS) + len(SKOBJ_FAILS)
                                    + len(HTL_FAILS),
                                    ", ".join(FAILS + SKOBJ_FAILS
                                              + HTL_FAILS)))
        return 1
    print("TODO OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
