# Fase 0 — Matriz MAPA/MOVIMIENTO/NPC/CAMARA (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema
**MAPA/MOVIMIENTO/NPC/CAMARA** (21 funciones, todas FALTANTE), carril B2
(BRAVO). Mismo metodo y convencion que `docs/fase0_efectos_particulas.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <21 nombres>` (21/21 OK,
  drawWarpGate verificado aparte), contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (21/21 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| checkGatePos | 0x47364 | 0x13c | 150 | logica/NPC |
| clearLocalBitmap | 0x1b460 | 0x30 | 24 | JNI/OMITIDA |
| clearMyField | 0x58cd8 | 0x44 | 33 | logica |
| closeRectBetweenRect | 0x6ba94 | 0x3a | 29 | pura |
| drawGameUIMapBox | 0x61a98 | 0x54 | 36 | draw |
| drawMapBoard | 0x3931c | 0x1c4 | 195 | draw |
| drawMapBox | 0x392ec | 0x30 | 20 | draw |
| drawWarpGate | 0x407ec | 0x2f0 | 330 | draw |
| getDivideDirection | 0x60e16 | 0x3e | 30 | pura |
| getIndexFromPosY | 0x60e80 | 0x10 | 7 | pura |
| miniMapKey | 0x39c78 | 0xd8 | 99 | input |
| miniMapTouch | 0x39bd4 | 0xa4 | 70 | input |
| newGameMap | 0x23510 | 0x88 | 67 | logica |
| newGameMapTile | 0x232f4 | 0xc | 6 | pura |
| portalVisitCheck | 0x47a04 | 0x50 | 40 | logica |
| pushFootStep | 0x2507c | 0xf0 | 110 | logica/movimiento |
| updateBaseMovingPos | 0x56d80 | 0x5c | 44 | logica/movimiento |
| updateRandomRotationMovingPos | 0x571d0 | 0x98 | 74 | logica/movimiento |
| updateStraightPauseMovingPos | 0x56ddc | 0x58 | 42 | logica/movimiento |
| warpGateKey | 0x3aa68 | 0x154 | 150 | input |
| warpGateTouch | 0x3abbc | 0x1c8 | 187 | input |

## 2. ASM + logica por funcion

### Movimiento (familia update*MovingPos)

#### updateBaseMovingPos @ELF 0x56d80 (44 insns)
- Caso especial: si `param_1->0x4 == 0x1b` (tipo 27) y `0x2c - 4 <= 0x28` y
  `0x34 >= 0`, llama `freeEffectObjectUsingIndex` y retorna (el "base"
  muere/limpia su efecto al acabar el trayecto).
- Desplazamiento: campo byte `0xc` = descriptor de direccion (bit 0 = escala
  0x46/100, bits 1-7 = indice de tabla de 2 bytes dx/dy con stride 1);
  `pos20 += dx * paso; pos24 += dy * paso`. Pura aritmetica, portable 1:1.

#### updateStraightPauseMovingPos @ELF 0x56ddc (42 insns)
- Igual que base pero con pausa: solo avanza cuando
  `(contador 0x28 - param_2) % 3 < 1` (via `__aeabi_idivmod`, resto < 1) y
  `contador 0x28 < 0x2c - 3`. Misma escala 0x46/100 por bit 0 del byte 0xc.

#### updateRandomRotationMovingPos @ELF 0x571d0 (74 insns)
- Al iniciar (`0x28 == 0`): resetea global (indice de shuffle) y llama
  `shuffle(tabla_global, 8)` — baraja 8 direcciones.
- Cuando `(0x28 - param_2)` no es negativo y `(0x28 & 1) == 0` y `0x28 < 0x10`:
  toma la siguiente direccion de la tabla barajada (u8 por dword, hasta 4
  entradas usadas), escala 0x46/100 si bit 0, y calcula posicion ABSOLUTA
  (`pos20 = 0x10 + dx*paso`, `pos24 = 0x14 + dy*paso`, origen 0x10/0x14, no
  acumulativa como las otras dos). Contador de tabla en global.

### NPC / colision de puertas

#### checkGatePos @ELF 0x47364 (150 insns)
- Convierte pos del heroe (u16 en 0x92/0x94) con `cPtO` y prueba
  `checkPositionMoveO(mapa, x, y, capa, 1)`; ademas rechaza tile == 200
  (`*(short*)(map + (x*0x33 + y + K)*2 + 2) == 200`: tile bloqueado; stride de
  fila 0x33 = 51 columnas).
- Si la pos actual es invalida: recorre 4 offsets (tabla de 4 pares s8
  `dx,dy`), valida limites (`0 <= x < mapa->W`, `0 <= y < mapa->H`, bytes en
  mapa+K), `checkPositionMoveO != 0` y tile != 200; al primero que pasa:
  escribe de vuelta `cOtP(dx)`, `cOtP(dy)` en 0x92/0x94 y
  `setUnitDirection(npc, getLargeDirection(idx))`.
- Patron "empujar NPC fuera de pared": portable 1:1.

#### pushFootStep @ELF 0x2507c (110 insns)
- Unidad = `*(char**)hero_ptr` (el heroe global). `dir = getRotateDirection(
  unidad->0x97, 4)`.
- Estado `0x96`: si == 2 (caminar lento?), `sVar9 = 0x12`; si flag global
  `> 0x7f`, rota +4 (mitad de vuelta) y `sVar9 = 0x24`. Si == 0x0b (11):
  `setUnitStatus(unidad, 0)` y `sVar9 = 0x24`. Si no, `sVar9 = 0x12`.
- Desplaza: `removeUnitPosition(mapa, cPtO(x), cPtO(y), capa)`; luego
  `x += sVar9 * tabla[dir]`, `y += sVar9 * tabla[dir+1]` (paso 18 o 36); y
  `setUnitMapObjPosition(mapa, cPtO(x), cPtO(y), capa, 1)`.
- Tabla de pasos compartida con updateBaseMovingPos (DAT).

### Mapa

#### newGameMapTile @ELF 0x232f4 (6 insns)
- `*t = valor; t[1] = 0; t[2] = 0` — tile de 3 dwords (id + 2 campos
  reservados a 0). Pura.

#### newGameMap @ELF 0x23510 (67 insns)
- Zeroiza ~14 campos del struct de mapa (u16 x10, u8 x1, u32 x4) y llama
  `newGameMapTile`. Init completo del mapa.

#### portalVisitCheck @ELF 0x47a04 (40 insns)
- Tabla global de 9 portales, stride 3 (byte 0 = id de mapa). Si
  `tabla[i].id == *(short*)mapa_actual`: `visited[i] = 1` y
  `*(char*)g_portal_sel = i`. Sin ramas extra; exacto.

#### clearMyField @ELF 0x58cd8 (33 insns)
- Reset de campos de unidad: 0x96=4, 0x98=0xff, 0xa0=0, 0xa2=0xffff, 0xc0=0,
  0xc4=0, 200(c8)=0xff, 2=0xffff, 0xd8=0. Si `0x1dc >= 0`, libera la particula
  ligada (`freeParticleObjectUsingIndex`); luego `0x1dc = -1`.
- Enlaza con u46 (particulas) y clearMyField ya documentado en PAPERDOLL.

#### clearLocalBitmap @ELF 0x1b460 (24 insns)
- Dos llamadas JNI por vtable: `(**env+0x10)(env, obj, 0, ...)` y
  `(**bitmap->vtbl+0x5c)(bitmap, param_1)`. Sin logica portable.
- **Decision: RED/JNI-OMITIDA** (hook para rayapp; patron ya anotado en u41).

### Geometria / helpers

#### getIndexFromPosY @ELF 0x60e80 (7 insns)
- `(param_3 * (param_1 - param_2)) / param_4` — pura, retorna division.

#### getDivideDirection @ELF 0x60e16 (30 insns)
- `param_2 == 3` → caso especial: `param_1 = (param_1 + 1) & 0xff`,
  `iVar1 = 3` (suma 1 y paso 3 = divide entre 3 direcciones?). Si no,
  `iVar1 = __divsi3(8)` (paso 8/param_2).
- `res = param_1 + (param_3 & ~param_3>>31) * paso` (param_3 clampeado a
  >= 0); luego wrap a 0..7 restando/sumando 8 en bucle. Pura.

#### closeRectBetweenRect @ELF 0x6ba94 (29 insns)
- Overlap de dos rects (x,y,w,h x2): `false` si
  `y2+h2 < y1 || y1+h1 < y2`; si no,
  `x1+w1 >= x2 && x1 <= x2+w2`. Nota: eje Y decide el early-out, eje X la
  comparacion final. Pura; candidata a golden.

### Draw de mapa/minimapa

#### drawMapBox @ELF 0x392ec (20 insns)
- `GRP_SetColor(K)`; `GRP_FillBox(x+0xb, y+0xb, w-0x16, h-0x16, 0, 0)`.
- Caja interior con margen fijo 0xb/0x16. Pura draw.

#### drawGameUIMapBox @ELF 0x61a98 (36 insns)
- `GRP_SetColor(K1)` + `GRP_SetAlpha(p5)`; `GRP_FillBox(x,y,w,h,0,2)`;
  `GRP_SetColor(K2)`; `GRP_DrawBox(x+1,y+1,w-2,h-2)`. Marco UI del minimapa.

#### drawMapBoard @ELF 0x3931c (195 insns)
- Tablero del minimapa: 4 franjas de alpha 0xd8 (top/bottom altura 0xc,
  laterales ancho 1); lineas de color K0/K1/K2 (3 tonos, 1px cada una) arriba
  y abajo; esquinas con imagen (obj+0x18) via `GRP_DrawImageEX` con flip y
  `GRP_DrawImage`; al final llama `drawMapBox(x+1, y+0xf, w-2, h-0x1e)`.
- Todo con la familia GRP_* ya portada; portable 1:1.

#### drawWarpGate @ELF 0x407ec (0x2f0 B, 330 insns)
- bl: drawDarkBackground, drawGameUIBox, drawGameUIWidthBox, GRP_SetColor,
  GL_SetFontType, drawThickString, GRP_FillBox, GRP_DrawSubImage,
  GRP_DrawImage, GL_DrawString.
- Pantalla completa de seleccion de warp gate: fondo oscuro, caja UI, lista
  de destinos con subimagenes, texto thick + string. Reutiliza todo el
  repertorio de draw ya portado.

### Input de minimapa y warp gate

#### miniMapKey @ELF 0x39c78 (99 insns)
- Si `*(char*)flag == 0` retorna. Keycodes:
  - `-3` y `0x34`: decrementa pagina (si flag grande `> 0x7f` no hace nada;
    usa `page` o `page2` segun otro flag; `page--`).
  - `-5` y `0x35`: toggle flag minimapa `f = 1 - (f == 1)`.
  - `-0x10`: cierra el minimapa: `setGameStatusGamePlaying(1)`,
    `setGamePlayStatus(2)`, `play(0x1c, 0)`.
  - `0x36`: pagina++ (con tope `page != page2max-1`).
- Patron identico al resto de pantallas key/touch ya documentadas.

#### miniMapTouch @ELF 0x39bd4 (70 insns)
- `getTouchEvent` + `readyTouchPress`; si presion:
  - Zona 0x104x0x104 centrada en (cx-0x82, cy-0x82): toggle flag minimapa.
  - Zona 0x1fx0x1f en (cx-0x24, cy - (alto>>1) + 4): `setGamePlayStatus(2)`,
    `play(0x1b, 0)`, flag = 2 (cerrar con boton X del minimapa).
- Retorna par (0x104/0x1f, ...) como convencion de retorno de touches.

#### warpGateKey @ELF 0x3aa68 (150 insns)
- `flag == 0` → exit. Keycodes:
  - `0x30` y `-0x10`: salir: `setGameStatusGamePlaying(1)`,
    `setGamePlayStatus(2)`, `play(0x1c, 0)`.
  - `-2` y `0x38`: cursor++ (tope 9); `-1`/`0x32`: cursor-- (bloquea en 0);
    `-4`/`0x36`: cursor += 5 (tope 4 como char con signo... `> 4` bloquea);
    `-5`/`0x34`: cursor -= 5 (bloquea `< 5`). Desplazamiento de pagina a
    saltos de 5 (5 filas visibles).
  - Confirmacion (`0x84` o caida desde 0x35/0x36 con cursor <= 8): si
    `tabla_gates[cur].id3 == mapa_actual` (stride 3, byte 0) →
    `setPopupInfo(0, -1, msg1, ...)` + flag=0; elif `tabla_gates[cur].flag2 != 0`
    → `setPopupInfo(0, -1, msg2, ...)` con param6=4; `play(0x1b, 0)`.
- Estructura identica a warpGateTouch (misma tabla stride 3 que
  portalVisitCheck).

#### warpGateTouch @ELF 0x3abbc (187 insns)
- `getTouchEvent` + `readyTouchPress`; zonas:
  - Flechas (0x1ex0x1e en cx-0x69 y cx+0x4b, y+0x6a): cursor -+5 (paginado).
  - Lista: 5 filas de 0xf0x0.15 (stride y 0x1f) en (cx-0x78, cy-0x42+i*0x1f):
    selecciona `cursor = fila + pagina*5`; si `< 9`, mismas 2 ramas de
    setPopupInfo que warpGateKey; `play(0x1b, 0)`.
  - Zona 0x1fx0x1f centrada abajo (cx + (ancho>>1) - 0x24,
    cy - (alto>>1) + 4): `setGamePlayStatus(2)`, `play(0x1b)`, flag = 2
    (boton cerrar).
- Confirma el reparto de la tabla: 9 gates, stride 3, paginado de 5.

## 3. Quirks y decisiones de port

1. **clearLocalBitmap → RED/JNI-OMITIDA**: solo vtable calls (offsets 0x10 y
   0x5c). Hook en rayapp, sin port de logica (mismo criterio u41/u36).
2. **Tile de mapa**: 3 dwords por tile (id + 2 reservados); stride de fila
   0x33 = 51 columnas confirmado en checkGatePos; tile 200 = bloqueado.
3. **Tabla de pasos de movimiento compartida**: los 3 update*MovingPos leen la
   misma tabla s8 dx/dy (indice = byte 0xc >> 1); bit 0 = escala 0x46/100
   (mismo factor 70% ya visto en u44 updateRighthandRotationMovingPos).
4. **updateRandomRotationMovingPos**: posicion absoluta desde origen 0x10/0x14
   (las otras dos acumulativas) + shuffle de 8 direcciones con global de
   indice. Cuidado al portear: no mezclar semantica de campos.
5. **portalVisitCheck / warpGate\***: misma tabla de 9 gates stride 3
   (byte 0 = id de mapa). warpGateTouch reordena la lectura de campos
   (page antes que cursor) pero la semantica es identica a warpGateKey.
6. **miniMapTouch/warpGateTouch**: retorno par por convencion de touches;
   boton X = zona 0x1fx0x1f en esquina con offset `(dim>>1)` — patron ya
   visto en u36/u40.
7. **Sin jumptables** en este subsistema: 0 switches decodificados necesarios
   (warpGateKey/miniMapKey son cadenas if/else de keycodes, no tablas).
8. Cobertura Fase 0 BRAVO tras esta unidad: **283 funciones** (262 + 21).

## 4. Verificacion

```
$ python3 tools/fase0_verify.py checkGatePos clearLocalBitmap clearMyField \
    closeRectBetweenRect drawGameUIMapBox drawMapBoard drawMapBox \
    getDivideDirection getIndexFromPosY miniMapKey miniMapTouch newGameMap \
    newGameMapTile portalVisitCheck pushFootStep updateBaseMovingPos \
    updateRandomRotationMovingPos updateStraightPauseMovingPos warpGateKey \
    warpGateTouch          # 20/20 OK
$ python3 tools/fase0_verify.py drawWarpGate   # 1/1 OK (21/21 total)
```
