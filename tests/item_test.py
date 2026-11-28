#!/usr/bin/env python3
"""Golden de item (checkEquipItem @0x63b3c + getItemSellPrice @0x63b4c).

Referencia independiente en Python: re-parsea ITEM_DATA/ITEM_PRICE_DATA
del ELF y replica el pseudocodigo (extracted/pdc/getItemSellPrice.c y
checkEquipItem.c). Compara contra la salida del CLI C `item <count> <plus>`.

Uso: python3 tests/item_test.py   (desde la raiz del repo)
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")


def vaddr_to_off(data, vaddr):
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, _, p_filesz, _ = struct.unpack_from("<6I", data, o)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % vaddr)


def load_data():
    data = open(SO, "rb").read()
    off = vaddr_to_off(data, 0xeeaf0)
    item_data = data[off:off + 7812]
    off2 = vaddr_to_off(data, 0xed414)
    price_data = data[off2:off2 + 3472]
    return item_data, price_data


def check_equip(typ):
    return 1 if typ <= 0x10 else 0


def sell_price(item_data, price_data, item_id, count, plus):
    typ = item_data[item_id * 9] & 0xFF
    if check_equip(typ):
        if plus > 4:
            return 0
        mult = 10 if plus == 0 else (20 if plus == 1 else 50)
        return count * mult
    price = struct.unpack_from("<I", price_data, item_id * 4)[0]
    return price // 10


def main():
    item_data, price_data = load_data()
    n_ids = len(item_data) // 9
    fails = 0
    checks = 0
    for count, plus in [(0, 0), (1, 0), (7, 1), (7, 2), (7, 4), (7, 5),
                        (255, 0), (999, 3), (-3, 0), (32767, 1)]:
        out = subprocess.run([BIN, "x", "item", str(count), str(plus)],
                             capture_output=True, text=True).stdout.strip().split("\n")
        assert out[0] == "N %d" % n_ids, out[0]
        for line in out[1:]:
            _, id_s, _, typ_s, _, eq_s, _, price_s = line.split()
            item_id, typ, eq, price = (int(id_s), int(typ_s),
                                       int(eq_s), int(price_s))
            want_typ = item_data[item_id * 9] & 0xFF
            want_eq = check_equip(want_typ)
            want_price = sell_price(item_data, price_data, item_id, count, plus)
            checks += 1
            if (typ, eq, price) != (want_typ, want_eq, want_price):
                fails += 1
                if fails <= 10:
                    print("FALLO count=%d plus=%d id=%d: C=(%d,%d,%d) py=(%d,%d,%d)"
                          % (count, plus, item_id, typ, eq, price,
                             want_typ, want_eq, want_price))
    print("item golden: %d checks, %d fallos" % (checks, fails))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
