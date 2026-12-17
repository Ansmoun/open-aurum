#!/usr/bin/env python3
"""Golden de setnewunitanditem (setNewUnitAndItem @0x4d76c, fin 0x4d962).

Referencia independiente en Python que replica el asm insn a insn
(tools/fase0_dis.py 0x4d76c 0x4d964, contract_unidades §8, u527):

  1. hero = addNewUnit(0, 0) @0x4d772 (Sim de tests/unitpool_test.py,
     u65/u-BM5.40; addNewUnit tipo 0 = pool + setOurUnitType(u,0) +
     setMyStat-hook noop).
  2. heroID = (byte)selectUnitId @0x4d78a; cls = (s8)heroID.
  3. Stats base: CLASS_BASE_STAT_DATA records 0xc: rec[+0] -> heroStr1,
     rec[+6] -> heroVit1, rec[+4] -> heroInt1, rec[+2] -> heroDex1
     (halfwords; orden ASM 0x4d79c-0x4d7ba).
  4. 17 flags step 3 @0x4d7c6-e4: v == 0 -> 1, v == 1 -> 0, otro sin
     cambio (QUIRK inversion).
  5. heroItemEquipDetail[0]/[1] = invert(DETAIL[cls]) / invert(DETAIL
     [cls+3]) @0x4d7ea-0x4d81e.
  6. Equipo: rec[+0] -> slot 3 SIN gate; rec[+4] -> slot 6 gate >= 0;
     freeMyShield SIEMPRE despues del armor @0x4d89c; rec[+2] -> slot 4
     gate; rec[+6] -> slot 1 gate. Cada bloque: putItemToInven(id,1,0) +
     searchItemIdx(mainItemInven, (s8)mainInvenMaxSize[0], id) +
     wearItem(hero, idx, slot).
  7. resetMyStat(hero); hero[0x1c] = hero[0x20]; hero[0x24] = hero[0x28];
     setHeroStartPos().
  8. initRankingScore((s8)currentSavePos[0]); loadGemDataFromFile();
     shareLoadData(); initUnitAllBuffInfo(hero).
  9. cutSceneEffectAlpha = 1; cutSceneEffectColor = 0;
     cutSceneEffectAlphaValue = 0xff.

Compara contra el CLI C `setnewunit <seed> <cls> [n_used]`
(tests/setnewunitanditem_golden.c): logs P/W/S/R/H/K/G/L/B en orden +
HEROID/STATS/AVAIL/DETAIL/MAX/INVEN/CUT/COUNTS/INDEX/UNITS.

Uso: python3 tests/setnewunitanditem_test.py   (desde la raiz del repo)
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys_path = os.path.join(ROOT, "tests")

import sys  # noqa: E402

sys.path.insert(0, sys_path)

import unitpool_test  # noqa: E402

BIN = "/tmp/setnewunitanditem_golden_bin"
SRC = os.path.join(ROOT, "port", "src")

s8 = unitpool_test.s8
s16 = unitpool_test.s16


class Ref:
    """Espejo del driver C: mismas tablas LCG, mismos hooks, mismo orden."""

    def __init__(self, seed, cls, n_used):
        self.lcg = seed & 0xFFFFFFFF
        self.sim = unitpool_test.Sim(10, 10, 0,
                                     unitpool_test.load_char_data())
        self.log = []
        self.share_n = 0
        self.select = cls & 0xFF
        self.cbstat = [self.rnd() & 0xFF for _ in range(8 * 0xc)]
        self.eqav = []
        for _ in range(0x140):
            r = self.rnd()
            self.eqav.append(0 if r % 4 == 0 else
                             1 if r % 4 == 1 else 2 + ((r >> 8) % 2))
        self.eqdt = [self.rnd() % 3 for _ in range(0x140)]
        self.cbitem = []
        for _ in range(8 * 7):
            r = self.rnd()
            v = 0x8000 + (r & 0x7f) if r % 5 == 0 else r & 0x3ff
            self.cbitem += [v & 0xff, (v >> 8) & 0xff]
        self.max_size = 1 + self.rnd() % 8
        self.savepos = self.rnd() & 0xFF
        self.inv = [0] * (8 * 0x6a)
        self.heroid = 0
        self.str1 = self.dex1 = self.int1 = self.vit1 = 0
        self.hav = [0] * 17
        self.hdt = [0] * 2
        self.alpha = 0
        self.color = 0
        self.alphaval = 0
        self.nextmap = -1
        for i in range(0x28):
            self.sim.units[i][0] = i
        for i in range(min(n_used, 0x28)):
            self.sim.units[i][0xd8] = 1

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def put_item(self, item_id, count, a2):
        self.log.append("P %d %d %d" % (item_id, count, a2))
        for s in range(8):
            rec = self.inv[s * 0x6a:]
            if (rec[2] | (rec[3] << 8)) == 0:
                self.inv[s * 0x6a] = item_id & 0xFF
                self.inv[s * 0x6a + 1] = (item_id >> 8) & 0xFF
                self.inv[s * 0x6a + 2] = count & 0xFF
                self.inv[s * 0x6a + 3] = (count >> 8) & 0xFF
                break

    def search(self, arr, mx, item_id):
        for i in range(0, s8(mx)):
            rec = arr[i * 0x6a:]
            if s16(rec[0] | (rec[1] << 8)) == item_id:
                return i
        return -1

    def wear_rec(self, hero, cls, off, slot):
        base = cls * 0xe + off
        item_id = s16(self.cbitem[base] | (self.cbitem[base + 1] << 8))
        self.put_item(item_id, 1, 0)
        idx = self.search(self.inv, self.max_size, item_id)
        self.log.append("W %d %d %d" % (hero[0], idx, slot))

    def run(self):
        sim = self.sim
        hero = sim.add_new_unit(0, 0)
        ui = hero[0]
        sim.set_our_type(ui, 0)
        self.heroid = self.select
        cls = s8(self.heroid)
        rec = self.cbstat[cls * 0xc:]
        self.str1 = rec[0] | (rec[1] << 8)
        self.vit1 = rec[6] | (rec[7] << 8)
        self.int1 = rec[4] | (rec[5] << 8)
        self.dex1 = rec[2] | (rec[3] << 8)
        for off in range(0, 0x33, 3):
            v = self.eqav[cls + off]
            if v == 0:
                self.hav[off // 3] = 1
            elif v == 1:
                self.hav[off // 3] = 0
        v = self.eqdt[cls]
        if v == 0:
            self.hdt[0] = 1
        elif v == 1:
            self.hdt[0] = 0
        v = self.eqdt[cls + 3]
        if v == 0:
            self.hdt[1] = 1
        elif v == 1:
            self.hdt[1] = 0
        self.wear_rec(hero, cls, 0, 3)
        base = cls * 0xe + 4
        if s16(self.cbitem[base] | (self.cbitem[base + 1] << 8)) >= 0:
            self.wear_rec(hero, cls, 4, 6)
        self.log.append("S %d" % hero[0])
        base = cls * 0xe + 2
        if s16(self.cbitem[base] | (self.cbitem[base + 1] << 8)) >= 0:
            self.wear_rec(hero, cls, 2, 4)
        base = cls * 0xe + 6
        if s16(self.cbitem[base] | (self.cbitem[base + 1] << 8)) >= 0:
            self.wear_rec(hero, cls, 6, 1)
        self.log.append("R %d" % hero[0])
        sim.u32(hero, 0x1c, int.from_bytes(hero[0x20:0x24], "little"))
        sim.u32(hero, 0x24, int.from_bytes(hero[0x28:0x2c], "little"))
        self.log.append("H")
        sim.u16(hero, 0x92, 0x120)
        sim.u16(hero, 0x94, 0x1c2)
        hero[0x97] = 4
        self.nextmap = 1
        self.log.append("K %d" % s8(self.savepos))
        self.log.append("G")
        self.share_n += 1
        ret = -1 if self.share_n % 2 else 0
        self.log.append("L %d" % ret)
        self.log.append("B %d" % hero[0])
        self.alpha = 1
        self.color = 0
        self.alphaval = 0xFF

    def dump(self):
        out = list(self.log)
        out.append("HEROID %d" % self.heroid)
        out.append("STATS %d %d %d %d" % (self.str1, self.vit1, self.int1,
                                          self.dex1))
        out.append("AVAIL" + "".join(" %d" % v for v in self.hav))
        out.append("DETAIL %d %d" % (self.hdt[0], self.hdt[1]))
        out.append("MAX %d" % self.max_size)
        out.append("INVEN" + "".join(" %02x%02x%02x%02x" % tuple(
            self.inv[i * 0x6a:i * 0x6a + 4]) for i in range(8)))
        out.append("CUT %d %d %d" % (self.alpha, self.color, self.alphaval))
        out.append("NEXTMAP %d" % self.nextmap)
        out.append("COUNTS %d %d %d" % tuple(self.sim.counts[:3]))
        out.append("INDEX" + "".join(
            " %d" % self.sim.unit_index.get(i, 0) for i in range(0x50)))
        out.append("UNITS" + "".join("%02x" % b
                                     for u in self.sim.units for b in u))
        return out


def build():
    srcs = ["setnewunitanditem_golden.c"] + [
        "unitpool.c", "paperdoll.c", "unitstat.c", "atlas.c", "raster.c",
        "datfile.c"]
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC] +
                        [os.path.join(ROOT, "tests", srcs[0])] +
                        [os.path.join(SRC, s) for s in srcs[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    return 0


def run_case(name, seed, cls, n_used):
    ref = Ref(seed, cls, n_used)
    ref.run()
    exp = ref.dump()
    p = subprocess.run([BIN, str(seed), str(cls), str(n_used)],
                       capture_output=True, text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:200])
    got = p.stdout.splitlines()
    if got != exp:
        for i, (g, e) in enumerate(zip(got, exp)):
            if g != e:
                if g.startswith("UNITS"):
                    for j in range(0, len(e), 2):
                        if g[5 + j:7 + j] != e[5 + j:7 + j]:
                            raise AssertionError(
                                "%s: UNITS byte %#x C=%s ref=%s" %
                                (name, j // 2, g[5 + j:7 + j],
                                 e[5 + j:7 + j]))
                raise AssertionError("%s: linea %d\n C  : %s\n ref: %s" %
                                     (name, i, g[:160], e[:160]))
        raise AssertionError("%s: %d lineas C vs %d ref" %
                             (name, len(got), len(exp)))
    return 1


def main():
    checks = 0
    if build():
        return 1
    for cls in range(6):
        checks += run_case("cls%d" % cls, 7, cls, 0)
    checks += run_case("n_used", 7, 2, 3)
    checks += run_case("otro_seed", 0xdead, 4, 1)
    checks += run_case("seed5", 5, 0, 5)
    checks += run_case("cls_max", 99, 7, 2)
    checks += run_case("casi_lleno", 1234, 3, 39)
    print("setnewunitanditem: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
