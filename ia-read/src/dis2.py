#!/usr/bin/env python3
"""dis2.py reencarnado: desensambla por funcion (espacio Ghidra = ELF + 0x10000).
Uso: python3 dis2.py <addr_ghidra> [nbytes]
"""
import sys, io
from elftools.elf.elffile import ELFFile

SO = "/workspace/github__Ansmoun__open-aurum/extracted/lib/armeabi/libGameNDKLIB.so"
GHIDRA_DELTA = 0x10000

raw = open(SO, "rb").read()
elf = ELFFile(io.BytesIO(raw))
segs = []
for seg in elf.iter_segments():
    if seg["p_type"] == "PT_LOAD":
        segs.append((seg["p_vaddr"], seg["p_filesz"], seg["p_offset"]))

def read(vaddr, size):
    for va, sz, off in segs:
        if va <= vaddr and vaddr + size <= va + sz:
            return raw[off + vaddr - va : off + vaddr - va + size]
    return None

def main():
    addr = int(sys.argv[1], 16)
    n = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x180
    code = read(addr - GHIDRA_DELTA, n)
    if code is None:
        print("addr fuera de segmentos"); return 1
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
    md.detail = True
    for ins in md.disasm(code, addr):
        line = "%08x  %-8s %s" % (ins.address, ins.mnemonic, ins.op_str)
        ann = ""
        if ins.mnemonic.startswith("ldr") and "pc" in ins.op_str:
            base = (ins.address + 4) & ~3
            try:
                imm = int(ins.op_str.split("#")[1].rstrip("]"), 16)
            except Exception:
                imm = 0
            pa = base + imm - GHIDRA_DELTA
            w = read(pa, 4)
            if w:
                val = int.from_bytes(w, "little")
                ann = "  ; pool ELF@%08x = 0x%08x (%d)" % (pa, val, val)
        if ins.mnemonic in ("bl", "blx") and ins.operands:
            ann = "  ; -> 0x%x" % ins.operands[-1].imm
        print(line + ann)
    return 0

if __name__ == "__main__":
    sys.exit(main())
