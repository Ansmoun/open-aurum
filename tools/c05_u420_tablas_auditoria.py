#!/usr/bin/env python3
"""u420 apéndice: resolución de las 2 lecturas de tabla de r0 (mainMenuKey
@0x2A3B4 y mainMenuTouch @0x2A432) + verificación byte-cruda de los movs r0
de los 28 sites (auditoría independiente de capstone)."""
from elftools.elf.elffile import ELFFile

SO = "extracted/lib/armeabi/libGameNDKLIB.so"
f = open(SO, "rb")
elf = ELFFile(f)
segs = [(s["p_vaddr"], s["p_filesz"], s.data()) for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"]

def read(addr, n):
    for base, size, data in segs:
        if base <= addr < base + size:
            off = addr - base
            return data[off:off+n].ljust(n, b"\x00")
    raise ValueError(hex(addr))

def u16(a): return int.from_bytes(read(a, 2), "little")
def u32(a): return int.from_bytes(read(a, 4), "little")
def u8(a): return read(a, 1)[0]

# --- mainMenuKey @0x2A3B4 ---
# ldr r3,[pc,#0x24] @0x2A3A4 -> literal en align4(0x2A3A8)+0x24
lit1 = 0x2A3A8 + 0x24
v1 = u32(lit1)
base1 = v1 + 0x2A3AA + 0x2C   # add r3,pc (PC=0x2A3AA) + adds #0x2C
print(f"mainMenuKey: literal@{lit1:#x}={v1:#x} -> tabla base {base1:#x}, r0 = *(u8*)(base+idx), idx<=4")
print("  tabla[0..7]:", " ".join(f"{u8(base1+i):#04x}" for i in range(8)))

# --- mainMenuTouch @0x2A432 ---
# ldr r3,[pc,#0x7c] @0x2A426 -> literal en align4(0x2A42A)+0x7c
lit2 = 0x2A428 + 0x7C
v2 = u32(lit2)
base2 = v2 + 0x2A430 + 0x31   # add r3,pc (PC=0x2A430) + adds #0x31
print(f"mainMenuTouch: literal@{lit2:#x}={v2:#x} -> tabla base {base2:#x}, r0 = (s8)*(base+r6), r6=(u8)idx")
print("  tabla[0..7]:", " ".join(f"{u8(base2+i):#04x}" for i in range(8)))

# --- auditoría byte-cruda de los movs r0 en los 28 sites ---
SITES_MOV = [
    (0x2A188, 7), (0x2A20E, 7), (0x2A2F2, 7), (0x2A3B2, 6), (0x2A460, 6),
    (0x2A4C2, 7), (0x2A4E0, 7), (0x2A7BC, 4), (0x2A848, 4), (0x2B44E, 7),
    (0x2B4EC, 0x17), (0x2B540, 7), (0x2B62C, 7), (0x2B6EE, 0x17), (0x2B71A, 7),
    (0x2D3F8, 0x18), (0x2D788, 7), (0x33D76, 4), (0x3A90A, 8), (0x3AA3C, 8),
    (0x40DAE, 0x17), (0x40FA8, 0xC), (0x49BCC, 0x18), (0x4D632, 0x18),
    (0x4D6C8, 0x18), (0x4DB98, 0x18), (0x4DBC4, 0x18),
]
ok = 0
for a, v in SITES_MOV:
    hw = u16(a)
    # movs r0, #imm8 T1: 001 00 rdn imm8 -> 0x2000 | (rd<<0... ) rdn=0 => 0x20 imm
    if (hw & 0xFF00) == 0x2000 and (hw & 0xFF) == v:
        ok += 1
    else:
        print(f"  DIVERGE @ {a:#x}: hw={hw:#06x} esperado movs r0,#{v}")
print(f"movs byte-crudos: {ok}/{len(SITES_MOV)} CONFORMES")
