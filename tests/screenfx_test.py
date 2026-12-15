#!/usr/bin/env python3
"""Golden de screenfx.c (setScreenEffect @0x67904, getScreenEffect
@0x67924, updateScreenEffect @0x67930, drawBackScreenEffect @0x679ac,
drawFrontScreenEffect @0x67a04, updateShake @0x48fa8, ELF). El espejo
se calcula desde el asm (capstone): fundidos con pasos de 0x32 sobre
nivel 0..255 (tipo 1: >0xcd -> 0xff, < -0x33 -> 0; tipo 2: >0x131 ->
0xff, <=0x31 -> 0), contador/duracion -> tipo -1, gates de capa back/
front por el byte modo, FillBox(0,0,W,H,0,0) con get/set 16bit color
alrededor, y maquina de shake (u16 contador, byte flag, byte trigger
con wrap 0x00->0xff -> flag 0 + contador 30). Compila
tests/screenfx_golden.c + screenfx.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/screenfx_golden_bin"


def u8(v):
    return v & 0xFF


def u16(v):
    return v & 0xFFFF


def s8(v):
    v = u8(v)
    return v - 0x100 if v >= 0x80 else v


def sx(v):
    v = u16(v)
    return v - 0x10000 if v >= 0x8000 else v


class Mirror:
    """Semantica del asm 0x67904/0x67924/0x67930/0x679ac/0x67a04/
    0x48fa8, independiente del C."""

    def __init__(self):
        self.st = [0] * 6
        self.reset_a = 0
        self.reset_b = 0
        self.cnt = 0
        self.flag = 0
        self.trig = 0
        self.wh = (0, 0)
        self.counts = [0, 0, 0, 0, 0]
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "set":
            self.set(int(t[1]), int(t[2], 0), int(t[3], 0), int(t[4], 0),
                     int(t[5]))
        elif c == "update":
            self.update()
        elif c == "drawback":
            self.draw(front=False)
        elif c == "drawfront":
            self.draw(front=True)
        elif c == "shake":
            self.shake()
        elif c == "st":
            self.st[int(t[1])] = int(t[2], 0)
        elif c == "wh":
            self.wh = (int(t[1]), int(t[2]))
        elif c == "trig":
            self.trig = u8(int(t[1], 0))
        elif c == "flag":
            self.flag = u8(int(t[1], 0))
        elif c == "cnt":
            self.cnt = u16(int(t[1], 0))
        elif c == "dump":
            self.out.append("st " + " ".join(str(v) for v in self.st))
            self.out.append("reset %d %d" % (self.reset_a, self.reset_b))
            self.out.append("shake %d %d %d"
                            % (self.cnt, self.flag, self.trig))
            self.out.append("counts %d %d %d %d %d" % tuple(self.counts))

    def set(self, tipo, modo, color, nivel, dur):
        self.st[3] = nivel
        self.st[4] = -1
        self.st[5] = dur
        self.st[0] = tipo
        self.st[1] = u8(modo)
        self.st[2] = color

    def update(self):
        self.reset_a = 0
        self.reset_b = 0
        tipo = self.st[0]
        if tipo < 0:
            return
        cont = self.st[4] + 1
        self.st[4] = cont
        if tipo == 1:
            n = self.st[3]
            if n > 0xCD:
                self.st[3] = 0xFF
            elif n + 0x32 < 0:
                self.st[3] = 0
            else:
                self.st[3] = n + 0x32
        elif tipo == 2:
            n = self.st[3]
            if n > 0x131:
                self.st[3] = 0xFF
            elif n <= 0x31:
                self.st[3] = 0
            else:
                self.st[3] = n - 0x32
        if cont < self.st[5]:
            return
        self.st[0] = -1

    def draw(self, front):
        self.counts[0] += 1
        self.out.append("G16 %d" % 0x1234)
        if self.st[0] < 0:
            return
        modo = u8(self.st[1])
        if (modo != 0) if not front else (modo == 0):
            return
        self.counts[2] += 1
        self.out.append("C %d" % (self.st[2] & 0xFFFFFFFF))
        self.counts[3] += 1
        self.out.append("A %d" % self.st[3])
        self.counts[4] += 1
        self.out.append("F %d %d %d %d %d %d"
                        % (modo if not front else 0,
                           modo if not front else 0,
                           self.wh[0], self.wh[1],
                           modo if not front else 0,
                           modo if not front else 0))
        self.counts[1] += 1
        self.out.append("S16 %d" % 0x1234)

    def shake(self):
        if sx(self.cnt) > 0:
            self.cnt = u16(self.cnt - 1)
            self.flag = 0
        if self.flag == 0:
            return
        self.trig = u8(self.trig - 1)
        if s8(self.trig) >= 0:
            return
        self.flag = 0
        self.cnt = 0x1E


def run_case(name, lines, mir, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    mir.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            mir.cmd(t)
    got = [l for l in r.stdout.splitlines() if l.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "screenfx_golden.c"),
                         os.path.join(SRC, "screenfx.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # U1: set escribe los 6 campos en el orden del asm (S[3], S[4]=-1,
    # S[5], S[0], S[1] byte, S[2]) y el modo se trunca a byte.
    ok = run_case("set", ["set 1 0x101 0x04030201 0x80 12", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U2: fundido de entrada (tipo 1) — pasos de 0x32 desde 0 y desde
    # 0xcc; tope >0xcd -> 0xff; agotada la duracion -> tipo -1 y el
    # update posterior no toca nada.
    ok = run_case("fade-in", ["set 1 0 0x0 0 3", "update", "dump",
                              "update", "dump", "update", "dump",
                              "update", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U3: bordes del tipo 1 — nivel 0xcd -> 0xff (tope), 0xcc -> 0xfe,
    # nivel -0x33 (-51) -> 0 (por el gate n+0x32 < 0), nivel -50 -> 0.
    ok = run_case("fade-in-bordes",
                  ["set 1 0 0 0xcd 9", "update", "dump",
                   "set 1 0 0 0xcc 9", "update", "dump",
                   "set 1 0 0 -51 9", "update", "dump",
                   "set 1 0 0 -50 9", "update", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U4: fundido de salida (tipo 2) — bordes 0x131 (306 -> 0xff) /
    # 0x130 (305 -> 255), 0x31 (49 -> 0) / 0x32 (50 -> 0).
    ok = run_case("fade-out-bordes",
                  ["set 2 0 0 306 9", "update", "dump",
                   "set 2 0 0 305 9", "update", "dump",
                   "set 2 0 0 49 9", "update", "dump",
                   "set 2 0 0 50 9", "update", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U5: tipo 0 y tipo 3 — solo contador y check de duracion (el nivel
    # no se toca); duracion 0 desactiva en el primer update.
    ok = run_case("otros-tipos",
                  ["st 0 0", "st 3 0x77", "st 5 2", "update", "dump",
                   "st 0 3", "update", "dump",
                   "st 0 3", "st 4 0", "st 5 0", "update", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U6: tipo < 0 — el update no toca nada (ni resetea el contador).
    ok = run_case("tipo-neg", ["st 0 -1", "st 4 7", "update", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U7: drawback activo (modo 0) — orden exacto G16, C(S[2]), A(S[3]),
    # F(0,0,W,H,0,0), S16; gates: tipo < 0 y modo != 0 no dibujan nada
    # (ni capturan el color 16bit en el gate de tipo; el G16 sale SIEMPRE
    # porque el bl va primero).
    ok = run_case("drawback",
                  ["wh 480 320", "set 1 0 0x2d2e59 0x80 9",
                   "drawback", "dump",
                   "st 0 -1", "drawback", "dump",
                   "st 0 1", "st 1 1", "drawback", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U8: drawfront (modo != 0) — misma secuencia con x/y/align/mode
    # literales 0; gate modo == 0 no dibuja.
    ok = run_case("drawfront",
                  ["wh 240 160", "set 2 1 0x0 0xff 9", "drawfront",
                   "dump", "st 1 0", "drawfront", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U9: shake — cnt>0 decrementa y apaga el flag (el trigger no se
    # toca); con flag=1 y cnt=0 el trigger baja hasta el wrap 0x00 ->
    # 0xff que apaga el flag y pone el contador en 30.
    ok = run_case("shake",
                  ["cnt 5", "flag 1", "trig 3", "shake", "dump",
                   "cnt 0", "flag 1", "trig 2", "shake", "dump",
                   "shake", "dump", "shake", "dump",
                   "cnt 0xffff", "flag 1", "trig 0", "shake", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    print("screenfx golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
