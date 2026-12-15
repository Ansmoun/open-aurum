#!/usr/bin/env python3
"""Golden de unitpool (spawnMonster @0x4926c + addNewUnit @0x46df8 +
dropUnit @0x238cc + checkPositionMoveO @0x23728 + pool/getUnitFromPool
@0x46dc0 + setUnitObjPosition/setUnitMapObjPosition/cPtO/cOtP).

Referencia independiente en Python traducida del pseudocodigo y del asm
(capstone). Compara el estado final (unidades + mapa de ocupantes) contra
el CLI C `unitpool`.

Uso: python3 tests/unitpool_test.py   (desde la raiz del repo)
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


def load_char_data():
    data = open(SO, "rb").read()
    off = vaddr_to_off(data, 0x10049c)
    return data[off:off + 7540]


ENEMY_TYPE_TAB = [0, 0, 0, 1, 1, 1, 2, 4, 0, 3, 3]  # @0x778e7

# setUnitImageNumber @0x69290 (tablas del ELF, mismo mapa que npc_test).
CID_ELF = 0x7A00C        # charImageDefine, records de 22 B (u16 LE)
SPD_ELF = 0x7B8F8        # setPartyDefine, records de 20 B (10 x u16)
CHARD_ELF = 0x10049C     # CHAR_DATA, records de 0x1a
MONSTER_MASK = 0x7BF     # literal @ELF 0x58d44 (kind 2 exento)
PAIRS = [
    (0x7CC75, 40, 2),    # helmet
    (0x7CBF9, 55, 2),    # head
    (0x7C912, 172, 4),   # body (u16)
    (0x7C824, 61, 2),    # sword
    (0x7C789, 47, 2),    # shield
    (0x7C6B4, 83, 2),    # armor
    (0x7C5FF, 63, 2),    # righthand
    (0x7C586, 48, 2),    # lefthand
    (0x7C516, 46, 2),    # boots
    (0x7C4AC, 44, 2),    # etclayer
]
_SO = None


def so_read(vaddr, n):
    global _SO
    if _SO is None:
        _SO = open(SO, "rb").read()
    off = vaddr_to_off(_SO, vaddr)
    return _SO[off:off + n]


def resolve_parts_img(char_idx):
    """setUnitImageNumber @0x69290: (arch, parts[10]) con rama monstruo."""
    cid = so_read(CID_ELF + char_idx * 22, 22)
    arch = s16(cid[0] | cid[1] << 8)
    parts = []
    for s in range(10):
        addr, cnt, stride = PAIRS[s]
        raw = so_read(SPD_ELF + arch * 20 + s * 2, 2)
        orig = s16(raw[0] | raw[1] << 8)
        var = s16(cid[2 + s * 2] | cid[3 + s * 2] << 8)
        resolved = orig
        for i in range(cnt):
            p = so_read(addr + i * stride, stride)
            a = s16(p[0] | p[1] << 8) if stride == 4 else p[0]
            b = s16(p[2] | p[3] << 8) if stride == 4 else s8(p[1])
            if a == orig and b == var:
                resolved = i
                break
        parts.append(resolved)
    rec = so_read(CHARD_ELF + char_idx * 0x1A, 0x1A)
    kind = rec[0] | rec[1] << 8
    if kind <= 10 and (1 << kind) & MONSTER_MASK:
        parts[1] = s8(rec[0x14])
        parts[3] = s8(rec[0x16])
        parts[4] = s8(rec[0x18])
    return arch, parts


def s8(v):
    return v - 256 if v >= 128 else v


def s16(v):
    return v - 65536 if v >= 32768 else v


class Sim:
    def __init__(self, W, H, seed, char_data):
        self.W = W
        self.H = H
        self.lcg = seed & 0xFFFFFFFF
        self.char_data = char_data
        self.board = [0xFF] * 0x6000
        self.board[0x5155] = W
        self.board[0x5156] = H
        for x in range(W):
            for y in range(H):
                self.board[x * 0x33 + y + 0xd] = 0
        self.units = [[0] * 0x1e0 for _ in range(0x28)]
        for i in range(0x28):
            self.units[i][0] = i
        self.counts = [0, 0, 0, 0]
        self.unit_index = {}   # slot -> indice de unidad
        self.spawn_unit = None
        self.spawn_monster_count = 0

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def setup(self, n_pre):
        for x in range(self.W):
            for y in range(self.H):
                r = self.rnd()
                cell = 0x4728 + x * 0x33 + y
                if r % 7 == 0:
                    self.board[cell + 4] = 0x7f
                elif r % 7 == 1:
                    self.board[cell + 4] = 0x80 | ((r >> 8) % 0x1f)
                elif r % 7 == 2:
                    self.board[x * 0x33 + y + 0xd] = 1
        for i in range(min(n_pre, 0x28)):
            u = self.units[i]
            r = self.rnd()
            u[0xd8] = 1
            self.u16(u, 0xa6, 1)
            u[0x12] = r % 11
            u[0xd9] = 1 if i % 3 == 0 else 0
            tx = self.rnd() % self.W
            ty = self.rnd() % self.H
            self.u16(u, 0x92, tx * 0x12 + 9)
            self.u16(u, 0x94, ty * 0x12 + 9)
            self.counts[1] += 1
            self.unit_index[0x28 + i] = i
            cell = 0x4728 + tx * 0x33 + ty
            if self.board[cell + 4] == 0xFF:
                self.board[cell + 4] = i

    @staticmethod
    def u16(u, off, v):
        u[off] = v & 0xFF
        u[off + 1] = (v >> 8) & 0xFF

    def rd16(self, u, off):
        return u[off] | (u[off + 1] << 8)

    def set_unit_status(self, ui, status):
        u = self.units[ui]
        if s8(u[0x96]) != status:
            self.u16(u, 0xac, 0)
        u[0x96] = status & 0xFF

    def check_pos(self, x, y, idx, strict):
        board = self.board
        if y < 0 or x < 0:
            return 0
        w = s8(board[0x5155])
        if x >= w:
            return 0
        h = s8(board[0x5156])
        if y >= h:
            return 0
        occ = s8(board[x * 0x33 + y + 0x4728 + 4])
        if occ != 0x7f and not (occ & 0x80):
            if s16(self.rd16(self.units[idx], 0xa6)) == 1:
                if y < 1 or x < 1:
                    return 0
                if x >= w - 1:
                    return 0
                if y >= h - 1:
                    return 0
        kind = s8(self.units[idx][0x12])
        if kind != 6:
            flag = s8(board[x * 0x33 + y + 0xd])
            if flag != 0:
                return 0
        if occ == -1:
            return 1
        if occ == idx:
            return 1
        if occ == 0x7f:
            return 0
        if occ < -1:
            return 1 if strict != 0 else 0
        if s16(self.rd16(self.units[occ], 0xa6)) == 2:
            return 0
        return 1 if strict != 0 else 0

    def set_obj_pos(self, ui, x, y):
        u = self.units[ui]
        self.u16(u, 0x92, x * 0x12 + 9)
        self.u16(u, 0x94, y * 0x12 + 9)

    def set_map_obj_pos(self, x, y, idx, force):
        board = self.board
        if x < s8(board[0x5155]) and y < s8(board[0x5156]) and \
           (force != 0 or s8(board[x * 0x33 + y + 0x4728 + 4]) == -1):
            board[x * 0x33 + y + 0x4728 + 4] = idx
            return 1
        return 0

    def drop_unit(self, x, y, idx, set_status):
        if set_status:
            self.set_unit_status(idx, 0)
        if self.check_pos(x & 0xFFFF, y & 0xFFFF, idx, 0):
            self.set_obj_pos(idx, s16((x & 0xFFFF)), s16((y & 0xFFFF)))
            self.set_map_obj_pos(s16(x & 0xFFFF), s16(y & 0xFFFF), idx, 0)
            return 1
        x16 = x & 0xFFFF
        y16 = y & 0xFFFF
        r = 1
        while r != 5:
            left = (x16 - r) & 0xFFFF
            top = (y16 - r) & 0xFFFF
            right = s16((r + x16) & 0xFFFF)
            bottom = s16((r + y16) & 0xFFFF)
            for k in range(0x10000):
                cx = (left + k) & 0xFFFF
                if not s16(cx) <= right:
                    break
                cand_x = k + s16(left)
                if self.check_pos(cand_x, s16(top), idx, 0):
                    self.set_obj_pos(idx, s16(cx), s16(top))
                    self.set_map_obj_pos(s16(cx), s16(top), idx, 0)
                    return 1
            for k in range(0x10000):
                cy = (top + k) & 0xFFFF
                if not s16(cy) <= bottom:
                    break
                cand_y = k + s16(top)
                if self.check_pos(s16(left), cand_y, idx, 0):
                    self.set_obj_pos(idx, s16(left), s16(cy))
                    self.set_map_obj_pos(s16(left), s16(cy), idx, 0)
                    return 1
            for k in range(0x10000):
                cx = (left + k) & 0xFFFF
                if not s16(cx) <= right:
                    break
                cand_x = k + s16(left)
                if self.check_pos(cand_x, bottom, idx, 0):
                    self.set_obj_pos(idx, s16(cx), bottom)
                    self.set_map_obj_pos(s16(cx), bottom, idx, 0)
                    return 1
            for k in range(0x10000):
                cy = (top + k) & 0xFFFF
                if not s16(cy) <= bottom:
                    break
                cand_y = k + s16(top)
                if self.check_pos(right, cand_y, idx, 0):
                    self.set_obj_pos(idx, right, s16(cy))
                    self.set_map_obj_pos(right, s16(cy), idx, 0)
                    return 1
            r += 1
        return 0

    # --- deleteUnit @0x5911c / deleteGroupUnit @0x59088 (golden u65) ---
    def remove_unit_position(self, tx, ty, idx):
        board = self.board
        if tx < 0 or ty < 0 or tx >= s8(board[0x5155]) or \
           ty >= s8(board[0x5156]):
            return
        cell = tx * 0x33 + ty + 0x4728 + 4
        if board[cell] == (idx & 0xFF):
            board[cell] = 0xFF

    def delete_unit(self, typ, idx):
        if typ < 0 or typ > 1:
            return
        count = s8(self.counts[typ])
        base = typ * 0x28
        found = -1
        for i in range(count):
            ui = self.unit_index[base + i]
            if self.units[ui][0] == idx:
                found = i
                break
        if found < 0:
            return
        u = self.units[self.unit_index[base + found]]
        self.remove_unit_position(s16(self.rd16(u, 0x92)) // 0x12,
                                  s16(self.rd16(u, 0x94)) // 0x12, u[0])
        u[0xd8] = 0
        for i in range(found, count - 1):
            self.unit_index[base + i] = self.unit_index[base + i + 1]
        self.counts[typ] = (count - 1) & 0xFF

    def delete_group_unit(self, typ, monster_id):
        if typ < 0 or typ > 1:
            return
        count = s8(self.counts[typ])
        base = typ * 0x28
        i = 0
        while i < count:
            u = self.units[self.unit_index[base + i]]
            if s16(self.rd16(u, 2)) != s16(monster_id & 0xFFFF):
                i += 1
                continue
            self.remove_unit_position(s16(self.rd16(u, 0x92)) // 0x12,
                                      s16(self.rd16(u, 0x94)) // 0x12, u[0])
            u[0xd8] = 0
            for j in range(i, count - 1):
                self.unit_index[base + j] = self.unit_index[base + j + 1]
            count -= 1
            self.counts[typ] = count & 0xFF

    # --- setEnemyUnitType @0x596f4 / setNpcUnitType @0x69724 /
    #     setOurUnitType @0x6975c + setUnitImageNumber (golden u66) ---
    def set_image_number(self, ui):
        u = self.units[ui]
        char_idx = s16(self.rd16(u, 2))
        arch, parts = resolve_parts_img(char_idx)
        self.u16(u, 4, arch & 0xFFFF)
        u[6] = parts[0] & 0xFF
        u[7] = parts[1] & 0xFF
        self.u16(u, 8, parts[2] & 0xFFFF)
        for k, off in ((3, 0xa), (4, 0xb), (5, 0xc), (6, 0xd),
                       (7, 0xe), (8, 0xf), (9, 0x10)):
            u[off] = parts[k] & 0xFF

    def set_enemy_type(self, ui, monster_id):
        u = self.units[ui]
        u[0x96] = 0
        u[0x97] = 0
        self.u16(u, 2, monster_id)
        u[0x12] = self.char_data[monster_id * 0x1a] & 0xFF
        u[0xc9] = 0
        u[0xd4] = 0xff
        self.set_image_number(ui)

    def set_npc_type(self, ui, type_id):
        u = self.units[ui]
        u[0x96] = 0
        u[0x97] = 0
        self.u16(u, 2, type_id)
        u[0x12] = self.char_data[type_id * 0x1a] & 0xFF
        self.u16(u, 0xa6, 2)
        u[0xc9] = 0
        u[0x82] = 0
        self.set_image_number(ui)

    def set_our_type(self, ui, type_id):
        u = self.units[ui]
        u[0x96] = 0
        u[0x97] = 0
        self.u16(u, 2, type_id)
        self.u16(u, 0x90, 1)
        u[0xc9] = 0
        u[0x82] = 0
        self.set_image_number(ui)

    def add_new_unit(self, monster_id, typ):
        idx = None
        for i in range(0x28):
            if self.units[i][0xd8] == 0:
                idx = i
                break
        if idx is None:
            return None
        u = self.units[idx]
        u[0xd8] = 1
        self.u16(u, 0xa6, typ)
        n = self.counts[typ]
        self.unit_index[typ * 0x28 + n] = idx
        self.counts[typ] = (n + 1) & 0xFF
        if typ == 1:
            u[0x96] = 0
            u[0x97] = 0
            self.u16(u, 2, monster_id)
            u[0x12] = self.char_data[monster_id * 0x1a] & 0xFF
            u[0xc9] = 0
            u[0xd4] = 0xff
            et = -1
            if u[0x12] <= 0xa:
                et = ENEMY_TYPE_TAB[u[0x12]]
            if et == 4 or et == 1:
                u[0xc9] = 9
                self.u32(u, 0xcc, 5)
                if et == 4:
                    self.spawn_unit = idx
                    self.spawn_monster_count = 0x1e
            u[0xd9] = 0
        return u

    @staticmethod
    def u32(u, off, v):
        for i in range(4):
            u[off + i] = (v >> (8 * i)) & 0xFF

    def spawn_monster(self, evx, evy, monster_id, count):
        monster_count = 0
        n = s8(self.counts[1])
        for i in range(n):
            ui = self.unit_index[0x28 + i]
            if self.units[ui][0xd9] != 0:
                monster_count += 1
        max_spawn = s8(self.max_enemy_spawn)
        for spawned in range(count):
            if max_spawn <= monster_count:
                return
            u = self.add_new_unit(monster_id, 1)
            tx = s16(evx) // 0x12
            ty = s16(evy) // 0x12
            self.drop_unit(tx & 0xFFFFFFFF, ty & 0xFFFFFFFF, u[0], 1)
            self.set_unit_status(u[0], 10)
            u[0xd9] = 1


def run_case(W, H, seed, evx, evy, monster_id, count, max_spawn, n_pre,
             char_data):
    sim = Sim(W, H, seed, char_data)
    sim.max_enemy_spawn = max_spawn
    sim.setup(n_pre)
    ev_px = evx * 0x12 + 9
    ev_py = evy * 0x12 + 9
    sim.spawn_monster(ev_px, ev_py, monster_id, count)

    out = subprocess.run([BIN, "x", "unitpool", str(W), str(H), str(seed),
                          str(evx), str(evy), hex(monster_id), str(count),
                          str(max_spawn), str(n_pre)],
                         capture_output=True, text=True).stdout.strip().split("\n")
    fails = 0
    checks = 0
    hdr = out[0].split()
    want_su = -1 if sim.spawn_unit is None else sim.spawn_unit
    got = (int(hdr[1]), int(hdr[3]), int(hdr[5]), int(hdr[6]), int(hdr[7]))
    want = (want_su, sim.spawn_monster_count, sim.counts[0], sim.counts[1],
            sim.counts[2])
    checks += 1
    if got != want:
        fails += 1
        print("FALLO hdr %s: C=%s py=%s" % ((W, H, seed, count, max_spawn,
                                             n_pre), got, want))
    for i in range(0x28):
        line = out[1 + i].split()
        u = sim.units[i]
        got = (int(line[3]), int(line[5]), int(line[7]), int(line[9]),
               int(line[11]), int(line[13]), int(line[15]))
        want = (u[0xd8], s16(u[0xa6] | (u[0xa7] << 8)), s8(u[0x12]), u[0xc9],
                int.from_bytes(bytes(u[0xcc:0xd0]), "little"),
                s16(u[0x92] | (u[0x93] << 8)), s16(u[0x94] | (u[0x95] << 8)))
        checks += 1
        if got != want:
            fails += 1
            if fails <= 5:
                print("FALLO unit %d (%s): C=%s py=%s"
                      % (i, (W, H, seed, count, max_spawn, n_pre), got, want))
    for x in range(W):
        for y in range(H):
            line = out[1 + 0x28 + x * H + y].split()
            got = int(line[3])
            want = sim.board[x * 0x33 + y + 0x4728 + 4]
            checks += 1
            if got != want:
                fails += 1
                if fails <= 5:
                    print("FALLO occ %d,%d (%s): C=%d py=%d"
                          % (x, y, (W, H, seed, count, max_spawn, n_pre),
                             got, want))
    return checks, fails


def run_case2(W, H, seed, n_pre, ops, char_data, ctx):
    """Golden u65: mismo setup que run_case + ops del/ delg/ sp sobre
    el pool (modo CLI unitpool2)."""
    sim = Sim(W, H, seed, char_data)
    sim.max_enemy_spawn = 0xff
    sim.setup(n_pre)
    args = [BIN, "x", "unitpool2", str(W), str(H), str(seed), str(n_pre)]
    for op in ops:
        if op[0] == "del":
            sim.delete_unit(op[1], op[2])
            args.append("del=%d:%d" % (op[1], op[2]))
        elif op[0] == "delg":
            sim.delete_group_unit(op[1], op[2])
            args.append("delg=%d:%d" % (op[1], op[2]))
        elif op[0] == "sp":
            sim.spawn_monster(op[1] * 0x12 + 9, op[2] * 0x12 + 9,
                              op[3], op[4])
            args.append("sp=%d:%d:%d:%d" % (op[1], op[2], op[3], op[4]))
        elif op[0] == "setet":
            sim.set_enemy_type(op[1], op[2])
            args.append("setet=%d:%d" % (op[1], op[2]))
        elif op[0] == "setnt":
            sim.set_npc_type(op[1], op[2])
            args.append("setnt=%d:%d" % (op[1], op[2]))
        else:
            sim.set_our_type(op[1], op[2])
            args.append("setot=%d:%d" % (op[1], op[2]))
    out = subprocess.run(args, capture_output=True,
                         text=True).stdout.strip().split("\n")
    fails = 0
    checks = 0
    hdr = out[0].split()
    want_su = -1 if sim.spawn_unit is None else sim.spawn_unit
    got = (int(hdr[1]), int(hdr[3]), int(hdr[5]), int(hdr[6]), int(hdr[7]))
    want = (want_su, sim.spawn_monster_count, sim.counts[0], sim.counts[1],
            sim.counts[2])
    checks += 1
    if got != want:
        fails += 1
        print("FALLO hdr %s %s: C=%s py=%s" % (ctx, ops, got, want))
    for i in range(0x28):
        line = out[1 + i].split()
        u = sim.units[i]
        got = (int(line[3]), int(line[5]), int(line[7]), int(line[9]),
               int(line[11]), int(line[13]), int(line[15]))
        want = (u[0xd8], s16(u[0xa6] | (u[0xa7] << 8)), s8(u[0x12]), u[0xc9],
                int.from_bytes(bytes(u[0xcc:0xd0]), "little"),
                s16(u[0x92] | (u[0x93] << 8)), s16(u[0x94] | (u[0x95] << 8)))
        checks += 1
        if got != want:
            fails += 1
            if fails <= 5:
                print("FALLO unit %d (%s %s): C=%s py=%s"
                      % (i, ctx, ops, got, want))
    for i in range(0x28):
        line = out[1 + 0x28 + i].split()
        u = sim.units[i]
        got = (int(line[3]), int(line[5]), int(line[7]), int(line[8]),
               int(line[9]), int(line[10]), int(line[11]), int(line[12]),
               int(line[13]), int(line[14]), int(line[15]), int(line[16]))
        want = (s16(u[2] | (u[3] << 8)), s16(u[4] | (u[5] << 8)),
                u[6], u[7], s16(u[8] | (u[9] << 8)),
                u[0xa], u[0xb], u[0xc], u[0xd], u[0xe], u[0xf], u[0x10])
        checks += 1
        if got != want:
            fails += 1
            if fails <= 5:
                print("FALLO img %d (%s %s): C=%s py=%s"
                      % (i, ctx, ops, got, want))
    for x in range(W):
        for y in range(H):
            line = out[1 + 0x50 + x * H + y].split()
            got = int(line[3])
            want = sim.board[x * 0x33 + y + 0x4728 + 4]
            checks += 1
            if got != want:
                fails += 1
                if fails <= 5:
                    print("FALLO occ %d,%d (%s %s): C=%d py=%d"
                          % (x, y, ctx, ops, got, want))
    return checks, fails


def main():
    char_data = load_char_data()
    total = 0
    fails = 0
    cases = [
        (8, 8, 42, 4, 4, 0x91, 5, 10, 3),
        (8, 8, 42, 4, 4, 0x91, 5, 2, 3),
        (8, 8, 42, 4, 4, 0xEA, 5, 10, 3),
        (12, 10, 7, 6, 5, 0x91, 8, 20, 6),
        (6, 6, 1, 3, 3, 0xEA, 3, 1, 0),
        (16, 16, 99, 8, 8, 0x7f, 10, 50, 10),
        (8, 8, 5, 0, 0, 0x91, 4, 10, 2),
        (8, 8, 12345, 7, 7, 0xEA, 12, 3, 9),
        (4, 4, 777, 2, 2, 0x10, 2, 5, 1),
        (20, 20, 2024, 10, 10, 0x99, 15, 12, 25),
        (8, 8, 42, 4, 4, 0x91, 40, 99, 0),
        (5, 5, 31337, 2, 2, 0xEA, 30, 99, 5),
    ]
    for c in cases:
        ck, fl = run_case(*c, char_data)
        total += ck
        fails += fl

    # u65: deleteUnit @0x5911c / deleteGroupUnit @0x59088 (unitpool2).
    cases2 = [
        ("up_del_hit", 8, 8, 42, 6, [("del", 1, 2)]),
        ("up_del_miss", 8, 8, 42, 6, [("del", 1, 0x27)]),
        ("up_del_tipo0", 8, 8, 42, 6, [("del", 0, 0)]),
        ("up_del_tipo2", 8, 8, 42, 6, [("del", 2, 0)]),
        ("up_delg_id0", 8, 8, 42, 6, [("delg", 1, 0)]),
        ("up_sp_delg", 12, 10, 7, 6,
         [("sp", 6, 5, 0x91, 3), ("delg", 1, 0x91)]),
        ("up_delg_ninguno", 8, 8, 42, 6, [("delg", 1, 0x55)]),
        ("up_del_luego_delg", 8, 8, 99, 8,
         [("del", 1, 0), ("delg", 1, 0)]),
    ]
    for tag, W, H, seed, n_pre, ops in cases2:
        ck, fl = run_case2(W, H, seed, n_pre, ops, char_data, tag)
        total += ck
        fails += fl

    # u66: setEnemyUnitType/setNpcUnitType/setOurUnitType +
    # setUnitImageNumber (id con y sin rama monstruo, unidad usada y
    # libre, y delg tras setet).
    cases3 = [
        ("up_setet", 8, 8, 42, 6, [("setet", 2, 0x8a)]),
        ("up_setet2", 8, 8, 42, 6, [("setet", 2, 0x91)]),
        ("up_setet_libre", 8, 8, 42, 6, [("setet", 0x20, 0xea)]),
        ("up_setnt", 8, 8, 42, 6, [("setnt", 3, 0x10)]),
        ("up_setot", 8, 8, 42, 6, [("setot", 4, 0x0)]),
        ("up_setet_delg", 8, 8, 99, 8,
         [("setet", 1, 0x91), ("setet", 2, 0x91), ("delg", 1, 0x91)]),
        ("up_mix", 12, 10, 7, 6,
         [("setnt", 0, 0x2a), ("setot", 5, 0x2b), ("setet", 6, 0x91),
          ("sp", 6, 5, 0x91, 2)]),
    ]
    for tag, W, H, seed, n_pre, ops in cases3:
        ck, fl = run_case2(W, H, seed, n_pre, ops, char_data, tag)
        total += ck
        fails += fl
    print("unitpool golden: %d checks, %d fallos" % (total, fails))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
