#!/usr/bin/env python3
"""u447 / contract_jni §25: desglose fino de los 132 callers de play —
funciones nombradas.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so e
ia-read/SUBSISTEMAS.md:

- census bl de play 0x58A20 en .text 0x1000-0x77A9C = 132 sitios
  (reverificación de §20).
- Cada sitio cae dentro de la función nombrada más cercana de
  SUBSISTEMAS.md (1492 funciones, columna ELF) con ventana ≤ 0x1800:
  cobertura 132/132, 0 sin nombre, 108 funciones distintas.
- Concentraciones exactas: gameMenuPaint ×5 (0x4235A/0x423CA/0x42402/
  0x4243A/0x4293C), runResult ×4, virtualPadTouch ×4,
  virtualPad4iPadTouch ×4, fieldKeyPressed ×3, drawUnitEffect ×3;
  play2 (0x58C10, variante de audio) también llama a play.
- Totales por subsistema: INPUT 18, RED/CASH 13, COMBATE 11, FORJA 11,
  MENU IN-GAME 10, MAPA 10, TIENDA 9, LOOP 8, ITEMS 8, UNIDADES 6,
  INVENTARIO 6, EVENTOS 5, BOOT 5, SAVE/LOAD 3, EFECTOS 3, QUICKSLOTS
  2, DUNGEONS 2, HUD 1, AUDIO 1."""
import bisect
import re
import sys

sys.path.insert(0, "tools")
from jni_u435_audit import census

N = 0
fails = []


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(name)
        print(f"FALLA: {name}: got {got} want {want}")


PLAY = 0x58A20
funcs = []
sub = None
for line in open("ia-read/SUBSISTEMAS.md", encoding="utf-8"):
    m = re.match(r"^###\s+(.+?)\s+—\s+", line)
    if m:
        sub = m.group(1).strip()
        continue
    m = re.match(r"^\|\s*(0x[0-9a-f]+)\s*\|\s*0x[0-9a-f]+\s*\|"
                 r"\s*`?([A-Za-z_][\w]*)`?\s*\|", line)
    if m and sub:
        funcs.append((int(m.group(1), 16), m.group(2), sub))
funcs.sort()
addrs = [f[0] for f in funcs]

check("SUBSISTEMAS: 1492 funciones", len(funcs), 1492)

sites = census([PLAY], 0x1000, 0x77A9C)[PLAY]
check("play callers = 132", len(sites), 132)

groups = {}
sin = []
for s in sites:
    i = bisect.bisect_right(addrs, s) - 1
    if i >= 0 and s - funcs[i][0] <= 0x1800:
        groups.setdefault((funcs[i][1], funcs[i][2]), []).append(s)
    else:
        sin.append(s)

check("cobertura 132/132", len(sites) - len(sin), 132)
check("0 sitios sin nombre", len(sin), 0)
check("108 funciones distintas", len(groups), 108)


def sitios(fn):
    return groups.get((fn[0], fn[1]), [])


check("gameMenuPaint x5", sorted(sitios(("gameMenuPaint", "BOOT/MENU/FLUJO"))),
      [0x4235A, 0x423CA, 0x42402, 0x4243A, 0x4293C])
check("runResult x4",
      len(sitios(("runResult", "LOOP PRINCIPAL/JUEGO"))), 4)
check("virtualPadTouch x4",
      len(sitios(("virtualPadTouch", "INPUT (TOUCH/KEY/PAD)"))), 4)
check("virtualPad4iPadTouch x4",
      len(sitios(("virtualPad4iPadTouch", "INPUT (TOUCH/KEY/PAD)"))), 4)
check("fieldKeyPressed x3",
      len(sitios(("fieldKeyPressed",
                  "MAPA/MOVIMIENTO/NPC/CAMARA"))), 3)
check("drawUnitEffect x3",
      len(sitios(("drawUnitEffect", "EFECTOS/PARTICULAS"))), 3)
check("handleGameOverUseItem x2",
      sorted(sitios(("handleGameOverUseItem", "ITEMS (DB/INTERFAZ)"))),
      [0x4AAB8, 0x4AAC0])
check("play2 llama a play",
      sorted(sitios(("play2", "AUDIO/VIBRACION"))), [0x58C10])

bysub = {}
for (nm, ss), lst in groups.items():
    bysub[ss] = bysub.get(ss, 0) + len(lst)
esperado = {"INPUT (TOUCH/KEY/PAD)": 18,
            "RED/CASH-OMITIDA (decision Ansmoun)": 13,
            "COMBATE/SKILLS": 11, "FORJA": 11, "MENU IN-GAME": 10,
            "MAPA/MOVIMIENTO/NPC/CAMARA": 10,
            "TIENDA/ALQUIMIA/CRAFT": 9, "LOOP PRINCIPAL/JUEGO": 8,
            "ITEMS (DB/INTERFAZ)": 8, "UNIDADES/PROGRESION": 6,
            "INVENTARIO/EQUIPO": 6,
            "EVENTOS/CUTSCENE/DIALOGO/QUEST": 5, "BOOT/MENU/FLUJO": 5,
            "SAVE/LOAD/DATOS": 3, "EFECTOS/PARTICULAS": 3,
            "QUICKSLOTS": 2, "DUNGEONS ESPECIALES": 2, "HUD/UI COMUN": 1,
            "AUDIO/VIBRACION": 1}
check("totales por subsistema", bysub, esperado)

print(f"u447: {N} checks")
if fails:
    print(f"CONFORME PARCIAL: {len(fails)} fallas")
    sys.exit(1)
print("TODO CONFORME")
