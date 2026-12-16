#!/usr/bin/env python3
"""Golden de getAutoLootState 0x4ee08 + handleRemoveDropItem 0x4ee18
(u290). Espejo desde el asm (contract_combate §16.2/§16.3 corregido
u290): getAutoLootState se lee antes del gate; flag = 0, = 1 por
record valido; timer--; si autoLoot && timer % 0x14 == 0 ->
getDropItem(rec, 1) y si ret != 0 createParticleObject(px, py-0x12,
1, 1, 0) (retorno ignorado), saltando el chequeo timer < 0 de ese
record; si no: timer < 0 -> id = -1 y particle >= 0 -> free +
particle = -1.

Uso: droptick_golden <seed> <frames>; sweep 48 seeds x frames.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/droptick_golden_bin"

NSLOTS = 15
checks = 0


def rnd(s):
    s[0] = (s[0] * 1103515245 + 12345) & 0xFFFFFFFF
    return (s[0] >> 16) & 0x7FFF


def build(seed):
    s = [seed]
    st = {
        "auto_loot": rnd(s) % 2,
        "recs": [],
        "flag": 0,
        "get": [],      # (idx_id, a2)
        "free": [],
        "part": [],     # (px, py)
    }
    for _ in range(NSLOTS):
        kind = rnd(s) % 3
        rid = -1
        if kind != 0:
            rid = (rnd(s) % 4) - 1
        st["recs"].append({
            "id": rid,
            "f18": rnd(s) % 0x100,
            "particle": rnd(s) % 6 - 2,
            "px": rnd(s) % 1000,
            "py": rnd(s) % 1000,
        })
    st["flag"] = rnd(s) % 2
    return st


def step(st):
    get_ret = [1, 1, 0]  # (get_calls % 3) ? 1 : 0

    auto = st["auto_loot"]
    if st["flag"] == 0:
        return
    st["flag"] = 0
    for rec in st["recs"]:
        if rec["id"] == -1:
            continue
        st["flag"] = 1
        rec["f18"] = (rec["f18"] - 1) & 0xFFFFFFFF
        timer = rec["f18"] - (1 << 32) if rec["f18"] >= 0x80000000 \
            else rec["f18"]
        if auto != 0 and timer % 0x14 == 0:
            ret = get_ret[len(st["get"]) % 3]
            st["get"].append((rec["id"], 1))
            if ret != 0:
                st["part"].append((rec["px"], rec["py"] - 0x12))
            continue
        if timer < 0:
            rec["id"] = -1
            if rec["particle"] >= 0:
                st["free"].append(rec["particle"])
                rec["particle"] = -1


def mirror(seed, frames):
    st = build(seed)
    for _ in range(frames):
        step(st)
    recs = ",".join("%d/%d/%d" % (r["id"], r["f18"], r["particle"])
                    for r in st["recs"])
    gets = ",".join("%d/%d" % g for g in st["get"])
    frees = ",".join(str(x) for x in st["free"])
    parts = ",".join("%d/%d" % p for p in st["part"])
    return "%d|%d|%d|%s|%d|%s|%d|%s|%s" % (
        st["flag"], st["auto_loot"], len(st["get"]), gets,
        len(st["free"]), frees, len(st["part"]), parts, recs)


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "droptick_golden.c"),
                         os.path.join(SRC, "drop.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    partfired = 0
    freefired = 0
    for seed in range(48):
        frames = 1 + (seed * 5) % 64
        r = subprocess.run([BIN, str(seed), str(frames)],
                           capture_output=True, text=True)
        assert r.returncode == 0, (seed, r.stderr)
        got = r.stdout.strip()
        want = mirror(seed, frames)
        assert got == want, (seed, frames, got, want)
        checks += 1
        if int(got.split("|")[6]) > 0:
            partfired += 1
        if int(got.split("|")[4]) > 0:
            freefired += 1
    assert partfired >= 8, ("cobertura create_particle insuficiente",
                            partfired)
    assert freefired >= 8, ("cobertura free_particle insuficiente",
                            freefired)

    print("OK %d checks (part %d seeds, free %d seeds)" %
          (checks, partfired, freefired))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
