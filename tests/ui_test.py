#!/usr/bin/env python3
"""Golden de la integracion de UI (a48d2593): strtable, placas de NPC
(drawNPCName @0x57eb0), minimapa (createDetailMiniMap @0x494e0 /
drawDetailMiniMap @0x4d30c / drawMiniMap @0x51098) y drawWarStat @0x5bfd4.

Casos (referencia Python independiente + condiciones literales del asm):
  strtable: getLocalizedString @0x2cc74 sobre el arsc (0=NEW GAME,
            517=Shining Dawn Village; clave ausente -> MISS).
  npcname:  u[0xa6]==2 && CHAR_DATA[charIdx*0x1a+0x12]==1,
            dist^2 < 0x1901 al lider; focused = tile lateral del NPC ocupa
            al lider Y tile frontal del lider ocupa al NPC.
  minimap:  tex = w*2 x h*2; HUD = marco + clip 45x45 + marcador;
            overlay = nombre del mapa (MAP_NAME @0xbad9f, KEY_STR) y
            prompt KEY_STR_192.
  warstat:  caja del lider (480-0x87, 0x34, 0x87, 0x19) con fill 0x25252f,
            barra compacta de HP (hp*0x59/hpmax, rojo 0xf32f06), retrato
            playing_64 blitado a alpha 200 en (2,2), barras right-aligned
            desde playing_65 y texto por UiTextList.
"""
import os
import struct
import subprocess
import sys
import zlib

from PIL import Image

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")
ROOT = os.path.join(os.path.dirname(__file__), "..", "extracted", "assets", "res")

fails = 0


def check(name, ok, detail=""):
    global fails
    if ok:
        print(f"OK   {name}")
    else:
        fails += 1
        print(f"FAIL {name} {detail}")


def run_cli(*args):
    r = subprocess.run([BIN, ROOT, *map(str, args)],
                       capture_output=True, text=True)
    return r.stdout


def rows_of(out):
    """ROW y x0 x1 [rrggbb] -> {(y,x) pintado}."""
    painted = set()
    for line in out.splitlines():
        if line.startswith("ROW "):
            f = line.split()
            painted.update((int(f[1]), x) for x in range(int(f[2]), int(f[3]) + 1))
    return painted


def runs_of(out):
    """ROW y x0 x1 rrggbb -> [(y, x0, x1, color)]."""
    runs = []
    for line in out.splitlines():
        if line.startswith("ROW "):
            f = line.split()
            runs.append((int(f[1]), int(f[2]), int(f[3]),
                         f[4] if len(f) > 4 else ""))
    return runs


def text_of(out):
    out_lines = []
    for line in out.splitlines():
        if line.startswith("TEXT "):
            out_lines.append(line)
    return out_lines


# ---------------------------------------------------------------- strtable
def test_strtable():
    out = run_cli("strtable", 0)
    check("strtable 0 = NEW GAME", out.strip() == 'STR 0 NEW GAME', out)
    out = run_cli("strtable", 517)
    check("strtable 517 = Shining Dawn Village",
          out.strip() == "STR 517 Shining Dawn Village", out)
    out = run_cli("strtable", 99999)
    check("strtable 99999 = MISS", out.strip() == "MISS 99999", out)


# ---------------------------------------------------------------- npcname
def test_npcname():
    # NPC 0 de mapData_0: charIdx 31 en (279, 315). Lider en la tile
    # (14,17) mirando a la derecha (dir 6) -> focused.
    out = run_cli("npcname", 0, 14, 17, 6)
    plates = {}
    for line in out.splitlines():
        if line.startswith("PLATE "):
            p = line.split(" ", 6)   # PLATE idx show focused cx y tw name...
            if len(p) < 7:
                continue
            tw_name = p[6].split(" ", 1)
            name = tw_name[1] if len(tw_name) > 1 else ""
            plates[int(p[1])] = (int(p[2]), int(p[3]), int(p[4]), int(p[5]),
                                 int(tw_name[0]), name)
    show = [k for k, v in plates.items() if v[0] == 1]
    check("npcname: solo el NPC cercano pasa el filtro", show == [0],
          f"show={show}")
    if 0 in plates:
        s, focused, cx, y, tw, name = plates[0]
        check("npcname: nombre resuelto (CHAR_NAME 31 -> KEY_STR)",
              name == "Weapon Merchant Ralph", name)
        # el lider CLI esta en la tile (14,17) = (252, 306):
        # dx=27, dy=9 -> dist^2 = 810 < 0x1901 ✓
        check("npcname: placa centrada en el NPC", (cx, y) == (279, 315),
              f"cx={cx} y={y}")
        check("npcname: focused con tile frontal", focused == 1,
              f"focused={focused}")
        check("npcname: ancho = 6 px/char * len", tw == 6 * len(name),
              f"tw={tw} name={name}")
    # lejos: nada
    out = run_cli("npcname", 0, 2, 2, 0)
    visible = [l for l in out.splitlines()
               if l.startswith("PLATE ") and l.split(" ")[2] == "1"]
    check("npcname: sin NPCs en rango -> nada", visible == [], str(visible))


def any_plate_visible(out):
    return [l for l in out.splitlines()
            if l.startswith("PLATE ") and l.split(" ")[2] == "1"] or ["PLATE "]


# ---------------------------------------------------------------- minimap
def test_minimap():
    out = run_cli("minimap", 0, 10, 10, 0)
    tex = None
    for line in out.splitlines():
        if line.startswith("TEX "):
            _, tw, th = line.split()
            tex = (int(tw), int(th))
    check("minimap: tex = w*2 x h*2 (mapData_0 50x50 -> 100x100)",
          tex == (100, 100), str(tex))
    painted = rows_of(out)
    # marco del HUD: drawGameUIBox(x-3, y-3, show+6, show+6) en x=480-0x30
    # (=432), y=3, con clip 45x45 (mapa 100x100 > 45): box 429..479.
    row0 = sorted(x for (y, x) in painted if y == 0)
    check("minimap HUD: marco x-3..", row0 and row0[0] == 429
          and row0[-1] == 479, f"{row0[:1]}..{row0[-1:]}")
    # overlay: grupo 1000, nombre + prompt
    out = run_cli("minimap", 0, 10, 10, 1)
    texts = text_of(out)
    check("minimap overlay: nombre del mapa (MAP_NAME 0)",
          any("Shining Dawn Village" in l for l in texts), str(texts[:3]))
    check("minimap overlay: prompt KEY_STR_192",
          any("Switch to Detail Map" in l for l in texts), str(texts[:3]))
    painted = rows_of(out)
    # caja del mapa actual: 0x1a x 0x1a centrada en (240, 160)
    check("minimap overlay: caja del mapa actual dibujada",
          (160 - 13, 227) in painted, "")


# ---------------------------------------------------------------- warstat
def test_warstat():
    out = run_cli("warstat", 100, 200, 30, 50, 10, 20, 12, 0, 5, 0)
    texts = text_of(out)
    painted = rows_of(out)
    runs = runs_of(out)

    # nombre: CHAR_NAME[0*0x39 + 8] resuelto por strtable
    check("warstat: nombre del lider en la caja",
          any(l.split(" ", 5)[-1] and float(l.split(" ")[1]) == 412
              for l in texts if "Allen" in l), str(texts[:2]))
    check("warstat: Lv 12 en la caja y en el HUD principal",
          sum(1 for l in texts if "Lv 12" in l) == 2, str(texts))

    sw = 480
    bx, by = sw - 0x87, 0x34
    # caja: fila superior y borde completo (fill alpha 0x96 tambien pinta)
    row0 = sorted(x for (y, x) in painted if y == by)
    check("warstat: caja del lider fila superior", row0 and
          row0[0] == bx and row0[-1] == sw - 1, f"{row0[:1]}..{row0[-1:]}")

    # recompute pixel-exacto de la cobertura completa del canvas (el texto
    # va por UiTextList, no al canvas):
    #   caja lider: borde 0x71717f + interior fill (bx+1,by+1,0x85,0x17)
    #   cara playing_15 alpha 255 en (sw-0x83, 0x46)
    #   barra compacta: negro (sw-0x5f,0x45,0x5a,3) + rojo hp*0x59/hpmax
    #   retrato playing_64 alpha 200 en (2,2) + caja Lv (2,0x1e,0x32,0xe)
    #   barras playing_65 right-aligned: HP (0x83,srcy 0), MP (0x7b,6),
    #   3a (0x7b,0xb); buffs y flash no aplican (tick=5, hp=50%)
    W, H = 480, 320
    want = set()

    def rect(x0, y0, x1, y1):
        for y in range(max(0, y0), min(H, y1) + 1):
            for x in range(max(0, x0), min(W, x1) + 1):
                want.add((y, x))

    rect(bx, by, sw - 1, by)
    rect(bx, by + 0x18, sw - 1, by + 0x18)
    rect(bx, by, bx, by + 0x18)
    rect(sw - 1, by, sw - 1, by + 0x18)
    rect(bx + 1, by + 1, bx + 0x85, by + 0x17)

    def blit(name, dx, dy, sx0=0, sy0=0, w=None, h=None):
        img = Image.open(os.path.join(ROOT, "img/playing", name)).convert("RGBA")
        iw, ih = img.size
        w = iw - sx0 if w is None else w
        h = ih - sy0 if h is None else h
        p = img.load()
        for j in range(h):
            if sy0 + j >= ih:
                break
            for i in range(w):
                if sx0 + i >= iw:
                    break
                if p[sx0 + i, sy0 + j][3] > 0:
                    want.add((dy + j, dx + i))

    blit("playing_15.png", sw - 0x83, 0x46)
    rect(sw - 0x5f, 0x45, sw - 0x5f + 0x5a - 1, 0x47)
    exp = 100 * 0x59 // 200
    rect(sw - 0x5e, 0x46, sw - 0x5e + exp - 1, 0x46)
    blit("playing_64.png", 2, 2)
    rect(2, 0x1e, 2 + 0x32 - 1, 0x1e + 0xe - 1)
    for fill_w, bar_w, hh, sy, dy in (
            (100 * 0x83 // 200 + 2, 0x83, 6, 0, 5),
            (30 * 0x7b // 50 + 2, 0x7b, 5, 6, 0xe),
            (10 * 0x7b // 20 + 2, 0x7b, 5, 0xb, 0x16)):
        blit("playing_65.png", 0x1f, dy, bar_w - fill_w, sy, fill_w, hh)

    miss = sorted(want - painted)[:4]
    extra = sorted(painted - want)[:4]
    check("warstat: HUD pixel-exacto (caja+cara+retrato+barras+cajaLv)",
          painted == want, f"missing={miss} extra={extra}")

    # barra compacta: solapada por el interior de la caja -> sonda de color
    reds = [r for r in runs if r[0] == 0x46 and r[3] == "f32f06"]
    check("warstat: barra compacta HP (rojo f32f06 en sw-0x5e..)",
          any(r[1] == sw - 0x5e and r[2] == sw - 0x5e + exp - 1 for r in reds),
          str(reds))
    check("warstat: base negra de la barra compacta",
          any(r[1] == sw - 0x5f and r[2] == sw - 0x5f + 0x5a - 1
              and r[3] == "000000" for r in runs if r[0] == 0x45), "")


def main():
    test_strtable()
    test_npcname()
    test_minimap()
    test_warstat()
    if fails:
        print(f"\n{fails} fallos")
        return 1
    print("\ntodos los casos coinciden con el asm")
    return 0


if __name__ == "__main__":
    sys.exit(main())
