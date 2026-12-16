#!/usr/bin/env python3
# u471: checkNetworkStatus wrapper (contract_jni §42)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
check((u16(0x1C704) & 0xFF00) == 0xB500, "0x1C704 no es push")
lit6 = u32(((0x1C706 + 4) & ~3) + (u16(0x1C706) & 0xFF) * 4)
check((0x1C70C + lit6) & 0xFFFFFFFF == 0x1062D8, "struct != 0x1062D8")
lit5 = u32(((0x1C710 + 4) & ~3) + (u16(0x1C710) & 0xFF) * 4)
check((0x1C71A + lit5) & 0xFFFFFFFF == 0x791EC, "env2 != 0x791EC")
litn = u32(((0x1C728 + 4) & ~3) + (u16(0x1C728) & 0xFF) * 4)
check((0x1C736 + litn) & 0xFFFFFFFF == 0x748E7, "nombre != checkNetworkStatus")
lits = u32(((0x1C72A + 4) & ~3) + (u16(0x1C72A) & 0xFF) * 4)
check((0x1C738 + lits) & 0xFFFFFFFF == 0x748FA, "firma != ()I")
litm = u32(((0x1C73A + 4) & ~3) + (u16(0x1C73A) & 0xFF) * 4)
check((0x1C742 + litm) & 0xFFFFFFFF == 0x791F0, "mid slot != 0x791F0")
check(u16(0x1C72E) == 0x24E2 and u16(0x1C730) == 0x0064, "GetStaticMethodID 0x1C4")
print(f"u471: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
