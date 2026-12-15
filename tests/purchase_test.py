#!/usr/bin/env python3
"""Golden de purchase.c (requestPurchase @0x1c8c4, ELF). El espejo se
calcula desde el asm (capstone): flujo JNI puro por vtable —
AttachCurrentThread (JavaVM+0x10), GetStaticMethodID (+0x1c4),
NewStringUTF (+0x29c), CallStaticObjectMethod (+0x1c8, payload en pila),
DeleteLocalRef (+0x5c); gates vm/clazz -> 0; quirk methodID NULL -> 1;
*env_slot se relee antes de cada call. Compila tests/purchase_golden.c
+ purchase.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/purchase_golden_bin"

NAME = "requestPurchaseItem"       # rodata @0x74b40
SIG = "(Ljava/lang/String;I)V"     # rodata @0x74b54


class Mirror:
    """Semantica del asm 0x1c8c4..0x1c946, independiente del C."""

    def __init__(self):
        self.vm = 0
        self.clazz = 0
        self.attach_env = 0     # valor que attach escribe en la var env
        self.env_var = 0        # var JNIEnv* simulada (se relee)
        self.mid_ret = 0
        self.mid_slot = 0       # var jmethodID simulada
        self.mut_env = 0
        self.mut_on = False
        self.jstr = 0
        self.counts = [0, 0, 0, 0, 0]
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "vm":
            self.vm = int(t[1], 0)
        elif c == "clazz":
            self.clazz = int(t[1], 0)
        elif c == "envval":
            self.attach_env = int(t[1], 0)
        elif c == "midret":
            self.mid_ret = int(t[1], 0)
        elif c == "mutmid":
            self.mut_env = int(t[1], 0)
            self.mut_on = True
        elif c == "req":
            self.req(t[1], int(t[2]))
        elif c == "dump":
            self.out.append("mid %d" % self.mid_slot)
            self.out.append("counts %d %d %d %d %d" % tuple(self.counts))

    def req(self, producto, payload):
        if self.vm == 0:                    # 0x1c8d2 cmp/beq (r6=0)
            self.out.append("R 0")
            return
        self.counts[0] += 1                 # 0x1c8e6 blx +0x10
        self.env_var = self.attach_env      # AttachCurrentThread escribe
        self.out.append("A")
        if self.clazz == 0:                 # 0x1c8ea cmp/beq (r6=0)
            self.out.append("R 0")
            return
        env = self.env_var                  # 0x1c8ee releccion
        self.counts[1] += 1                 # 0x1c902 blx +0x1c4
        self.out.append(
            "M env=%d clazz=%d name=%s sig=%s ret=%d"
            % (env, self.clazz, NAME, SIG, self.mid_ret))
        self.mid_slot = self.mid_ret        # 0x1c90c str r0,[r4]
        if self.mut_on:                     # solo mock: mutacion de la var
            self.env_var = self.mut_env
            self.out.append("E %d" % self.env_var)
        if self.mid_ret == 0:               # 0x1c90e quirk: return 1
            self.out.append("R 1")
            return
        env = self.env_var                  # 0x1c912 releccion
        self.jstr += 1
        self.counts[2] += 1                 # 0x1c91e blx +0x29c
        self.out.append("N env=%d s=%s jstr=%d" % (env, producto, self.jstr))
        self.counts[3] += 1                 # 0x1c936 blx +0x1c8
        self.out.append("O env=%d clazz=%d mid=%d obj=%d payload=%d"
                        % (env, self.clazz, self.mid_slot, self.jstr,
                           payload))
        self.counts[4] += 1                 # 0x1c940 blx +0x5c
        self.out.append("D env=%d obj=%d" % (env, self.jstr))
        self.out.append("R 1")              # 0x1c944 adds r0,r6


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
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (exp, got))
        return False
    checks[0] += 1
    return True


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "purchase_golden.c"),
                         os.path.join(SRC, "purchase.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # U1: vm NULL -> 0 sin ninguna llamada (ni attach).
    ok = run_case("vm-null", ["vm 0", "req GEM_10 3", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U2: vm set, clazz NULL -> attach una vez, 0; la var env queda
    # escrita por el attach (observable con el dump de counts).
    ok = run_case("clazz-null", ["vm 1", "clazz 0", "envval 0x2a",
                                 "req GEM_10 3", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U3: camino feliz — M/N/O/D con la var env post-attach (0x2a, no
    # la preexistente 0), mid almacenado en el slot, R 1.
    ok = run_case("feliz", ["vm 1", "clazz 2", "envval 0x2a",
                            "midret 0x55", "req GEM_10 3", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U4: quirk 0x1c90e — methodID NULL no cambia el retorno (1) y no
    # hay NewStringUTF/Call/Delete; el slot queda en 0.
    ok = run_case("mid-null", ["vm 1", "clazz 2", "envval 0x2a",
                               "midret 0", "req GEM_10 3", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U5: releccion de *env_slot — si la var env cambia durante
    # GetStaticMethodID (mock mutmid), N/O/D usan el valor nuevo (0x33),
    # no el del attach (0x2a).
    ok = run_case("env-reread", ["vm 1", "clazz 2", "envval 0x2a",
                                 "midret 0x55", "mutmid 0x33",
                                 "req GEM_10 3", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U6: passthrough literal de producto/payload (payload negativo,
    # producto con varios caracteres) — NewStringUTF recibe el string
    # tal cual y el 5o arg via pila.
    ok = run_case("passthrough", ["vm 1", "clazz 2", "envval 0x2a",
                                  "midret 0x55",
                                  "req COMBO_FULL_UPGRADE -7", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U7: dos compras seguidas — el handle de NewStringUTF es unico por
    # llamada (jstr 1 y 2) y el slot de mid se reescribe en cada una.
    ok = run_case("dos-compras", ["vm 1", "clazz 2", "envval 0x2a",
                                  "midret 0x55", "req GEM_10 3",
                                  "req POTION_HP 9", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U8: env var preexistente a 0 — sin attach que la escriba no se
    # llega a llamar nada; con attach, todas las calls ven 0x2a aunque
    # la var empezara en 0 (el orden attach->lectura manda).
    ok = run_case("env-cero", ["vm 1", "clazz 2", "envval 0x2a",
                               "midret 0x55", "req A 1", "dump",
                               "clazz 0", "req A 1", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    print("purchase golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
