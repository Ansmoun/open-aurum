# Fase 0 — Matriz LOOP PRINCIPAL/JUEGO (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **LOOP
PRINCIPAL/JUEGO** (SUBSISTEMAS.md detalle: 40 funciones, 27 PORTADAS /
13 FALTANTE), carril B2 (BRAVO). Mismo metodo y convencion que
`docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <13 nombres>` (13/13 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (13/13 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Clase |
|---|---|---:|---:|---:|---|
| destroyGameInfo | 0x225a2 | 0xa | 4 | 9 | RED hook |
| drawGameInfo | 0x3ea84 | 0xa4 | 68 | 25 | draw |
| freeGamePlayingImgs | 0x606b8 | 0x1c | 8 | 14 | logica |
| gamePlayingPressTouch | 0x5053c | 0x318 | 360 | 165 | logica |
| gamePlayingPressTouch4iPad | 0x5092c | 0x358 | 390 | 178 | logica |
| gamePlayingReleaseTouch | 0x50854 | 0xd8 | 95 | 38 | logica |
| gamePlayingReleaseTouch4iPad | 0x50c84 | 0xe4 | 100 | 42 | logica |
| getProcessingType | 0x27c20 | 0x14 | 10 | 8 | getter |
| initDefenseMode | 0x53b04 | 0xb0 | 65 | 36 | logica |
| pauseGameInfo | 0x225ac | 0x2 | 1 | 8 | stub |
| resumeGameInfo | 0x225ae | 0x2 | 1 | 8 | stub |
| setGameSpeed | 0x4f0a0 | 0x34 | 25 | 33 | logica/switch |
| setProcessingCounter | 0x27c00 | 0x10 | 8 | 9 | setter |

Segundo switch case_uqi del dia (setGameSpeed), pequeno y ya cubierto
por el pdc (casos 1..5 completos).

## 2. ASM + logica por funcion

### Stubs, hooks y accessors

#### pauseGameInfo @ELF 0x225ac (0x2 B) / resumeGameInfo @0x225ae (0x2 B)
- `bx lr` puro: NO-OP ambos. El pause/resume real vive en el flujo de
  estado (paintGame2/updateGame2, ya PORTADAS).

#### destroyGameInfo @ELF 0x225a2 (0xa B, 4 insns)
- bl: NET_CloseSocket1 · tail-call `NET_CloseSocket1(1)`. Solo cierre
  de socket -> RED/CASH-OMITIDA (decision Ansmoun); hook / no aplica.

#### setProcessingCounter @ELF 0x27c00 (0x10 B, 8 insns)
- setter leaf: `*g_u32 = v`.

#### getProcessingType @ELF 0x27c20 (0x14 B, 10 insns)
- getter leaf: `return (char)*g_b`. Par setter/getter del estado de
  "processing" (usado por popup.c, ya PORTADA).

### Velocidad de juego

#### setGameSpeed @ELF 0x4f0a0 (0x34 B, 25 insns)
- bl: `__gnu_thumb1_case_uqi` (switch de 1 byte del compilador)
- Logica (pdc 0x5f0a0): gate `1 <= v <= 5`; tabla de delays de frame
  escritos en u16 global: `1->0x46 (70), 2->0x37 (55), 3->0x28 (40),
  4->0x19 (25), 5->10`. Fuera de rango: sin efecto. Velocidad = delay
  entre ticks del loop (menor = mas rapido).

### Modo defensa

#### initDefenseMode @ELF 0x53b04 (0xb0 B, 65 insns)
- bl: NINGUNO (todo globals via pool)
- Logica (pdc 0x63b04): reset de struct de modo defensa: contadores u16
  a 0, flag a 1; copia posicion del lider `u->0x92 / u->0x94`; escanea
  tabla con stride 0xe buscando entrada con `entry == hero_id - 10`;
  toma el ultimo `entry[1] != -1` y almacena `valor + 1`. La tabla es
  la de mapeo de heroe->indice de defensa.

### Info de juego (debug/overlay)

#### drawGameInfo @ELF 0x3ea84 (0xa4 B, 68 insns)
- bl: GRP_SetColor, GRP_FillBox, GRP_DrawBox, GL_DrawString
- Logica (pdc 0x4ea84): panel `GRP_FillBox(x-0x82, y, 0x104, 0x73)`;
  6 filas (step 0x13): 2 cajas `GRP_DrawBox` (0x87 y 0x7d de ancho) +
  2 etiquetas `GL_DrawString` desde 2 tablas de strings con stride
  0x20, columna izquierda en `x-0x3f`, derecha en `x+0x43`. Overlay de
  estadisticas por filas (pairs label/valor).

### Teardown de imagenes

#### freeGamePlayingImgs @ELF 0x606b8 (0x1c B, 8 insns)
- bl: freePlayingImgs, freeCombatEffectImgs, freeEmoticonImgs,
  freeItemIconImgs, freeSkillIconImgs, freeTmpImgs
- Orchestrador de liberacion: 6 llamadas en orden fijo. Enlaza con la
  familia free* verificada en u39 (freeEmoticonImgs).

### Touch de juego (el nucleo de control, gemelos)

#### gamePlayingPressTouch @ELF 0x5053c (0x318 B, 360 insns)
- bl: getViewType, closePointToRect, play, useSlot, withinRange,
  setUnitStatus
- Gates (pdc 0x6053c): `*g_estado == 2` (en juego), `*g_flag == 1`,
  `unit->0x96 != 0x0b` (heroe no en estado 11); marca flags de touch
  activos. Con `param_3 == 0` (no repeticion):
  - Boton toggle (rect `w-0xea, h-0x34, 0x2a, 0x32`):
    `*g_toggle ^= 1; play(0x1e, 0)`.
  - 4 rects de quickslots alrededor de `(w, h)` (-0xaa/-0x34, -0x95/
    -0x6b, -0x6b/-0x95, -0x34/-0xaa, -0x34/-0xde): cada uno arma un
    bitfield de slot (`slot << 0x12 / << 0x1a / base 0x1000000 /
    combinaciones`) y llama `useSlot(unit, bits >> 0x18)`.
  - Joystick virtual: centro `(w-0x47, h-0x47)`;
    `withinRange(0x47, 0x47, dx, dy) > umbral` -> dentro: contador de
    press `++` y al superar 0 -> estado de correr (flags 2 / -5 / 1);
    fuera del deadzone: direccion de 8 lados por comparaciones dx/dy
    (`0..6` en pasos de 2, ejes intercambiados si `getViewType()==2`
    con espejo); `setUnitStatus(unit, 0)` solo si `param_3 == 0` o
    (estado 2 y direccion nueva); escribe direccion en 3 globals +
    flag 1.
- gamePlayingPressTouch4iPad @0x5092c (0x358 B, 390 insns): gemelo con
  mismos gates y bl; diffs: rects/constantes propias de layout iPad y
  radio del joystick leido del struct (`(s[8])/2 + 5` en la variante
  release). Estructura identica caso a caso (diff del pdc normalizado:
  solo renames + constantes).

#### gamePlayingReleaseTouch @ELF 0x50854 (0xd8 B, 95 insns)
- bl: getViewType, withinRange
- Logica (pdc 0x60854): mismos 3 gates que press; centro
  `(w-0x29, h-0x29)`; `withinRange < 0x511` (distancia cuadrada) ->
  mantiene touch-hold (flag 1, valor -5); si no: reset de direccion a
  `8` (ninguna) + flag, y `*g_flag0 = 1` si estaba 0. Sin play ni
  useSlot (solo estado).

#### gamePlayingReleaseTouch4iPad @ELF 0x50c84 (0xe4 B, 100 insns)
- bl: getViewType, withinRange
- Gemelo con radio DINAMICO: `r = (s[8] / 2 + 5)` y comparacion
  `r*r < dist` (radio calculado del layout vs 0x511 fijo de la
  variante normal). Mismo resultado de estado.

## 3. Quirks y decisiones para el port

1. destroyGameInfo = RED-OMITIDA (hook); pause/resume = stubs 1:1.
2. setGameSpeed: tabla {70, 55, 40, 25, 10} — el port debe mapear su
   tick a estos delays exactos (velocidad 1..5).
3. Press/Release touch: 4 gemelos; extraer a helpers compartidos en
   port (gates identicos, layout distinto). Direcciones de 8 lados
   codificadas 0..6/8 (pares), flags de "correr" (-5/2) al superar
   umbral de press sostenido.
4. useSlot por bitfield: bits <<0x12/<<0x1a/0x1000000 = seleccion de
   slot desplazada; conectar con la matriz de QUICKSLOTS (u31).
5. gamePlayingPressTouch/4iPad dependen del layout (rects absolutas
   respecto a w/h del struct) — port por-layout, no unificar
   constantes.
