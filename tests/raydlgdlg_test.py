#!/usr/bin/env python3
"""Golden de drawDialog @0x4ac54 (u-BM5.71). Espejo insn a insn del asm
(c05_fase2_retrazado.md §41 u317 + trazado fresco; 2 erratas de §41
corregidas: 1er arg de drawCharString = DPTR[idx], caja (CX, SCRHEIGHT,
SCRWIDTH, 0x64)). Todas las GRP/GL/texto como dobles que graban; la caja
0x618ac va REAL via raydlg_draw_game_ui_dialogue_box (replicada aquí
desde port/src/raydlg.c, u-BM5.68). Compila tests/raydlgdlg_golden.c +
raydlg.c + grp.c + raster.c.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/raydlgdlg_golden_bin"

checks = 0
IDX = [3]
BOXED = [0]


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def box_align(x, y, w, h, align):
    """grp_set_align @0x7ccaa (port/src/grp.c, verificado u274)."""
    if align - 1 >= 8:
        return x, y
    if align == 1:
        x -= w >> 1
    elif align == 2:
        x -= w
    elif align == 3:
        y -= h >> 1
    elif align in (4, 5):
        x -= w >> 1
        y -= h >> 1
    elif align == 6:
        y -= h
    elif align == 7:
        x -= w >> 1
        y -= h
    elif align == 8:
        x -= w
        y -= h
    return x, y


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def draw_box(st_box, x, y, w, h, a5, a6, a7, aux2, inner):
    """raydlg_draw_game_ui_dialogue_box (u-BM5.68, 1:1 verificado)."""
    x, y = box_align(x, y, w, h, a5)
    st_box[8] &= 0xFFFFFF00          # byte +0x20 = 0 @0x618d2
    st_box[9] = 0xFF                 # +0x24 @0x618d6
    if a6 == 0xE:
        st_box[2] = 0x14
        st_box[3] = 0x30
        st_box[0] = 0
        st_box[1] = 0
        st_box[4] = 7
        st_box[5] = 0x18
        st_box[6] = 6
        st_box[10] = 0x2D2E59
        st_box[7] = 0x10
        st_box[9] = 0xCC
    if a7 == 1:
        off = cdiv(0x1E * w, 0x64) + 0x2A
        mode = 0x17
    elif a7 == 2:
        off = cdiv(0x46 * w, 0x64) - 0x2A
        mode = 0x17
    else:
        off = 0
        mode = 0
    if inner:
        return (x, y, w, h, aux2, x + off - (mode >> 1), mode), st_box
    return (0, 0, 0, 0, 0, 0, 0), st_box


def mirror(p, nullhook, innerhook):
    (counter, black, spot, idx, head0, hero, img, hnum, gray, tw, th,
     dw, cx, cy, W, H, sx, sy) = p
    IDX[0] = idx
    BOXED[0] = 0
    heads = [head0] * 16
    dptr = [2 * i for i in range(16)]
    tline = 63                        # centinela del driver
    mono = 0
    ops = []
    st_box = [0xAA0 + i for i in range(16)]
    bb = 0x2EBB
    hk = not nullhook
    SENTINEL = 0x7E

    def set_color(c):
        if hk:
            ops.append(("C", c, 0, 0, 0, 0, 0))

    def fill_box(*a):
        if hk:
            ops.append(("F",) + a)

    def char_string(s, x_, y_, w_, f):
        if hk:
            ops.append(("M", s, x_, y_, w_, f, 0))
            return (0x30 + s) & 0xFF
        return 0

    def font(t):
        if hk:
            ops.append(("T", t, 0, 0, 0, 0, 0))

    def text_image(s, x_, y_, w_, f):
        if hk:
            ops.append(("X", s, x_, y_, w_, f, 0))

    def bufop(v):
        if hk:
            ops.append(("B", v, 0, 0, 0, 0, 0))

    def buffer_effect(*a):
        if hk:
            ops.append(("E",) + a)

    def draw_image(*a):
        if hk:
            ops.append(("I",) + a)

    def draw_image_ex(*a):
        if hk:
            ops.append(("D",) + a)

    def prop(h, pi):
        if hk:
            ops.append(("P", h, pi, 0, 0, 0, 0))
            return tw if pi == 0 else th
        return 0

    def draw_string(s, x_, y_, f):
        if hk:
            ops.append(("S", s, x_, y_, f, 0, 0))

    if counter > 0:                                    # guard @0x4ac62
        BOXED[0] = 0
        return finish(heads, tline, mono, ops, st_box, (0,) * 7, 0,
                      innerhook)

    if black != 0:                                     # rama A @0x4ac90
        set_color(0)
        fill_box(0, 0, W, H, 0, 0)
        set_color(0xFFFFFF)
    elif spot != 0:                                    # rama B @0x4acaa
        set_color(0xFFFFFF)
    else:                                              # rama C @0x4ad6c
        v = heads[idx] & 0xFFFF
        if v > 0x121:                                  # bls @0x4ad76-8
            draw_image(0x77, W - 0x3C, 2, 0, 0)        # cola @0x4af12
            return finish(heads, tline, mono, ops, st_box, (0,) * 7, 0,
                          innerhook)
        sv = v - 0x10000 if v >= 0x8000 else v
        if sv <= 0xE:                                  # remap @0x4ad84
            b = hero
            sb = s8(b)
            if b == 1:
                remap = 5
            elif sb == 2:
                remap = 0xA
            elif sb == 0:
                remap = 0
            else:
                remap = None
            if remap is not None:
                heads[idx] = remap                     # strh @0x4ada4
        head = heads[idx]                              # ldrsh @0x4adac
        x = 0
        if head > 0xB:                                 # @0x4adb0
            x = W
            if img != 0:
                x -= prop(img, 0)                      # bl 0x6bff2
        if hnum <= 0x7F:                               # @0x4adce
            if img != 0:
                hh = prop(img, 1)                      # bl 0x6bff2
                if x != 0:
                    hh += 0x64
                y_ = H - hh
                mode = s8(gray)
                if mode == 3:
                    draw_image_ex(img, x, y_, 0, 3, 0)  # bl 0x69736
                else:
                    draw_image(img, x, y_, 0, 0)        # bl 0x6964a
        BOXED[0] = 1
        iargs, st_box = draw_box(st_box, cx, H, W, 0x64, 7, 0xE, 1,
                                 0, innerhook)          # bl 0x618ac
        tw_ = prop(0x66, 0)                             # baseimg[0x68/4]
        th_ = prop(0x66, 1)
        if x != 0:
            x = W - tw_
        y_ = H - 0x64 - th_
        draw_image(0x66, x, y_, 0, 1)                   # bl 0x6964a
        set_color(0xF9C408)
        x = x + (tw_ >> 1)
        y_ = y_ + (th_ >> 1)
        font(2)
        draw_string(0x39 * head, x, y_, 4)              # bl 0x6c414
        tline = dptr[idx]                               # str @0x4aedc
        set_color(0xEFDCB0)
        text_image(tline, sx, sy - 6, dw, 0x2D)         # bl 0x622cc
        font(1)
        draw_image(0x77, W - 0x3C, 2, 0, 0)             # cola @0x4af12
        return finish(heads, tline, mono, ops, st_box, iargs, 1,
                      innerhook)

    # Compartido A/B @0x4acb0
    tline = dptr[idx]                                   # str @0x4acc2
    head = heads[idx]                                   # ldrsh @0x4acc4
    if head == 0x6A:                                    # monologo @0x4acca
        mono = char_string(tline, cx - (dw >> 1), cy - 0x32, dw, 0x14)
        draw_image(0x77, W - 0x3C, 2, 0, 0)             # cola @0x4ad66
        return finish(heads, tline, mono, ops, st_box, (0,) * 7, 0,
                      innerhook)
    if head in (0x6B, 0x6E):                            # @0x4acf2
        font(3)
        text_image(tline, cx - 0x6E, cy - 0x19, 0xDC, 0x1E)
        font(1)
        a = s8(hnum)
        if a > 0x23:
            a -= 0x23
        elif a <= 4:
            a = 5 - a
        else:
            draw_image(0x77, W - 0x3C, 2, 0, 0)         # cola @0x4ad66
            return finish(heads, tline, mono, ops, st_box, (0,) * 7, 0,
                          innerhook)
        bufop(a)                                        # bl 0x692b0
        buffer_effect(0, cy - 0xA, W, 0x28, 5, bb)      # bl 0x69968
    draw_image(0x77, W - 0x3C, 2, 0, 0)                 # cola @0x4ad66
    return finish(heads, tline, mono, ops, st_box, (0,) * 7, 0,
                  innerhook)


def finish(heads, tline, mono, ops, st_box, iargs, inner_called,
           innerhook):
    if not innerhook:
        iargs = (0,) * 7
    out = "calls=%d" % len(ops)
    for o in ops:
        args6 = list(o[1:]) + [0] * (6 - len(o[1:]))
        out += "|%s:%s" % (o[0], ",".join(str(v) for v in args6))
    out += "|head=%d|tline=%d|mono=%d|inner=%d" % (
        ((heads[IDX[0]] + 0x8000) & 0xFFFF) - 0x8000, tline, mono,
        BOXED[0] if innerhook else 0)
    for i in range(7):
        out += "|i%d=%d" % (i, iargs[i])
    out += "|box="
    out += ",".join("%x" % (v & 0xFFFFFFFF) for v in st_box)
    return out


def run(p, nullhook=0, innerhook=1):
    args = [BIN] + [str(v) for v in p] + [str(nullhook), str(innerhook)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def chk(name, got, want):
    global checks
    checks += 1
    assert got == want, "%s:\n  got  %s\n  want %s" % (name, got, want)



cc = subprocess.run(
    ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
     os.path.join(TESTS, "raydlgdlg_golden.c"),
     os.path.join(SRC, "raydlg.c"), os.path.join(SRC, "grp.c"),
     os.path.join(SRC, "raster.c"), "-lm", "-o", BIN],
    capture_output=True, text=True)
assert cc.returncode == 0, cc.stderr
assert cc.stderr == "", cc.stderr

BASE = (0, 0, 0, 3, 7, 1, 5, 0x40, 0, 20, 12, 0x64, 240, 160, 480, 320,
        40, 200)

# guard del contador (0x4ac62): > 0 -> return sin nada
for cnt in (0, 1, 5, -3):
    want = mirror((cnt,) + BASE[1:], 0, 1)
    chk("guard cnt=%d" % cnt, run((cnt,) + BASE[1:]), want)

# rama A: fundido a negro + compartido (black manda sobre spot)
for spot in (0, 1):
    p = (0, 1, spot) + BASE[3:]
    chk("ramaA spot=%d" % spot, run(p), mirror(p, 0, 1))

# rama B: spot sin fill
p = (0, 0, 1) + BASE[3:]
chk("ramaB", run(p), mirror(p, 0, 1))

# compartido: monologo 0x6a
for dw in (0x64, 1, -8):
    p = (0, 1, 0, 3, 0x6A, 1, 5, 0x40, 0, 20, 12, dw, 240, 160, 480,
         320, 40, 200)
    chk("monologo dw=%d" % dw, run(p), mirror(p, 0, 1))

# compartido: 0x6b/0x6e con black-counter: a>0x23, a<=4, 5..0x23, s8
# negativo (quirk: 0x80 -> a = 5 - (-128) = 133)
for head in (0x6B, 0x6E):
    for hnum in (0x30, 4, 0, 5, 0x23, 0x24, 0x80, 0xFF):
        p = (0, 1, 0, 3, head, 1, 5, hnum, 0, 20, 12, 0x64, 240, 160,
             480, 320, 40, 200)
        chk("c%d hnum=%#x" % (head, hnum), run(p), mirror(p, 0, 1))

# head 5..0x23 con font byte en medio -> sin bufop, cola directa
p = (0, 1, 0, 3, 0x6B, 1, 5, 0x10, 0, 20, 12, 0x64, 240, 160, 480, 320,
     40, 200)
chk("sin-efecto", run(p), mirror(p, 0, 1))

# rama C: remap por hero_id (raw==1 -> 5; s8==2 -> 0xa; s8==0 -> 0;
# otro sin escritura)
for head0 in (0, 1, 2, 3, 0xE, 0xF, 0xB, 0xC, 7, 0x121, 0x122, 0xFFFF):
    for hero in (0, 1, 2, 3, 0x80, 0xFF):
        p = (0, 0, 0, 3, head0, hero, 5, 0x40, 0, 20, 12, 0x64, 240,
             160, 480, 320, 40, 200)
        chk("C head=%#x hero=%#x" % (head0, hero), run(p),
            mirror(p, 0, 1))

# rama C: modo 3 -> DrawImageEX; img_number > 0x7f -> sin cabeza;
# img handle 0 -> sin cabeza ni props de retrato
for gray in (0, 3, 0xFF, 2):
    p = (0, 0, 0, 3, 7, 0, 5, 0x40, gray, 20, 12, 0x64, 240, 160, 480,
         320, 40, 200)
    chk("C gray=%#x" % gray, run(p), mirror(p, 0, 1))
for hnum in (0x7F, 0x80):
    p = (0, 0, 0, 3, 7, 0, 5, hnum, 0, 20, 12, 0x64, 240, 160, 480,
         320, 40, 200)
    chk("C hnum=%#x" % hnum, run(p), mirror(p, 0, 1))
for img in (0, 5):
    p = (0, 0, 0, 3, 7, 0, img, 0x40, 0, 20, 12, 0x64, 240, 160, 480,
         320, 40, 200)
    chk("C img=%d" % img, run(p), mirror(p, 0, 1))

# head > 0xb: x = SCRWIDTH - tw (quirk x==0: retrato en x=0 y cx = tw/2)
for head0 in (7, 0xC):
    p = (0, 0, 0, 3, head0, 0, 5, 0x40, 0, 20, 12, 0x64, 240, 160, 480,
         320, 40, 200)
    chk("C x head=%#x" % head0, run(p), mirror(p, 0, 1))

# hooks NULL: sin llamadas, solo estado (guard/ramas/gates iguales)
for p in ((0,) + BASE[1:], (0, 1, 0) + BASE[3:], (0, 0, 1) + BASE[3:],
          (0, 0, 0, 3, 7, 1, 5, 0x40, 0, 20, 12, 0x64, 240, 160, 480,
           320, 40, 200)):
    chk("nullhook %s" % (p,), run(p, nullhook=1), mirror(p, 1, 1))

# inner NULL: la caja escribe st_box igualmente, sin inner_args
p = (0, 0, 0) + BASE[3:]
chk("inner-null", run(p, innerhook=0), mirror(p, 0, 0))

# determinismo: 2 corridas identicas
p = (0, 0, 0, 3, 7, 1, 5, 0x40, 3, 20, 12, 0x64, 240, 160, 480, 320,
     40, 200)
chk("determinismo", run(p), run(p))

# sanidad de contenido: secuencia exacta de la rama C tipica
p = (0, 0, 0, 3, 7, 1, 5, 0x40, 0, 20, 12, 0x64, 240, 160, 480, 320,
     40, 200)
want = ("calls=12|P:5,1,0,0,0,0|I:5,0,308,0,0,0|P:102,0,0,0,0,0|"
        "P:102,1,0,0,0,0|I:102,0,208,0,1,0|C:16368648,0,0,0,0,0|"
        "T:2,0,0,0,0,0|S:285,10,214,4,0,0|C:15719600,0,0,0,0,0|"
        "X:6,40,194,100,45,0|T:1,0,0,0,0,0|I:119,420,2,0,0,0|"
        "head=5|tline=6|mono=0|inner=1|"
        "i0=0|i1=220|i2=480|i3=100|i4=0|i5=175|i6=23|"
        "box=0,0,14,30,7,18,6,10,a00,cc,2d2e59,aab,aac,aad,aae,aaf")
chk("sanidad rama C", run(p), want)

# sanidad monologo: args exactos de drawCharString (errata §41:
# 1er arg = DPTR[idx])
p = (0, 1, 0, 3, 0x6A, 1, 5, 0x40, 0, 20, 12, 0x64, 240, 160, 480, 320,
     40, 200)
out = run(p)
mop = [p_ for p_ in out.split("|") if p_.startswith("M:")][0]
chk("monologo arg0", mop, "M:6,190,110,100,20,0")
chk("monologo mono", "|mono=54" in out, True)


asan = subprocess.run(
    ["cc", "-O1", "-g", "-std=c99", "-fsanitize=address,undefined",
     "-I", SRC, os.path.join(TESTS, "raydlgdlg_golden.c"),
     os.path.join(SRC, "raydlg.c"), os.path.join(SRC, "grp.c"),
     os.path.join(SRC, "raster.c"), "-lm", "-o", BIN + "_asan"],
    capture_output=True, text=True)
assert asan.returncode == 0, asan.stderr
for p in (BASE, (0, 1, 0) + BASE[3:],
          (0, 0, 0, 3, 0x6A, 1, 5, 0x40, 0, 20, 12, 0x64, 240, 160, 480,
           320, 40, 200),
          (0, 0, 0, 3, 0x6B, 1, 5, 0x80, 0, 20, 12, 0x64, 240, 160, 480,
           320, 40, 200),
          (0, 0, 0, 3, 0xFFFF, 0x80, 0, 0xFF, 3, 20, 12, -8, 240, 160,
           480, 320, 40, 200)):
    r = subprocess.run([BIN + "_asan"] + [str(v) for v in p] +
                       ["0", "1"], capture_output=True, text=True)
    assert r.returncode == 0, (p, r.stderr)
    assert "ERROR" not in r.stderr, r.stderr
    checks += 1

print("raydlgdlg: %d checks OK" % checks)
