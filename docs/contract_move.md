# Contrato del subsistema de MOVIMIENTO (lider)

Fuente: desensamblado verificado de `libGameNDKLIB.so` (Ghidra 12.2, capstone)
+ pdc. **Convención de direcciones: Ghidra; ELF = Ghidra − 0x10000.**
Port C: `port/src/move.{h,c}`, CLI `move`, test `tests/move_test.py`.
Wiring: `rayapp.c` llama `move_unit_war_move` cada tick (`updateOurLeader
@0x64f78`), sustituyendo al `step_hero` simplificado que inventaba velocidad.

## 1. Funciones

| Función | Ghidra | ELF | Papel |
|---|---|---|---|
| `unitWarMove` | 0x64808 | 0x54808 | tick de movimiento del líder |
| `moveMap` | 0x69cc8 | 0x59cc8 | avance real en px + board |
| `checkNextFieldMovePos` | 0x3452c | 0x2452c | probe de la celda frontal |
| `checkPositionMove` | 0x3369c | 0x2369c | colisión por flags (sin "O") |
| `checkPositionMoveO` | 0x33728 | 0x23728 | colisión con ocupantes (port: unitpool.c) |
| `setUnitDirection` | 0x68de8 | 0x58de8 | `u[0x97] = dir` |
| `getRotateDirection` | 0x70dfe | 0x60dfe | (dir+step) con aritmética de char |
| `removeUnitPosition` | 0x33598 | 0x23598 | libera la celda si el ocupante es idx |
| `setUnitMapObjPosition` | 0x335d0 | 0x235d0 | ocupa la celda si está vacía (o force) |
| `resetMapBoard` | 0x3366c | 0x2366c | w/h @0x5155/56 y pixelW/H @0x5158/5a = w*18/h*18 |
| `updateOurLeader` | 0x64f78 | 0x54f78 | llama `unitWarMove(leader, map)` cada tick |
| `updateOurUnit` | 0x6bacc | 0x5bacc | seguidor: copia `u[0x83]` del líder |
| `checkNpcBox` | 0x3447c | 0x2447c | celda frontal: muro/NPC (port: event.c) |
| `dirvec` | 0x8d8c0 | 0x7d8c0 | 8 pares (dx,dy) i8; 0=abajo, antihorario |

## 2. Velocidad real: `u[0x83]` px/frame

Escritores (todos verificados):

| Escritor | Valor |
|---|---|
| `newGameUnit` @0x68c80 | 9 (solo unidades de nueva partida no-héroe) |
| `setMyStat` @0x5fda8, rama `param_2==0` (héroe/nueva partida) | **8** |
| `setMyStat` rama enemigo | `(u8)CHAR_DATA[charIdx*0x1a+6]` (u16 @+6) |
| `resetMyStat` @0x5d174 tail | `(u8)CHAR_DATA[getCharSetType()*0x1a+6]` |

`CHAR_DATA` (290 records × 0x1a; `gamedata.h`): héroes `charIdx` 0/6/12 → 8.
Distribución completa: 15 records con 8, 120 con 1, 82 con 4, 36 con 3,
23 con 2, 9 con 0, 5 con 0xffff. El port anterior usaba `HERO_BASE_SPEED 9`
(literal de `newGameUnit`, que NO aplica a héroes) como fallback: eliminado.

Nota de wiring corregida en la misma sesión: `addNewUnit` @0x56df8 pasa el
type **sin transformar** a `setMyStat` (0 = nuestro → rama héroe; 1 = enemigo
→ rama enemigo); `pool_set_my_stat` de rayapp.c lo invertía (los enemigos del
demo recibían stats de héroe y los héroes la rama de enemigo).

## 3. `unitWarMove(u, map)` — @0x64808

```
switch (u[0x96]):                       # status de unidad
  case 2:  ACTION_ATTACK_commonAct; cae al case 0/1 (input)
  case 0/1: byte global de ataque pendiente != 0
            -> getCurrentWeaponType/searchSwordUnitAttack (combate, NO portado)
  case 3:  setUnitStatus(u, 0)
  case 4:  return (muerto)
```

Input: `dir = *input_global; if (dir == 8) dir = *input_buffer; *input_buffer = 8;`
(el byte bufferizado de respaldo se consume y se resetea a 8).

- `dir == 8` → `if (u[0x96] != 0xb) setUnitStatus(u, 0)`; return.
- `setUnitDirection` (`u[0x97] = dir`); `if (u[0x96] != 0xb) setUnitStatus(u, 1)`;
  `u[0xa0] = u[0xa1] = 0`.
- `mv = checkNextFieldMovePos(map, px, py, u[0], dir, u[0x83], 1)`.

**Rama directa** (`mv != 0 && mv != -100`): celda frontal a `speed` px.
- ocupante `occ != 0x7f && occ > 0`:
  - `u[occ].0xa6 != 0` (enemigo/NPC) → STOP **sin** putEvent.
  - `0xa6 == 0` (unidad nuestra) → **intercambio**: `removeUnitPosition(occ)`,
    reintento `checkNextFieldMovePos(..., 0)`, `moveMap(u, dir, mv2, 0, 1)`,
    `putEvent(2,0,tx,ty)`, y el desplazado se suelta DETRÁS del líder
    (`back = getRotateDirection(u[0x97], 4)`, `dropUnit(board, px+dv[back]*18,
    py+dv[back]*18, occ, 1)`).
- ocupante vacío/muro → `moveMap(u, dir, mv, 0, 1)` + `putEvent(2,0,tx,ty)`
  **CADA FRAME** (no solo al cambiar de tile).

**Rama bloqueada** (`mv == 0 || mv == -100`):
1. bounds en px (`0 <= px+speed*dv < pixelW/H` @+0x5158/0x515a) y ocupante
   nuestro → mismo intercambio que arriba.
2. `checkNpcBox(map, u, dir) != 0` → STOP (muro/NPC sólido).
3. **rotación-búsqueda**: laterales `d±2` a `k*0x12` px (`k = 1..7`) con
   esquina hacia `dir` (`checkPositionMoveO` strict=1); un lado "muere" al
   fallar el lateral, y falla la ronda si falla la esquina;
   `last_both` = último k con ambos lados transitables. Si ambos mueren y
   `last_both == -1` → STOP.
4. **pick del slide**: corner `lateral(1) + dir(1)` a 18 px transitable con
   strict=0 → slide = `dir+1` (rama plus) / `dir-1` (rama minus); si no →
   el lateral `d±2`. `moveMap(u, slide, u[0x83], 0, 0)`; si movió →
   `putEvent(2,0,tx,ty)`.

`caseD_4()` (cola compartida del jumptable; animación del tick) **no se
modela**: el caller gestiona estado/anim. Las ramas de combate tras el byte
de ataque pendiente tampoco (`MoveEnv.attack_pending` inyecta el byte; 0 en
el port).

## 4. `moveMap(u, dir, speed, force, retflag)` — @0x69cc8

1. `if (dir & 1) speed = speed*7/10` (`__divsi3`: **trunc hacia 0**, modifica
   `param_3` antes del probe).
2. Buffs de skill (solo `isHeroUnit`): 0x31/0x32 bloquean el movimiento,
   0x2e suma velocidad (cap 0x11). Sin sistema de skills en el port → no-op.
3. Probe `nx = cPtO(px + speed*dv[dir][0])`, `ny = ...`;
   `changed = (nx != otx || ny != oty)`.
4. Si changed: `setUnitMapObjPosition(nx, ny, u[0], force)` — si la celda
   está ocupada **NO se mueve** (return `changed` con posición intacta);
   si ocupa: `removeUnitPosition(otx, oty)` y avanza.
5. **LAB_00069de6 (el avance corre también con changed==0**, i.e. dentro del
   mismo tile — sin esto el probe frontal cae siempre en el tile propio y la
   unidad no avanza):
   - centering vertical (`dir == 0 || dir == 4`):
     `rem = px % 18; if (rem < 6) px += 6-rem; else if (rem > 12) px += 12-rem;`
     (x cae en la banda `[tile*18+6, tile*18+12]`).
   - `px += speed*dv[dir][0]; py += speed*dv[dir][1];`
6. `retflag != 0` → return `changed` (sin tail; lo usan las llamadas de
   unitWarMove).
7. **Tail (retflag==0)**: si `checkPositionMoveO(celda actual, strict=1)` es
   transitable → return `changed`. Si no, micro-nudgeo: lateral `d+2` desde
   `u[0x97]` a 18 px; si es transitable Y la esquina hacia `d+4` también →
   buscar el primer `i` en `0..0x11` con `(px±i, py±i)` transitable; si el
   lateral `d+2` o su esquina fallan, lo mismo con `d-2`; si nada →
   `i=0, dir=0`. Repos: `removeUnitPosition(tile actual)` + avance de `i` px
   en el dir elegido + `setUnitMapObjPosition(nuevo tile, force)`.

   Nota del pdc: `iVar4 = (iVar4 << 0x18) >> 0x17` en LAB_0006a0a6 es solo el
   `*2` del índice de byte-pair del dirvec (verificado en asm 0x5a0c4/0x5a0d6).

## 5. `checkPositionMove` @0x2369c

`ty<0 || tx<0 || tx>=w || ty>=h → 0`. Margen para enemigos: ocupante
`!= 0x7f` **con bit7 set** (`0xff` vacío u objeto sólido `idx|0x80`;
asm 0x236cc: `mvns/lsls/bpl`) y `u[unit].0xa6 == 1` → exige borde interior
(`1 <= tx <= w-2`, `1 <= ty <= h-2`). Resultado = `board[tx*0x33+ty+0xd] == 0`
(SOLO flags; ignora ocupantes — para eso está checkPositionMoveO).

## 6. Board

Mismo struct de mapa que events/unitpool: flags `+0xd + x*0x33 + y`,
ocupante `+0x4728+4 + x*0x33 + y`, `w/h` @+0x5155/0x5156 (bytes con signo),
`pixelW/pixelH` @+0x5158/0x515a (shorts, `w*0x12`/`h*0x12`; los escribía
`resetMapBoard` @0x2366c, que el port no hacía — añadido al board init de
rayapp.c y del CLI `move`).

## 7. Omitido / pendiente

- Combate tras el byte de ataque pendiente (`getCurrentWeaponType`,
  `searchSwordUnitAttack`, `resetCombo`, palabra de arma en pila).
- `caseD_4` (animación del tick; el caller la sustituye).
- Buffs de skill de moveMap (sin sistema de skills).
- `moveFieldUnitToTarget` @0x6a2b4 (seguidores, follow_leader actual sigue
  siendo la versión simplificada).
- `removeUnitPosition` original no comprueba cota inferior (tx/ty negativos
  escribirían fuera del board); el port añade el guard inferior.
