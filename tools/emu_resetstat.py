#!/usr/bin/env python3
"""Harness Unicorn para resetMyStat @ELF 0x5d175 (libGameNDKLIB.so ARM Thumb).

Ejecuta la funcion ORIGINAL (bytecode ARM real) sobre estado sintetico y
dumpea la memoria final (unidad + globals + party) como golden para los
tests del porte C. Los helpers (getCharSetType, getItemWeaponStyle,
getWeaponItemType, checkEquip*, equipSet*, getSetBonus*, getPassiveSkill*,
__divsi3, __gnu_thumb1_case_*) corren como codigo real del .so.

Uso:
  python3 tools/emu_resetstat.py                      # estado por defecto
  python3 tools/emu_resetstat.py STATE.json OUT.json  # estado custom
  python3 tools/emu_resetstat.py --print-default      # volcar estado default

El estado (JSON) permite sobreescribir:
  unit       : dict {offset_hex: valor} sobre la unidad 0x1e0 prellenada 0xAB
  party_p    : dict sobre el struct P de *(int*)0x11181c
  roster     : dict sobre el array de roster *(int*)0x110864 (stride 0x1a)
  members    : lista de dicts sobre los records de miembro (base 0x11e872,
               stride 0x6a); índice = miembro
  globals    : dict {"0x110864": valor, ...} writes crudos (u32)
  raw        : dict {"addr_hex": "hexbytes"} writes crudos de bytes

Golden: dumpea BSS completa 0x110000-0x120000, P (0x1000), roster (0x400),
unidad y el byte currentWeaponType (0x7d040) para diff byte a byte.
"""
import json
import struct
import sys

from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_MODE_THUMB,
                     UC_HOOK_INTR, UC_HOOK_MEM_INVALID)
from unicorn.arm_const import (
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
    UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
    UC_ARM_REG_R12, UC_ARM_REG_LR, UC_ARM_REG_SP, UC_ARM_REG_PC,
    UC_ARM_REG_CPSR,
)

sys.path.insert(0, "tools")
from elfread import Elf  # noqa: E402

SO = "extracted/lib/armeabi/libGameNDKLIB.so"

RESETMYSTAT = 0x5D175
GOT_BASE = 0x79EB4
UNIT_ADDR = 0x20000000
UNIT_SIZE = 0x1E0
P_PTR_ADDR = 0x11181C
P_ADDR = 0x20001000
ROSTER_PTR_ADDR = 0x110864
ROSTER_ADDR = 0x20002000
MEMBERS_ADDR = 0x11E872
MEMBER_STRIDE = 0x6A
MEMBER_COUNT = 8
STACK_ADDR = 0x30000000
STACK_TOP = 0x3000F000
MAGIC_RET = 0x2000F000

# region completa que se dumpea para golden-diff byte a byte
BSS_DUMP_ADDR = 0x110000
BSS_DUMP_SIZE = 0x10000
CWT_ADDR = 0x7D040  # currentWeaponType (byte, en data del .so)

DEFAULT_STATE = {
    # heroe: cid 3, clase etc. se dejan a la fase A/tail
    "unit": {"0x000": 0, "0x002": 0, "0x012": 0,
             "0x090": 20, "0x0a6": 2},
    "party_p": {"0x020": 55, "0x090": 20},
    "roster": {"0x002": 1, "0x006": 2},
    "members": [
        {"0x000": 3, "0x002": 1, "0x004": 2, "0x010": 30,
         "0x014": 5, "0x016": 3, "0x018": 4, "0x019": 1,
         "0x01a": 7, "0x01b": 2, "0x01c": 10, "0x01d": 0, "0x01e": 1,
         "0x01f": 0, "0x020": 2, "0x021": 0, "0x022": 9, "0x023": 0,
         "0x024": 17, "0x025": 0, "0x026": 22, "0x027": 0, "0x028": 11,
         "0x029": 0, "0x02a": 16, "0x02b": 0},
        {"0x000": 5, "0x002": 1, "0x004": 1, "0x006": 644,
         "0x010": 12, "0x014": 2, "0x016": 8, "0x018": 0, "0x019": 0,
         "0x01a": 0, "0x01b": 0, "0x01c": 0, "0x01d": 0, "0x01e": 0,
         "0x01f": 0, "0x020": 0, "0x021": 0, "0x022": 0, "0x023": 0,
         "0x024": 0, "0x025": 0, "0x026": 0, "0x027": 0, "0x028": 0,
         "0x029": 0, "0x02a": 0, "0x02b": 0},
    ],
    "globals": {"0x110864": ROSTER_ADDR, "0x11181c": P_ADDR,
                "0x11c5a1": 0},
    "raw": {"0x11e878": "bc02bd02"},  # halfword ids 700/701 en member 0
}


def _apply_dict(base, size, patch, label):
    for k, v in patch.items():
        off = int(k, 16)
        if off + 4 > size:
            raise SystemExit("offset %s fuera de %s" % (k, label))
        struct.pack_into("<I", base, off, v & 0xFFFFFFFF)


def load_so(uc):
    e = Elf(SO)
    mapped = []
    for va, fo, fsz, msz in e.segs:
        start = va & ~0xFFF
        end = (va + msz + 0xFFF) & ~0xFFF
        for (s0, s1) in mapped:
            if start < s1 and end > s0:
                raise SystemExit("PT_LOAD solapados")
        uc.mem_map(start, end - start)
        mapped.append((start, end))
        uc.mem_write(va, e.data[fo:fo + fsz])
    return e


def setup_state(uc, state):
    unit = bytearray(b"\xAB" * UNIT_SIZE)
    _apply_dict(unit, UNIT_SIZE, state.get("unit", {}), "unit")
    uc.mem_write(UNIT_ADDR, bytes(unit))

    p = bytearray(0x1000)
    _apply_dict(p, 0x1000, state.get("party_p", {}), "party_p")
    uc.mem_write(P_ADDR, bytes(p))

    roster = bytearray(0x400)
    _apply_dict(roster, 0x400, state.get("roster", {}), "roster")
    uc.mem_write(ROSTER_ADDR, bytes(roster))

    mems = bytearray(MEMBER_STRIDE * MEMBER_COUNT)
    for i, patch in enumerate(state.get("members", [])):
        _apply_dict(mems, MEMBER_STRIDE * MEMBER_COUNT,
                    {hex(int(k, 16) + i * MEMBER_STRIDE): v
                     for k, v in patch.items()}, "member %d" % i)
    uc.mem_write(MEMBERS_ADDR, bytes(mems))

    for k, v in state.get("globals", {}).items():
        uc.mem_write(int(k, 16), struct.pack("<I", v & 0xFFFFFFFF))
    for k, hexs in state.get("raw", {}).items():
        uc.mem_write(int(k, 16), bytes.fromhex(hexs))


def run(state):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    load_so(uc)
    uc.mem_map(0x20000000, 0x20000)
    uc.mem_map(STACK_ADDR, 0x10000)
    uc.mem_write(MAGIC_RET, b"\x00\xbf")  # nop de espera
    setup_state(uc, state)

    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_R0, UNIT_ADDR)
    uc.reg_write(UC_ARM_REG_R6, GOT_BASE)
    uc.reg_write(UC_ARM_REG_LR, MAGIC_RET)

    errors = []

    def hook_mem(utype, access, address, size, value, user):
        msg = "mem %s addr=0x%08x size=%d pc=0x%08x lr=0x%08x r6=0x%08x sp=0x%08x" % (
            access, address, size,
            uc.reg_read(UC_ARM_REG_PC) & ~1,
            uc.reg_read(UC_ARM_REG_LR), uc.reg_read(UC_ARM_REG_R6),
            uc.reg_read(UC_ARM_REG_SP))
        errors.append(msg)
        print("FALLO:", msg, file=sys.stderr)

    def hook_intr(uc_, intno, user):
        errors.append("intr %d pc=0x%08x" % (intno, uc_.reg_read(UC_ARM_REG_PC)))

    uc.hook_add(UC_HOOK_MEM_INVALID, hook_mem)
    uc.hook_add(UC_HOOK_INTR, hook_intr)

    uc.emu_start(RESETMYSTAT, MAGIC_RET, timeout=20 * 1000000, count=0)

    unit = bytes(uc.mem_read(UNIT_ADDR, UNIT_SIZE))
    dump = {"unit": unit.hex()}
    dump["bss"] = bytes(uc.mem_read(BSS_DUMP_ADDR, BSS_DUMP_SIZE)).hex()
    dump["p"] = bytes(uc.mem_read(P_ADDR, 0x1000)).hex()
    dump["roster"] = bytes(uc.mem_read(ROSTER_ADDR, 0x400)).hex()
    dump["cwt"] = "%02x" % bytes(uc.mem_read(CWT_ADDR, 1))[0]
    dump["errors"] = errors
    return dump


def main():
    argv = sys.argv[1:]
    if argv and argv[0] == "--print-default":
        print(json.dumps(DEFAULT_STATE, indent=1))
        return
    state = DEFAULT_STATE
    out = "/tmp/golden_arm.json"
    if len(argv) >= 1:
        state = json.load(open(argv[0]))
    if len(argv) >= 2:
        out = argv[1]
    dump = run(state)
    json.dump(dump, open(out, "w"), indent=1)
    if dump["errors"]:
        print("ERRORES:")
        for e in dump["errors"][:20]:
            print(" ", e)
        sys.exit(1)
    print("golden OK -> %s" % out)


if __name__ == "__main__":
    main()
