#!/usr/bin/env python3
"""Golden test de drawMapObject @ELF 0x46094 (casos especiales de capa3).

Referencia independiente en Python traducida del pseudocodigo de Ghidra
(extracted/pdc/drawMapObject.c + drawObjectAnimation/drawSmokeAnimation/
drawObjectShadow) y verificada contra el desensamblado en los puntos
ambiguos (mascara 0x80000003 del caso 0x18, doble SetAlpha del 0x58).
Compara la TRAZA completa de ops GRP (no pixeles) contra el modo CLI
`objanim` del port C.

Convenciones del CLI (mismas en ambos lados):
  id del obj, n ticks, counters (ca=0x1066b0, cb=0x10fb34, auxA=0x1ea100,
  auxB=0x10fdb0), shadow_type=1, gate=1, img=9, xoff=4, yoff=-10, x=y=100,
  dims 36x36, tabla 0x84/85 = [0,1,2,1,0,-1] (ELF 0x7d900), handles d4..ec = 1..5,
  a18=6, smoke=7.

Los returns tempranos NO incrementan counter_b; toda salida comun si
(TICK). Ver docs/contract_map.md 6.3.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

IMG = 9
XOFF, YOFF = 4, -10
X0 = Y0 = 100
IMW, IMH = 36, 36
TAB85 = [0, 1, 2, 1, 0, -1]  # ELF 0x7d900 (bobbing), ver hallazgos 20.7
H_D4, H_D8, H_DC, H_E0, H_EC, H_A18, H_SMOKE = 1, 2, 3, 4, 5, 6, 7

# PNGs de overlay identificados (hallazgos 20.6): loadPlayingImgs @0x603cc
# carga res/img/playing/playing_%d.png en la tabla *(0x11c670) (indice =
# offset/4); el overlay 0x84 viene de loadCombatEffectImgs @0x6048c
# (res/img/effects/effects_%d.png, tabla *(0x11c62c)).
H2FILE = {H_D4: "playing_53.png", H_D8: "playing_54.png",
          H_DC: "playing_55.png", H_E0: "playing_56.png",
          H_EC: "playing_59.png", H_A18: "effects_6.png",
          H_SMOKE: "playing_52.png"}


def op_file(out, img):
    if img in H2FILE:
        out.append("FILE %s" % H2FILE[img])


def smod(a, b):
    return a % b  # C99: truncacion hacia 0 con operandos con signo


def sdiv(a, b):
    q = a // b
    if (a % b != 0) and ((a < 0) != (b < 0)):
        q += 1
    return q


def draw_shadow_ops(env, out, img, x, y):
    out.append("SHADOWIMG %d %d %d %d %d" % (x, y, env["img_w"], env["img_h"], img))


def draw_animation_ops(env, out, img, x, y, w, h, period, p7, p8):
    idx = smod(env["aux_a"] + env["aux_b"], period) if period > 0 else 0
    out.append("SUBIMGEX %d %d %d %d %d %d %d %d %d %d"
               % (x, y, w, h, img, w * idx, 0, 0, p7, p8))


def draw_smoke_ops(env, out, x, y):
    v = smod(env["aux_a"] + env["aux_b"], 0x18)
    idx = (v + ((v >> 31) >> 30)) >> 2
    if idx > 4:
        return
    img = H_SMOKE
    srcx = 0
    if idx == 1:
        y -= 0xF
        srcx = 0x3E
    elif idx == 2:
        y -= 0x1E
        srcx = 0x7C
    elif idx == 3:
        out.append("ALPHA 150")
        x -= 5
        y -= 0x28
        srcx = 0x7C
    elif idx == 4:
        out.append("ALPHA 100")
        x -= 0xA
        y -= 0x32
        srcx = 0x7C
    op_file(out, img)
    out.append("SUBIMGEX %d %d %d %d %d %d %d %d %d %d"
               % (x, y, 0x3E, 0x34, img, srcx, 0, 4, 7, 1))


def alpha_pulse_12(env):
    v = sdiv(smod(env["ca"] + env["cb"], 0xC), 3)
    if v == 3:
        v = 1
    return 255 - v * 0x32


def overlay_draw(out, img, x, y):
    op_file(out, img)
    out.append("IMGEX %d %d %d %d %d %d" % (img, x, y, 4, 7, 1))


def default_path(env, oid, out, x, y):
    out.append("IMG %d %d %d" % (IMG, x, y))
    if env["shadow_type"] == 2:
        if oid == 0x35:
            return False
        if oid < 0x36:
            if oid == 5:
                return False
            if oid == 10:
                return False
        elif (oid - 0x4E) % (1 << 32) < 2:
            return False
    if oid == 0x4F:
        op_file(out, H_D4)
        draw_animation_ops(env, out, H_D4, x + 5, y - 0x20, 0x19, 0x29, 3, 0, 1)
        out.append("ALPHA %d" % alpha_pulse_12(env))
        overlay_draw(out, H_DC, x + 0x12, y - 2)
    elif oid < 0x50:
        if oid == 10:
            op_file(out, H_D4)
            draw_animation_ops(env, out, H_D4, x + 4, y - 0x20, 0x19, 0x29, 3, 0, 1)
            out.append("ALPHA %d" % alpha_pulse_12(env))
            overlay_draw(out, H_DC, x + 0x11, y - 0xC)
        elif oid < 0xB:
            if oid != 5:
                return True
            op_file(out, H_D8)
            draw_animation_ops(env, out, H_D8, x + 3, y - 0x1F, 0x1A, 0x29, 3, 0, 1)
            out.append("ALPHA %d" % alpha_pulse_12(env))
            overlay_draw(out, H_DC, x + 0x10, y - 0xB)
        elif oid == 0x35:
            op_file(out, H_D8)
            draw_animation_ops(env, out, H_D8, x + 4, y - 0x23, 0x1A, 0x29, 3, 0, 1)
            out.append("ALPHA %d" % alpha_pulse_12(env))
            overlay_draw(out, H_DC, x + 0x11, y - 0xF)
        elif oid == 0x4E:
            op_file(out, H_D4)
            draw_animation_ops(env, out, H_D4, x + 5, y - 0x1D, 0x19, 0x29, 3, 0, 1)
            out.append("ALPHA %d" % alpha_pulse_12(env))
            overlay_draw(out, H_DC, x + 0x12, y - 9)
        else:
            return True
    elif oid < 99:
        if oid < 0x61:
            if oid == 0x58:
                a = alpha_pulse_12(env)
                out.append("ALPHA %d" % a)
                op_file(out, H_E0)
                out.append("IMGEX %d %d %d %d %d %d" % (H_E0, x + 4, y + 0x25, 4, 7, 1))
                out.append("ALPHA %d" % a)
                overlay_draw(out, H_E0, x + 0x24, y + 0x16)
                return True
            if oid != 0x5A:
                return True
            x += 0x56
        else:
            x += 0x26
        draw_smoke_ops(env, out, x, y)
        return True
    elif oid != 99:
        return True
    else:
        if smod(env["ca"], 0x2A) > 5:
            return False
        phase = smod(env["ca"], 6)
        w = h = srcx = dx = dy = 0
        if phase == 0:
            w, h, srcx, dx, dy = 6, 11, 0x2B, 8, 0x46
        elif phase == 1:
            w, h, srcx, dx, dy = 9, 8, 0x31, 8, 0x48
        elif phase == 2:
            w, h, srcx, dx, dy = 10, 6, 0x3A, 8, 0x4A
        elif phase == 3:
            w, h, srcx, dx, dy = 14, 10, 0, 0x3E, 0x3D
        elif phase == 4:
            w, h, srcx, dx, dy = 17, 14, 0xE, 0x3E, 0x3E
        else:
            w, h, srcx, dx, dy = 12, 11, 0x1F, 0x45, 0x44
        op_file(out, H_EC)
        out.append("SUBIMG9 %d %d %d %d %d %d %d %d %d"
                   % (x + dx, y + dy, w, h, H_EC, srcx, 0, 0, 1))
        return True
    return True


def draw_map_object(env, oid, out):
    img = IMG
    if img == 0:
        out.append("NOIMG")
        return
    x = X0 + XOFF
    y = Y0 + YOFF

    if oid < 0x31:
        if oid < 0x2E and oid != 0x15:
            if oid > 0x14:
                draw_shadow = ((oid - 0x18) & 0xFFFFFFFF) > 1
            else:
                draw_shadow = True
        else:
            draw_shadow = False
    else:
        draw_shadow = ((oid - 0x84) & 0xFFFFFFFF) > 1
    if draw_shadow and env["shadow_type"] < 2:
        draw_shadow_ops(env, out, img, x, y - 6)

    done = True
    if oid == 0x2E:
        v = sdiv(smod(env["ca"] + env["cb"], 0x18), 3)
        if v > 5:
            v = 8 - v
        out.append("ALPHA %d" % (255 - v * 0x1A))
        out.append("IMGEX %d %d %d %d %d %d" % (img, x, y + v + 1, 0, 7, 1))
    elif oid > 0x2E:
        if oid == 0x30:
            if env["gate_30"] == 0:
                return
            draw_animation_ops(env, out, img, x, y, 0x35, 0x4D, 3, 0, 1)
        elif oid > 0x30:
            if (oid - 0x84) % (1 << 32) <= 1:
                off = TAB85[smod(env["ca"], 0xC) >> 1]
                out.append("IMG %d %d %d" % (img, x, y + off))
                v = smod(env["ca"] + env["cb"], 0x28)
                if v > 0x13:
                    v = 0x28 - v
                out.append("ALPHA %d" % (200 - v * 5))
                out.append("SCALE -3")
                overlay_draw(out, H_A18, x + 9, y + 0xE)
            else:
                done = default_path(env, oid, out, x, y)
        else:
            draw_animation_ops(env, out, img, x, y, 0xB, 0x2C, 3, 7, 1)
    elif oid == 0x18:
        draw_animation_ops(env, out, img, x, y, 0xD, 0x17, 3, 0, 1)
        v = smod(env["ca"] + env["cb"], 4)
        if v == 3:
            v = 1
        out.append("ALPHA %d" % (255 - v * 0x32))
        overlay_draw(out, H_DC, x + 6, y + 0xD)
    elif oid == 0x19:
        draw_animation_ops(env, out, img, x, y, 0x2E, 0x33, 3, 7, 1)
    elif oid == 0x15:
        draw_animation_ops(env, out, img, x, y, 9, 0x3E, 3, 0, 1)
    else:
        done = default_path(env, oid, out, x, y)

    if done:
        env["cb"] += 1


def simulate(oid, n_ticks, ca, cb, aux_a, aux_b, shadow_type=1, gate=1):
    env = {"ca": ca, "cb": cb, "aux_a": aux_a, "aux_b": aux_b,
           "shadow_type": shadow_type, "gate_30": gate,
           "img_w": IMW, "img_h": IMH}
    out = []
    for _ in range(n_ticks):
        draw_map_object(env, oid, out)
    return out


def main():
    ok = fail = 0
    cases = []
    ids = [0, 4, 5, 6, 10, 11, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x2D,
           0x2E, 0x2F, 0x30, 0x31, 0x35, 0x36, 0x4D, 0x4E, 0x4F, 0x50,
           0x58, 0x59, 0x5A, 0x60, 0x61, 0x62, 0x63, 0x64, 0x83, 0x84,
           0x85, 0x86, 0x90]
    for oid in ids:
        for ca, cb in ((0, 0), (5, 3), (11, 13), (23, 40), (27, 1), (42, 7)):
            cases.append((oid, 8, ca, cb, 0, 0, 1, 1))
    for aux_a, aux_b in ((0, 0), (7, 5), (23, 24), (100, 13)):
        cases.append((0x15, 8, 0, 0, aux_a, aux_b, 1, 1))
        cases.append((0x5A, 8, 0, 0, aux_a, aux_b, 1, 1))
    for shadow_type in (0, 2):
        for oid in (5, 10, 0x35, 0x4E, 0x4F, 7):
            cases.append((oid, 4, 3, 5, 0, 0, shadow_type, 1))
    for gate in (0, 1):
        cases.append((0x30, 4, 0, 0, 0, 0, 1, gate))
    for oid, n, ca, cb, aa, ab, st, gt in cases:
        ref = simulate(oid, n, ca, cb, aa, ab, st, gt)
        cmd = [BIN, "x", "objanim", str(oid), str(n), str(ca), str(cb),
               str(aa), str(ab), str(st), str(gt)]
        got = subprocess.run(cmd, capture_output=True, text=True).stdout.strip()
        got = got.split("\n") if got else []
        if got == ref:
            ok += len(ref)
        else:
            fail += 1
            print("FALLA id=0x%x ca=%d cb=%d aux=%d/%d st=%d gate=%d" %
                  (oid, ca, cb, aa, ab, st, gt))
            for i, (a, b) in enumerate(zip(got, ref)):
                if a != b:
                    print("  linea %d:\n    C     : %s\n    py ref: %s" % (i, a, b))
                    break
            else:
                print("  len C=%d ref=%d" % (len(got), len(ref)))
    print("objdraw_test: %d checks ok, %d casos fallidos (de %d)" % (ok, fail, len(cases)))
    return 1 if (fail or ok == 0) else 0


if __name__ == "__main__":
    sys.exit(main())
