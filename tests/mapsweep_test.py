#!/usr/bin/env python3
"""Barrido de los 278 mapData (loadMap/loadEvent): compila y corre
tests/mapsweep_golden.c; valida 278 lineas OK, EOF exacto y que los ids
de mapa/referencias sean consistentes con MAP_DATA (gamedata.h).
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, "port", "src")
RES = os.path.join(ROOT, "extracted", "assets", "res")
BIN = "/tmp/mapsweep_bin"


def count_teleports_python(res):
    """Espejo python: parsea cada mapData_N.dat ([count u8] + count*
    [n u8][n u16 LE]; record: trig 6 shorts, ncond s[6], limit s[7+ncond*10],
    instrs s[8+ncond*10..], 10 shorts c/u con op en idx 4) y cuenta las
    instrucciones B==14 (id 11 = teleport) con op en [0, 278)."""
    import struct
    total = 0
    for mid in range(278):
        path = os.path.join(res, "mapData", "mapData_%d.dat" % mid)
        data = open(path, "rb").read()
        pos = 0
        # salto las capas hasta la cola de eventos: recorro con el mismo
        # formato que consume loadMap (map.c): [id=4][w][h] + 3 skip + [VV]
        # + capa1 + 3 + [id2] + capa2 + 3 + capa3 (u16) + 3 + eventos
        if len(data) < 9:
            print("mapsweep py: %s corto" % path)
            return None
        w, h = data[1], data[2]   # [id][w][h] + 3 skip + [VV]
        wh = w * h
        pos = 7 + wh + 3 + 1 + wh + 3 + wh * 2 + 3  # capa1+capa2+capa3+skips
        count = data[pos]
        pos += 1
        for _ in range(count):
            n = data[pos]
            pos += 1
            s = struct.unpack_from("<%dh" % n, data, pos)
            pos += n * 2
            ncond = s[6]
            limit = s[7 + ncond * 10]
            for j in range(limit):
                o = s[8 + ncond * 10 + j * 10:(8 + ncond * 10 + j * 10) + 10]
                if o[1] == 14:
                    if not (0 <= o[4] < 278):
                        print("mapsweep py: mapa %d op fuera de rango" % mid)
                        return None
                    total += 1
    return total


def build():
    srcs = [os.path.join(SRC, s) for s in
            ("map.c", "datfile.c", "event.c", "unitpool.c", "raster.c",
             "atlas.c", "paperdoll.c", "unitstatus.c", "unitstat.c",
             "rng.c")]
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I", SRC,
                         os.path.join(HERE, "mapsweep_golden.c")] + srcs +
                        ["-lm", "-o", BIN], capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return False
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return False
    return True


def main():
    if not os.path.exists(BIN):
        if not build():
            return 2
    r = subprocess.run([BIN, RES], capture_output=True, text=True,
                       timeout=120)
    if r.returncode != 0:
        print("mapsweep: rc=%d\n%s" % (r.returncode, r.stdout))
        return 1
    if r.stderr.strip():
        print("STDERR:\n" + r.stderr)
        return 1

    lines = r.stdout.strip().splitlines()
    n_ok = 0
    tp_total = 0
    ids = set()
    pat = re.compile(
        r"^MAP (\d+) (\d+)x(\d+) vv=(\d+) id2=(\d+) ev=(\d+) tp=(\d+) "
        r"bytes=(\d+)/(\d+) OK$")
    for ln in lines:
        m = pat.match(ln)
        if not m:
            print("mapsweep: linea inesperada: %s" % ln)
            return 1
        mid = int(m.group(1))
        ids.add(mid)
        tp_total += int(m.group(7))
        n_ok += 1

    esperados = set(range(278))
    if n_ok != 278 or ids != esperados:
        falta = sorted(esperados - ids)
        sobra = sorted(ids - esperados)
        print("mapsweep: OK=%d/278 falta=%s sobra=%s" % (n_ok, falta, sobra))
        return 1

    n_maps = len([f for f in os.listdir(os.path.join(RES, "mapData"))
                  if re.match(r"mapData_\d+\.dat$", f)])
    if n_maps != 278:
        print("mapsweep: %d ficheros en res/mapData (se esperaban 278)" % n_maps)
        return 1

    tp_ref = count_teleports_python(RES)
    if tp_ref is None:
        return 1
    if tp_ref != tp_total:
        print("mapsweep: teleports C=%d vs espejo python=%d" % (tp_total, tp_ref))
        return 1

    print("mapsweep_test: 278 mapas OK (EOF exacto + %d ficheros + %d "
          "teleports)" % (n_maps, tp_total))
    return 0


if __name__ == "__main__":
    sys.exit(main())
