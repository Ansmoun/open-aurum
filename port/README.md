# port/ — Port C99 del motor de AurumBladeEX (x86, offline)

Compila en PC sin Android ni OpenGL; rasteriza por software y saca PPM.
Empezó por **paperdoll** (render de unidades); hoy cubre múltiples
subsistemas integrados en `rayapp`. La autoridad de cobertura es
`docs/ASM-VERIFICACION.md` (regenerable con `tools/gen_matriz_asm.py`):
**767 portadas / 723 con golden / 8 citas a revisar / 167 omitidas**
al 2026-12-18, tras la jornada 17-dic (u521-u553 + u-BM5.x en main).

## Front-end raylib (`rayapp`)

`src/rayapp.c` integra todos los subsistemas porteados en una ventana real:
mapa precompuesto + viewport de camara + 3 heroes paperdoll (8 dirs,
idle/walk/attack/death) + unitpool/board de ocupantes + colision por flags +
mystat/resetstat + items + boss (AI real) + objdraw en vivo + dialogos.

```bash
# requiere una compilacion de raylib (probado con 5.5) en $RAYLIB_HOME:
#   git clone https://github.com/raysan5/raylib && cd raylib/src && make raylib
make rayapp RAYLIB_HOME=/ruta/raylib
build/rayapp ../extracted/assets/res
```

Controles: flechas/WASD mover, ESPACIO atacar, E dialogo, I items,
R resetMyStat fase A, Q golpear boss, K matar/revivir, H shake, F1 debug.
`--shot nombre.png N` captura N frames y sale (el PNG se escribe en el CWD;
raylib usa solo el basename). El demo scriptado que ejercita todos los flujos
sin teclado SOLO corre en modo `--shot` (smoke test headless con Xvfb); en
juego normal el input es exclusivamente del jugador.

Nota de build: raylib y el port incrustan ambos `stb_image`; el enlazado usa
`-Wl,--allow-multiple-definition` (primera definicion gana; mismo codigo).

### Dialogos en espanol

El dialogo de la demo arranca en espanol (`lang 1 -> res/SDIADATA%d.dat`,
UTF-8). Los 419 archivos los genera `tools/pack_sdiadata.py` desde EDIADATA
(estructura 1:1, entradas marcador '이티' re-inyectadas byte a byte y
saltadas al renderizar) + `port/i18n/dialogs_es.jsonl` (traduccion);
`tests/dialogs_es_test.py` los valida. CLI sin raylib:
`paperdoll <assets_root> dialog 1 3`.

> Nota: solo la fuente por defecto de raylib cubre Latin-1, suficiente para
> los acentos y signos ¿¡ del espanol; no soporta texto coreano/japones.

## Estado inicial (primeras unidades; cobertura actual: `docs/ASM-VERIFICACION.md`)

| Módulo | Origen (Ghidra, addr = ELF + 0x10000) | Verificación |
|---|---|---|
| `datfile.c` | parsers de `*DefineData`/`setNameDefine`/`animDataDefine` (checkAndCreateSetAndAnim y carga de slots) | EOF exacto; abort si el formato no cuadra |
| `atlas.c` | `createNewUnitImage` @0x534e4 (grid 5 col, par = tamaño (w,h)) | golden test |
| `raster.c` | mezcla alpha "over" idéntica a PIL (enteros, SHIFTFORDIV255) | golden test pixel-perfect |
| `paperdoll.c` | `drawUnit` @0x6c83c, `drawNormalSizeUnit` @0x54d50, `getSetNameDefineIdx` @0x6c258, `checkAndCreateEtclayer` @0x54874 | golden test pixel-perfect (idle + muerte) |
| `tables.h` | tablas .rodata del ELF (realCount ×10, zorder 24×4, setPartyDefine, charImageDefine) | generado por `tools/extract_tables.py` |

## Build y test

```bash
cd port && make                       # build/paperdoll
cd .. && python3 tests/golden_test.py # pixel-diff vs docs/evidencia/*.png
```

Golden test: `idle` y `death` con **maxdiff=0** (0 píxeles distintos).

## Uso del binario

```bash
port/build/paperdoll <assets_root> <idle|walk|attack|death> <out.ppm> [n_frames] [dir] [charIdx]
port/build/paperdoll <assets_root> map <mapId> <out.ppm>
port/build/paperdoll <assets_root> mapfull <mapId> <out.ppm>   # suelo + objetos capa3
# assets_root = extracted/assets/res
# charIdx: 0=Allen, 1=Simurg, 2=Enoshu (setUnitImageNumber @0x69290:
# arquetipo = charImageDefine[charIdx], partes = setPartyDefine[arquetipo])
```

## Contrato del mapa (resumen; completo en docs/contract_map.md)

- `map.c`: parseo de `mapData_N.dat` (`loadMap` @0x35b6c): cabecera
  `[id=4][w][h]`, skip 3, VV, capa1 (w*h), skip 3, id2, capa2 (w*h),
  skip 3, capa3 (w*h SHORTS LE), skip 3, eventos (sin portar).
- Flags de colisión (`loadTile` @0x33358): `flags=1` si
  `capa1 >= n(tileSet_VV)` o `capa2 >= n(tileSet_id2)`;
  `tileSet_%d.dat` = `[n][x]` (2 B). Transitable = `flags == 0`
  (`checkPositionMove` @0x3369c).
- `map_compose_floor` = `createFullMap` @0x49aa4: por celda, tile
  `capa1` desde `resultimage_VV.png` y encima `capa2` desde
  `resultimage_id2.png`; tile v → `((v%10)*18, (v/10)*18)`; tiles
  fuera del atlas no se dibujan (GL los recorta). Copia directa
  (reemplazo), como la referencia Python.
- Golden: mapData_1/0/3 pixel-perfect vs `tools/render_map.py`
  (maxdiff=0; incluidos en `tests/golden_test.py`).

## Contrato del paperdoll (resumen)

- `setNameDefine.dat` entry = héroe; record de 11 B:
  `[helmet, head, body, sword, shield, armor, righthand, lefthand, boots, etclayer, zorder_config]`
  (cada byte = frame en el DefineData de esa parte).
- `animDataDefine.dat` entry = héroe; bloque = `base[state] + dir`
  (idle 0, walk 4, attack 8, muerte 12); record = `block[counter % len]`.
- Record del body de 19 B = esqueleto: `[dx,dy]` propio + 8 pares de anclas
  (head, sword, shield, armor, rh, lh, boots, etc) + sprite del body.
  Posiciones: head = body[2,3]+head[0,1]; helmet = body[2,3]+helmet[0,1]+head[2,3];
  resto = body[ancla]+rec[0,1]. Offsets i8 con signo.
- Visibilidad: frame ≥ `realCount[slot][imgID]` → slot oculto; body oculto →
  unidad entera sin dibujar.
- Zorder: `zorder_table[config*4 + stage]` = grupo (0 head+helmet,
  1 body+boots+etclayer+armor, 2 rh+sword, 3 lh+shield); >3 → nada.
- Imágenes: `lefthand id<14` → `righthandImage`; `etclayer id<14` →
  `bootsImage` (capa trasera de pierna/brazo). DefineData siempre propio.

## Movimiento real (decompilado, verificado en el binario)

- dirvec @ELF 0x7d8c0: 8 dirs x (dx,dy) i8; 0=abajo, antihorario
  (`{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1},{1,0},{1,1}`).
- Velocidad: `newGameUnit` @0x68c80 fija `u[0x83] = 9`; `resetMyStat` la
  recalcula desde `CHAR_DATA[charset*0x1a + 6]`; `updateOurUnit` @0x6bacc
  copia `u[0x83]` del lider a cada seguidor por frame. Diagonal = `x7/10`
  (`__divsi3`, trunc; `moveMap` @0x69cc8 la aplica dentro).
- Lider (`unitWarMove` @0x64808): paso de `u[0x83]` px; el cambio de celda
  exige `checkPositionMoveO`; si el ocupante es unidad NUESTRA (0xa6==0)
  hay INTERCAMBIO: el lider entra y el desplazado se suelta DETRAS
  (`getRotateDirection(dir,4)`, `dropUnit`) despues de mover al lider.
- Seguidores (`updateOurUnit` case 0/1 + `moveFieldUnitToTarget` @0x6b2b4):
  si `dist² > 2916` (54 px, literal ELF 0x5bd04) persiguen al lider:
  `getTargetDirection1` @0x70dd2 (8-dir), paso clampeado al delta restante,
  slide por ejes (0,sy) luego (sx,0), y si todo bloqueado rotacion de
  direccion (`getRotateDirection` @0x70dfe, hasta 8 intentos).
- Colision: `checkPositionMoveO` @0x23728 (unitpool.c): celda ocupada por
  otra unidad = bloqueada (no hay intercalado); NPC y enemigos bloquean;
  flags del mapa != 0 bloquean.
- `moveMap` @0x69cc8: centrado del eje x en movimientos verticales
  (resto <6 -> +6-resto; >12 -> +12-resto).

## Heroes y caras

- Los heroes jugables son `charIdx = seleccion * 6` (selectHeroTouch
  @0x4a7b0: `addNewUnit(*pb * 6, 0)`) -> 0/6/12.
- La CARA sale del entry de `setNameDefine`/`animDataDefine` = arquetipo
  (`charImageDefine[charIdx].u16[0]`): entry 0/6/12 usan frames de cabeza
  0/4/8 del atlas `headData_0` -> cabellos distintos. Pasar `entry=0` a
  todos hacia que los tres usaran el record SetName de Allen.

## Objetos animados (fuente 25, portal 48, auras 132/133)

- Frame = `(counter_a + counter_b) % period` (`drawObjectAnimation` @0x45f58;
  GOT resuelto: 0x1ea100 + 0x10fdb0).
- `counter_b` (+1 al final de CADA `drawMapObject` completado, sitio ELF
  0x4669c verificado en asm) NO debe incrementarse ademas por frame: el
  doble tick duplicaba la velocidad de fuente/portal.
- `GRP_SetScale(-3)` de las auras 0x84/0x85: factor `(10+s)/10` = 0.7
  (convencion escala/10 del motor), anclado arriba-izquierda. Semantica
  exacta de SetScale sin verificar contra hardware.
- Las 3 auras del mapa (celdas (6,43), (24,1), (37,30) de mapData_0) son
  objetos id 132 REALES del mapa, no parte del portal.

## Pendiente

- Variantes 0-4 (paletas `createChangePaletteImage`).
- Flip (dirs 1-2), `drawScalingUnit`, modos `drawUnitImg` 0-10.
- Paletas (`createChangePaletteImage`).
- Mapa: semántica completa de `checkEvent`/`runResult`,
  cámara/`drawMap` con viewport (+0x5178..+0x518C), footprints flags=2.
- Cadencia real de `counter_a` (0x1ea100): nadie la incrementa dentro de
  libGameNDKLIB.so con un +1 localizable (32 xrefs, todas lecturas); puede
  venir del engine/JNI. Confirmar con Frida en dispositivo
  (`tools/run_frida.py`); hoy el port asume +1/frame.
- Enemigos/items/combate en el field (el pool y `spawnMonster` estan
  portados; falta el arbol de eventos del mapa).
