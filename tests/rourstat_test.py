#!/usr/bin/env python3
"""Golden de rourstat (resetOurUnitStat @0x5ad1a, dynsym 0x5ad1b).

Referencia independiente en Python que replica el asm 0x5ad1a-0x5aeac
insn a insn (verificado con tools/fase0_dis2.py):

  - Gate: (s16)u[0xa6] != 0 -> salto directo a los clamps 0x5ae94
    (b @0x5ad2e); los resets/formulas NO corren pero los clamps SI.
  - Resets 0x5ad30-0x5ad90: u8[0xda/0xdb]=0; u32[0x20]=u32[0x28]=10;
    u32[0x34..0x40]=1; u32[0x44..0x60]=0; u16[0x64/66/68/6a]=0;
    u16[0x70/78/7a/7c]=1; u16[0x7e/0x80]=0; u16[0x90]=(s16)arg1.
  - Switch sobre (s8)u[0x82]-1 (bhi>3 -> 0x5adda sin escribir 300):
    tabla @0x5adaa bytes 02 06 0d 13 -> casos 0/1/2/3 en
    0x5adae/0x5adb6/0x5adc4/0x5add0. Escribe u16[0x64+2*caso]=0x12c y
    reparte arg1: caso0 r7=arg1; caso1 r6=arg1; caso2 sp4=arg1;
    caso3 sp8=arg1; default todo 0.
  - Formulas 0x5ade2-0x5ae92 (r5=arg1; las 6 blx 0x6e9b8 son
    __aeabi_idiv, truncado hacia cero; bl 0x6e990 @0x5ada6 es el
    trampolin __gnu_thumb1_case_uqi, NO llamada):
      b  = 3*arg1 + 0x14 + idiv(0x1b*arg1, 10)
      v1 = b - (s16)idiv(arg1, 10) - 10        -> u32[0x20]=u32[0x1c]=v1
      h1 = idiv(3*arg1, 0x28)                  (@0x5ae2c-2e, r0=[sp,#0x10]=3*arg1)
      t  = idiv((0x19*arg1 + 0x32) * (arg1+2), 10) + 0x64   (@0x5ae10-28)
      h2 = idiv(t, h1 + 5)                     (@0x5ae32-36, r1=h1+5)
      v2 = idiv(idiv((0x12*arg1 + 0x24) * (arg1+2), 10) + 0x64, 0x28)
      s  = h2 + v2 - arg1 - 3                  -> u32[0x38]=u32[0x40]=h2+v2,
                                                  u32[0x34]=u32[0x3c]=s
      u16[0x70]=0; u16[0x78]=0x50; u16[0x7c]=5; u16[0x7e]=0x64
      k  = idiv(s, 0x64)                       (@0x5ae78)
      u32[0x44]=sp8*k; u32[0x48]=sp4*k; u32[0x4c]=r7*k; u32[0x50]=r6*k
  - Clamps 0x5ae94-0x5aea6 (SIEMPRE): u32[0x1c]=min(u32[0x1c],u32[0x20]);
    u32[0x24]=min(u32[0x24],u32[0x28]).

Compara el buffer completo de 0x1e0 bytes (pre-llenado LCG, mismo
generador que el CLI) contra el C `rourstat`.

Uso: python3 tests/rourstat_test.py   (desde la raiz del repo)
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "port", "build", "paperdoll")


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def s8(v):
    v &= 0xFF
    return v - 0x100 if v & 0x80 else v


def i32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v & 0x80000000 else v


def mul32(a, b):
    return i32((a * b) & 0xFFFFFFFF)


def cdiv(a, b):
    q = abs(a) // abs(b)
    if (a < 0) != (b < 0):
        q = -q
    return q


def ref_rourstat(u, arg1):
    if s16(u[0xa6] | (u[0xa7] << 8)) == 0:
        u[0xda] = 0
        u[0xdb] = 0
        for off in (0x20, 0x28):
            u[off:off + 4] = i32(10).to_bytes(4, "little")
        for off in range(0x34, 0x44, 4):
            u[off:off + 4] = i32(1).to_bytes(4, "little")
        for off in range(0x44, 0x64, 4):
            u[off:off + 4] = i32(0).to_bytes(4, "little")
        for off in (0x64, 0x66, 0x68, 0x6a):
            u[off:off + 2] = b"\x00\x00"
        for off in (0x70, 0x78, 0x7a, 0x7c):
            u[off:off + 2] = (1).to_bytes(2, "little")
        u[0x7e:0x82] = b"\x00\x00\x00\x00"
        u[0x90:0x92] = (s16(arg1) & 0xFFFF).to_bytes(2, "little")
        r6 = r7 = sp4 = sp8 = 0
        c = s8(u[0x82]) - 1
        if c > 3:
            r6 = 0
            r7 = 0
        elif c == 0:
            u[0x68:0x6a] = i32(0x12c).to_bytes(2, "little")
            r7 = arg1
        elif c == 1:
            u[0x6a:0x6c] = i32(0x12c).to_bytes(2, "little")
            r6 = arg1
        elif c == 2:
            u[0x66:0x68] = i32(0x12c).to_bytes(2, "little")
            sp4 = arg1
        else:
            u[0x64:0x66] = i32(0x12c).to_bytes(2, "little")
            sp8 = arg1
        b = mul32(mul32(3, arg1) + 0x14 + cdiv(mul32(0x1b, arg1), 10), 1)
        v1 = b - s16(cdiv(arg1, 10)) - 10
        u[0x20:0x24] = i32(v1).to_bytes(4, "little")
        u[0x1c:0x20] = i32(v1).to_bytes(4, "little")
        h1 = cdiv(mul32(3, arg1), 0x28)
        t = cdiv(mul32(mul32(0x19, arg1) + 0x32, arg1 + 2), 10) + 0x64
        h2 = cdiv(t, h1 + 5)
        v2 = cdiv(cdiv(mul32(mul32(0x12, arg1) + 0x24, arg1 + 2), 10) + 0x64,
                  0x28)
        s = h2 + v2 - arg1 - 3
        u[0x38:0x3c] = i32(h2 + v2).to_bytes(4, "little")
        u[0x40:0x44] = i32(h2 + v2).to_bytes(4, "little")
        u[0x34:0x38] = i32(s).to_bytes(4, "little")
        u[0x3c:0x40] = i32(s).to_bytes(4, "little")
        u[0x70:0x72] = (0).to_bytes(2, "little")
        u[0x78:0x7a] = (0x50).to_bytes(2, "little")
        u[0x7c:0x7e] = (5).to_bytes(2, "little")
        u[0x7e:0x80] = (0x64).to_bytes(2, "little")
        k = cdiv(s, 0x64)
        u[0x44:0x48] = i32(mul32(sp8, k)).to_bytes(4, "little")
        u[0x48:0x4c] = i32(mul32(sp4, k)).to_bytes(4, "little")
        u[0x4c:0x50] = i32(mul32(r7, k)).to_bytes(4, "little")
        u[0x50:0x54] = i32(mul32(r6, k)).to_bytes(4, "little")
    if i32(int.from_bytes(u[0x1c:0x20], "little")) > \
            i32(int.from_bytes(u[0x20:0x24], "little")):
        u[0x1c:0x20] = u[0x20:0x24]
    if i32(int.from_bytes(u[0x24:0x28], "little")) > \
            i32(int.from_bytes(u[0x28:0x2c], "little")):
        u[0x24:0x28] = u[0x28:0x2c]


def run_case(arg1, u82, a6, seed):
    lcg = seed & 0xFFFFFFFF
    ref = bytearray(0x1E0)
    for i in range(0x1E0):
        lcg = (lcg * 1103515245 + 12345) & 0xFFFFFFFF
        ref[i] = (lcg >> 16) & 0xFF
    ref[0xa6:0xa8] = (s16(a6) & 0xFFFF).to_bytes(2, "little")
    ref[0x82] = u82 & 0xFF
    ref_rourstat(ref, arg1)
    out = subprocess.run([BIN, "x", "rourstat", str(arg1), str(u82),
                          str(a6), str(seed)],
                         capture_output=True, text=True)
    assert out.returncode == 0, out.stderr
    line = out.stdout.strip().splitlines()[0]
    assert line.startswith("U "), line
    got = bytes.fromhex(line[2:])
    assert len(got) == 0x1E0, len(got)
    return got == bytes(ref)


def main():
    checks = 0
    cases = []
    for arg1 in (0, 1, 5, 10, 27, 100, 300, 1000, 4095):
        for u82 in (0, 1, 2, 3, 4, 5, 200, 255):
            cases.append((arg1, u82, 0, 42))
    for seed in (0, 1, 7, 0xdeadbeef, 0xffffffff):
        cases.append((150, 2, 0, seed))
        cases.append((300, 3, 1, seed))
        cases.append((75, 255, -1, seed))
    for arg1, u82, a6, seed in cases:
        assert run_case(arg1, u82, a6, seed), \
            "mismatch arg1=%d u82=%d a6=%d seed=%#x" % (arg1, u82, a6, seed)
        checks += 1
    print("ROURSTAT PASS=%d FAIL=0" % checks)


if __name__ == "__main__":
    main()
