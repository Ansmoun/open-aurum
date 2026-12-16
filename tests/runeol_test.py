#!/usr/bin/env python3
"""Golden de runEventOneLine @0x375b8 (0x275b8..0x276b0, 248 B).

El espejo replica el asm insn a insn (capstone, trazado u-BM5.64):
  - reset match_count @ev+0x5374 (str r6 @0x275c0, pool 0x5374);
  - loop r5 = 0..count @ev+0x5368 (pool 0x5368 @0x2767c);
  - por record i: rec.trig[k] = (s16)*(records + 256*i + 2k) (k=0..5) contra
    ring[slot][k] = (s16)*(ev + 0x5476 + 12*slot + 2k) (pools 0x5470+2k y
    lectura +6: 0x5476+12*slot+2k);
  - 6/6 iguales -> bl checkEvent(ev, i, 1) @0x2765e (ncond==0 -> 1);
  - match -> matches[match_count++] = (u16)i (strh @0x27672, matches
    @ev+0x5378, pool 0x29BC*2 @0x2766a);
  - al acabar: runResult(ev, matches[j], 0) @0x27698 por j (records con
    instrucciones id 1 -> on_flag(idx, op, val));
  - return 1 si match_count>0, si no 0 (asrs/subs/lsrs @0x276aa-ae).

Deltas documentados del port (tests/runeol_golden.c): el port devuelve
match_count (el asm 0/1; runEvent solo compara != 0) y acota matches a 256.
"""
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/runeol_golden_bin"


def s16(v):
    return ((v & 0xFFFF) ^ 0x8000) - 0x8000


def build():
    subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(TESTS, "runeol_golden.c"),
         os.path.join(SRC, "event.c"), "-lm", "-o", BIN],
        check=True)


class Mirror:
    """Estado + semantica asm de runEventOneLine con records ncond==0."""

    def __init__(self):
        self.recs = []
        self.ring = [[0] * 6 for _ in range(40)]
        self.g = [0] * 64
        self.calls = []

    def cmd(self, tokens):
        c = tokens[0]
        if c == "nrec":
            self.recs = [None] * int(tokens[1])
            return "NREC %d" % len(self.recs)
        if c == "rec":
            i = int(tokens[1])
            s = [int(x) for x in tokens[2:]]
            ncond = s16(s[6])
            base = 7 + ncond * 10
            limit = s16(s[base]) if base < len(s) else 0
            instrs = []
            for j in range(limit):
                b = 8 + ncond * 10 + j * 10
                instrs.append([s16(x) for x in s[b:b + 10]])
            self.recs[i] = (s[0:6], ncond, limit, instrs)
            return "REC %d ncond=%d limit=%d" % (i, ncond, limit)
        if c == "ring":
            slot = int(tokens[1])
            self.ring[slot] = [int(x) & 0xFFFF for x in tokens[2:8]]
            return "RING %d" % slot
        if c == "run":
            slot = int(tokens[1])
            matches = []
            for i, rec in enumerate(self.recs):
                if rec is None:
                    continue
                trig, ncond, limit, instrs = rec
                if ncond != 0:
                    continue
                ok = all(s16(trig[k]) == s16(self.ring[slot][k])
                         for k in range(6))
                if ok:
                    matches.append(i)
            count = len(matches)
            for i in matches:
                _, _, limit, instrs = self.recs[i]
                for ins in instrs:
                    if s16(ins[1]) - 3 == 1 and 0 <= s16(ins[5]) <= 2:
                        idx, op = s16(ins[2] & 0xFFFF), s16(ins[5])
                        val = s16(ins[8]) & 0xFFFF
                        if 0 <= idx < 64:
                            if op == 0:
                                self.g[idx] = s16(val)
                            elif op == 1:
                                self.g[idx] = s16(self.g[idx] + s16(val))
                            elif op == 2:
                                self.g[idx] = s16(self.g[idx] - s16(val))
                        self.calls.append("%d:%d:%d" % (idx, op, val))
            ret = 1 if count > 0 else 0
            gs = ",".join(str(x) for x in self.g[:8]) + ","
            return ("RUN ret=%d count=%d matches=%s calls=%d%s g=%s"
                    % (ret, count, ",".join(str(m) for m in matches),
                       len(self.calls),
                       "".join(" " + c for c in self.calls), gs))
        raise AssertionError(c)


def main():
    build()
    mirror = Mirror()

    def feed(lines):
        inp = "".join(l + "\n" for l in lines)
        out = subprocess.run([BIN], input=inp, capture_output=True,
                             text=True, check=True).stdout
        return [l for l in out.splitlines() if l]

    checks = [0]

    def eq(what, got, want):
        checks[0] += 1
        assert got == want, "%s: got %r want %r" % (what, got, want)

    scen = [
        # 1. sin records: ret 0, sin llamadas, globals intactos
        (["nrec 0", "ring 3 1 2 3 4 5 6", "run 3"],
         ["RUN ret=0 count=0 matches= calls=0 g=0,0,0,0,0,0,0,0,"]),
        # 2. record unico que matchea + instr id 1 op 0: flag 5 = 7
        (["nrec 1",
          "rec 0 10 11 12 13 14 15 0 1 0 4 5 0 0 0 0 0 7 0",
          "ring 0 10 11 12 13 14 15", "run 0"],
         ["RUN ret=1 count=1 matches=0 calls=1 5:0:7 g=0,0,0,0,0,7,0,0,"]),
        # 3. record unico que NO matchea (un campo distinto)
        (["nrec 1",
          "rec 0 10 11 12 13 14 15 0 1 0 4 5 0 0 0 0 0 7 0",
          "ring 0 10 11 12 13 14 99", "run 0"],
         ["RUN ret=0 count=0 matches= calls=0 g=0,0,0,0,0,0,0,0,"]),
        # 4. tres records, cada ring matchea uno distinto: orden y matches
        (["nrec 3",
          "rec 0 1 1 0 0 0 0 0 1 0 4 10 0 0 0 0 0 100 0",
          "rec 1 9 9 9 9 9 9 0 1 0 4 11 0 0 0 0 0 200 0",
          "rec 2 2 2 2 2 2 2 0 1 0 4 10 0 0 1 0 0 1 0",
          "ring 7 1 1 0 0 0 0", "run 7",
          "ring 7 9 9 9 9 9 9", "run 7",
          "ring 7 2 2 2 2 2 2", "run 7"],
         ["RUN ret=1 count=1 matches=0 calls=1 10:0:100 g=0,0,0,0,0,0,0,0,",
          "RUN ret=1 count=1 matches=1 calls=2 10:0:100 11:0:200 g=0,0,0,0,0,0,0,0,",
          "RUN ret=1 count=1 matches=2 calls=3 10:0:100 11:0:200 10:1:1 g=0,0,0,0,0,0,0,0,"]),
        # 5. trig s16 negativos (cast (int16_t) a ambos lados)
        (["nrec 2",
          "rec 0 -1 -2 3 4 5 6 0 0",
          "rec 1 -1 -2 3 4 5 -7 0 0",
          "ring 39 65535 65534 3 4 5 6", "run 39"],
         ["RUN ret=1 count=1 matches=0 calls=0 g=0,0,0,0,0,0,0,0,"]),
        # 6. match_count se resetea entre runs
        (["nrec 2",
          "rec 0 5 5 5 5 5 5 0 0",
          "rec 1 6 6 6 6 6 6 0 0",
          "ring 1 5 5 5 5 5 5", "run 1", "ring 1 6 6 6 6 6 6", "run 1"],
         ["RUN ret=1 count=1 matches=0 calls=0 g=0,0,0,0,0,0,0,0,",
          "RUN ret=1 count=1 matches=1 calls=0 g=0,0,0,0,0,0,0,0,"]),
        # 7. d fuera de 0..2: on_flag NO se llama (no-op)
        (["nrec 1",
          "rec 0 7 7 7 7 7 7 0 1 0 4 20 0 0 3 0 0 5 0",
          "ring 2 7 7 7 7 7 7", "run 2"],
         ["RUN ret=1 count=1 matches=0 calls=0 g=0,0,0,0,0,0,0,0,"]),
        # 8. add y sub encadenados en el mismo global (30)
        (["nrec 2",
          "rec 0 8 8 8 8 8 8 0 1 0 4 30 0 0 1 0 0 1 0",
          "rec 1 9 9 9 9 9 9 0 1 0 4 30 0 0 2 0 0 1 0",
          "ring 4 8 8 8 8 8 8", "run 4", "ring 4 9 9 9 9 9 9", "run 4"],
         ["RUN ret=1 count=1 matches=0 calls=1 30:1:1 g=0,0,0,0,0,0,0,0,",
          "RUN ret=1 count=1 matches=1 calls=2 30:1:1 30:2:1 g=0,0,0,0,0,0,0,0,"]),
        # 9. limit=0: match sin llamadas
        (["nrec 1", "rec 0 2 2 2 2 2 2 0 0", "ring 5 2 2 2 2 2 2", "run 5"],
         ["RUN ret=1 count=1 matches=0 calls=0 g=0,0,0,0,0,0,0,0,"]),
        # 10. determinismo: dos runs identicos acumulan en el global (40)
        (["nrec 1", "rec 0 5 5 5 5 5 5 0 1 0 4 40 0 0 1 0 0 1 0",
          "ring 6 5 5 5 5 5 5", "run 6", "run 6"],
         ["RUN ret=1 count=1 matches=0 calls=1 40:1:1 g=0,0,0,0,0,0,0,0,",
          "RUN ret=1 count=1 matches=0 calls=2 40:1:1 40:1:1 g=0,0,0,0,0,0,0,0,"]),
    ]

    for lines, want in scen:
        mirror = Mirror()
        calc = [mirror.cmd(l.split()) for l in lines]
        calc = [l for l in calc if l and l.startswith("RUN")]
        got = [l for l in feed(lines) if l.startswith("RUN")]
        eq("espejo asm vs esperado (%s)" % lines[0], calc, want)
        for wl, gl in zip(want, got):
            eq(wl[:60], gl, wl)
        eq("num lineas", len(got), len(want))

    # 11. dos matches en un run: divergencia documentada del retorno — el
    # port devuelve match_count (2), el asm 0/1 (runEvent solo compara != 0).
    lines = ["nrec 2",
             "rec 0 50 51 52 53 54 55 0 1 0 4 60 0 0 0 0 0 1 0",
             "rec 1 50 51 52 53 54 55 0 1 0 4 61 0 0 0 0 0 1 0",
             "ring 9 50 51 52 53 54 55", "run 9"]
    mirror = Mirror()
    calc = [mirror.cmd(l.split()) for l in lines]
    calc = [l for l in calc if l and l.startswith("RUN")]
    got = [l for l in feed(lines) if l.startswith("RUN")]
    eq("espejo asm ret 0/1 con 2 matches", calc,
       ["RUN ret=1 count=2 matches=0,1 calls=2 60:0:1 61:0:1 "
        "g=0,0,0,0,0,0,0,0,"])
    eq("port ret=count con 2 matches (adaptacion documentada)", got,
       ["RUN ret=2 count=2 matches=0,1 calls=2 60:0:1 61:0:1 "
        "g=0,0,0,0,0,0,0,0,"])

    print("runeol_golden: %d checks OK" % checks[0])


if __name__ == "__main__":
    main()
