#!/usr/bin/env python3
"""Golden test del sistema de eventos (loadEvent/putEvent/runEvent/checkEvent/
runResult; docs/contract_events.md).

Referencia independiente en Python del formato REAL extraido del binario:
  - Bloque de eventos del mapData en offset 17 + 4*w*h:
    [count u8] -> count x [n u8][n u16 LE]; record de 10*n shorts:
    trig s[0..5], ncond s[6], limit s[7+ncond*10], condiciones s[8..8+ncond*10),
    instrucciones s[8+ncond*10..+limit*10) (10 shorts c/u).
  - getStatusValue @0x3471c (tabla pura; identidad fuera de 0x15..0x3a).
  - checkEvent @0x34890 con estado a cero + dispatcher runResult @0x362ec.

Se compara contra el port C (modos `events`, `eventsim`) para los 278 mapData.
"""
import glob
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

# getStatusValue @0x3471c: casos 0x15..0x3a (identidad fuera de rango).
SV_TAB = {
    0x15: 0x19, 0x16: 0x1E, 0x17: 0x23, 0x18: 0x28, 0x19: 0x2D, 0x1A: 0x32,
    0x1B: 0x3C, 0x1C: 0x46, 0x1D: 0x4B, 0x1E: 0x50, 0x1F: 0x5A, 0x20: 100,
    0x21: 200, 0x22: 0xFA, 0x23: 0x96 << 1, 0x24: 200 << 1, 0x25: 0xFA << 1,
    0x26: 0x96 << 2, 0x27: 0xAF << 2, 0x28: 200 << 2, 0x29: 0xE1 << 2,
    0x2A: 0xFA << 2, 0x2B: 1500, 0x2C: 2000, 0x2D: 3000, 0x2E: 4000,
    0x2F: 5000, 0x30: 6000, 0x31: 7000, 0x32: 8000, 0x33: 9000, 0x34: 10000,
    0x35: 15000, 0x36: 20000, 0x37: 30000, 0x38: 100000, 0x39: 150000,
    0x3A: 300000,
}


def sv(i):
    return SV_TAB.get(i, i) if 0x15 <= i <= 0x3A else i


def s16(v):
    return ((v & 0xFFFF) ^ 0x8000) - 0x8000


def s8(v):
    return ((v & 0xFF) ^ 0x80) - 0x80


def op_cmp(op, left, right):
    return {0: left == right, 1: left != right, 2: left >= right,
            3: left > right, 4: left <= right, 5: left < right}.get(op, True)


class Op:
    __slots__ = ("type", "b", "c", "op", "d", "e", "a", "f", "g")


class Rec:
    __slots__ = ("trig", "ncond", "limit", "conds", "instrs", "raw")


def parse_events(d):
    """Parser de referencia del bloque de eventos. None si es invalido."""
    w, h = d[1], d[2]
    p = 17 + 4 * w * h
    if p >= len(d):
        return None
    cnt = d[p]
    p += 1
    recs = []
    for _ in range(cnt):
        n = d[p]
        p += 1
        if p + n * 2 > len(d) or n < 8:
            return None
        s = list(struct.unpack_from("<%dh" % n, d, p))
        p += n * 2
        ncond = s[6]
        if ncond < 0 or ncond > 12 or 7 + ncond * 10 >= n:
            return None
        limit = s[7 + ncond * 10]
        if limit < 0 or limit > 16 or 8 + (ncond + limit) * 10 > n:
            return None
        r = Rec()
        r.trig = s[0:6]
        r.ncond = ncond
        r.limit = limit
        r.raw = s

        def mk(o):
            x = Op()
            (x.type, x.b, clo, chi, x.op, x.d, x.e, x.a, x.f, x.g) = o
            x.c = (clo & 0xFFFF) | ((chi & 0xFFFF) << 16)
            return x

        r.conds = [mk(s[8 + 10 * j:18 + 10 * j]) for j in range(ncond)]
        base = 8 + ncond * 10
        r.instrs = [mk(s[base + 10 * j:base + 10 + 10 * j]) for j in range(limit)]
        recs.append(r)
    if p != len(d):
        return None
    return recs


def check_event(rec, with_alerts):
    """checkEvent @0x34890 con estado a cero (todos los hooks a 0)."""
    alerts = []
    for c in rec.conds:
        right = sv(c.f)
        t = c.type
        if t == 3:
            if not op_cmp(c.op, 0, c.a):
                return False, alerts
        elif t in (4, 6, 0x12):
            if not op_cmp(c.op, 0, right):
                return False, alerts
        elif t == 8:
            if c.b == 0:
                if 2 <= c.op <= 5 and not op_cmp(c.op, 0, right):
                    return False, alerts
            elif c.b == 4:
                if c.op in (2, 5) and not op_cmp(c.op, 0, right):
                    return False, alerts
            elif c.b == 10:
                if c.op == 0:      # isRecipeAll()==0 -> falla
                    return False, alerts
            elif c.b == 11:
                if c.op == 0:      # isCardAll()==0 -> falla
                    return False, alerts
        elif t == 0x11:
            if c.op in (2, 4, 5) and not op_cmp(c.op, 0, right):
                return False, alerts
        elif t in (0x16, 0x19):
            if c.op == 0 and 0 != (1 if right == 0 else 0):
                return False, alerts
        elif t == 0x1A:
            if c.op == 0 and 0 != c.b:
                return False, alerts
        elif t == 0x1B:
            if with_alerts and c.b in (0, 1, 2):
                need = right
                if c.op == 2:
                    if 0 < need:
                        alerts.append((need, {0: 6, 1: 0xD, 2: 0xC}[c.b]))
                        return False, alerts
                elif c.op == 5:
                    if need <= 0:
                        return False, alerts
        elif t == 0x22:
            if c.op == 0 and c.b == 1:
                return False, alerts
    return True, alerts


def dump_ref(map_id, d):
    """Referencia del modo `events <mapId>`."""
    recs = parse_events(d)
    if recs is None:
        return None
    out = ["EV %d %d" % (map_id, len(recs))]
    for i, r in enumerate(recs):
        out.append("R %d trig %s ncond %d limit %d" %
                   (i, " ".join(str(t) for t in r.trig), r.ncond, r.limit))
        for j, o in enumerate(r.conds):
            out.append("C %d %d %d %d %u %d %d %d %d %d %d" %
                       (i, j, o.type, o.b, o.c & 0xFFFFFFFF, o.op, o.d, o.e,
                        o.a, o.f, o.g))
        for j, o in enumerate(r.instrs):
            out.append("I %d %d %d %d %u %d %d %d %d %d %d" %
                       (i, j, o.type, o.b, o.c & 0xFFFFFFFF, o.op, o.d, o.e,
                        o.a, o.f, o.g))
    return "\n".join(out) + "\n"


def run_result_ref(rec, out):
    """Dispatcher runResult @0x362ec con hooks de log (estado a cero)."""
    for counter in range(rec.limit):
        ins = rec.instrs[counter]
        ident = ins.b - 3
        c16 = s16(ins.c & 0xFFFF)
        if ident == 0:
            if ins.d != 0:
                continue
            out.append("QUEST %d %d" % (c16, s8(ins.f)))
        elif ident == 1:
            if 0 <= ins.d <= 2:
                out.append("FLAG %d %d %d" % (c16, ins.d, ins.f & 0xFFFF))
        elif ident == 3:
            out.append("ITEM %d %d %d" % (ins.d, c16, sv(ins.f)))
        elif ident == 5:
            out.append("REWARD %d %d %d" % (ins.d, c16, sv(ins.f)))
        elif ident == 7:
            if ins.d != 0:
                continue
            if (ins.c & 0xFFFF) == 0:
                out.append("DIALOG %d" % (ins.f & 0xFFFF))
            elif (ins.c & 0xFFFF) in (10, 11):
                # C==10 (0x36a68) y C==11 (0x36a80) comparten el prefijo
                # globals[143]=(s16)F @0x36a6a (ldrsh r0 + bl 0x7baf4); C==11
                # ademas setUnitStatus(leader,0) @0x68df0 + setCutScene
                # @0x3516c (hook on_cutscene, sin salida en eventsim).
                out.append("FLAG 143 0 %d" % (ins.f & 0xFFFF))
            else:
                out.append("UI %d %d" % (c16, ins.f & 0xFFFF))
        elif ident == 8:
            out.append("GROUP %d %d" % (1 if ins.d == 1 else 0, c16))
        elif ident == 11:
            if c16 != 0:
                continue
            # teleport @0x3639a (ELF 0x2639a): nextFieldMap = op (strh
            # @0x363b6); el hook recibe (op, D, A) = (map_id, tx, ty).
            out.append("TELEPORT %d %d %d" % (ins.op, ins.d, ins.a))
        elif ident == 15:
            out.append("VAR %d %d" % (c16, sv(ins.f)))
        elif ident == 19:
            if ins.d == 1:
                out.append("FLAG %d 3 1" % c16)
                out.append("ALERT %d 15" % c16)
        elif ident == 22:
            if ins.d == 1:
                out.append("FLAG %d 3 1" % c16)
                out.append("ALERT %d 16" % c16)
        elif ident == 25:
            if ins.d == 0:
                out.append("ALERT %d 14" % c16)
        elif ident in (26, 27, 30):
            out.append("LOG %d %d %d" % (ident, ins.c - (1 << 32)
                                         if ins.c >> 31 else ins.c, ins.f))


def sim_ref(map_id, d):
    """Referencia del modo `eventsim <mapId>` (ring/matching/gate a nivel de
    byte, como el struct crudo del motor)."""
    recs = parse_events(d)
    if recs is None:
        return None
    out = ["SIM %d %d" % (map_id, len(recs))]

    raw = bytearray(0x20000)
    for r in recs:
        if r.trig[0] != 2:
            continue
        idx = r.trig[3] * 0x33 + r.trig[4]
        if idx < 0 or idx >= 0x8000:
            continue
        if r.trig[1] == 0:
            # RE-TRAZADO u310 (c05 §34): el binario escanea shorts crudos
            # rec[ncond*10 - 1 + 10*j] == 0xE (off-by-one: cond[ncond-1].b
            # para j=0, instr[j-1].b para j>=1; no llega a
            # instr[limit-1].b). Con ncond==0 el short -1 cae fuera del
            # record -> skip (divergencia documentada).
            ncond = r.ncond if r.ncond >= 0 else 0
            hit = False
            for j in range(r.limit):
                o = ncond * 10 - 1 + 10 * j
                if 0 <= o < len(r.raw) and r.raw[o] == 0xE:
                    hit = True
                    break
            if hit:
                off = 2 + (idx + 0x196C) * 2
                raw[off] = 200 & 0xFF
                raw[off + 1] = 200 >> 8
        elif r.trig[1] == 2 and r.trig[3] >= 0 and r.trig[4] >= 0:
            raw[0x4728 + 4 + idx] = 0x7F
    for i in range(0x8000):
        v = raw[2 + i * 2] | (raw[3 + i * 2] << 8)
        if v:
            out.append("GATEW %d %d" % (i, v))
    for i in range(0x8000):
        if raw[0x4728 + 4 + i] == 0x7F:
            out.append("GATEG %d" % i)

    for i, r in enumerate(recs):
        p2 = (r.trig[1] & 0xFFFF) | ((r.trig[2] & 0xFFFF) << 8)
        p4 = (r.trig[4] & 0xFFFF) | ((r.trig[5] & 0xFFFF) << 8)
        slot = [r.trig[0] & 0xFFFF, p2 & 0xFFFF, (p2 >> 8) & 0xFFFF,
                r.trig[3] & 0xFFFF, p4 & 0xFFFF, (p4 >> 8) & 0xFFFF]
        lines = []
        matches = 0
        for k, rk in enumerate(recs):
            if any(s16(a) != s16(b) for a, b in zip(slot, rk.trig)):
                continue
            ok, alerts = check_event(rk, True)
            if not ok:
                continue
            matches += 1
            if matches <= 256:
                for a in alerts:
                    lines.append("ALERT %d %d" % a)
                run_result_ref(rk, lines)
        out.extend(lines)
        out.append("PUT %d -> %d matches" % (i, matches))
    return "\n".join(out) + "\n"


def c_run(args):
    r = subprocess.run([BIN, ASSETS] + args, capture_output=True, timeout=60)
    return r.stdout.decode() if r.returncode == 0 else None


def main():
    fails = 0

    # 1) getStatusValue (event_get_status_value @0x3471c).
    want = "".join("SV %d %d\n" % (i, sv(i)) for i in range(0x41))
    got = c_run(["events"])
    if got != want:
        fails += 1
        print("FALLO getStatusValue: ref %d B vs C %s" %
              (len(want), "None" if got is None else "%d B" % len(got)))
    else:
        print("OK getStatusValue (0..0x40)")

    total = ok = 0
    for path in sorted(glob.glob(os.path.join(ASSETS, "mapData", "mapData_*.dat"))):
        map_id = int("".join(c for c in os.path.basename(path) if c.isdigit()))
        d = open(path, "rb").read()
        for mode, ref in (("events", dump_ref(map_id, d)),
                          ("eventsim", sim_ref(map_id, d))):
            total += 1
            got = c_run([mode, str(map_id)])
            if ref is None:
                print("FALLO %s %d: parse de referencia invalido" % (mode, map_id))
                fails += 1
                continue
            if got != ref:
                fails += 1
                rl, gl = ref.splitlines(), (got or "").splitlines()
                diff = next((k for k in range(min(len(rl), len(gl)))
                             if rl[k] != gl[k]), min(len(rl), len(gl)))
                print("FALLO %s %d: linea %d\n  ref: %s\n  C  : %s" %
                      (mode, map_id, diff,
                       rl[diff] if diff < len(rl) else "<eof>",
                       gl[diff] if diff < len(gl) else "<eof>"))
            else:
                ok += 1
    print("mapas: %d/%d volcados iguales" % (ok, total))
    print("RESULTADO: %s" % ("FALLO" if fails else "OK"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
