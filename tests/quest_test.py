#!/usr/bin/env python3
"""Golden de quest.c (unidad 2 BRAVO). Espejo independiente del conductor
tests/quest_golden.c: modela putQuestReceiveData @0x46c58 (dup skip +
orden), removeQuestReceiveData @0x46ca4 (compactar), runResult @0x26488
(estados 3/2/0 con guards exp>0/gold>0 del asm @0x264de/@0x264f8) y
runCutScene @0x241a0 case 2 (sub 0/1). Lee las tablas reales 0xd8220
(recompensas u32 x4) y 0xd8c90 (kind s8) del ELF.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/quest_golden_bin"
LEN = 167

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf  # noqa: E402

REWARD_VA = 0xD8220
KIND_VA = 0xD8C90


class Mirror:
    def __init__(self, reward, kind):
        self.reward = reward
        self.kind = kind
        self.out = []
        self.reset()

    def reset(self):
        self.qtt = [0] * LEN
        self.recv = [-1] * LEN
        self.count = 0
        self.last_id = 0
        self.book_id = -1
        self.toast = 0
        self.hard = 0
        self.gold = 0
        self.sorts = 0
        self.alerts = []
        self.exp_calls = 0
        self.exp_total = 0
        self.emo = 0

    def alert(self, param, type_):
        self.alerts.append((param, type_))
        self.out.append("alert(%d,%d,0)" % (param, type_))

    def exp(self, amount):
        self.exp_calls += 1
        self.exp_total += amount
        self.out.append("exp(%d,0,0)" % amount)

    def put(self, qid):
        for i in range(self.count):
            if self.recv[i] == qid:
                return
        self.count = (self.count + 1) & 0xFFFF
        self.recv[self.count - 1] = qid
        self.sorts += 1
        head = self.recv[:self.count]
        head.sort()
        self.recv[:self.count] = head

    def remove(self, qid):
        for i in range(self.count):
            if self.recv[i] == qid:
                break
        else:
            return
        for j in range(i, self.count - 1):
            self.recv[j] = self.recv[j + 1]
        self.count -= 1

    def event(self, qid, state):
        self.qtt[qid] = state if state < 128 else state - 256
        if state == 3:
            exp = self.reward[qid][0]
            gold = self.reward[qid][1]
            self.last_id = qid
            self.remove(qid)
            if self.kind[self.last_id] != 2:
                self.alert(self.last_id, 1)
            if self.hard != 0:
                exp = self.reward[qid][2]
                gold = self.reward[qid][3]
            if exp > 0:
                self.exp(exp)
                self.alert(exp, 4)
            if gold > 0:
                self.gold += gold
                if self.gold > 1999999999:
                    self.gold = 2000000000
                self.alert(gold, 2)
        elif state == 2:
            self.last_id = qid
            self.put(qid)
            if self.kind[self.last_id] == 2:
                self.book_id = qid & 0xFFFF
                self.toast = 0x14
            else:
                self.alert(qid, 0)
        elif state == 0:
            self.last_id = qid
            self.remove(qid)
        self.emo += 1

    def sort_array(self, a, n, mode):
        # sortArray @0x6bcd6 (ELF): selection sort s16 con comparaciones
        # firmadas (lsls/asrs #0x10 @0x6bcf6-c); mode 0 ascendente (swap
        # si *p > *q, ble @0x6bd00), 1 descendente (swap si *p < *q,
        # bge @0x6bd32); mode fuera de 0/1 = no-op (bne pop @0x6bce0).
        head = [s16(v) for v in a[:n]]
        if mode == 0:
            for i in range(n):
                for j in range(i + 1, n):
                    if head[i] > head[j]:
                        head[i], head[j] = head[j], head[i]
        elif mode == 1:
            for i in range(n):
                for j in range(i + 1, n):
                    if head[i] < head[j]:
                        head[i], head[j] = head[j], head[i]
        return head + list(a[n:])

    def cutscene(self, qid, sub):
        if sub == 0:
            self.qtt[qid] = 3
            self.last_id = qid
            self.remove(qid)
            self.alert(qid, 1)
        elif sub == 1:
            self.qtt[qid] = 2
            self.last_id = qid
            self.put(qid)
            self.alert(qid, 0)
        self.emo += 1


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def expected(m):
    o = m.out

    # S1: init.
    m.reset()
    o.append("S1 count=%d zeros=%d ffff=%d" % (
        m.count, sum(1 for v in m.qtt if v == 0),
        sum(1 for v in m.recv if v == -1)))

    # S2: put con dup skip y orden.
    m.reset()
    for qid in (60, 50, 61, 60):
        m.put(qid)
    o.append("S2 count=%d l0=%d l1=%d" % (m.count, m.recv[0], m.recv[1]))
    o.append("S2 l2=%d sorts=%d" % (m.recv[2], m.sorts))

    # S3: remove existente e inexistente.
    m.remove(60)
    m.remove(99)
    o.append("S3 count=%d l0=%d l1=%d" % (m.count, m.recv[0], m.recv[1]))
    o.append("S3 l2=%d" % m.recv[2])

    # S4: event F=2 kind1 (id 60).
    m.reset()
    m.event(60, 2)
    o.append("S4 qtt=%d last=%d count=%d" % (m.qtt[60], m.last_id, m.count))
    o.append("S4 l0=%d book=%d toast=%d" % (m.recv[0], m.book_id, m.toast))
    o.append("S4 alerts=%d emo=%d" % (len(m.alerts), m.emo))

    # S5: event F=2 kind2 (id 0, main story -> book + toast 0x14).
    m.reset()
    m.event(0, 2)
    o.append("S5 qtt=%d book=%d toast=%d" % (m.qtt[0], m.book_id, m.toast))
    o.append("S5 alerts=%d count=%d" % (len(m.alerts), m.count))

    # S6: event F=3 normal (id 1).
    m.reset()
    m.event(1, 3)
    o.append("S6 qtt=%d last=%d gold=%d" % (m.qtt[1], m.last_id, m.gold))
    o.append("S6 exps=%d exptot=%d alerts=%d" % (
        m.exp_calls, m.exp_total, len(m.alerts)))

    # S7: event F=3 hard (id 7).
    m.reset()
    m.hard = 1
    m.event(7, 3)
    o.append("S7 qtt=%d gold=%d exptot=%d" % (m.qtt[7], m.gold, m.exp_total))
    o.append("S7 alerts=%d" % len(m.alerts))

    # S8: cap del oro con id 11.
    m.reset()
    m.gold = 1999999990
    m.event(11, 3)
    o.append("S8 gold=%d" % m.gold)

    # S9: F=0 (abandonar) y F=1 (solo strh).
    m.reset()
    m.put(60)
    m.alerts = []
    m.event(60, 0)
    o.append("S9 qtt=%d last=%d count=%d" % (m.qtt[60], m.last_id, m.count))
    m.event(60, 1)
    o.append("S9 qtt=%d alerts=%d emo=%d" % (m.qtt[60], len(m.alerts), m.emo))

    # S10: cutscene sub 1 y sub 0 (id 13).
    m.reset()
    m.cutscene(13, 1)
    o.append("S10 qtt=%d last=%d count=%d" % (m.qtt[13], m.last_id, m.count))
    o.append("S10 l0=%d alerts=%d" % (m.recv[0], len(m.alerts)))
    m.cutscene(13, 0)
    o.append("S10 qtt=%d count=%d alerts=%d" % (
        m.qtt[13], m.count, len(m.alerts)))

    # S11: recompensa real del id 60 (guards exp>0/gold>0 del asm).
    m.reset()
    m.event(60, 3)
    o.append("S11 qtt=%d gold=%d exptot=%d" % (
        m.qtt[60], m.gold, m.exp_total))
    o.append("S11 alerts=%d emo=%d" % (len(m.alerts), m.emo))

    # S12: sortArray @0x6bcd6 directo (asc/desc/no-op + extremos).
    base = [3, -1, 32767, -32768, 0, 3]
    asc = m.sort_array(base, 6, 0)
    o.append("S12 asc=%d %d %d %d %d %d" % tuple(asc))
    desc = m.sort_array(base, 6, 1)
    o.append("S12 desc=%d %d %d %d %d %d" % tuple(desc))
    o.append("S12 uno=%d" % m.sort_array([7, -2], 1, 0)[0])
    o.append("S12 vacio=%d" % m.sort_array([7, -2], 0, 1)[0])
    o.append("S12 modo5=%d %d" % tuple(m.sort_array([7, -2], 2, 5)))

    return o


def main():
    elf = Elf()
    raw_r = elf.read(REWARD_VA, LEN * 16)
    reward = [[s32(int.from_bytes(raw_r[i * 16 + k * 4:i * 16 + k * 4 + 4],
                                  "little")) for k in range(4)]
              for i in range(LEN)]
    kind = [c - 256 if c >= 128 else c for c in elf.read(KIND_VA, LEN)]

    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "quest_golden.c"),
                         os.path.join(SRC, "quest.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    r = subprocess.run([BIN], capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO driver rc=%d\n%s" % (r.returncode, r.stderr))
        return 1
    got = [l for l in r.stdout.splitlines() if l.strip()]
    exp = expected(Mirror(reward, kind))

    ok = True
    for i, (e, g) in enumerate(zip(exp, got)):
        if e != g:
            print("FALLO linea %d:\n  esperado: %s\n  obtenido: %s" % (
                i + 1, e, g))
            ok = False
    if len(exp) != len(got):
        print("FALLO largo: esperado %d lineas, obtenido %d" % (
            len(exp), len(got)))
        ok = False
    if not ok:
        return 1
    print("quest_test: %d lineas OK (S1-S11, tablas ELF 0xd8220/0xd8c90)"
          % len(got))
    return 0


if __name__ == "__main__":
    sys.exit(main())
