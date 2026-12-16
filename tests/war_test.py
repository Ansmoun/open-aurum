#!/usr/bin/env python3
"""Golden de updateDrawWar 0x4eec4 (u289). Espejo desde el asm
(contract_combate §25, re-verificado capstone u289): loop de 3 timers
(t <= 0x1d -> t++; t == 0x1e -> rotación de la cola de 3 líneas de
0x32 con shift de timers/shift y QUIRK timer2++), anuncio parpadeante
(gate <= 0x7f -> cnt--; (s8)cnt <= 0 -> gate = 0xff), hooks drop/shake,
timer de evento u16 con putEvent(board, 2, 0xd, 0, 0) cuando
(s16)(*(base+0x90)) == 2 y v == 5, y 3 timers de UI con write 0xffff.

Uso: war_golden <seed> <frames>; sweep determinista 60 seeds x frames.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/war_golden_bin"

LLEN = 0x32
checks = 0


def s8(x):
    x &= 0xFF
    return x - 0x100 if x >= 0x80 else x


def s16(x):
    x &= 0xFFFF
    return x - 0x10000 if x >= 0x8000 else x


def rnd(s):
    s[0] = (s[0] * 1103515245 + 12345) & 0xFFFFFFFF
    return (s[0] >> 16) & 0x7FFF


def cstr(b):
    n = b.find(0)
    return b if n < 0 else b[:n]


def build(seed):
    s = [seed]
    timers = [0, 0, 0]
    shift = [0, 0, 0]
    for f in range(3):
        timers[f] = rnd(s) % 0x24
        shift[f] = rnd(s) % 1000 - 500
    msg = bytearray(3 * LLEN)
    for f in range(3):
        ln = rnd(s) % (LLEN - 1)
        for k in range(ln):
            msg[f * LLEN + k] = 0x41 + rnd(s) % 26
    env = {
        "timers": timers,
        "shift": shift,
        "msg": msg,
        "gate": rnd(s) % 0x100,
        "cnt": rnd(s) % 0x100,
        "evt": rnd(s) % 0x40,
        "revive": rnd(s) % 0x100,
        "toast": rnd(s) % 0x100,
        "shop": rnd(s) % 0x100,
        "target": rnd(s) % 0x10000,
        "unit": None,
        "drop": 0, "shake": 0, "put": 0, "last": [0, 0, 0],
    }
    if rnd(s) % 2:
        env["unit"] = None
    else:
        u = bytearray(0x100)
        u[0x90] = 2 if rnd(s) % 2 else rnd(s) % 5
        env["unit"] = u
    return env


def step(env):
    for i in range(3):
        t = env["timers"][i]
        if t <= 0x1D:
            env["timers"][i] = t + 1
            continue
        if t != 0x1E:
            continue
        m = env["msg"]
        if i == 0:
            if m[0x32] == 0:
                m[0] = 0
                env["timers"][0] = t + 1
            else:
                cp = cstr(bytes(m[LLEN:]))
                m[0:len(cp) + 1] = cp + b"\0"
                env["shift"][0] = env["shift"][1]
                env["timers"][0] = env["timers"][1]
                if m[0x64] == 0:
                    m[LLEN] = 0
                    env["timers"][1] = env["timers"][1] + 1
                else:
                    cp = cstr(bytes(m[2 * LLEN:]))
                    m[LLEN:LLEN + len(cp) + 1] = cp + b"\0"
                    env["shift"][1] = env["shift"][2]
                    env["timers"][1] = env["timers"][2]
                    m[2 * LLEN] = 0
                    env["timers"][2] = env["timers"][2] + 1
        elif i == 1:
            if m[0x64] == 0:
                m[LLEN] = 0
                env["timers"][1] = env["timers"][1] + 1
            else:
                cp = cstr(bytes(m[2 * LLEN:]))
                m[LLEN:LLEN + len(cp) + 1] = cp + b"\0"
                env["shift"][1] = env["shift"][2]
                env["timers"][1] = env["timers"][2]
                m[2 * LLEN] = 0
                env["timers"][2] = env["timers"][2] + 1
        else:
            m[2 * LLEN] = 0
            env["timers"][2] = env["timers"][2] + 1
    if env["gate"] <= 0x7F:
        env["cnt"] = (env["cnt"] - 1) & 0xFF
        if s8(env["cnt"]) <= 0:
            env["gate"] = 0xFF
    env["drop"] += 1
    env["shake"] += 1
    v = env["evt"]
    if s16(v) > 0:
        v = (v - 1) & 0xFFFF
        env["evt"] = v
        if env["unit"] is not None and s16(env["unit"][0x90]) == 2 and v == 5:
            env["put"] += 1
            env["last"] = [2, 0xD, 0]
    if s8(env["revive"]) > 0:
        env["revive"] = (env["revive"] - 1) & 0xFF
    if s16(env["toast"]) > 0:
        env["toast"] = (env["toast"] - 1) & 0xFFFF
    if s8(env["shop"]) > 0:
        env["shop"] = (env["shop"] - 1) & 0xFF
        if env["shop"] == 0:
            env["target"] = 0xFFFF


def mirror(seed, frames):
    env = build(seed)
    for _ in range(frames):
        step(env)
    lines = []
    for f in range(3):
        lines.append(bytes(env["msg"][f * LLEN:(f + 1) * LLEN]).hex())
    return ("|".join([
        ",".join(str(x) for x in env["timers"]),
        ",".join(str(x) for x in env["shift"]),
        ":".join(lines),
        str(env["gate"]), str(env["cnt"]), str(env["evt"]),
        str(env["revive"]), str(env["toast"]), str(env["shop"]),
        str(env["target"]),
    ]) + "|%d,%d,%d,%d,%d,%d" % (env["drop"], env["shake"], env["put"],
                                 env["last"][0], env["last"][1],
                                 env["last"][2]))


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "war_golden.c"),
                         os.path.join(SRC, "war.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    pufired = 0
    for seed in range(60):
        frames = 1 + (seed * 7) % 200
        r = subprocess.run([BIN, str(seed), str(frames)],
                           capture_output=True, text=True)
        assert r.returncode == 0, (seed, r.stderr)
        got = r.stdout.strip()
        want = mirror(seed, frames)
        assert got == want, (seed, frames, got, want)
        pufired += 1 if int(got.split("|")[-1].split(",")[2]) > 0 else 0
        checks += 1
    assert pufired >= 10, ("cobertura put_event insuficiente", pufired)

    print("OK %d checks (put_event disparado en %d seeds)" % (checks, pufired))
    return 0


if __name__ == "__main__":
    sys_exit = main()
    raise SystemExit(sys_exit)
