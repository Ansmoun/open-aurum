#!/usr/bin/env python3
"""Golden de initEventBoss @0x5bd5c + createEventBoss @0x5bf4c (ELF, u296).

El espejo se calcula desde el ASM, no desde el C del port:

- initEventBoss @0x5bd5c: bossHitStatus[0..3] = 0xe (@0x5bd60..6e, GOT
  0x799a0 -> 0x11c448); idx = bossId - 0x6f; si (u32)idx <= 5 el
  jumptable uqi @0x5bd80 (helper __gnu_thumb1_case_uqi @0x6e990:
  target = (lr&~1) + 2*tabla[idx], tabla = bytes en 0x5bd80 = [03,07,
  25,36,70,51,4b]) va a 0x5bd86/0x5bd8e/0x5bdca/0x5bdec/0x5be60/0x5be22
  y cada caso escribe 16 s16 en bossArea (GOT 0x79c74 -> 0x11c450); las
  tablas de abajo se decodificaron insn a insn de esos bloques. Tail
  @0x5be94..a6 incondicional: bossAreaIndex (0x79c78 -> 0x11c44c) = -1,
  bossSkillNum (0x79c7c -> 0x11c444) = -1.
  REFUTA la hipotesis de contract_combate §15.1 (u165): cada boss tiene
  su tabla; el {315,0x78,0x46,0x46}x4 es solo el de 0x6f (0x78 = 120).
- createEventBoss @0x5bf4c: sbn = (s8)specialBattleNumber[0] (@0x5bf58,
  GOT 0x79398 -> 0x110a1f); si (u32)sbn <= 6: jt uqi @0x5bf62 = [04,0b,
  12,19,27,20,27] -> casos con addNewUnit(id,1) @0x46df8 (espejo Sim.
  add_new_unit de unitpool_test.py) + initEventBoss(id) con
  id = {0x71,0x70,0x72,0x6f,0x74,0x73,0x74}[sbn]. Escaneo @0x5bfc0..12:
  para x < (s8)board[0x5155] (ldrsh @0x5c000), para y en 1..(s8)
  board[0x5156] (@0x5bfcc adds r3,#1 antes de usarse: y=0 no se
  escanea, y=h se lee una vez): si (s16)objeto[x*0x66 + y*2 + 0x32d8]
  == 0xb6 (@0x5bfd8 ldrsh) -> setUnitObjPosition(u, x, y) @0x58d94
  (u[0x92] = x*0x12+9 via cOtP @0x60d04, u[0x94] = y*0x12+9; espejo
  Sim.set_obj_pos) y corta el lazo interno; el externo sigue (la ultima
  fila con match gana). setAllUnitPosition(board) @0x474a0 (hook SAUP,
  solo usa r0), setCamera(board, 2, -1, (s8)*unitIndex[0]) @0x23fe4
  (hook CAM), updateCamera(board) @0x24098 (hook UPD),
  lastHitTargetNumber = u[0] (@0x5c03a, GOT 0x7938c -> 0x110a39) y
  setBossGuardOff(0) @0x5c044. Con sbn > 6 el binario deja u=0 y
  crashea: contrato de caller; el espejo omite el uso de u igual que el
  port.

Compila tests/bossevt_golden.c + port/src/{boss,bossanim,enemyai,
unitpool}.c (driver stdin-driven).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/bossevt_golden_bin"

sys.path.insert(0, TESTS)
import unitpool_test as ut  # noqa: E402  (espejo addNewUnit/setObjPos)

BOSS_EVENT_IDS = [0x71, 0x70, 0x72, 0x6F, 0x74, 0x73, 0x74]  # jt @0x5bf62

# Tablas de bossArea por boss (bloques de strh de cada caso @0x5bd80).
BOSS_AREA = {
    0x6F: [315, 120, 70, 70] * 4,
    0x70: [245, 120, 299, 150, 250, 130, 290, 10, 250, 120, 100, 170,
           440, 120, 100, 170],
    0x71: [243, 180, 70, 70] * 4,
    0x72: [300, 100, 120, 20, 250, 150, 20, 220, 250, 200, 300, 20,
           350, 120, 250, 40],
    0x73: [265, 150, 280, 120, 265, 150, 120, 50, 265, 150, 495, 50,
           380, 50, 200, 50],
    0x74: [250, 120, 300, 230, 100, 180, 230, 320, 100, 180, 420, 100,
           350, 100, 300, 300],
}

FAILS = []


def s8(v):
    return ut.s8(v)


def s16(v):
    return ut.s16(v)


class EvtSim(ut.Sim):
    """Sim de unitpool + estado del evento (globals inyectados)."""

    def __init__(self):
        super().__init__(32, 32, 0, ut.load_char_data())
        self.boss_area = [0x7000 + i for i in range(16)]
        self.hit_status = [0x11] * 4
        self.aidx = 0x7A7A
        self.skill = 0x7A7A
        self.last_hit = 0x5A
        self.guard = 0
        self.unit0 = bytearray(0x1E0)  # unitIndex[0]: jugador (tipo 0)
        self.log = []

    def set_obj_pos(self, ui, x, y):
        super().set_obj_pos(ui, x, y)
        self._placed = (ui, x, y)


def mirror_init(sim, boss_id):
    """initEventBoss @0x5bd5c (desde el ASM)."""
    for i in range(4):
        sim.hit_status[i] = 0xE
    idx = boss_id - 0x6F
    if 0 <= idx <= 5:  # (u32)idx <= 5 en el binario (@0x5bd70 bls)
        sim.boss_area = list(BOSS_AREA[0x6F + idx])
    sim.aidx = -1
    sim.skill = -1


def mirror_evt(sim, sbn):
    """createEventBoss @0x5bf4c (desde el ASM)."""
    sim._placed = None
    u = None
    if (sbn & 0xFF) <= 6:
        bid = BOSS_EVENT_IDS[sbn & 0xFF]
        u = sim.add_new_unit(bid, 1)
        mirror_init(sim, bid)
    w = s8(sim.board[0x5155])
    h = s8(sim.board[0x5156])
    for x in range(0, max(w, 0)):
        row = x * 0x66 + 0x32D8
        for y in range(1, h + 1):
            v = s16(sim.board[row + y * 2] | (sim.board[row + y * 2 + 1] << 8))
            if v == 0xB6:
                if u is not None:
                    sim.set_obj_pos(u[0], x, y)
                break
    sim.log.append("SAUP")
    sim.log.append("CAM 2 -1 %d" % s8(sim.unit0[0]))
    sim.log.append("UPD")
    if u is not None:
        sim.last_hit = u[0]
    sim.guard = 0


def dump_mirror(sim):
    u = sim.units[0]
    rd16 = lambda buf, off: buf[off] | (buf[off + 1] << 8)  # noqa: E731
    return ("E mid=%d kind=%d x=%d y=%d a6=%d d8=%d d9=%d lasthit=%d "
            "guard=%d hit=%d,%d,%d,%d aidx=%d skill=%d" % (
                s16(rd16(u, 2)), s8(u[0x12]), s16(rd16(u, 0x92)),
                s16(rd16(u, 0x94)), s16(rd16(u, 0xA6)), u[0xD8], u[0xD9],
                sim.last_hit, sim.guard, sim.hit_status[0],
                sim.hit_status[1], sim.hit_status[2], sim.hit_status[3],
                sim.aidx, sim.skill))


def run(scenario):
    r = subprocess.run([BIN], input="\n".join(scenario) + "\n",
                       capture_output=True, text=True)
    assert r.returncode == 0, (scenario, r.stderr)
    return r.stdout.splitlines()


def mirror(scenario):
    sim = EvtSim()
    out = []
    for line in scenario:
        p = line.split()
        cmd, args = p[0], [int(a, 0) for a in p[1:]]
        if cmd == "sbn":
            sim.sbn = args[0] & 0xFF
        elif cmd == "dims":
            sim.board[0x5155] = args[0] & 0xFF
            sim.board[0x5156] = args[1] & 0xFF
        elif cmd == "obj":
            off = args[0] * 0x66 + args[1] * 2 + 0x32D8
            b = sim.board
            v = args[2] & 0xFFFF
            b[off] = v & 0xFF
            b[off + 1] = (v >> 8) & 0xFF
        elif cmd == "u0":
            sim.unit0[0] = args[0] & 0xFF
        elif cmd == "init":
            mirror_init(sim, args[0])
        elif cmd == "evt":
            mirror_evt(sim, getattr(sim, "sbn", 0))
            out.extend(sim.log)
            del sim.log[:]
        elif cmd == "dump":
            out.append(dump_mirror(sim))
            out.append("A " + " ".join(str(v) for v in sim.boss_area))
    return out


def check(name, scenario):
    got = run(scenario)
    want = mirror(scenario)
    if got != want:
        FAILS.append(name)
        print("FALLO %s" % name)
        print("  cmd: %s" % " ; ".join(scenario))
        for i, (g, w) in enumerate(zip(got + [None] * len(want),
                                       want + [None] * len(got))):
            if g != w:
                print("  linea %d: C=%r espejo=%r" % (i, g, w))
        return False
    print("ok %s" % name)
    return True


def main():
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(TESTS, "bossevt_golden.c"),
         os.path.join(SRC, "boss.c"), os.path.join(SRC, "bossanim.c"),
         os.path.join(SRC, "enemyai.c"), os.path.join(SRC, "unitpool.c"),
         "-o", BIN], capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    # --- 1. initEventBoss @0x5bd5c: tabla por boss ---
    for bid in (0x6F, 0x70, 0x71, 0x72, 0x73, 0x74):
        check("init_%x" % bid, ["init %d" % bid, "dump"])
    # id fuera de rango: area sentinel intacta, hit/aidx/skill igualmente.
    check("init_low", ["init 0x6e", "dump"])
    check("init_high", ["init 0x75", "dump"])
    check("init_neg", ["init -1", "dump"])
    # hit_status se resetea a 0xe pase lo que pase.
    check("init_hit", ["init 0x70", "init 0x6f", "dump"])

    # --- 2. createEventBoss @0x5bf4c: sbn -> boss y unidad ---
    for sbn in range(7):
        check("evt_sbn%d" % sbn, ["sbn %d" % sbn, "evt", "dump"])
    # sbn > 6: sin unidad ni init; SAUP/CAM/UPD igual; lasthit/guard no.
    check("evt_sbn7", ["sbn 7", "evt", "dump"])
    check("evt_sbn255", ["sbn 255", "evt", "dump"])
    check("evt_sbn_guard", ["sbn 2", "u0 0x83", "evt", "dump"])

    # --- 3. escaneo del tile 0xb6 ---
    # y=0 no se escanea (quirk del adds previo); y=1 si.
    check("scan_y0", ["sbn 3", "obj 2 0 0xb6", "evt", "dump"])
    check("scan_y1", ["sbn 3", "obj 2 1 0xb6", "evt", "dump"])
    # la ultima fila con match gana (el lazo externo sigue tras colocar).
    check("scan_last_row", ["sbn 3", "obj 1 5 0xb6", "obj 4 7 0xb6",
                            "evt", "dump"])
    # dentro de una fila gana el y mas bajo.
    check("scan_first_col", ["sbn 3", "obj 2 9 0xb6", "obj 2 4 0xb6",
                             "evt", "dump"])
    # sin tile: unidad en (0,0) (addNewUnit no posiciona).
    check("scan_none", ["sbn 5", "evt", "dump"])
    # dimensiones chicas: limites 0x5155/0x5156 con signo.
    check("scan_dims", ["sbn 0", "dims 3 4", "obj 2 4 0xb6", "evt", "dump"])
    check("scan_dims_edge", ["sbn 0", "dims 3 4", "obj 3 1 0xb6",
                             "evt", "dump"])
    check("scan_dims_yh", ["sbn 0", "dims 3 4", "obj 1 4 0xb6",
                           "evt", "dump"])
    # tile con valor distinto no matchea.
    check("scan_other", ["sbn 4", "obj 2 2 0xb5", "obj 2 3 0xb7",
                         "evt", "dump"])

    print("%d fallos" % len(FAILS))
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
