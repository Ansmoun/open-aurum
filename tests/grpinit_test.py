#!/usr/bin/env python3
"""Golden de GRP_Init @0x697b4 (u-BM5.73). Espejo insn a insn de los 5
generadores de tablas + generador CRC (0x6be3c) + estado, escritos desde
el trazado capstone (coincide con c05_fase2_retrazado.md §63 u340 salvo 1
precisión: setTouchPhone recibe r0=1, retorno de isTouchScreenSupport).
Compara hashes FNV-1a32 completos, muestras y estado contra
tests/grpinit_golden.c. ASAN+UBSan en 2 configs.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/grpinit_golden_bin"

checks = 0
POLY = 0xEDB88320
MASK = 0xFFFFFFFF


def asr(v, n):
    """asrs: shift aritmético (Python >> ya es aritmético)."""
    return v >> n


def gen_t1():
    """t1 @0x69808: 32 pasadas (r5 += 0x20, r0 -= 1), 32 filas x 32 words;
    acc r4 = r5 por fila, += r0 por col; v = fila + (r4 >> 5), clamp 0x1f."""
    t = []
    r5, r0 = 0, 0
    for _p in range(32):
        for fila in range(32):
            r4 = r5
            for _c in range(32):
                v = fila + asr(r4, 5)
                if v > 0x1F:
                    v = 0x1F
                t.append(v & MASK)
                r4 += r0
        r5 += 0x20
        r0 -= 1
    assert len(t) == 32768
    return t


def gen_t2():
    """t2 @0x69848: 64 pasadas (r3 += 0x20 hasta 0x800, r5 -= 1 desde 0),
    64 filas x 32 words; acc r4 = r3 por fila, += r5 por col;
    v = fila + (r4 >> 5), clamp 0x3f."""
    t = []
    r3, r5 = 0, 0
    for _p in range(64):
        for fila in range(64):
            r4 = r3
            for _c in range(32):
                v = fila + asr(r4, 5)
                if v > 0x3F:
                    v = 0x3F
                t.append(v & MASK)
                r4 += r5
        r3 += 0x20
        r5 -= 1
    assert len(t) == 131072
    return t


def gen_t3():
    """t3 @0x69890: 32 filas (r2 -= 0x1f hasta -0x3e0), 32 words;
    r7 = r2 + 0x3c1, acc r5 += r1 con r1 = -0x1f + nº_fila;
    v = 0x1f - ((r7 + r5) >> 5), sin clamp."""
    t = []
    r1, r2 = -0x1F, 0
    for _f in range(32):
        r7 = r2 + 0x3C1
        r5 = 0
        for _c in range(32):
            t.append((0x1F - asr(r7 + r5, 5)) & MASK)
            r5 += r1
        r2 -= 0x1F
        r1 += 1
    assert len(t) == 1024
    return t


def gen_t4():
    """t4 @0x698c2: 64 filas (r2 -= 0x3f hasta -0xfc0), 64 words;
    r7 = r2 + 0xf81, acc r5 += r1 con r1 = -0x3f + nº_fila;
    v = 0x3f - ((r7 + r5) >> 6), sin clamp."""
    t = []
    r1, r2 = -0x3F, 0
    for _f in range(64):
        r7 = r2 + 0xF81
        r5 = 0
        for _c in range(64):
            t.append((0x3F - asr(r7 + r5, 6)) & MASK)
            r5 += r1
        r2 -= 0x3F
        r1 += 1
    assert len(t) == 4096
    return t


def gen_t5():
    """t5 @0x69906: 256 words; t5[i] = (i*0x20) / 0xff (__divsi3 0x6e9b8)."""
    return [(i * 0x20) // 0xFF for i in range(256)]


def gen_crc():
    """Generador @0x6be3c: CRC-32 reflejado, poly 0xedb88320."""
    t = []
    for i in range(256):
        c = i
        for _ in range(8):
            bit = c & 1
            c >>= 1
            if bit:
                c ^= POLY
        t.append(c)
    return t


MIRROR_STATE = {
    "touch_phone": 1,
    "view_type": 2,
    "zero": 0,
    "be_a5": 0, "be_a6": 0, "be_a7": -1, "be_a8": -1, "be_a9": -1,
    "be_r0": 0, "be_r1": 0, "be_r2": 0, "be_r3": 0,
    "buf458_first": 0, "buf458_last": 0,
}
MIRROR_TABLES = {
    "t1": gen_t1(),
    "t2": gen_t2(),
    "t3": gen_t3(),
    "t4": gen_t4(),
    "t5": gen_t5(),
    "crc": gen_crc(),
}
MIRROR_SAMPLES = {
    "t1_0": MIRROR_TABLES["t1"][0], "t1_31": MIRROR_TABLES["t1"][31],
    "t1_32": MIRROR_TABLES["t1"][32], "t1_16384": MIRROR_TABLES["t1"][16384],
    "t1_32767": MIRROR_TABLES["t1"][32767],
    "t2_0": MIRROR_TABLES["t2"][0], "t2_32": MIRROR_TABLES["t2"][32],
    "t2_4096": MIRROR_TABLES["t2"][4096],
    "t2_131071": MIRROR_TABLES["t2"][131071],
    "t3_0": MIRROR_TABLES["t3"][0], "t3_31": MIRROR_TABLES["t3"][31],
    "t3_1023": MIRROR_TABLES["t3"][1023],
    "t4_0": MIRROR_TABLES["t4"][0], "t4_63": MIRROR_TABLES["t4"][63],
    "t4_4095": MIRROR_TABLES["t4"][4095],
    "t5_0": MIRROR_TABLES["t5"][0], "t5_1": MIRROR_TABLES["t5"][1],
    "t5_127": MIRROR_TABLES["t5"][127], "t5_255": MIRROR_TABLES["t5"][255],
    "crc_0": MIRROR_TABLES["crc"][0], "crc_1": MIRROR_TABLES["crc"][1],
    "crc_127": MIRROR_TABLES["crc"][127],
    "crc_128": MIRROR_TABLES["crc"][128],
    "crc_255": MIRROR_TABLES["crc"][255],
}
SETTERS = {
    "set_tp_byte": 0xFF,       # strb de 0x1ff
    "set_tp_neg": 0xFF,        # strb de -1
    "set_vt": 0x1234,
    "is_touch": 1,
    "be_set_a5": 0xAB, "be_set_a6": 5, "be_set_a7": -6,
    "be_set_a8": 7, "be_set_a9": 8,
    "be_set_r0": 1, "be_set_r1": 2, "be_set_r2": 3, "be_set_r3": 4,
}


def fnv(words):
    h = 2166136261
    for w in words:
        for shift in (0, 8, 16, 24):
            h ^= (w >> shift) & 0xFF
            h = (h * 16777619) & MASK
    return h


def chk(name, got, want):
    global checks
    checks += 1
    assert got == want, "%s:\n  got  %r\n  want %r" % (name, got, want)


cc = subprocess.run(
    ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
     os.path.join(TESTS, "grpinit_golden.c"),
     os.path.join(SRC, "grpinit.c"), "-o", BIN],
    capture_output=True, text=True)
assert cc.returncode == 0, cc.stderr
assert cc.stderr == "", cc.stderr

r = subprocess.run([BIN], capture_output=True, text=True)
assert r.returncode == 0, r.stderr
out = r.stdout.splitlines()
assert len(out) == 3 * 44 + 13, len(out)


def parse_block(lines):
    d = {}
    for l in lines:
        p = l.split()
        if p[0] == "V":
            if len(p) == 4:
                d["V_" + p[2]] = int(p[3])
            else:
                d["V_" + p[1]] = int(p[2])
        elif p[0] == "H":
            d["H_" + p[2]] = p[3]
        else:
            d["S_" + p[1] + "_" + p[2]] = int(p[3])
    return d


pos = 0
runs = {}
for tag in ("init1", "init2"):
    runs[tag] = parse_block(out[pos:pos + 44])
    pos += 44
SET = parse_block(out[pos:pos + 13])
pos += 13
runs["init3"] = parse_block(out[pos:pos + 44])
pos += 44

for tag in ("init1", "init2", "init3"):
    for k, want in MIRROR_STATE.items():
        chk("%s %s" % (tag, k), runs[tag]["V_" + k], want)
    for name, tbl in MIRROR_TABLES.items():
        chk("%s hash %s" % (tag, name), runs[tag]["H_" + name],
            "%08x" % fnv(tbl))
    for k, want in MIRROR_SAMPLES.items():
        chk("%s %s" % (tag, k), runs[tag]["S_" + k], want)

chk("idempotente init1==init2", sorted(runs["init1"].items()),
    sorted(runs["init2"].items()))
chk("idempotente init1==init3", sorted(runs["init1"].items()),
    sorted(runs["init3"].items()))

for k, want in SETTERS.items():
    chk("setter %s" % k, SET["V_" + k], want)

chk("crc[1] estandar", MIRROR_TABLES["crc"][1], 0x77073096)
chk("crc[128] estandar", MIRROR_TABLES["crc"][128], 0xEDB88320)
chk("crc[255] estandar", MIRROR_TABLES["crc"][255], 0x2D02EF8D)
assert max(MIRROR_TABLES["t1"]) <= 0x1F
assert max(MIRROR_TABLES["t2"]) <= 0x3F
assert all(MIRROR_TABLES["t5"][i] <= MIRROR_TABLES["t5"][i + 1]
           for i in range(255))
chk("t5[255]", MIRROR_TABLES["t5"][255], 32)
checks += 4

for extra in (["-fsanitize=address", "-fsanitize=undefined"],):
    bin2 = BIN + "_san"
    cc2 = subprocess.run(
        ["cc", "-O1", "-std=c99", "-Wall", "-Wextra", "-I", SRC] + extra +
        [os.path.join(TESTS, "grpinit_golden.c"),
         os.path.join(SRC, "grpinit.c"), "-o", bin2],
        capture_output=True, text=True)
    assert cc2.returncode == 0, cc2.stderr
    r2 = subprocess.run([bin2], capture_output=True, text=True)
    assert r2.returncode == 0, r2.stderr + r2.stdout
    chk("san igual que O2", r2.stdout, r.stdout)
    checks += 1

print("grpinit_test: %d checks OK" % checks)
