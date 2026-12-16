#!/usr/bin/env python3
"""Golden de la cola de sonido (u297) — play @0x58a94, requestSound
@0x58a20, runSound @0x58ad0, stopTick @0x58b48, play2 @0x58b64,
setBGM @0x6c114/getBGM @0x6c168, isValidChannel @0x6c0da (ELF).

El espejo se calcula desde el ASM, no desde el C del port:

- isValidChannel @0x6c0da: ch > 12 -> 1, si no 0.
- play @0x58a94: isValidChannel(id) != 0 (id > 12) ->
  JNI_PlayEffectSound(id, vol >= 1 ? 1 : 0) (@0x58ac0..c8, sbcs del
  vol-1); id <= 12 -> si JNI_IsPlayingBGMSound(id) != 0 return
  (@0x58aa6); JNI_ReleaseBGMResource con r0 = 0 (retorno anterior)
  (@0x58aaa); setBGM(id) (@0x6c134: *0x1ea138 = id) +
  JNI_LoadBGMResource(id); JNI_StartBGMSound(vol >= 1) (@0x58aba).
- requestSound @0x58a20: gate1 *0x10673e == 0 && (s8)type[id] == 1 ->
  return (@0x58a2a..38); gate2 *0x10673d == 0 && (s8)type[id] == 0 ->
  return (@0x58a3a..4c); *req_id < 0 -> *req_id = id, *vol_pending =
  flag (@0x58a5c..62); si no, si (s8)*vol_pending != 0xa -> *req_id =
  id (@0x58a6a..6e); al final *vol_pending = 0xa (@0x58a70).
- runSound @0x58ad0: si *0x11c3e8 == 0 return; si *req_id < 0 return;
  play(*req_id, *vol_flag); *last_req = *req_id; *vol_pending =
  *vol_copy (@0x58b04..06); *counter = sbcs @0x58b0a: (*vol_flag != 0)
  ? -1 : 1 (subs r3,fa,#1; sbcs; rsbs; orr #1); *req_id = -1;
  *0x11c3e8 = 0.
- stopTick @0x58b48: JNI_StopAllEffectSound + si *0x11c3e8 -> 0.
- play2 @0x58b64: gate 0x10673e == 0 -> return; contador *0x11c41c:
  si > 0 y *vol_flag == 0, ++ (@0x58b7c..8a); <= 0x14 -> return;
  *mode_106758 != 2 -> return; st = *state_110f01, (unsigned)(st-1) > 1
  -> return; st == 2: v = tbl[idx] (u16 @0x58bb4), (unsigned)(v-0x6a)
  <= 1 o v == 0x6e -> return; st != 2: *b52 != 0 o *b53 != 0 -> return;
  scan @0x58be0: rec = entries + 0x24 * (s16)entry_ids[0] (muls 0x24),
  (s16)rec[+0x12] == -1 o getBGM() >= 0 -> saltan al TAIL (beq/bge
  0x58c1c); si no: request((s16)rec[+0x12], 1) y *0x11c3e8 = 1; TAIL:
  *req_id == -1 -> return; *0x11c408 == 0 -> return; stopTick;
  *0x11c3e8 = 1.

Compila tests/soundq_golden.c + port/src/soundq.c (driver stdin-driven,
hooks que loguean JIP/JRL/JLD/JST/JEF/JSP).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/soundq_golden_bin"

FAILS = []


def s8(v):
    return v - 256 if v >= 128 else v


def s16(v):
    return v - 65536 if v >= 32768 else v


class Sim:
    """Estado canonico del clúster audio (globals del motor)."""

    def __init__(self):
        self.g = {
            "flag": 0, "f8": 0, "f9": 0, "fa": 0,
            "req": -1, "last": 0, "cnt": 0, "gate": 0,
            "bgm": -1, "g3e": 0, "g3d": 0, "md": 0,
            "st": 0, "b52": 0, "b53": 0, "idx": 0,
        }
        self.type = {}
        self.tbl = {}
        self.eid = 0
        self.rec12 = 0
        self.log = []

    def is_valid_channel(self, ch):
        return 1 if ch > 0xC else 0  # @0x6c0da

    def bgm_set(self, v):
        self.g["bgm"] = v  # @0x6c114

    def bgm_get(self):
        return self.g["bgm"]  # @0x6c168

    def play(self, id_, vol):
        if self.is_valid_channel(id_):
            self.log.append("JEF %d %d" % (id_, 1 if vol >= 1 else 0))
            return
        if self.log_hook_is_playing(id_):
            return
        self.log.append("JRL 0")
        self.bgm_set(id_)
        self.log.append("JLD %d" % id_)
        self.log.append("JST %d" % (1 if vol >= 1 else 0))

    def log_hook_is_playing(self, id_):
        r = id_ % 2  # mismo hook que el driver (par = no suena)
        self.log.append("JIP %d" % id_)
        return r

    def request(self, id_, flag):
        g = self.g
        t = s8(self.type.get(id_, -1))
        if g["g3e"] == 0 and t == 1:
            return
        if g["g3d"] == 0 and t == 0:
            return
        if g["req"] < 0:
            g["req"] = id_
            g["f9"] = flag & 0xFF
        elif s8(g["f9"]) != 0xA:
            g["req"] = id_
        g["f9"] = 0xA

    def run(self):
        g = self.g
        if g["flag"] == 0:
            return
        if g["req"] < 0:
            return
        self.play(g["req"], g["fa"])
        g["last"] = g["req"]
        g["f9"] = g["f8"]
        g["cnt"] = -1 if g["fa"] != 0 else 1
        g["req"] = -1
        g["flag"] = 0

    def stop_tick(self):
        self.log.append("JSP")
        if self.g["flag"] != 0:
            self.g["flag"] = 0

    def play2(self):
        g = self.g
        if g["g3e"] == 0:
            return
        if g["cnt"] > 0 and g["fa"] == 0:
            g["cnt"] += 1
        if g["cnt"] <= 0x14:
            return
        if g["md"] != 2:
            return
        st = g["st"]
        if (st - 1) & 0xFFFFFFFF > 1:
            return
        if st == 2:
            v = self.tbl.get(g["idx"], 0)
            if ((v - 0x6A) & 0xFFFF) <= 1 or v == 0x6E:
                return
        else:
            if g["b52"] != 0 or g["b53"] != 0:
                return
        rec12 = s16(self.rec12)
        do_scan = rec12 != -1 and self.bgm_get() < 0
        if do_scan:
            self.request(rec12, 1)
            g["flag"] = 1
        if g["req"] == -1:
            return
        if g["gate"] == 0:
            return
        self.stop_tick()
        g["flag"] = 1

    def dump(self):
        g = self.g
        return ("S flag=%(flag)d f8=%(f8)d f9=%(f9)d fa=%(fa)d "
                "req=%(req)d last=%(last)d cnt=%(cnt)d gate=%(gate)d "
                "bgm=%(bgm)d g3e=%(g3e)d g3d=%(g3d)d md=%(md)d st=%(st)d "
                "b52=%(b52)d b53=%(b53)d idx=%(idx)d" % g)


def run(scenario):
    r = subprocess.run([BIN], input="\n".join(scenario) + "\n",
                       capture_output=True, text=True)
    assert r.returncode == 0, (scenario, r.stderr)
    return r.stdout.splitlines()


def mirror(scenario):
    sim = Sim()
    out = []
    for line in scenario:
        p = line.split()
        cmd, args = p[0], [int(a, 0) for a in p[1:]]
        if cmd == "g8":
            sim.g["flag"] = args[0] & 0xFF
        elif cmd == "f8":
            sim.g["f8"] = args[0] & 0xFF
        elif cmd == "f9":
            sim.g["f9"] = args[0] & 0xFF
        elif cmd == "fa":
            sim.g["fa"] = args[0] & 0xFF
        elif cmd == "c40":
            sim.g["req"] = args[0]
        elif cmd == "c41":
            sim.g["cnt"] = args[0]
        elif cmd == "c08":
            sim.g["gate"] = args[0]
        elif cmd == "bgm":
            sim.g["bgm"] = args[0]
        elif cmd == "bgmset":
            sim.bgm_set(args[0])
        elif cmd == "g3e":
            sim.g["g3e"] = args[0] & 0xFF
        elif cmd == "g3d":
            sim.g["g3d"] = args[0] & 0xFF
        elif cmd == "md":
            sim.g["md"] = args[0]
        elif cmd == "type":
            sim.type[args[0]] = args[1] & 0xFF
        elif cmd == "st1":
            sim.g["st"] = args[0] & 0xFF
        elif cmd == "b52":
            sim.g["b52"] = args[0] & 0xFF
        elif cmd == "b53":
            sim.g["b53"] = args[0] & 0xFF
        elif cmd == "idx":
            sim.g["idx"] = args[0]
        elif cmd == "tbl":
            sim.tbl[args[0]] = args[1] & 0xFFFF
        elif cmd == "eid":
            sim.eid = args[0]
        elif cmd == "rec12":
            sim.rec12 = args[0]
        elif cmd == "play":
            sim.play(args[0], args[1])
        elif cmd == "req":
            sim.request(args[0], args[1])
        elif cmd == "chan":
            out.append("CH %d" % sim.is_valid_channel(args[0]))
        elif cmd == "run":
            sim.run()
        elif cmd == "stop":
            sim.stop_tick()
        elif cmd == "p2":
            sim.play2()
        elif cmd == "dump":
            out.append(sim.dump())
        out.extend(sim.log)
        del sim.log[:]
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
         os.path.join(TESTS, "soundq_golden.c"),
         os.path.join(SRC, "soundq.c"), "-o", BIN],
        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    # --- isValidChannel @0x6c0da ---
    check("chan_bordes", ["chan 0", "chan 12", "chan 13", "chan -1",
                          "chan 100"])

    # --- play @0x58a94 ---
    # id <= 12: BGM. JIP par (0) -> no suena -> JRL/JLD/JST.
    check("play_bgm_nuevo", ["play 5 0", "dump"])
    check("play_bgm_vol", ["play 5 1", "play 7 3", "dump"])
    # JIP impar (suena) -> sin acciones.
    check("play_bgm_activo", ["play 6 1", "dump"])
    # id > 12: efecto directo con flag vol>=1.
    check("play_efecto", ["play 13 0", "play 31 1", "play 12 2", "dump"])

    # --- requestSound @0x58a20 ---
    check("req_vacio", ["req 9 1", "dump"])
    check("req_gate1", ["type 9 1", "req 9 1", "dump"])
    check("req_gate2", ["type 9 0", "req 9 1", "dump"])
    check("req_gates_off", ["type 9 1", "g3e 1", "type 9 0", "g3d 1",
                            "req 9 1", "dump"])
    check("req_full_0xa", ["req 3 1", "req 5 0", "dump"])
    check("req_fill_ciclo", ["f9 0xa", "req 7 1", "dump"])
    check("req_fill_neg", ["f9 0xff", "req 7 1", "dump"])

    # --- runSound @0x58ad0 ---
    check("run_flag0", ["g8 0", "c40 5", "run", "dump"])
    check("run_req_neg", ["g8 1", "c40 -1", "run", "dump"])
    check("run_vol0", ["g8 1", "c40 5", "fa 0", "f8 3", "run", "dump"])
    check("run_vol1", ["g8 1", "c40 5", "fa 1", "f8 3", "run", "dump"])
    check("run_vol2", ["g8 1", "c40 13", "fa 2", "f8 1", "run", "dump"])

    # --- stopTick @0x58b48 ---
    check("stop_flag", ["g8 1", "stop", "dump"])
    check("stop_noflag", ["stop", "dump"])

    # --- play2 @0x58b64 ---
    check("p2_gate", ["g3e 0", "p2", "dump"])
    # contador: necesita > 0x14 y mode 2; fa=1 congela el conteo.
    check("p2_contador", ["g3e 1", "md 2", "c41 5", "fa 0", "p2",
                          "p2", "p2", "dump"])
    check("p2_contador_fa", ["g3e 1", "md 2", "c41 5", "fa 1", "p2",
                             "p2", "dump"])
    check("p2_limite", ["g3e 1", "md 2", "c41 0x14", "p2", "dump"])
    check("p2_limite1", ["g3e 1", "md 2", "c41 0x15", "p2", "dump"])
    check("p2_modo", ["g3e 1", "md 1", "c41 0x20", "p2", "dump"])
    check("p2_st0", ["g3e 1", "md 2", "c41 0x20", "st1 0", "p2", "dump"])
    check("p2_st3", ["g3e 1", "md 2", "c41 0x20", "st1 3", "p2", "dump"])
    # st=1: bytes bloquean.
    check("p2_st1_b52", ["g3e 1", "md 2", "c41 0x20", "st1 1", "b52 1",
                         "rec12 4", "p2", "dump"])
    check("p2_st1_b53", ["g3e 1", "md 2", "c41 0x20", "st1 1", "b53 1",
                         "rec12 4", "p2", "dump"])
    check("p2_st1_ok", ["g3e 1", "md 2", "c41 0x20", "st1 1", "rec12 4",
                        "c08 1", "p2", "dump"])
    # st=2: tabla 0x6a/0x6b/0x6e bloquean; 0x6c pasa.
    for v in (0x69, 0x6A, 0x6B, 0x6C, 0x6E):
        check("p2_st2_%x" % v, ["g3e 1", "md 2", "c41 0x20", "st1 2",
                                "idx 0", "tbl 0 %d" % v, "rec12 4",
                                "c08 1", "p2", "dump"])
    # scan: rec -1 y bgm activo saltan al TAIL (con gate 1 corta BGM).
    check("p2_rec_neg", ["g3e 1", "md 2", "c41 0x20", "st1 1", "rec12 -1",
                         "c08 1", "p2", "dump"])
    check("p2_bgm_on", ["g3e 1", "md 2", "c41 0x20", "st1 1", "rec12 4",
                        "bgm 3", "c08 1", "p2", "dump"])
    check("p2_tail_gate0", ["g3e 1", "md 2", "c41 0x20", "st1 1",
                            "rec12 4", "c08 0", "p2", "dump"])
    check("p2_tail_req_neg", ["g3e 1", "md 2", "c41 0x20", "st1 1",
                              "rec12 4", "c08 1", "c40 -1", "p2", "dump"])
    # flujo completo: request -> run -> play2 limpia y corta.
    check("p2_full", ["g3e 1", "md 2", "c41 0x20", "st1 1", "rec12 7",
                      "c08 1", "p2", "dump", "g8 1", "fa 1", "run",
                      "dump"])

    print("%d fallos" % len(FAILS))
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
