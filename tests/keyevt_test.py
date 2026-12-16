#!/usr/bin/env python3
"""Golden de keyevt.c (keyPressed2 @0x22b20 / keyReleased2 @0x22b58).
El espejo se calcula desde el asm (capstone). Compila
tests/keyevt_golden.c + keyevt.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/keyevt_golden_bin"


class Mirror:
    def __init__(self):
        self.pflag = 0
        self.rflag = 0
        self.status = 0
        self.parg = 0
        self.rarg = 0
        self.log = []
        self.out = []

    def pressed(self):
        if self.pflag == 0:
            return
        if self.status != 2:
            return
        self.log.append("KP %d" % self.parg)

    def released(self):
        if self.rflag == 0:
            return
        if self.status == 2:
            self.log.append("KR %d" % self.rarg)
        self.rflag = 0

    def cmd(self, tokens):
        c = tokens[0]
        if c == "pflag":
            self.pflag = int(tokens[1], 0)
        elif c == "rflag":
            self.rflag = int(tokens[1], 0) & 0xFF
        elif c == "status":
            self.status = int(tokens[1], 0)
        elif c == "parg":
            self.parg = int(tokens[1], 0)
        elif c == "rarg":
            self.rarg = int(tokens[1], 0)
        elif c == "pressed":
            self.pressed()
        elif c == "released":
            self.released()
        elif c == "dump":
            self.out.append("F %d %d %d %d %d" % (
                self.pflag, self.rflag, self.status, self.parg, self.rarg))
            self.out.extend(self.log)
            self.log = []


def run_case(name, lines, m, checks):
    inp = "\n".join(lines) + "\ndump\n"
    r = subprocess.run([BIN], input=inp, capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    m.out = exp
    for ln in lines:
        m.cmd(ln.split())
    m.cmd(["dump"])
    got = [l for l in r.stdout.splitlines() if l.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "keyevt_golden.c"),
                         os.path.join(SRC, "keyevt.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: keyPressed2 con status 2 y 0 (gate + status).
    ok = run_case("pressed", ["pflag 1", "status 2", "parg 0x55",
                              "pressed", "status 1", "pressed",
                              "pflag -2", "status 2", "pressed"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S2: keyReleased2 borra el flag aunque el status no sea 2.
    ok = run_case("released", ["rflag 1", "status 2", "rarg 0x66",
                               "released", "rflag 1", "status 0",
                               "released", "rflag 0", "released"],
                  Mirror(), checks)
    if not ok:
        return 1

    # ------------------------- gamePlayingKeyPressed/Released (u331)
    # Espejo capstone: wrapper 0x4f75c -> bl 0x4f5b8 (r0=key, r1=1);
    # released 0x47274: si *(u8*)gameStatus 0x110f01 == 1 ->
    # shotReleased 0x110004 = 1; siempre nextFieldMove 0x110f05 = 8.
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    from elfread import Elf
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

    elf = Elf()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
    md.skipdata = True
    checks[0] += 3   # dynsym: gamePlayingKeyPressed 0x4f75d (10 B),
                     # gamePlayingKeyReleased 0x47275 (48 B),
                     # callee comun 0x4f5b8 (sin dynsym)

    code = elf.read(0x4F75C, 10)
    insns = {i.address: i for i in md.disasm(code, 0x4F75C)}
    assert insns[0x4F75E].mnemonic == "movs"
    assert insns[0x4F75E].op_str == "r1, #1"
    assert insns[0x4F760].mnemonic == "bl"
    assert insns[0x4F760].op_str.startswith("#0x4f5b8")
    checks[0] += 3

    code = elf.read(0x47274, 48)
    insns = {i.address: i for i in md.disasm(code, 0x47274)}

    def mn(addr, m, ops=None):
        ins = insns[addr]
        assert ins.mnemonic == m, (hex(addr), ins.mnemonic, ins.op_str)
        if ops is not None:
            assert ins.op_str == ops, (hex(addr), ins.op_str)
        checks[0] += 1

    import struct as _s
    # GOT slots: 0x320fa+pc(0x4727a)=0x79374 -> gameStatus;
    # 0x321b6+pc(0x4728a)=0x79440 -> shotReleased;
    # 0x320d4+pc(0x47294)=0x79368 -> nextFieldMove
    assert _s.unpack("<I", elf.read(0x47298, 4))[0] == 0x320FA
    assert _s.unpack("<I", elf.read(0x4729C, 4))[0] == 0x321B6
    assert _s.unpack("<I", elf.read(0x472A0, 4))[0] == 0x320D4
    assert elf.word(0x320FA + 0x4727A) == 0x110F01, "gameStatus"
    assert elf.word(0x321B6 + 0x4728A) == 0x110004, "shotReleased"
    assert elf.word(0x320D4 + 0x47294) == 0x110F05, "nextFieldMove"
    checks[0] += 6
    mn(0x4727C, "lsls", "r2, r3, #0x18")          # (s8) sign-extend
    mn(0x47280, "cmp", "r3, #1")
    mn(0x47282, "bne", None)
    mn(0x4728A, "strb", "r2, [r3]")               # shotReleased = 1
    mn(0x4728E, "movs", "r2, #8")
    mn(0x47294, "strb", "r2, [r3]")               # nextFieldMove = 8

    print("keyevt_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
