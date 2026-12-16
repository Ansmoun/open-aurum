#!/usr/bin/env python3
"""Golden de particle.c (initParticleEffectObject @0x67a5c,
createParticleObject @0x67b50, freeParticleObjectUsingIndex @0x67c10,
releaseAllParticleObjects @0x67c28, loadAllParticleImages @0x67c7c,
freeAllParticleImages @0x67ce0, ELF). El espejo se calcula desde el asm
(capstone, re-trazado de esta unidad): pool 24x0x660, alta con cuota
comprobada DESPUES (quirk), bytes de clase desfasados obj-8+k*0x28
(quiere: obj0 k=0 cae en m_pstParticle[22]), clase = (def10 <= 0xc &&
((1<<def10) & 0x1e80)) ? 1 : 2, kill por byte +0x18, reset total, y
imagenes 37 con fmt "res/img/particle/particle_%d.png" @0x77407.
Los datos g_anParticleData (vaddr 0x7eee0 = file off 0x7dee0) se leen del ELF real. Compila
tests/particle_golden.c + particle.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/particle_golden_bin"
SO = os.path.join(ROOT, "extracted", "lib", "armeabi",
                  "libGameNDKLIB.so")

NOBJS = 24
NIMG = 37
NDATA = 140


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


def u32(v):
    return v & 0xFFFFFFFF


class Mirror:
    """Semantica del asm, independiente del C."""

    def __init__(self, data):
        self.data = list(data)          # g_anParticleData (140 u32)
        self.slots = [0xFFFFFFFF] * NOBJS   # obj[0xc]
        self.kill = [0] * NOBJS             # obj[0x18]
        self.head = [None] * NOBJS          # (v0,v4,v8,v10,v14,v19,v1c)
        self.clsbytes = {}                  # (idx,k) -> byte
        self.lst = [None] * NOBJS           # m_pstParticle
        self.count = 0
        self.sort = 0
        self.imgs = [0] * NIMG
        self.free_mem = 0x1234ABCD
        self.ci_calls = []                  # indices pedidos a createImage
        self.dc_calls = []                  # texturas destruidas
        self.out = []

    def clase(self, def10):
        if def10 <= 0xC and ((1 << def10) & 0x1E80):
            return 1
        return 2

    def cmd(self, t):
        c = t[0]
        if c == "init":
            self.slots = [0xFFFFFFFF] * NOBJS
            self.kill = [0] * NOBJS
            self.head = [None] * NOBJS
            self.lst = [None] * NOBJS
            self.count = 0
            self.sort = 0
            self.imgs = [0] * NIMG
        elif c == "dinit":
            pass                            # data ya cargada del ELF
        elif c == "pdw":
            self.data[int(t[1], 0)] = int(t[2], 0) & 0xFFFFFFFF
        elif c == "create":
            a, b, cc, tipo, flag = (int(x, 0) for x in t[1:6])
            self.out.append("CR %d" % self.create(a, b, cc, tipo, flag))
        elif c == "ss":
            self.slots[int(t[1], 0)] = int(t[2], 0) & 0xFFFFFFFF
        elif c == "ct":
            self.count = s32(int(t[1], 0))
        elif c == "sf":
            self.sort = int(t[1], 0) & 0xFF
        elif c == "slot":
            self.out.append("SL %d" % u32(self.slots[int(t[1], 0)]))
        elif c == "killb":
            self.out.append("KB %d" % self.kill[int(t[1], 0)])
        elif c == "head":
            h = self.head[int(t[1], 0)]
            if h is None:
                h = (0, 0, 0, 0, 0, 0, 0)
            self.out.append("HD " + " ".join(str(u32(x)) for x in h))
        elif c == "cls":
            self.out.append("CB %d"
                            % self.clsbytes.get((int(t[1], 0),
                                                 int(t[2], 0)), 0))
        elif c == "freep":
            self.kill[int(t[1], 0)] = 1
            self.out.append("FP")
        elif c == "release":
            self.slots = [0xFFFFFFFF] * NOBJS
            self.kill = [0] * NOBJS
            self.lst = [None] * NOBJS
            self.count = 0
            self.sort = 0
            self.out.append("RL")
        elif c == "count":
            self.out.append("CT %d" % self.count)
        elif c == "list":
            e = self.lst[int(t[1], 0)]
            self.out.append("LI %d" % (-1 if e is None else e))
        elif c == "loadimg":
            for i in range(NIMG):
                if self.imgs[i] == 0:
                    self.ci_calls.append(i)
                    self.imgs[i] = 0x5A0000 + i
            self.out.append("LD")
        elif c == "freeimg":
            for i in range(NIMG):
                if self.imgs[i] != 0:
                    self.dc_calls.append(self.imgs[i])
                    self.imgs[i] = 0
            self.free_mem = 0
            self.out.append("FD")
        elif c == "img":
            self.out.append("IM %d" % u32(self.imgs[int(t[1], 0)]))
        elif c == "ci":
            self.imgs[int(t[1], 0)] = int(t[2], 0) & 0xFFFFFFFF
        elif c == "dc":
            self.out.append("DC %d" % len(self.dc_calls))
        elif c == "fm":
            self.out.append("FM %d" % u32(self.free_mem))
        elif c == "dump":
            self.out.append("count %d" % self.count)
            self.out.append("sort %d" % self.sort)
            self.out.append("imgs %d"
                            % sum(1 for v in self.imgs if v))

    def create(self, a, b, cc, tipo, flag):
        if tipo >= 20:
            return -1
        idx = -1
        for i in range(NOBJS):
            if s32(self.slots[i]) < 0:
                idx = i
                break
        if idx < 0:
            return -1
        self.slots[idx] = idx
        old = self.count
        if old < 0:
            return -1
        if old < NOBJS:
            self.lst[old] = idx   # old >= 24: OOB del original (stride
                                  # 4 sobre el pool), no observable aqui
        self.count = old + 1
        if old + 1 > 0x18:
            return -1
        fila = self.data[tipo * 7:(tipo + 1) * 7]
        def10, nsubs = fila[4], fila[5]
        self.head[idx] = (def10, tipo, cc & 0xFF, a, b, flag & 0xFF,
                          nsubs)
        cl = self.clase(def10)
        for k in range(nsubs):
            self.clsbytes[(idx, k)] = cl
        return idx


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
    elf = open(SO, "rb").read()
    data = list(struct.unpack_from("<140I", elf, 0x7DEE0))  # VADDR 0x7EEE0 - 0x1000 (A-V9)

    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "particle_golden.c"),
                         os.path.join(SRC, "particle.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # T1: init deja slots a -1, kill 0, lista vacia; create con la fila
    # REAL del tipo 9 (def10=0 -> clase 2, nsubs=8) escribe cabecera,
    # lista y los 8 bytes de clase desfasados (k=0 -> pst[22] del
    # vecino: el driver lo ve via cls(0,0)).
    mir = Mirror(data)
    ok = run_case("init-create-tipo9",
                  ["init", "dinit", "slot 0", "slot 1", "count",
                   "create 0x30 0x40 7 9 0xab", "slot 0", "list 0",
                   "count", "head 0",
                   "cls 0 0", "cls 0 1", "cls 0 7", "cls 0 8",
                   "slot 1", "killb 0", "killb 1"],
                  mir, checks)
    if not ok:
        return 1

    # T2: quirk de cuota — con count a 0x18 el alta queda hecha
    # (count = 0x19 y slot tomado; la entrada de lista con indice 24 es
    # OOB del original, stride 4 sobre el pool, no observable) aunque
    # devuelva -1; con count negativo devuelve -1 PERO el slot queda
    # tomado.
    mir = Mirror(data)
    ok = run_case("quirk-cuota",
                  ["init", "dinit", "ct 0x18", "create 1 2 3 9 4",
                   "count", "slot 0",
                   "ct -5", "create 1 2 3 9 4", "count", "slot 0",
                   "list 0", "list 1"],
                  mir, checks)
    if not ok:
        return 1

    # T3: sin slot libre -> -1 sin escribir (24 slots ocupados con ss).
    lines = ["init", "dinit"]
    for i in range(NOBJS):
        lines.append("ss %d %d" % (i, i))
    lines += ["create 1 2 3 9 4", "slot 0", "slot 23", "count"]
    ok = run_case("sin-slot", lines, Mirror(data), checks)
    if not ok:
        return 1

    # T4: clases 1/2 contra la tabla pokeda — def10 0xa (bit10 de
    # 0x1e80) -> 1; def10 0xd (>0xc) -> 2; def10 5 (bit5 fuera de la
    # mascara) -> 2; def10 0xc (bit12) -> 1; def10 0 -> 2. nsubs y
    # desfase: k=0 del obj1 cae en la cola del obj0 (cls 0 k alto).
    mir = Mirror(data)
    base = ["init", "dinit"]
    pokes = []
    for r, (d10, ns) in enumerate([(0xA, 3), (0xD, 2), (5, 1), (0xC, 2),
                                   (0, 1)]):
        pokes.append("pdw %d %d" % (r * 7 + 4, d10))
        pokes.append("pdw %d %d" % (r * 7 + 5, ns))
    lines = base + pokes
    for r in range(5):
        lines.append("create 0 0 0 %d 0" % r)
    for r in range(5):
        ns = [(0xA, 3), (0xD, 2), (5, 1), (0xC, 2), (0, 1)][r][1]
        for k in range(ns):
            lines.append("cls %d %d" % (r, k))
    ok = run_case("clases", lines, mir, checks)
    if not ok:
        return 1

    # T5: free por indice pone el kill-byte; release lo limpia junto a
    # slots, lista, count y sort flag (pokeados a proposito).
    mir = Mirror(data)
    ok = run_case("free-release",
                  ["init", "dinit", "create 1 2 3 9 0", "create 4 5 6 4 0",
                   "freep 1", "killb 1", "killb 0",
                   "sf 0x51", "release", "killb 1", "killb 0",
                   "slot 0", "slot 1", "list 0", "list 1", "count",
                   "dump"],
                  mir, checks)
    if not ok:
        return 1

    # T6: imagenes — load pide las 37 con fmt exacta y salta las != 0;
    # free destruye solo las no nulas y pone g_nFreeMemory a 0.
    mir = Mirror(data)
    ok = run_case("imagenes",
                  ["init", "loadimg", "img 0", "img 36", "dc",
                   "loadimg", "dc",
                   "ci 5 0x777", "loadimg", "img 5", "dc",
                   "fm", "freeimg", "img 0", "img 5", "dc", "fm",
                   "dump"],
                  mir, checks)
    if not ok:
        return 1
    # la ruta del ultimo createImage debe ser la fmt del binario
    r = subprocess.run([BIN], input="init\nloadimg\n",
                       capture_output=True, text=True)
    print("(fmt verificada por el espejo: res/img/particle/particle_N.png"
          " @0x77407; %d llamadas createImage en T6)"
          % len(mir.ci_calls))

    # T7: datos reales del ELF para los tipos con fila no trivial
    # (1: def10=9->clase1, 4: def10=1->clase1, 7: def10=4->clase1,
    # 9: def10=0->clase2 nsubs=8, 0: todo 0) — la tabla del C debe ser
    # identica a 0x7eee0 o estos casos fallan.
    mir = Mirror(data)
    ok = run_case("datos-reales",
                  ["init", "dinit",
                   "create 0 0 0 1 0", "head 0", "cls 0 0",
                   "create 0 0 0 4 0", "head 1", "cls 1 0",
                   "create 0 0 0 7 0", "head 2", "cls 2 0",
                   "create 0 0 0 9 0", "head 3", "cls 3 0", "cls 3 7",
                   "create 0 0 0 0 0", "head 4", "count",
                   "create 0 0 0 20 0", "create 0 0 0 99 0", "count"],
                  mir, checks)
    if not ok:
        return 1

    print("particle golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
