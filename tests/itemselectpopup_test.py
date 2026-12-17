#!/usr/bin/env python3
"""Golden de itemSelectPopupKey @0x2db30 / itemSelectPopupTouch @0x2dc50
(u526).

El espejo se calcula desde el asm del ELF original (contract_items
§2/§3, re-verificado insn-a-insn con capstone + pools en u526):

- key: gate **(0x1066f8) != 0; kc = **(0x1066f4):
  -1/0x32: L > 3 y sy = min(sy+0x14, 0x3e). -2/0x38: L > 3 y
  sy = max(sy-0x14, 0x7a-0x14*L). -3/0x34: (s8)cnt > 0; sel != 0 ->
  sel-1, sel == 0 -> cnt-1; sy = 0x3e. -4/0x36: (s8)cnt > 0;
  (s8)sel == cnt-1 -> 0, si no sel+1; sy = 0x3e. -5/0x35:
  setItemSelectIndex((s8)sel) + setSelectedButtonType(0x11), sin
  reset. -0x10/0x30: setPopupType(0) + freeTmpItemInven + play(0x1c,0).
- touch: setItemSelectIndex(-1) preventivo; t->[0x14] == 1 ->
  memo 0x10e97c = sy; readyTouchPress != 0 -> out. Rects en orden:
  fila1 (S1-0x64, S2+0xa, 0xb4, 0x1e), fila2 (S1-0x64, S2+0x28,
  0xb4, 0x1e), cerrar (SCRWIDTH-0x1e, ret_fila2 = 0, 0x1e, 0x1e)
  [QUIRK u526], confirmar (S1-0x32, S2+0x5d, 0x64, 0x1e), pagina-5
  (S2-0x4f, S1-0x96, 0x28, 0x1e) [CORRECCION u526: ejes
  intercambiados], pagina+5 (S1+0x6e, S2-0x4f, 0x28, 0x1e), grid
  (S1-0x6e+i*0x2d, S2-0x63, 0x28, 0x23). Pagina-5: sel == 0 -> cnt-1;
  (s8)sel > 4 -> sel-5; si no -> (u8)ret_confirmar = 0 [quirk].
  Pagina+5: (s8)sel == cnt-1 -> 0x84 [BUG binario]; (s8)sel+4 >=
  cnt-1 -> cnt-1; si no sel+5. Grid: sel' = (u8)((s8)sel/5*5 + hit);
  (s8)sel' < (s8)cnt -> strb; sin hit en grid -> out sin coda.

Compila tests/itemselectpopup_golden.c + port/src/ingamemenu.c.
"""
import os
import random
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/itemselectpopup_golden_bin"

checks = 0


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def u8(v):
    return v & 0xFF


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout


def mirror_key(bkey, kc, L, sy, cnt, sel):
    plays = []
    popup = -1
    nidx = 0
    idx = 0
    btn = 0
    nfree = 0
    if bkey == 0:
        return sel, sy, idx, nidx, btn, popup, nfree, plays
    if kc in (-1, 0x32):                       # @0x2db94
        if L > 3:
            sy = sy + 0x14 if sy + 0x14 <= 0x3E else 0x3E
    elif kc in (-2, 0x38):                     # @0x2dba0
        if L > 3:
            floor = 0x7A - 0x14 * L
            sy = floor if floor >= sy - 0x14 else sy - 0x14
    elif kc in (-3, 0x34):                     # @0x2dbba
        if s8(cnt) > 0:
            sel = u8(sel - 1) if sel != 0 else u8(cnt - 1)
            sy = 0x3E
    elif kc in (-4, 0x36):                     # @0x2dbe2
        if s8(cnt) > 0:
            sel = 0 if s8(sel) == cnt - 1 else u8(sel + 1)
            sy = 0x3E
    elif kc in (-5, 0x35):                     # @0x2dc14
        idx = s8(sel)
        nidx = 1
        btn = 0x11
    elif kc in (-0x10, 0x30):                  # @0x2dc28
        popup = 0
        nfree = 1
        plays.append((0x1C, 0))
    return sel, sy, idx, nidx, btn, popup, nfree, plays


def c_tok(px, py, x, y, w, h, ret):
    return "c%d,%d,%d,%d,%d,%d:%d" % (px, py, x, y, w, h, ret)


def mirror_touch(px, py, st14, rtp, sa, sb, scrw, L, sy, cnt, sel,
                 rets):
    plays = []
    popup = -1
    nidx = 0
    idx = 0
    btn = 0
    nfree = 0
    memo = 0
    log = ["t"]
    if st14 == 1:                              # @0x2dc70-6
        memo = sy
    log.append("I-1")                          # setItemSelectIndex(-1)
    idx = -1
    nidx = 1
    log.append("p%d" % rtp)
    if rtp != 0:                               # @0x2dc80-8
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    ri = 0

    ret = rets[ri]; ri += 1                    # fila 1
    log.append(c_tok(px, py, sa - 0x64, sb + 0xA, 0xB4, 0x1E, ret))
    if ret:
        if L > 3:
            sy = sy + 0x14 if sy + 0x14 <= 0x3E else 0x3E
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    ret = rets[ri]; ri += 1                    # fila 2
    log.append(c_tok(px, py, sa - 0x64, sb + 0x28, 0xB4, 0x1E, ret))
    if ret:
        if L > 3:
            floor = 0x7A - 0x14 * L
            sy = sy - 0x14 if floor < sy - 0x14 else floor
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    r2 = ret
    ret = rets[ri]; ri += 1                    # cerrar (y = ret fila 2)
    log.append(c_tok(px, py, scrw - 0x1E, r2, 0x1E, 0x1E, ret))
    if ret:
        popup = r2                             # quirk [sp+0xc]
        nfree = 1
        log.append("F")
        plays.append((0x1C, r2))
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    ret = rets[ri]; ri += 1                    # confirmar
    log.append(c_tok(px, py, sa - 0x32, sb + 0x5D, 0x64, 0x1E, ret))
    if ret:
        idx = s8(sel)
        nidx += 1
        log.append("I%d" % idx)
        btn = 0x11
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    r4 = ret
    ret = rets[ri]; ri += 1                    # pagina -5
    log.append(c_tok(px, py, sb - 0x4F, sa - 0x96, 0x28, 0x1E, ret))
    if ret:
        if s8(cnt) > 0:
            if sel != 0:
                if s8(sel) > 4:
                    sel = u8(sel - 5)
                else:
                    sel = u8(r4)               # quirk = ret confirmar
            else:
                sel = u8(cnt - 1)
            sy = 0x3E
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    ret = rets[ri]; ri += 1                    # pagina +5
    log.append(c_tok(px, py, sa + 0x6E, sb - 0x4F, 0x28, 0x1E, ret))
    if ret:
        if s8(cnt) > 0:
            if s8(sel) == cnt - 1:
                sel = 0x84                     # BUG binario
            elif s8(sel) + 4 >= cnt - 1:
                sel = u8(cnt - 1)
            else:
                sel = u8(sel + 5)
            sy = 0x3E
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    hit = 0xFF                                 # grid 5 celdas
    for i in range(5):
        ret = rets[ri]; ri += 1
        log.append(c_tok(px, py, sa - 0x6E + i * 0x2D, sb - 0x63,
                         0x28, 0x23, ret))
        if ret and hit == 0xFF:
            hit = i
    if hit > 4:                                # sin coda
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    if s8(cnt) <= 0:                           # ble @0x2de6c: sin coda
        return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log
    nsel = u8(int(s8(sel) / 5) * 5 + hit)
    if s8(nsel) < s8(cnt):
        sel = nsel
    sy = 0x3E
    return sel, sy, memo, idx, nidx, btn, popup, nfree, plays, log


def case_key(bkey, kc, L, sy, cnt, sel):
    global checks
    out = run("key", bkey, kc, L, sy, cnt, sel).strip().split("\n")
    f = out[0].split()
    gl = out[1][4:].split("|") if len(out) > 1 else [""]
    ws, wy, wi, wn, wb, wp, wf, wpl = mirror_key(bkey, kc, L, sy, cnt,
                                                 sel)
    pid, pflag = (wpl[-1] if wpl else (0, 0))
    want0 = ("sel=%d sy=%d memo=0 idx=%d nidx=%d btn=%d popup=%d "
             "free=%d play=%d,%d,%d" % (ws, wy, wi, wn, wb, wp, wf,
                                        len(wpl), pid, pflag))
    want = [want0, "log=" + "|".join(gl)]
    got = ["%s %s %s %s %s %s %s %s %s" % tuple(f[:9])]
    got[0] = " ".join(f)
    got = [got[0], out[1]] if len(out) > 1 else [got[0], "log="]
    assert got == want, (bkey, kc, L, sy, cnt, sel, got, want)
    checks += 1


def mirror_touch2(px, py, st14, rtp, sa, sb, scrw, L, sy, cnt, sel,
                  rets):
    """Espejo de itemSelectPopupTouch2 @0x2deb4 (contract_items §4 con
    las 4 correcciones u528; ver ingamemenu.h)."""
    plays = []
    popup = -1
    nidx = 0
    idx = 0
    btn = 0
    nfree = 0
    memo = 0
    memo2 = 0
    log = ["t"]
    if st14 == 1:                              # @0x2ded4-da
        memo2 = sy
    log.append("I-1")                          # setItemSelectIndex(-1)
    idx = -1
    nidx = 1
    log.append("p%d" % rtp)
    if rtp != 0:                               # @0x2dee4-ec
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    ri = 0

    ret = rets[ri]; ri += 1                    # fila 1 (0x14, S2+0xa)
    log.append(c_tok(px, py, 0x14, sb + 0xA, 0xF0, 0x1E, ret))
    if ret:
        if L > 3:
            sy = 0x3E if sy + 0x14 > 0x3E else sy + 0x14
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    ret = rets[ri]; ri += 1                    # fila 2 (0x14, S2+0x28)
    log.append(c_tok(px, py, 0x14, sb + 0x28, 0xF0, 0x1E, ret))
    if ret:
        if L > 3:
            floor = 0x7A - 0x14 * L
            sy = sy - 0x14 if floor < sy - 0x14 else floor
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    r2 = ret
    ret = rets[ri]; ri += 1                    # cerrar (y = ret fila 2)
    log.append(c_tok(px, py, scrw - 0x1E, r2, 0x1E, 0x1E, ret))
    if ret:
        popup = r2                             # quirk [sp+0xc]
        nfree = 1
        log.append("F")
        plays.append((0x1C, r2))
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    ret = rets[ri]; ri += 1                    # confirmar (0x5a, S2+0x5d)
    log.append(c_tok(px, py, 0x5A, sb + 0x5D, 0x64, 0x1E, ret))
    if ret:
        idx = s8(sel)
        nidx += 1
        log.append("I%d" % idx)
        btn = 0x11
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    r4 = ret
    ret = rets[ri]; ri += 1                    # pagina -5 (r4, 0x55)
    log.append(c_tok(px, py, r4, 0x55, 0x1E, 0x28, ret))
    if ret:
        if s8(cnt) > 0:
            if sel == 0:
                sel = u8(cnt - 1)              # rama que el contrato omite
            elif s8(sel) <= 4:
                sel = u8(r4)                   # quirk = ret confirmar
            else:
                sel = u8(sel - 5)
            sy = 0x3E
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    ret = rets[ri]; ri += 1                    # pagina +5 (0xe6, 0x55)
    log.append(c_tok(px, py, 0xE6, 0x55, 0x28, 0x28, ret))
    if ret:
        if s8(cnt) > 0:
            if s8(sel) == cnt - 1:
                sel = u8(L)                    # [sp+0x10] = L (u528)
            elif s8(sel) + 4 >= cnt - 1:
                sel = u8(cnt - 1)
            else:
                sel = u8(sel + 5)
            sy = 0x3E
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    hit = 0xFF                                 # grid 5 celdas
    for i in range(5):
        ret = rets[ri]; ri += 1
        log.append(c_tok(px, py, 0x19 + i * 0x2D, sb - 0x71,
                         0x28, 0x23, ret))
        if ret:                                # store incondicional
            hit = i                            # -> ultimo hit gana
    if hit > 4:                                # sin coda
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    if s8(cnt) <= 0:                           # sin coda
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    if s8(sel) <= 0:                           # gate extra @0x2e0a2
        return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
                plays, log)
    nsel = u8(int(s8(sel) / 5) * 5 + hit)
    if s8(nsel) < s8(cnt):
        sel = nsel
    sy = 0x3E
    return (sel, sy, memo, memo2, idx, nidx, btn, popup, nfree,
            plays, log)


def case_touch2(px, py, st14, rtp, sa, sb, scrw, L, sy, cnt, sel, rets):
    global checks
    out = run("touch2", px, py, st14, rtp, sa, sb, scrw, L, sy, cnt,
              sel, *rets).strip().split("\n")
    f = out[0].split()
    ws, wy, wm, wm2, wi, wn, wb, wp, wf, wpl, wlog = mirror_touch2(
        px, py, st14, rtp, sa, sb, scrw, L, sy, cnt, sel, rets)
    pid, pflag = (wpl[-1] if wpl else (0, 0))
    want0 = ("sel=%d sy=%d memo=%d memo2=%d idx=%d nidx=%d btn=%d "
             "popup=%d free=%d play=%d,%d,%d" %
             (ws, wy, wm, wm2, wi, wn, wb, wp, wf, len(wpl), pid,
              pflag))
    want = [want0, "log=" + "|".join(wlog)]
    got = [" ".join(f), out[1]]
    assert got == want, (px, py, st14, rtp, sa, sb, scrw, L, sy, cnt,
                         sel, rets, got, want)
    checks += 1


def case_touch(px, py, st14, rtp, sa, sb, scrw, L, sy, cnt, sel, rets):
    global checks
    out = run("touch", px, py, st14, rtp, sa, sb, scrw, L, sy, cnt,
              sel, *rets).strip().split("\n")
    f = out[0].split()
    ws, wy, wm, wi, wn, wb, wp, wf, wpl, wlog = mirror_touch(
        px, py, st14, rtp, sa, sb, scrw, L, sy, cnt, sel, rets)
    pid, pflag = (wpl[-1] if wpl else (0, 0))
    want0 = ("sel=%d sy=%d memo=%d idx=%d nidx=%d btn=%d popup=%d "
             "free=%d play=%d,%d,%d" % (ws, wy, wm, wi, wn, wb, wp, wf,
                                        len(wpl), pid, pflag))
    want = [want0, "log=" + "|".join(wlog)]
    got = [" ".join(f), out[1]]
    assert got == want, (px, py, st14, rtp, sa, sb, scrw, L, sy, cnt,
                         sel, rets, got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests",
                                      "itemselectpopup_golden.c"),
                         os.path.join(SRC, "ingamemenu.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    # ---- key
    for bkey in (0, 1):
        for kc in (-1, -2, -3, -4, -5, -0x10, 0x30, 0x32, 0x34, 0x35,
                   0x36, 0x38, 1, -6, -0x0f, -0x11, 0x2f, 0x33, 0x37):
            case_key(bkey, kc, 10, 20, 5, 2)
    # scrolls con L <= 3 y bordes del rango
    for L in (0, 3, 4, 10):
        for sy in (0, 0x2a, 0x3e, 0x50):
            case_key(1, -1, L, sy, 5, 2)
            case_key(1, -2, L, sy, 5, 2)
    for L in (4, 5, 9, 0x64):
        case_key(1, -2, L, 0x3e, 5, 2)
    # cursor -3/-4 con cnt y sel variados
    for cnt in (0, 1, 5, 0x80, 0xFF):
        for sel in (0, 1, 4, 5, 0x80, 0xFF):
            case_key(1, -3, 10, 20, cnt, sel)
            case_key(1, -4, 10, 20, cnt, sel)

    # ---- touch
    # gates
    for st14 in (0, 1):
        for rtp in (0, 1):
            case_touch(320, 200, st14, rtp, 480, 320, 480, 10, 20, 5,
                       2, [0] * 12)
    # cada rect con hit
    for i in range(12):
        rets = [0] * 12
        rets[i] = 1
        case_touch(320, 200, 1, 0, 480, 320, 480, 10, 20, 5, 2, rets)
    # scrolls con L <= 3
    rets = [1] + [0] * 11
    case_touch(320, 200, 0, 0, 480, 320, 480, 3, 20, 5, 2, rets)
    rets = [0, 1] + [0] * 10
    case_touch(320, 200, 0, 0, 480, 320, 480, 3, 20, 5, 2, rets)
    # cerrar: flag/popup dependen del ret de fila 2 (quirk = 0)
    rets = [0, 0, 1] + [0] * 9
    case_touch(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 2, rets)
    # pagina -5: sel 0 / <=4 / >4, cnt 0
    for cnt in (0, 1, 5, 12, 0xFF):
        for sel in (0, 1, 4, 5, 9, 10, 0xFF):
            rets = [0] * 5 + [1] + [0] * 6
            case_touch(320, 200, 0, 0, 480, 320, 480, 10, 20, cnt,
                       sel, rets)
    # pagina +5: BUG 0x84 en el ultimo record
    for cnt in (0, 1, 5, 12):
        for sel in (0, 3, 4, 7, 11, 12, 0xFF):
            rets = [0] * 6 + [1] + [0] * 5
            case_touch(320, 200, 0, 0, 480, 320, 480, 10, 20, cnt,
                       sel, rets)
    # grid: hit en cada celda, con/sin espacio de cnt
    for i in range(5):
        rets = [0] * 7 + [0] * 5
        rets[7 + i] = 1
        case_touch(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 2, rets)
        rets = [0] * 7 + [0] * 5
        rets[7 + i] = 1
        case_touch(320, 200, 0, 0, 480, 320, 480, 10, 20, 0, 2, rets)
    # sin hit en ningun rect -> out sin coda
    case_touch(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 2, [0] * 12)

    # aleatorio
    rng = random.Random(526)
    for _ in range(400):
        bkey = rng.choice([0, 1, 0xFF])
        kc = rng.choice([-1, -2, -3, -4, -5, -0x10, 0x30, 0x32, 0x34,
                         0x35, 0x36, 0x38,
                         rng.randint(-300, 300)])
        L = rng.choice([0, 3, 4, 10, 0x64])
        sy = rng.choice([0, 0x14, 0x2a, 0x3e, 0x50, 0x7a])
        cnt = rng.choice([0, 1, 5, 12, 0x80, 0xFF])
        sel = rng.choice([0, 1, 4, 5, 9, 0x80, 0xFF])
        case_key(bkey, kc, L, sy, cnt, sel)
    for _ in range(400):
        st14 = rng.choice([0, 1])
        rtp = rng.choice([0, 0, 0, 1])
        cnt = rng.choice([0, 1, 5, 12, 0xFF])
        sel = rng.choice([0, 1, 4, 5, 9, 11, 0x80, 0xFF])
        rets = [rng.choice([0, 0, 0, 1]) for _ in range(12)]
        case_touch(rng.choice([0, 320, 500, -5]),
                   rng.choice([0, 200, 330, -5]), st14, rtp, 480, 320,
                   480, 10, rng.choice([0, 0x14, 0x3e]), cnt, sel, rets)

    # ---- touch2 (u528, itemSelectPopupTouch2 @0x2deb4)
    # gates st14/rtp
    for st14 in (0, 1):
        for rtp in (0, 1):
            case_touch2(320, 200, st14, rtp, 480, 320, 480, 10, 20, 5,
                        2, [0] * 12)
    # cada rect con hit
    for i in range(12):
        rets = [0] * 12
        rets[i] = 1
        case_touch2(320, 200, 1, 0, 480, 320, 480, 10, 20, 5, 2, rets)
    # scrolls con L <= 3
    rets = [1] + [0] * 11
    case_touch2(320, 200, 0, 0, 480, 320, 480, 3, 20, 5, 2, rets)
    rets = [0, 1] + [0] * 10
    case_touch2(320, 200, 0, 0, 480, 320, 480, 3, 20, 5, 2, rets)
    # cerrar: flag/popup dependen del ret de fila 2 (quirk = 0)
    rets = [0, 0, 1] + [0] * 9
    case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 2, rets)
    # pagina -5: sel 0 / <=4 / >4, cnt 0
    for cnt in (0, 1, 5, 12, 0xFF):
        for sel in (0, 1, 4, 5, 9, 10, 0xFF):
            rets = [0] * 5 + [1] + [0] * 6
            case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, cnt,
                        sel, rets)
    # pagina +5: wrap escribe (u8)L
    for cnt in (0, 1, 5, 12):
        for sel in (0, 3, 4, 7, 11, 12, 0xFF):
            rets = [0] * 6 + [1] + [0] * 5
            case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, cnt,
                        sel, rets)
    for L in (0, 0x14, 0x64, 0x1F4):
        rets = [0] * 6 + [1] + [0] * 5
        case_touch2(320, 200, 0, 0, 480, 320, 480, L, 20, 5, 4, rets)
    # grid: hit en cada celda, con/sin espacio de cnt, gate sel <= 0
    for i in range(5):
        rets = [0] * 7 + [0] * 5
        rets[7 + i] = 1
        case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 2, rets)
        rets = [0] * 7 + [0] * 5
        rets[7 + i] = 1
        case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 0, 2, rets)
        rets = [0] * 7 + [0] * 5
        rets[7 + i] = 1
        case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 0, rets)
        rets = [0] * 7 + [0] * 5
        rets[7 + i] = 1
        case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 0xFF,
                    rets)
    # grid con DOS hits -> gana el ULTIMO (store incondicional)
    rets = [0] * 7 + [0] * 5
    rets[7] = 1
    rets[9] = 1
    case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 2, rets)
    rets = [0] * 7 + [0] * 5
    rets[8] = 1
    rets[11] = 1
    case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 7, rets)
    # sin hit en ningun rect -> out sin coda
    case_touch2(320, 200, 0, 0, 480, 320, 480, 10, 20, 5, 2, [0] * 12)

    # aleatorio touch2
    rng = random.Random(528)
    for _ in range(400):
        st14 = rng.choice([0, 1])
        rtp = rng.choice([0, 0, 0, 1])
        cnt = rng.choice([0, 1, 5, 12, 0xFF])
        sel = rng.choice([0, 1, 4, 5, 9, 11, 0x80, 0xFF])
        L = rng.choice([0, 3, 4, 10, 0x64])
        rets = [rng.choice([0, 0, 0, 1]) for _ in range(12)]
        case_touch2(rng.choice([0, 320, 500, -5]),
                    rng.choice([0, 200, 330, -5]), st14, rtp, 480, 320,
                    480, L, rng.choice([0, 0x14, 0x3e]), cnt, sel, rets)

    print("itemselectpopup_test: %d checks OK" % checks)


if __name__ == "__main__":
    raise SystemExit(main())
