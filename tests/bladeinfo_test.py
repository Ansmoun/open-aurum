#!/usr/bin/env python3
"""Golden u-BM5.83/u-BM5.84: cluster menú blade / skill-info
(contract_combate §2 y §3).

Espejo Python INDEPENDIENTE de blade_info_* (blade.c): 1:1 con el
trazado capstone fresco (ELF 0x29974/0x32810/0x32c9c/0x32d48 y
0x32da4, GOT base 0x79eb4). Construye el driver C en 2 configs
(cc -O2 base + ASAN/UBSan) y compara la salida hook a hook.

Erratas documentadas respecto al contrato §2 (ver ESTADO-BRAVO
u-BM5.83):
- §2.2 paso 8: solo v0 (KEY_160) se divide por 10; v1 va RAW.
- §2.2 paso 9: color 0xfee86d en AMBAS ramas de y=0x9a (r3=0xf0).
- §2.2 paso 10: skillId2 > 5 NO deja la fila vacia: drawSimpleText con
  el tmpBuffer sin limpiar (texto previo).
- §2.2 paso 11: el orden de stack del texto peso es [sp]=3, [sp+4]=2
  (el contrato decia sp[0]=2) y el 7º arg es el literal 0x4348b.

Erratas del contrato §3 (u-BM5.84, ver ESTADO-BRAVO u-BM5.84):
- paso 6: el titulo usa el nivel CRUDO, no lvlEff (se computa despues).
- paso 6: drawSimpleText del titulo recibe 0xffffff, no 0.
- paso 7: la fila de nivel usa el nivel CRUDO, no lvlEff.
- pasos 9/12: el selector de formula ACTIVA de ambas explicaciones es
  (s16)rec[+4] (SKILL_DATA), no det[+4] de ACTIVE detail.
- pasos 7/12: los checks de locale leen *(0x79de8), no game_locale
  0x793e8.
- paso 12: lvl+1 se trunca a u8/s8; el titulo usa lvl+1 crudo.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "tests")
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(TESTS, "bladeinfo_golden")


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def csprintf(fmt, *args):
    if "%" in fmt:
        return fmt % args
    return fmt


class Mirror:
    def __init__(self):
        self.qs = [0] * 0x50
        self.lvl = [0] * 8
        self.pts = [0] * 32
        self.sb = 0
        self.si = 0
        self.si2 = 0
        self.bkey = 0
        self.kc = 0
        self.sum = [0] * (6 * 0xA)
        self.sd = 0
        self.loc = 0
        self.cx = 0
        self.sh = 0
        self.icons = {}
        self.gp = {}
        self.bd = [0] * 10
        self.bs = 0
        self.cpr = 0
        self.rtp = 0
        self.tev = [0, 0]
        self.asl = [0] * 0x80
        self.msl = [0] * 0x80
        self.sdt = [0] * 0xA00
        self.ad = {}
        self.pd = {}
        self.gad = 0
        self.gpd = 0
        self.ui = 0
        self.lb = 0
        self.tmp = ""
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "si":
            self.si = int(t[1], 0)
        elif c == "si2":
            self.si2 = int(t[1], 0)
        elif c == "bkey":
            self.bkey = int(t[1], 0)
        elif c == "kc":
            self.kc = int(t[1], 0)
        elif c == "lv":
            self.lvl[int(t[1], 0)] = int(t[2], 0) & 0xFF
        elif c == "pt":
            self.pts[int(t[1], 0) * 4] = int(t[2], 0) & 0xFF
        elif c == "qs":
            row = int(t[1], 0)
            self.qs[row * 0xA] = int(t[2], 0) & 0xFF
            self.qs[row * 0xA + 2] = int(t[3], 0) & 0xFF
            self.qs[row * 0xA + 3] = (int(t[3], 0) >> 8) & 0xFF
        elif c == "sum":
            row = int(t[1], 0)
            step = int(t[2], 0)
            skill = int(t[3], 0)
            self.sum[row * 0xA + 2] = step & 0xFF
            self.sum[row * 0xA + 3] = (step >> 8) & 0xFF
            self.sum[row * 0xA + 8] = skill & 0xFF
            self.sum[row * 0xA + 9] = (skill >> 8) & 0xFF
        elif c == "sd":
            self.sd = int(t[1], 0)
        elif c == "loc":
            self.loc = int(t[1], 0)
        elif c == "cx":
            self.cx = int(t[1], 0)
        elif c == "sh":
            self.sh = int(t[1], 0)
        elif c == "icon":
            self.icons[int(t[1], 0)] = int(t[2], 0)
        elif c == "gp":
            self.gp[int(t[1], 0)] = int(t[2], 0)
        elif c == "bd":
            self.bd[int(t[1], 0)] = int(t[2], 0)
        elif c == "bs":
            self.bs = int(t[1], 0)
        elif c == "cpr":
            self.cpr = int(t[1], 0)
        elif c == "rtp":
            self.rtp = int(t[1], 0)
        elif c == "tev":
            self.tev = [int(t[1], 0), int(t[2], 0)]
        elif c == "asl":
            self.asl[int(t[1], 0)] = int(t[2], 0) & 0xFF
        elif c == "msl":
            self.msl[int(t[1], 0)] = int(t[2], 0) & 0xFF
        elif c == "skr":
            row = int(t[1], 0)
            off = int(t[2], 0)
            v = int(t[3], 0)
            o = row * 0x1A + off
            self.sdt[o] = v & 0xFF
            self.sdt[o + 1] = (v >> 8) & 0xFF
        elif c == "ad":
            row = int(t[1], 0)
            self.ad.setdefault(row, {})[int(t[2], 0)] = int(t[3], 0)
        elif c == "pd":
            row = int(t[1], 0)
            self.pd.setdefault(row, {})[int(t[2], 0)] = \
                int(t[3], 0) & 0xFF
        elif c == "ui":
            self.ui = s16(int(t[1], 0))
        elif c == "lb":
            self.lb = int(t[1], 0)
        elif c == "gad":
            self.gad = int(t[1], 0)
        elif c == "gpd":
            self.gpd = int(t[1], 0)
        elif c == "call":
            if t[1] == "r":
                self.out.append("REG %d" % self.check_regist(int(t[2], 0)))
            elif t[1] == "d":
                self.draw()
            elif t[1] == "k":
                self.key()
            elif t[1] == "t":
                self.touch()
            elif t[1] == "s":
                self.draw_s(int(t[2], 0), int(t[3], 0), int(t[4], 0))
        elif c == "dump":
            self.out.append("D SB %d SI %d SI2 %d"
                            % (self.sb, self.si, self.si2))
            self.out.append("L " + " ".join(
                str(s8(self.lvl[j])) for j in range(6)))
            self.out.append("P " + " ".join(
                str(self.pts[j * 4]) for j in range(6)))

    def check_regist(self, skill_id):
        for off in range(0, 0x50, 0xA):
            if s8(self.qs[off]) == 3 and \
                    s16(self.qs[off + 2] | (self.qs[off + 3] << 8)) == \
                    skill_id:
                return 1
        return 0

    def step_of(self, idx):
        return s16(self.sum[idx * 0xA + 2]
                   | (self.sum[idx * 0xA + 3] << 8))

    def skill2_of(self, idx):
        return s16(self.sum[idx * 0xA + 8]
                   | (self.sum[idx * 0xA + 9] << 8))

    def tx(self, txt, x, y, color, al, f, shadow):
        self.out.append("TX %d %d %d %d %d %d|%s"
                        % (x, y, color, al, f, shadow,
                           txt.replace("\n", "\\n")))

    def draw(self):
        idx = s8(self.si)
        cx = self.cx
        self.out.append("FT 1")
        self.out.append("DI %d %d %d %d %d"
                        % (self.gp.get(0x8C, 0), cx + 0xC, 0x30, 0, 0))
        self.out.append("SI %d %d %d %d %d %d %d %d %d"
                        % (cx + 0xF, 0x33, 0x12, 0x12,
                           self.icons.get(self.sd, 0),
                           0x276 + idx * 0x12, 0, 0, 0))
        lvl = s8(self.lvl[idx])
        name = "BN%d" % idx
        self.out.append("LOC %s" % name)
        if self.loc == 2:
            self.tmp = "%s\n(STEP %d)" % (name, lvl)
        else:
            self.tmp = "%s (STEP %d)" % (name, lvl)
        self.tx(self.tmp, cx + 0xF, 0x36, 0xB4, 3, 0, 0xFFFFFF)
        step = self.step_of(idx)
        cn = "CN%d" % step
        if self.loc == 2:
            self.out.append("LOC %s" % cn)
            self.out.append("BDV %d %d" % (idx, 9))
            self.tmp = "%s LV %d" % (cn, self.bd[9])
        else:
            self.out.append("LOC KEY_STR_171")
            self.out.append("LOC %s" % cn)
            self.out.append("BDV %d %d" % (idx, 9))
            self.tmp = "%s [%s] LV %d" % ("KEY_STR_171", cn, self.bd[9])
        self.tx(self.tmp, cx + 0xF, 0x5E, 0xF0, 3, 0, 0x12C709)
        for w in (3, 4, 5):
            self.out.append("BDV %d %d" % (idx, w))
        self.tmp = "ATK:%d DEF:%d HP:%d" % (self.bd[3], self.bd[4],
                                            self.bd[5])
        self.tx(self.tmp, cx + 0xF, 0x72, 0xF0, 3, 0, 0xFFFFFF)
        self.out.append("LOC KEY_STR_161")
        self.out.append("BDV %d %d" % (idx, 1))
        self.out.append("LOC KEY_STR_160")
        self.out.append("BDV %d %d" % (idx, 0))
        v1 = self.bd[1]
        v0 = cdiv(self.bd[0], 0xA)
        self.tmp = "%s [%d] %s [%d sec]" % ("KEY_STR_161", v1,
                                            "KEY_STR_160", v0)
        self.tx(self.tmp, cx + 0xF, 0x86, 0xF0, 3, 0, 0xFFFFFF)
        sid2 = self.skill2_of(idx)
        if self.loc == 2:
            self.tx("SKN%d" % sid2, cx + 0xF, 0x9A, 0xF0, 3, 0, 0xFEE86D)
        else:
            self.out.append("LOC KEY_STR_162")
            self.out.append("LOC SKN%d" % sid2)
            self.tmp = "%s [%s]" % ("KEY_STR_162", "SKN%d" % sid2)
            self.tx(self.tmp, cx + 0xF, 0x9A, 0xF0, 3, 0, 0xFEE86D)
        if 0 <= sid2 <= 5:
            flags = 1 << sid2
            self.out.append("LOC SKE%d" % sid2)
            self.out.append("BSV %d" % idx)
            if flags & 0x24:
                self.tmp = "%s [%d]" % ("SKE%d" % sid2, self.bs)
            elif flags & 0x1B:
                self.tmp = "%s [%d%s]" % ("SKE%d" % sid2, self.bs, "%")
        self.tx(self.tmp, cx + 0xF, 0xAE, 0xDC, 3, 0, 0xFEE86D)
        self.out.append("LOC KEY_STR_167")
        self.out.append("BDV %d %d" % (idx, 8))
        self.tmp = "%s : %d" % ("KEY_STR_167", self.bd[8])
        self.tx(self.tmp, cx + 0xE1, 0xC2, 0xF0, 3, 2, 0x4348B)
        lvl = s8(self.lvl[idx])
        self.out.append("LOC BN%d" % idx)
        bname = "BN%d" % idx
        if lvl <= 0x13:
            self.out.append("LOC KEY_STR_169")
            self.tmp = "%s %s" % (bname, "KEY_STR_169")
            color = 0xFEE86D
        else:
            self.out.append("LOC KEY_STR_170")
            self.tmp = "%s %s" % (bname, "KEY_STR_170")
            color = 0x878181
        self.tx(self.tmp, cx + 0xF, 0xD6, 0xDC, 3, 0, color)
        self.out.append("DI %d %d %d %d %d"
                        % (self.gp.get(0xC0, 0), cx + 0x78,
                           self.sh - 0x3C, 1, 0))
        self.out.append("SC %d" % 0x443419)
        self.out.append("TH %d %d %d %s"
                        % (cx + 0x78, self.sh - 0x30, 4, "KEY_STR_259"))

    def key(self):
        if self.bkey == 0:
            return
        kc = self.kc
        if kc != -5:
            if kc + 5 > 0:
                if kc == 0x30:
                    self.close()
                    return
                if kc != 0x35:
                    return
            else:
                if kc != -0x10:
                    return
                self.close()
                return
        idx2 = self.si2
        idx = s8(self.si)
        if idx2 == 3:
            self.sb = self.si & 0xFF
            self.out.append("PT 0")
        else:
            lvl = s8(self.lvl[idx])
            if lvl > 1:
                self.lvl[idx] = (lvl - 1) & 0xFF
                p = self.pts[idx * 4]
                self.pts[idx * 4] = (p + 1) & 0xFF
        self.out.append("PLAY 27 0")

    def close(self):
        self.out.append("PT 0")
        self.out.append("PLAY 28 0")

    def touch(self):
        self.out.append("RTP")
        if self.rtp != 0:
            return
        y = self.sh - 0x41
        self.out.append("CPR %d %d %d %d %d %d"
                        % (self.tev[0], self.tev[1], 0x136, y,
                           0x64, 0x23))
        if self.cpr == 0:
            return
        self.sb = self.si & 0xFF
        self.out.append("PT 0")
        self.out.append("PLAY 27 %d" % self.rtp)

    def rec16(self, skill_idx, off):
        b = self.sdt
        o = skill_idx * 0x1A + off
        return s16(b[o] | (b[o + 1] << 8))

    def exp_args(self, skill_idx, detail, tipo, lvl):
        """Formula de la explicacion (contrato §3 pasos 9/12): el
        selector ACTIVO es (s16)rec[+4]; sprintf recibe 2 args en las
        ramas activa sel!=0 y pasiva en rango 0x58..0x60."""
        exp = "FEX%d" % skill_idx
        self.out.append("LOC %s" % exp)
        if tipo == 0:
            sel = self.rec16(skill_idx, 4)
            det = self.ad.get(detail, {})
            a2 = lvl * det.get(6, 0) + det.get(8, 0)
            if sel == 0:
                return a2, det.get(8, 0), exp
            a1 = cdiv(lvl * det.get(0xA, 0) + det.get(0xC, 0), 0x12)
            return a1, a2, exp
        pb = self.pd.get(detail, {})
        if 0 <= skill_idx - 0x58 <= 8:
            a1 = lvl * s8(pb.get(1, 0)) + s8(pb.get(2, 0))
            a2 = lvl * s8(pb.get(3, 0)) + s8(pb.get(4, 0))
            return a1, a2, exp
        return lvl * s8(pb.get(1, 0)) + s8(pb.get(2, 0)), \
            s8(pb.get(2, 0)), exp

    def draw_s(self, x, y, skill_idx):
        tipo = self.rec16(skill_idx, 0)
        if tipo == 0:
            self.out.append("GAD %d" % skill_idx)
            detail = self.gad
        else:
            self.out.append("GPD %d" % skill_idx)
            detail = self.gpd
        self.out.append("BIW %d %d %d" % (x, y, 1))
        self.out.append("DI %d %d %d %d %d"
                        % (self.gp.get(0x8C, 0), x + 5, y + 0x10, 0, 0))
        self.out.append("SI %d %d %d %d %d %d %d %d %d"
                        % (x + 8, y + 0x13, 0x12, 0x12,
                           self.icons.get(tipo, 0),
                           self.rec16(skill_idx, 2) * 0x12, 0, 0, 0))
        self.out.append("SC %d" % 0xFFFFFF)
        lvl = s8(self.msl[skill_idx])
        add = s8(self.asl[skill_idx])
        name = "KN%d" % skill_idx
        self.out.append("LOC %s" % name)
        if add > 0:
            self.tmp = "%s (%d/%d) + %d" % (name, lvl,
                                            self.rec16(skill_idx, 0x10),
                                            add)
        else:
            self.tmp = "%s (%d/%d)" % (name, lvl,
                                       self.rec16(skill_idx, 0x10))
        self.tx(self.tmp, x + 0x24, y + 0x16, 0xB9, 5, 0, 0xFFFFFF)
        raw = self.msl[skill_idx]
        lvl_eff = s8(raw if raw != 0 else 1)
        lb = self.lb
        self.out.append("SC %d" % 0x12C709)
        if add > 0:
            if lb == 2:
                self.tmp = "Lv%d + %d" % (lvl, add)
            else:
                self.out.append("LOC %s" % name)
                self.tmp = "%s Lv%d + %d" % (name, lvl, add)
        elif lvl != 0:
            if lb == 2:
                self.tmp = "Lv%d" % lvl
            else:
                self.out.append("LOC %s" % name)
                self.tmp = "%s Lv%d" % (name, lvl)
        if add > 0 or lvl != 0:
            self.out.append("GLS %d %d %d %s"
                            % (x + 6, y + 0x41, 0, self.tmp))
        det = self.ad.get(detail, {})
        if tipo == 0:
            self.out.append("SC %d" % 0xFFFF)
            self.tmp = "MP %d" % (lvl_eff * det.get(2, 0) +
                                  det.get(4, 0))
            self.out.append("GLS %d %d %d %s"
                            % (x + 0xC9, y + 0x41, 2, self.tmp))
        self.out.append("SC %d" % 0xFFFFFF)
        a1, a2, exp = self.exp_args(skill_idx, detail, tipo, lvl_eff)
        self.tmp = csprintf(exp, a1, a2)
        self.tx(self.tmp, x + 6, y + 0x55, 0xD7, 5, 0, 0xFFFFFF)
        if lvl == 0:
            req = self.rec16(skill_idx, 0x12)
            self.out.append("SC %d"
                            % (0xFF0000 if req > self.ui else 0xFFFFFF))
            self.out.append("LOC KEY_STR_109")
            self.tmp = "%s: %d" % ("KEY_STR_109", req)
            self.out.append("GLS %d %d %d %s"
                            % (x + 0x5D, y + 0xAA, 1, self.tmp))
        req_skill = self.rec16(skill_idx, 0x14)
        req_lvl = self.rec16(skill_idx, 0x16)
        my_req = s8(self.msl[req_skill]) if req_skill >= 0 else 0
        if req_skill >= 0 and my_req < req_lvl:
            rn = "KN%d" % req_skill
            self.out.append("SC %d" % 0xFF0000)
            self.out.append("LOC %s" % rn)
            self.out.append("LOC KEY_STR_110")
            self.tmp = "%s (LV %d) %s" % (rn, req_lvl, "KEY_STR_110")
            self.out.append("GLS %d %d %d %s"
                            % (x + 0x5D, y + 0xBE, 1, self.tmp))
        if lvl > 0 and lvl < self.rec16(skill_idx, 0x10):
            lvl_next = s8((lvl + 1) & 0xFF)
            self.out.append("SC %d" % 0x12C709)
            if lb == 2:
                self.tmp = "Lv%d" % (lvl + 1)
            else:
                self.out.append("LOC %s" % name)
                self.tmp = "%s Lv%d" % (name, lvl + 1)
            self.out.append("GLS %d %d %d %s"
                            % (x + 6, y + 0x8C, 0, self.tmp))
            if tipo == 0:
                self.out.append("SC %d" % 0xFFFF)
                self.tmp = "MP %d" % (lvl_next * det.get(2, 0) +
                                      det.get(4, 0))
                self.out.append("GLS %d %d %d %s"
                                % (x + 0xC9, y + 0x8C, 2, self.tmp))
            self.out.append("SC %d" % 0xFFFFFF)
            a1, a2, exp = self.exp_args(skill_idx, detail, tipo,
                                        lvl_next)
            self.tmp = csprintf(exp, a1, a2)
            self.tx(self.tmp, x + 6, y + 0xA0, 0xD7, 5, 0, 0xFFFFFF)


def run_case(name, lines, mir, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode,
                                              r.stderr))
        return False
    exp = []
    mir.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            mir.cmd(t)
    got = [x for x in r.stdout.splitlines() if x.strip()]
    if got != exp:
        for i, (a, b) in enumerate(zip(exp, got)):
            if a != b:
                print("FALLO %s (linea %d):\n  esperado: %s\n"
                      "  obtenido: %s" % (name, i, a, b))
                break
        else:
            print("FALLO %s: longitud %d vs %d" % (name, len(exp),
                                                   len(got)))
        return False
    checks[0] += 1
    return True


def main():
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        binp = BIN + ("_san" if "sanitize" in " ".join(flags) else "")
        srcs = [os.path.join(SRC, s) for s in
                ("blade.c", "skill.c", "combat.c", "move.c",
                 "unitpool.c", "event.c", "paperdoll.c", "unitstat.c",
                 "unitstatus.c", "rng.c", "atlas.c", "raster.c",
                 "datfile.c", "boot.c", "grp.c", "uitext.c",
                 "strtable.c", "effectstate.c")]
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS,
                                         "bladeinfo_golden.c")] +
                            srcs + ["-lm", "-o", binp],
                            capture_output=True, text=True)
        if cc.returncode != 0:
            print(cc.stderr)
            return 1
        if cc.stderr.strip():
            print("WARNINGS:\n" + cc.stderr)
            return 1
        if not cases(binp):
            return 1
    print("bladeinfo golden: OK en 2 configs")
    return 0


def cases(binp):
    global run_case
    checks = [0]

    def rc(name, lines):
        global BIN
        old = BIN
        BIN = binp
        ok = run_case(name, lines, Mirror(), checks)
        BIN = old
        return ok

    # U1: checkRegistQuickSlotSkill — match en fila con tipo 3, sin
    # match, tipo distinto, id en la segunda mitad de la tabla.
    ok = rc("quickslot-regist", [
        "qs 0 3 0x1f", "qs 5 3 0x2a", "qs 2 1 0x1f",
        "call r 0x1f", "call r 0x2a", "call r 0x1e", "call r 0x30"])
    if not ok:
        return False

    # U2: drawBladeSimpleInfo — locale!=2, fila exp con bits de
    # porcentaje (flags 0x1b) y de valor plano (0x24), lvl bajo.
    ok = rc("draw-base", [
        "cx 0", "sh 320", "loc 0", "si 2", "sd 3",
        "sum 2 4 1", "lv 2 7", "icon 3 0x51",
        "gp 0x8c 0x11", "gp 0xc0 0x22",
        "bd 3 30", "bd 4 40", "bd 5 50", "bd 1 55", "bd 0 25",
        "bd 9 9", "bd 8 120", "bs 7",
        "call d", "call d"])
    if not ok:
        return False

    # U3: draw — locale==2 (fmts alternativos y skill directo) y
    # skillId2 > 5 (fila y=0xae con el tmp previo, errata).
    ok = rc("draw-locale2", [
        "cx 0", "sh 320", "loc 2", "si 0", "sd 1",
        "sum 0 3 6", "lv 0 20", "icon 1 0x52",
        "bd 3 1", "bd 4 2", "bd 5 3", "bd 1 44", "bd 0 55",
        "bd 9 2", "bd 8 9",
        "call d", "call d"])
    if not ok:
        return False

    # U4: draw — nivel alto (KEY_STR_170, color 0x878181) y fila exp
    # con el skill 0 (bit 0 -> porcentaje).
    ok = rc("draw-lvl-alto", [
        "cx 0", "sh 320", "loc 0", "si 1", "sd 0",
        "sum 1 2 0", "lv 1 30", "bs 3",
        "call d"])
    if not ok:
        return False

    # U5: bladeSimpleInfoKey — cerrar (0x30/-0x10), seleccionar
    # (idx2==3 con -5/0x35), subir nivel (lvl>1, stride 4 del
    # bladePoints) y gates (bkey 0, lvl<=1 sin play).
    ok = rc("key", [
        "bkey 1", "si 2", "si2 1", "lv 2 5", "pt 2 10",
        "kc -5", "call k", "dump",
        "kc 0x35", "call k", "dump",
        "kc 0x30", "call k",
        "kc -0x10", "call k",
        "kc 7", "call k",
        "bkey 0", "kc -5", "call k",
        "bkey 1", "si2 0", "lv 3 1", "kc 0x35", "call k",
        "lv 3 2", "call k", "dump"])
    if not ok:
        return False

    # U6: bladeSimpleInfoTouch — press activo sale; dentro del rect
    # selecciona; fuera no hace nada.
    ok = rc("touch", [
        "sh 320", "si 4", "rtp 1", "tev 300 250", "cpr 1", "call t",
        "rtp 0", "tev 400 300", "call t", "dump",
        "tev 10 10", "call t", "dump"])
    if not ok:
        return False

    # U7: drawSkillSimpleInfo — activa (tipo 0) con add>0, selector
    # rec[+4]!=0 (formula B, sprintf con 2 args), KEY_STR_110 roja,
    # MP/MP-next y explicaciones 1/2.
    ok = rc("skillinfo-activa-add", [
        "skr 3 0 0", "skr 3 2 5", "skr 3 4 1",
        "skr 3 0x10 5", "skr 3 0x12 4", "skr 3 0x14 1",
        "skr 3 0x16 3",
        "msl 3 2", "asl 3 1", "msl 1 1", "gad 7", "ui 9", "lb 0",
        "icon 0 0x11",
        "ad 7 2 6", "ad 7 4 3", "ad 7 6 10", "ad 7 8 2",
        "ad 7 0xa 30", "ad 7 0xc 9",
        "call s 10 30 3", "call s 10 30 3"])
    if not ok:
        return False

    # U8: drawSkillSimpleInfo — activa en nivel maximo (sin siguiente
    # nivel), selector rec[+4]==0 (formula A, 1 arg), req_skill -1
    # (sin KEY_STR_110), lvl!=0 (sin KEY_STR_109).
    ok = rc("skillinfo-activa-max", [
        "skr 4 0 0", "skr 4 2 3", "skr 4 4 0", "skr 4 0x10 5",
        "skr 4 0x12 9", "skr 4 0x14 -1", "skr 4 0x16 0",
        "msl 4 5", "gad 2", "ui 3",
        "ad 2 2 12", "ad 2 4 5", "ad 2 6 7", "ad 2 8 1",
        "call s 0 0 4"])
    if not ok:
        return False

    # U9: drawSkillSimpleInfo — lvl 0: KEY_STR_109 roja (req > heroVal)
    # y blanca (req <= heroVal), MP con lvlEff=1, sin siguiente nivel.
    ok = rc("skillinfo-nivel0", [
        "skr 5 0 0", "skr 5 2 2", "skr 5 4 0", "skr 5 0x10 4",
        "skr 5 0x12 7", "skr 5 0x14 1", "skr 5 0x16 2",
        "gad 3", "ui 5",
        "ad 3 2 9", "ad 3 4 4", "ad 3 6 3", "ad 3 8 1",
        "call s 20 40 5", "ui 9", "call s 20 40 5"])
    if not ok:
        return False

    # U10: drawSkillSimpleInfo — pasiva en rango 0x58..0x60 (formula
    # con b[3]/b[4], sprintf 2 args, b[4] con signo), add>0, sin MP.
    ok = rc("skillinfo-pasiva-rango", [
        "skr 0x5a 0 1", "skr 0x5a 2 4", "skr 0x5a 4 0",
        "skr 0x5a 0x10 6", "skr 0x5a 0x12 3", "skr 0x5a 0x14 -1",
        "skr 0x5a 0x16 0",
        "msl 0x5a 2", "asl 0x5a 1", "gpd 4", "ui 1", "lb 0",
        "pd 4 1 5", "pd 4 2 7", "pd 4 3 3", "pd 4 4 0xfe",
        "call s 8 9 0x5a"])
    if not ok:
        return False

    # U11: drawSkillSimpleInfo — pasiva fuera de rango (formula corta)
    # con KEY_STR_110 (req skill 2 sin nivel).
    ok = rc("skillinfo-pasiva-fuera", [
        "skr 0x10 0 2", "skr 0x10 2 1", "skr 0x10 4 1",
        "skr 0x10 0x10 3", "skr 0x10 0x12 0", "skr 0x10 0x14 2",
        "skr 0x10 0x16 1",
        "msl 0x10 1", "msl 2 0", "gpd 1", "ui 0",
        "pd 1 1 4", "pd 1 2 6",
        "call s 5 7 0x10"])
    if not ok:
        return False

    # U12: drawSkillSimpleInfo — locale2 (lb 2: fmts cortos) y nivel
    # negativo (s8) en la fila de nivel.
    ok = rc("skillinfo-lb2", [
        "skr 6 0 0", "skr 6 2 1", "skr 6 4 0", "skr 6 0x10 9",
        "skr 6 0x12 0", "skr 6 0x14 -1", "skr 6 0x16 0",
        "msl 6 2", "asl 6 2", "gad 5", "lb 2",
        "ad 5 2 4", "ad 5 4 1", "ad 5 6 2", "ad 5 8 3",
        "call s 1 2 6",
        "skr 7 0 0", "skr 7 2 0", "skr 7 4 0", "skr 7 0x10 9",
        "skr 7 0x12 0", "skr 7 0x14 -1", "skr 7 0x16 0",
        "msl 7 0x83", "gad 5",
        "call s 1 2 7"])
    if not ok:
        return False

    print("bladeinfo golden: %d casos OK" % checks[0])
    return True


if __name__ == "__main__":
    sys.exit(main())
