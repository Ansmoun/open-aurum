# Contrato del subsistema de MAPA

Fuente: desensamblado verificado de `libGameNDKLIB.so` (Ghidra 12.2).
**Convención de direcciones: todas las direcciones de este documento son
de Ghidra; ELF = Ghidra − 0x10000.** Cada afirmación cita la función y la
dirección donde se verificó. Estado: verificado byte a byte contra
`mapData_0/1/2/3.dat` y renderizado a PNG coherente (`tools/render_map.py`,
`docs/evidencia/map_{0,1,3}_floor.png`).

## 1. Archivos implicados

| Archivo | Papel | Evidencia |
|---|---|---|
| `res/mapData/mapData_%d.dat` | definición del mapa (278 mapas) | loadMap @0x35b6c |
| `res/tileSet/tileSet_%d.dat` | 2 bytes: `[n][x]`; `n` = primer índice de tile BLOQUEADO | loadTile @0x33358 |
| `res/resultimage/resultimage_%d.png` | ATLAS de tiles de 18×18, **10 columnas**; el suelo entero se compone desde él | loadTile (createImage ×2), createFullMap @0x49aa4 |

## 2. Parseo de `mapData_N.dat` (loadMap @0x35b6c)

Lector global: `readDataByte` @0x59a2c (1 B), `readDataShort` @0x59a50
(2 B **LE**); cursor y buffer en globals (buffer ptr = Ghidra 0x8945c).

Orden EXACTO de lectura (verificado contra los bytes reales):

```
[id=4][w][h]            3 bytes de cabecera (id siempre 4 en los 278 mapas)
resetMapBoard(this, w, h)         @0x3366c: w->+0x5155, h->+0x5156,
                                            pixelW=w*18 ->+0x5158, pixelH=h*18 ->+0x515a
[3 bytes sin usar]      (el motor los lee y descarta; en los archivos son [00][w][h])
[VV]                    tileset/atlas primario  -> struct +0x515c (u16)
capa1  : w*h bytes      tile(x,y) = byte en offset x*h + y
[3 bytes sin usar]
[id2]                   tileset/atlas secundario -> struct +0x515e (u16)
capa2  : w*h bytes      overlay; 255 = sin overlay
[3 bytes sin usar]
                        (limpia flags de capa3: byte en +0xD, stride 0x33)
[3 bytes sin usar]
capa3  : w*h SHORTS LE  capa de lógica/eventos
[3 bytes sin usar]
loadEvent(this)         resto del archivo = eventos (portado: event.c,
                        docs/contract_events.md)
```

Verificación con `mapData_1.dat` (4456 B, 32×32, VV=2, id2=3):
`7 + 1024 + 3 + 1 + 1024 + 3 + 2048 + 3 = 4113` bytes consumidos;
restan 343 B para `loadEvent`. Igual de exacto en mapData_0 (10017 de
20230) y mapData_3 (1553 de 2946).

OJO: `id2` NO es `VV + 1` en general (mapData_17: VV=4, id2=0).

## 3. Layout del struct de mapa (offsets desde el literal pool)

Literal pools verificados: 0x35e70–0x35ebc, 0x36158–0x361a4 (loadMap),
0x334d8–0x33510 (loadTile), 0x3368c–0x33698 (resetMapBoard),
0x33e0c–0x33e74 (drawMap), 0x49bc4–0x49bd0 (createFullMap).

| Offset | Contenido |
|---|---|
| `+0x00` | self-ptr: apunta al PROPIO board (lo escribe `newGameMapTile` @0x232f4; por eso los setters que derivan `*(board+0)` caen de vuelta en el struct, ver §7.6) |
| `+0x04` | imagen1 (atlas `resultimage_VV`) — `loadTile` hace `createImage(param_1+1, ...)` |
| `+0x08` | imagen2 (atlas `resultimage_id2`) — `createImage(param_1+2, ...)` |
| `+0x0C` | byte id de formato (4) |
| `+0x0D` | **flags por celda**, `flags[x][y]` en `+0xD + x*0x33 + y` (u8, stride 0x33) |
| `+0x0A36` | **capa1**, `u16[x][y]` en `+0xA36 + x*0x66 + y*2` (x ∈ [0,w), y ∈ [0,h)) |
| `+0x1E88` | **capa2**, mismo layout |
| `+0x32DA` | **capa3**, mismo layout (SHORTS) |
| `+0x5155` | w (u8) |
| `+0x5156` | h (u8) |
| `+0x5158` | pixelW = w*18 (short) |
| `+0x515A` | pixelH = h*18 (short) |
| `+0x515C` | VV (short) |
| `+0x515E` | id2 (short) |
| `+0x5178` | primera col visible (int) — ventana de cámara (drawMap) |
| `+0x517C` | inicio de filas a dibujar (int) |
| `+0x5180` | fin de filas/cols visibles (int) — setDrawLimit |
| `+0x5184` | fin de filas a dibujar (int) |
| `+0x5188` | x de pantalla del origen de objetos (int) |
| `+0x518C` | y de pantalla del origen de objetos (int) |
| `+0x519E` | cámara X (short) — publicada al global 0x89500 |
| `+0x51A0` | cámara Y (short) — publicada al global 0x89504 |
| `+0x51A6` | flag "redibujar fondo" (u8) |
| `+0x51A7` | `tileUsed[0x91]` (u8 ×145): capa3 marca tile id usado (`loadMap`: `*(this + 0x51a7 + v) = 1` para v < 0x91) |
| `+0x472C` | **grid de unidades**, `u8[x][y]` en `+0x472C + x*0x33 + y`: índice de slot de unidad (struct unidad = 0x1E0 B); 0x7F = libre |
| `+0x5238` | contador de lista de objetos/portales (u8) |
| `+0x523A` | entradas de 10 B: `[x:short][y:short][0:short][tipo:short]`; tipo=1 si la celda era 0xB4, tipo=2 si 0xB5. **0xB4 y 0xB5 comparten la MISMA lista** (los dos incrementan el contador de +0x5238) |

Globals (ancla Ghidra 0x89EB4): buffer del lector 0x8945C, cursor 0x89460,
imagen de suelo compuesta 0x8941C (la escribe `updateLoad`/`createFullMap`
y la leen `drawMap`/`createDetailMiniMap`), tabla `tileInfo` 0x89510 (5 B
por tile id: `[+0] footprint (i8), [+2] xoff (i8), [+3] yoff (i8), [+4]
flag sólido`; la llena `loadImageGameObject` @0x55d4c), arrays spawnX/spawnY
(capá3 = 0xB7, máx 20), tabla de triples de spawn con count 0x101.

## 4. Suelo: composición y dibujado

- `createFullMap` @0x49aa4 (se llama desde la máquina de carga, ver §7):
  limpia un buffer 1024×1024 (`GRP_FillBox(0,0,0x400,0x400)`) y por cada
  celda:
  1. `v = capa1[x][y]`; dibuja `GL_DrawSubImageFull(x*18, y*18, 18, 18,
     img1, (v%10)*18, (v/10)*18, ...)`.
  2. `v2 = capa2[x][y]`; si `v2 != -1` (como short) dibuja ENCIMA el tile
     `img2` igual. En la práctica capa2 solo contiene bytes (0..255);
     255 → tile (5,25), fuera de cualquier atlas → GL recorta → no se
     dibuja nada. Un valor < filas del atlas sí se dibuja (overlay).
  - El resultado queda en el global 0x8941C y `clearMapTile(this)` cierra.
- `drawMap` @0x33b3c: pinta esa imagen UNA vez con `GL_DrawSubImage`
  (recorte por cámara, sin tiling), luego recorre FILAS de arriba abajo:
  unidades (`drawUnit`, posición pixel `unit+0x92/+0x94` menos cámara,
  structs de 0x1E0 B, grid de unidades en +0x472C) y objetos de capa3
  (`drawMapObject`, structs de 0x10 B en tabla global, solo si
  `obj+4 != 0`; x avanza 18 px por columna). Z-order = orden de filas.
- **Los tiles son 18×18 top-down.** NO hay proyección isométrica
  (refuta hallazgos.md §11.5/§11.11).

## 5. Colisión (flags por celda)

Escritura:
- `loadMap` limpia flags a 0 (antes de parsear capa3) y luego, para cada
  `v = capa3[x][y] < 0x91` con `tileInfo[v*5+4] == 0`, marca `flags = 2`
  en las filas de footprint: desde `x - (fp/2 - 1)` hasta
  `x + fp - (fp/2 - 1) - 1` (fp = `(signed char)tileInfo[v*5+0]`).
- `loadTile` @0x33358 (se ejecuta DESPUÉS de loadMap, ver §7): para cada
  celda, `flags = 1` si `capa1 >= n(tileSet[VV])` o `capa2 >=
  n(tileSet[id2])`. `tileSet_%d.dat` = `[n][x]` (2 B).

Lectura:
- `checkPositionMove` @0x3369c: devuelve 1 (paso OK) si
  `flags == 0` (y la celda está en rango y el grid de unidades lo
  permite); `checkNextFieldMovePos` @0x3452c cancela el paso si devuelve 0.
- `checkDropObjOk`: exige `flags == 0` para soltar objetos.
- Con esta regla los mapas renderizados dan estructuras coherentes
  (mapData_0: 73.4% libre, pueblo con caminos; mapData_1: 76.1% libre,
  mazmorra de salas y corredores; mapData_3: 21.6% libre, paso de
  montaña en diagonal).

## 6. Capa3 (eventos) — semántica de valores (loadMap)

| Valor | Significado |
|---|---|
| `0xFFFF` (−1) | vacío |
| `< 0x91` | objeto de tile: marca `tileUsed[v] = 1`; si `tileInfo[v*5+4]==0`, marca flags=2 en su footprint |
| `0xB4` | objeto de lista: entrada `[x][y][0][1]` en la lista +0x523A; la celda pasa a 0xFFFF |
| `0xB5` | portal: entrada `[x][y][0][2]` en la MISMA lista; la celda pasa a 0xFFFF |
| `0xB7` | spawn de coordenadas: guarda (x,y) en los arrays globales spawnX/spawnY (máx 20) |
| `>= 0x91` | spawn de unidad: busca `v` en la tabla de triples `(id, charIdx, dir)` global (count 0x101); si hay match y `triple[1] >= 0`: `addNewUnit(triple[1], triple[2])` + `setUnitObjPosition(unit, x, y)`; la celda pasa a 0xFFFF. Solo si `param_3 != 0` |

La celda 0xB7 usa los arrays en `*(ELF 0x89514)` / `*(ELF 0x89518)`
(x e y, u16 c/u, máx 20 entradas, contador en `*(ELF 0x89370)`).

La tabla de triples está RESUELTA: `*(ELF 0x7951c)` → 0x101 records de
3 shorts @ELF 0xc2f5c (Ghidra 0xd2f5c, .data); spawnX/spawnY (slots ELF
0x79514/0x79518) apuntan a .bss (arrays runtime). Detalles y cobertura
contra los 278 mapas en `docs/contract_npc.md` §2. Port:
`port/src/npc.c`.

### 6.1 La tabla tileInfo (RESUELTO)

- Puntero estático @ELF `0x79510` (Ghidra `0x89510`) → tabla @ELF
  **`0xbaaca`** (Ghidra `0xcaaca`, en `.data`), `0x91` entradas × 5 B:
  `[fp i8][b1 i8][xoff i8][yoff i8][solid u8]`.
- **Nunca se reescribe en runtime**: las únicas xrefs al puntero son
  lecturas (`loadMap` @0x35d8e y `loadImageGameObject` @0x55d7e).
- `fp` = footprint/anchura. Solo con `fp >= 1` el objeto crea imagen
  (`loadImageGameObject`: `if (fp < 1) skip`). Con la tabla real, TODOS
  los ids presentes en mapData_0/1/3 tienen `fp >= 1` ✓.
- `solid` (`+4`): loadMap marca flags=2 **solo si `solid == 0`**. Los
  ids con `solid=1` (25, 46-49, 90, 97-99, 125, 132, 144: árboles
  grandes / decoración que sobresale) NO bloquean.
- Footprint (loadMap): marca `fp` tiles horizontales empezando en
  `x - (fp/2 - 1)` (quirk: con `fp == 1` marca solo `x+1`).

### 6.2 Dibujado de objetos (drawMapObject @0x56094, loadImageGameObject @0x55d4c)

- Imagen: `res/objImage/objImage_%d.png` (fmt @Ghidra 0x86d42) — PNG
  completo, NO atlas (createImage directo). La objlist se indexa POR ID
  (`base + v*0x10`, base = `*(ELF 0x89420)`): un struct compartido por
  todas las celdas con el mismo id.
- Struct 0x10 B: `[+0 id][+4 image handle][+8 xoff][+12 yoff]`.
- Offsets px (loadImageGameObject):
  `xoff = (adj >> 1) * 18 + tileInfo[v*5+2]`,
  `yoff = tileInfo[v*5+3] - imgHeight + 18`,
  con `adj` = `0` (fp 1), `fp−2` (fp 2-4), `fp−4` (fp 5), `fp−6` (fp 6),
  luego `adj = max(adj, 0)`.
- drawMap itera capa3 POR FILAS (z-order por Y): para fila y,
  columnas x con offset de celda `x*0x66 + y*2` (column-major, stride
  fijo 51) y dibuja `drawMapObject(obj, winX + x*18, winY + y*18)` solo
  si el id `< 0x91` y el handle de imagen `!= 0`.
- Camino por defecto de drawMapObject: sombra opcional
  (`drawObjectShadow(img, x, y-6)` si el byte global `*(ELF 0x89350) < 2`)
  + `GRP_DrawImage(img, x+xoff, y+yoff, 0, 0)`.
### 6.3 Casos especiales de drawMapObject — PORTADO (port/src/objdraw.{h,c})

Golden: `tests/objdraw_test.py` — traza de ops GRP, 4.856 checks, 0 fallas
(238 casos: 36 ids x 6 pares de counters + humo + shadow_type 0/2 + gate).
El port emite las llamadas GRP como trazas (orden, offsets, alphas);
la identificacion de los PNG de efectos queda abierta (6.4).

Globales (slots GOT del binario; base r5 = 0x79eb4, pc SIN alinear —
ver hallazgos 20.7; los valores 0x1066b0/0x10fb34/0x106408/0x10673c/
0x11bbec/0x10fb20 de la primera resolucion eran ERRONEOS por alinear pc):
| global | direccion ELF | papel |
|--------|---------------|-------|
| counter_a (= aux_a) | 0x1ea100 | par de drawMapObject/drawObjectAnimation/drawSmokeAnimation (pulsos/bobbing/id 99). 0x1066b0 es el indice del popup de notices, NO este counter |
| counter_b (= aux_b) | 0x10fdb0 | **+1 al final de CADA drawMapObject completado** (los returns tempranos no incrementan); tambien entra en la suma de animacion |
| shadow_type | 0x106730 (byte) | <2 dibuja sombras; ==2 ademas EXCLUYE overlays de ids 5/10/0x35/0x4e/0x4f |
| gate | 0x106980 (byte) | id 0x30 no dibuja si es 0 |
| tabla offsets | 0x7d900 (6 ints: 0,1,2,1,0,-1) | variante 0x84/0x85: `y += tabla[(ca%12)/2]` (bobbing) |
| tabla playing | ptr @0x11c670 | `res/img/playing/playing_%d.png` (74 imgs, loadPlayingImgs @0x603cc): handles +0xD4=53, +0xD8=54, +0xDC=55, +0xE0=56, +0xEC=59, humo +0xD0=52 |
| tabla efectos | ptr @0x11c62c | `res/img/effects/effects_%d.png` (17 imgs, loadCombatEffectImgs @0x6048c): a18 = idx 6 (effects_6.png) |

Auxiliares:
- `drawObjectShadow` @0x45f10: `GRP_SetColor(0); GRP_SetAlpha(0x7d);
  GL_DrawShadowImage(x, y-6, w, h, img, 0, 1, 0)` (silueta negra alpha 125).
- `drawObjectAnimation` @0x45f58: `idx = (aux_a + aux_b) % period;
  GRP_DrawSubImageEX(x, y, w, h, img, w*idx, 0, 0, p7, p8)`.
- `drawSmokeAnimation` @0x45fa8: `idx = ((aux_a+aux_b) % 24) / 4` (0..5,
  >4 sin dibujo); imagen = *(0x11c670+0xd0); sub-imagen 62x52 con
  srcX = 0/0x3e/0x7c y deriva (0,0), (0,-15), (0,-30), (-5,-40, alpha 150),
  (-10,-50, alpha 100).

Despacho por id (`drawMapObject` @0x46094; x/y ya incluyen xoff/yoff):
| id | comportamiento |
|----|----------------|
| sin imagen | return inmediato |
| sombra | todos MENOS ids <0x15 (sin sombra... salvo <=0x14 que SI), {0x18,0x19}, {0x84,0x85}, y los ids 0x2e-0x30/0x15 del grupo <0x31; condicion exacta en objdraw.c |
| 0x2e (46) | pulso: `v=(ca+cb)%24/3` (>5 -> 8-v); `alpha=255-v*26`; `IMGEX(img, x, y+v+1, 0, 7, 1)` |
| 0x2f (47) | `drawObjectAnimation(img, x, y, 11, 44, 3, 7, 1)` |
| 0x30 (48) | si gate==0: return; si no: `drawObjectAnimation(img, x, y, 53, 77, 3, 0, 1)` |
| 0x84/0x85 | `IMG(img, x, y+tabla[(ca%12)/2])`; `alpha=200-((ca+cb)%28 invertido)*5`; `SCALE(-3)`; overlay a18 en (x+9, y+14) |
| 0x18 (24) | `anim(img,x,y,13,23,3,0,1)`; `alpha=255-((ca+cb)%4 con 3->1)*50`; overlay dc en (x+6, y+13) |
| 0x19 (25) | `anim(img,x,y,46,51,3,7,1)` |
| 0x15 (21) | `anim(img,x,y,9,62,3,0,1)` |
| defecto | `IMG(img, x, y)` + overlays: id 5 (anim d8 en x+3,y-31 + alpha + dc x+16,y-11), id 10 (d4, x+4,y-32 + dc x+17,y-12), id 0x35 (d8, x+4,y-35 + dc x+17,y-15), id 0x4e (d4, x+5,y-29 + dc x+18,y-9), id 0x4f (d4, x+5,y-32 + dc x+18,y-2); alpha comun `v=((ca+cb)%12)/3 (3->1); 255-v*50` |
| 0x58 (88) | `alpha=v`; `IMGEX(e0, x+4, y+37, 4,7,1)`; `alpha=v` de nuevo; `IMGEX(e0, x+36, y+22, 4,7,1)` |
| 0x5a (90) | humo en (x+86, y) |
| 0x61..0x62 | humo en (x+38, y) |
| 99 (0x63) | si `ca%42 > 5`: return sin tick; fase = `ca%6`; 6 sub-imagenes de `*(struct+0xec)` con (w,h,srcX,dx,dy) = (6,11,43,8,70), (9,8,49,8,72), (10,6,58,8,74), (14,10,0,62,61), (17,14,14,62,62), (12,11,31,69,68) |

`GRP_DrawImageEX(img, x, y, p4, 7, 1)` y `GRP_DrawSubImageEX(..., p7, p8)`:
p4/p7/p8 con valores 0/4/7/1 — semantica de los flags GRP sin mapear
(probables flag/alpha-src/scale); quedan como ops crudas en la traza.

### 6.4 Abiertos de drawMapObject

- [CERRADO] PNG de overlays identificados (ver 6.6): tabla playing
  (`res/img/playing/playing_%d.png`, global 0x11c670) y tabla de efectos
  (`res/img/effects/effects_%d.png`, global 0x11c62c).
- Quien incrementa counter_a (0x1ea100) y aux_b (0x10fdb0)
  (0x10fdb0) fuera de drawMapObject (tick de escena).
- Semantica exacta de los flags de GRP_DrawImageEX / DrawSubImageEX.
- Casos especiales (pendientes, usan `drawObjectAnimation`, alpha
  dependiente del tick global `*(ELF 0x89250)` y de la unidad jugador
  @`*(ELF 0x892D4)`): ids 5, 10, 21, 24, 25, 46 (0x2e, pulso alpha), 47,
  48, 53, 78, 79, 88 (0x58, bobbing), 132-133 (0x84/0x85, bobbing
  vertical), y posiblemente más allá de 99.


### 6.5 loadEvent @0x34584 (formato, RESUELTO el parser)

- Al final de mapData: `[count u8]` → `map+0x5368` = count; luego
  count × `[n u8][n × u16 LE]`, cada evento escrito en el record
  `eventos_base + i*0x100` (globals: base = `*(ELF 0x89494)`).
- Record de evento (0x100 B): `+0x0C` u16 = nº de condiciones;
  condiciones desde `+0x10`, 20 B c/u: `[type u16 @+0x10][B u16 @+0x12]
  [op u16 @+0x18][A u16 @+0x1e]` (campos no usados entre medias);
  la entrada `count` (tras las condiciones) es la ACCIÓN:
  `runResult` @0x362ec lee su campo B (`+0x12`) − 3 = id de acción
  (jump table @0x36358). Verificado con mapData_1: 6 eventos,
  343 B consumidos exactos; acciones = [0, 6, 6, 6, 6, 6].
- `checkEvent` @0x34890: ops 0-5 = `==, !=, <, <=, >, >=`; tipos de
  condición 3 (flag global), 4 (getStatusValue), 6 (item en inventario),
  8, 0x11 (tiempo), 0x12, 0x16, 0x19, 0x1a, 0x1b (nivel de
  equipamiento/alerta), 0x22. Ejecución: `runEventOneLine` @0x375b8
  compara 6 u16 de un trigger (map + `param_2*0xC`) contra una tabla
  global de patrones y lanza `runResult` por cada evento que matchee.
- SEMÁNTICA de los tipos/op (qué tabla global toca cada tipo):
  pendiente de enumerar campo a campo.

### 6.6 Overlays de drawMapObject: PNG identificados (CERRADO, Sesion 5e)

- **loadPlayingImgs @ELF 0x603cc** (Ghidra 0x703cc): bucle i = 0..0x49
  (74 imagenes); si `tabla[i] == 0`, `sprintf(buf, fmt, i, ...)` y
  `createImage(&tabla[i], buf)`. Tabla = `*(ELF 0x11c670)`, buffer global
  @0x10675c, selector de dispositivo byte @0x106978.
  - Formato general (pool @0x60414 -> .rodata 0x7733b):
    **`res/img/playing/playing_%d.png`**.
  - Para i == 0x49 (73) y 0x46 (70) el sufijo depende de *(0x106978):
    1 -> `playing_%dK.png` (0x772fb), 2 -> `playing_%dJ.png` (0x7731b),
    otro -> `playing_%d.png`.
  - liberado por freePlayingImgs @0x60455.
- **loadCombatEffectImgs @ELF 0x6048c** (Ghidra 0x7048c): i = 0..0x10
  (17 imagenes), tabla = `*(ELF 0x11c62c)`, formato (0x7735a):
  **`res/img/effects/effects_%d.png`**; liberado por
  freeCombatEffectImgs @0x604d1.
- Mapeo de handles usados por drawMapObject (indice = offset/4):

| campo (offset en tabla playing) | indice | PNG | usado por |
|---|---|---|---|
| +0xD0 | 52 | `playing_52.png` (186x52) | humo (drawSmokeAnimation): 3 frames de 62 px (62x3=186 exacto) |
| +0xD4 | 53 | `playing_53.png` (75x42) | overlays de ids 0x4F/10/0x4E: anim w=25 x 3 frames (75 exacto) |
| +0xD8 | 54 | `playing_54.png` (78x42) | overlays de ids 5/0x35: anim w=26 x 3 (78 exacto) |
| +0xDC | 55 | `playing_55.png` (54x54) | segundo overlay (con alpha pulsante) de ids 5/10/0x35/0x4E/0x4F y del caso 0x18 |
| +0xE0 | 56 | `playing_56.png` (20x20) | caso 0x58 (doble draw) |
| +0xEC | 59 | `playing_59.png` (68x14) | id 99: 6 sub-imagenes; rects caben en 68x14 |
| tabla efectos +0x18 | 6 | `effects_6.png` (58x130) | caso 0x84/0x85 (bobbing vertical) |

- Evidencia dimensional: los anchos de frame de la tabla del port
  multiplicados por el nº de frames coinciden EXACTO con el ancho del PNG
  (75 = 25x3, 78 = 26x3, 186 = 62x3), y los rects del id 99 caben en
  playing_59. El traza golden (objanim) ahora emite `FILE <png>` antes de
  cada op que dibuja un overlay (5808 checks, 0 fallas).

## 7. Transito de zonas (RE 2025, sesion zonas; addr ELF, Ghidra = ELF + 0x10000)

CORRECCION sobre esta seccion (re-verificacion asm completa con jumptables
resueltas): el despachador es `updateGamePlaying @0x55718` (Ghidra 0x65718)
y la maquina de carga son los PASOS 1..8 (el resumen antiguo decia 0..7 por
un desfase del `subs #1`). Todo el camino modo 0 esta portado 1:1 en
`port/src/zone.c` con golden (`tests/zone_golden.c` + espejo Python, 15/15).

### 7.1 Despachador de modo @0x55718

- `mode` u8 @0x110f01 (GOT 0x79374). `cmp #6; bhi` -> epilogo @0x55df4.
- Jumptable u16 @0x55734 (base = bl+4): modo 0 -> 0x55742 (maquina de
  paso), 1 -> 0x55b4a (playing), 2 -> 0x55cfc, 3/4 -> 0x55df4,
  5 -> 0x55bec, 6 -> 0x55d9e. Solo el modo 0 vive en zone.c.

### 7.2 Maquina de recarga (modo 0): pasos 1..8

Switch con `(s8)paso - 1`, jumptable u16 @0x5575a; casos 1..8; cola comun
@0x55b40 (`paso++` u8, UN paso por frame; con paso-1 > 7 solo incrementa):

| paso | target | contenido |
|------|--------|-----------|
| 1 | 0x5576a | clearAllUiEffects @0x4b4b4; getGameReadyStatus @0x479f0: 0 -> setNewUnitAndItem @0x4d76c, 1 -> loadData((s8)*0x10edf1) @0x4d9b0; freeObject @0x47330; clearDropItem @0x4e038; clearFieldAllUnit(0) @0x47a54; **clearMapTile(board) @0x23300** (NO createDetailMiniMap); tick=0 |
| 2 | 0x557ae | tick=0; `loadMap(board, nextFieldMap, 1)` @0x25b6c |
| 3 | 0x557c8 | tick=0; loadTile(board) @0x23358 |
| 4 | 0x557d8 | tick=0; @0x606a0 (loadGamePlayingImgs) |
| 5 | 0x557e4 | tick=0; loadObject @0x472a4; eventGateCheck @0x24658 |
| 6 | 0x557fe | tick=0; loadFieldEnemy @0x47ab8 |
| 7 | 0x5580e | setAllUnitPosition @0x474a0; setCamera(board, 2, -1, 3, (s8)*lider) @0x23fe4 + updateCamera @0x24098; cur=next (strh); setCanUseSkillMap(cur) @0x4f3e0; cur==0 -> @0x65f80 (INDEX "shopItemSet", dudoso); MAP_DATA[cur].+0x16==5 -> tmpElement = getRandom(4)+1; putEvent(2,4,0,0); checkHaveEvent -> runEvent; questEmoticonCheck @0x24e74; createDetailMiniMap(1) y (0) @0x394e0; dialogTableInit(cur*0x31 + *(0xbad9f)) @0x4bf24; stores: s16@0x10698c=-1, u8@0x10fee0=0xff, @0x5aeb4, u8@0x106731=0xff, s32@0x11c41c=1, u8@0x10fddc=0; resetGrenade @0x4b9d8; checkMoreFieldSpawn @0x55204; loop party 0x558ea..0x55978 (recoloca/dropea units del array de punteros) |
| 8 | 0x559cc | paso=8; checkAutoLootItem @0x4f070; **setGameStatusGamePlaying(1) @0x4a8c4** (restaura playing); fn_49f5c != 0 -> putNewAlert(1, 0x15); doble fn_50d90 (getCashDungeonPlayStruct @0x50d90): si (s8)*p == 1 -> *p2 = 2, setGamePlayStatus(2) @0x22850, setGameStatusGamePlaying(1), startEventPlayTime(0xe1<<3 = 0x708) @0x261a8, *0x7d01c = 0xe1<<6 = 0x3840 (o 0x4650 si *0x1062e8 != 0), putEvent(2,0x1a,0,0); si s16@0x106744 == 1 -> =2, startEventPlayTime(0x96<<3 = 0x4b0), putEvent(2,0x1c,0,0); si s16@0x106744 == 2 && MAP_DATA[cur].+0x16 == 5 && s16@0x110a1c == cur && u8@0x110a12 == 0 -> fn_46df8(MAP_DATA[cur].+6, 1) -> r4, fn_1ad7c(s16@0x110a1a, s16@0x110a18, (s8)r4) [str 0x771d4], dropUnit(board, tx, ty, (s8)r4, 1) @0x238cc, fn_58df0(r4, 0xa) @0x58df0; bloque final 0x55ae4..0x55b3e (parcial: reposicion party + auto-walk): si u8@0x106739 != 0 && u8@0x106738 == 0 && fn_34614() != 0 && *0x106734 - *0x110f03 > 0xc8 -> fn_4cfb8((s8)*0xb875c) [rodata 0x75], fn_494b4, fn_58a20(0x1b, *0x106738), fn_48ff8(0, 0xaaaaaa) [str 0x7689b], *0x106734 = *0x110f03; SIEMPRE u8@0x106738 = 0 al final |

`loadMap` (paso 2) ANTES que `loadTile` (paso 3): por eso los flags=1 de
rango de loadTile sobreviven (loadMap ya limpio los flags al parsear).

### 7.3 setGameStatusGamePlaying @0x4a8c4 (COMPLETA)

`r3 = (modo != 0 && modo != 2) ? modo : *(u8*)0x110f00` (status aux,
GOT 0x79378); switch (p); TODOS los casos escriben `*status_aux = r3`:

| p | target | stores + llamadas |
|---|--------|-------------------|
| 0 | 0x4a932 | modo=0; u8@0x10674b=8; paso=0; BGM_StopMusic @0x7c124; stop @0x68b48; s32@0x11c3fc=-1; u8@0x10fb20=getRandom(0x42) @0x7baf4; setGameReadyStatus(2) @0x579e0 |
| 1 | 0x4a90a | modo=1; u8@0x110f05=8; u8@0x10674a=0; s32@0x11c41c=1; u8@0x10fddc=0; GL_SetFontType @0x7c278 |
| 2 | 0x4a9d8 | modo=2; fn_4a77c |
| 5 | 0x4a978 | modo=5; s32@0x110a34=0x1e; fn_58a20(0xc, 0) |
| 0xa | 0x4a96c | si s32@0x10fdc8 == 3 -> salta a 0x4a8e0 con r5=1 = switch(1); si no modo=0xa |
| 0xb | 0x4a98c | modo=0xb; *(s32*)*(0x79a50)=0 (ptr 0xc4d9e); fn_70280(0, str 0x76fcc) + fn_70280(1, str 0x76fe1) @0x60280; fn_58a20(9, 1) |
| 0xc | 0x4a9bc | modo=0xc; u8@0x10fdcc=0 (GOT 0x79b0c; DISTINTO de 0x10fddc); *(u8*)*(0x79a4c)=0 (ptr 0xc42a9); *(s32*)*(0x79a50)=0 |
| default (3/4/6..9) | 0x4a906 | modo = p |

### 7.4 Teleport (accion 11 de runResult) @0x2639a..0x26462

- C != 0 -> `bl 0x27582` = continue (la cola del loop, NO una llamada).
- `nextFieldMap = (s16)op` @0x263b6.
- `removeUnitPosition(board, cPtO(px), cPtO(py), (s8)lider[0])` @0x23598
  (lider = *(0x79318) = 0x11181c; byte 0 = id del pool, px/py +0x92/+0x94).
- `lider.px = cOtP(tile_x)`, `lider.py = cOtP(tile_y)` (cOtP = v*18+9
  @0x60d04) @0x263f8/0x2640c.
- Si `cur == next` (mismo mapa): `dropUnit(board, cPtO(px), cPtO(py), uid, 0)`
  @0x26454 **leyendo los px/py YA actualizados** (quirk: cPtO(cOtP(D)) != D
  para D negativo) + `setGameStatusGamePlaying(1)`.
- Si no: `setGameStatusGamePlaying(0)` = maquina de recarga.
- Port: `zone_teleport` en zone.c; hook `on_teleport(ev, op, D, A)`.

### 7.5 Warp-gate (case 7 de runResult, C==0x11) @0x26adc..0x26b1e

`warp_gate` u8 @0x106980 (GOT 0x7957c): si == 0 -> continue; si no:
`nextFieldMap = *(s16*)0x106986` (GOT 0x79580), `lider.px = *(s16*)0x106984`,
`lider.py = *(s16*)0x106982` (GOT 0x79584/0x79588; PIXELES DIRECTOS, sin
cOtP), `warp_gate = 0`, `setGamePlayStatus(2) @0x22850`,
`setGameStatusGamePlaying(0)`. Los escritores de los globals de warp viven
en la ruta checkAndDo (sin portear); Port: `zone_warp_gate` expuesto en
zone.c, sin cablear aun en el demo.

### 7.6 Ciclo de vida del board: newGameMapTile / newGameMap / clearMapTile (u203, 2026-12-15 sesión 2)

Board = `fieldMap`, struct @ELF 0x116508 (puntero en los slots GOT 0x7941c y
0x79420, R_ARM_RELATIVE → 0x116508 ambos; ver contract_combate §globals).
Los offsets citados abajo son campos de ese struct (tabla §3).

- **newGameMapTile 0x232f4..0x232fe** (12 B): `*(u32*)tile = world;
  tile[+4] = 0; tile[+8] = 0`. Caller ÚNICO (barrido BL): `newGameMap`
  @0x23554.
- **newGameMap 0x23510..0x23558** (r0 = board): pone a 0 las 9 halfwords
  +0x5192/+0x5194/+0x5196/+0x5198/+0x519a/+0x519c/+0x519e (cámara X,
  ldrsh @0x2359a en removeUnitPosition)/+0x51a0 (cámara Y)/+0x51a2 (pools
  @0x2355c..0x23584, literales de struct NO slots), el byte +0x51a6 (flag
  "redibujar fondo", pool @0x23588) y las 4 words +0x5368 (count de
  eventos)/+0x536c/+0x5370 (tail)/+0x5374 (match_count) (pools
  @0x2358c..0x23594; nombres según contract_events §6.5). Cierra con
  `newGameMapTile(board, board)` @0x23554 — QUIRK: el campo +0x00 del board
  queda apuntando al PROPIO board y +0x04/+0x08 (handles de atlas
  imagen1/imagen2) a 0. Caller ÚNICO (barrido BL): `updateLoad` @0x22bd4
  (arg = `*(r4 + 0xfffff56c)` con base GOT r4 = 0x79eb4 → slot 0x79420 =
  fieldMap).
- **clearMapTile 0x23300..0x23350** (r0 = board):
  1. `*(s16*)(*(board+0x00) + 0x515c) = -1` @0x2330a (literal 0x515c en
     pool @0x23350 — offset de struct, NO slot): invalida el tileset
     primario VV (§3). Gracias al self-ptr de +0x00, `*(board+0)` == board.
  2. Libera los atlas imagen1 (board+0x04) e imagen2 (board+0x08) con
     `GL_DestroyTexture 0x6cc84` + null (@0x23312-0x2331c y
     @0x2331e-0x2332a; los mismos handles que crea loadTile §2).
  3. `GRP_SetBufferEffect(0, 0, 0, 0, 0, 0, -1, -1, -1)` @0x23340
     (r0..r3 = 0 @0x2332c-0x23334; stack: sp+0/sp+4 = 0, sp+8/0xc/0x10 = -1
     @0x23336-0x2333a): reset del efecto de buffer de GRP.
  4. `*(u32*)0x10670c = 0` @0x2334c (slot 0x79458 → 0x10670c,
     R_ARM_RELATIVE): MISMA global que ponen a 0 `freeObject` @0x4734e,
     `returnUnitToPool` @0x46dae, `freeCutSceneImage` @0x471f8,
     `freeOpenImgs` @0x603b8 y `freePlayingImgs` @0x60478 (xref del slot
     0x79458: 13 refs) — flag/contador de estado de objetos de escena;
     papel exacto pendiente (§8).
  - `GRP_SetBufferEffect` **0x69788..0x697b0** (INDEX/Ghidra 0x79788,
    "no aplica" en SUBSISTEMAS): setter puro de 9 campos del record de
    efecto `*(slot 0x79df4)` (R_ARM_RELATIVE, valor en reposo 0x1d6434 =
    placeholder; lo inicializa `GRP_Init` @0x6995c en runtime): byte arg5
    →+0x00 (ldrb @0x6978c), arg6 →+0x04 (@0x69796), arg7 →+0x08 (@0x6979e),
    arg8 →+0x0c (@0x697a4), arg9 →+0x10 (@0x697aa), r0 →+0x14, r1 →+0x18,
    r2 →+0x1c, r3 →+0x20 (@0x69794-0x697a2). Verificado con el cuerpo
    completo 0x69788..0x697ae.
  - Callers de clearMapTile (barrido BL, 3): `updateGamePlaying` paso 1
    @0x557a0 (arg = `*(baseGOT − 0xa94)` = slot 0x79420 = fieldMap; §7.2),
    `createFullMap` @0x39bba (arg = param_1 board — cierra la composición
    del suelo §4) y `updateLoad` @0x22ca0 (arg = *(0x79420)).

### 7.7 clearLocalBitmap 0x1b460 (u203)

0x1b460..0x1b484 (0x25 B). Con r0 = referencia local JNI (jobject del
bitmap):

1. `vm = *(slot 0x1062d8)` @0x1b46a (literal 0xeae6c + pc; slot en .bss,
   SIN reloc — lo escribe la inicialización JNI en runtime) y
   `env = *(slot 0x791ec)` @0x1b46e (literal 0x5dd7c + pc; R_ARM_RELATIVE,
   valor en reposo 0x202620 = placeholder).
2. `vm->vtable[0x10](vm, env, 0)` blx @0x1b478 (r1 = env por VALOR) —
   preámbulo común a TODA la familia JNI_* (43 refs al slot 0x1062d8:
   JNI_CreateImage @0x1b492, JNI_CreateSubImage @0x1b53e,
   JNI_GetResourceData @0x1bf05, getUTFSTR @0x1bde2, ...). El offset 0x10
   es el de `AttachCurrentThreadAsDaemon` en JNIInvokeInterface, pero r1 =
   env (no &env) no matchea la firma estándar y el objeto además guarda
   datos en +0x04 (JNI_CreateImage lee `*(helper+4)` @0x1b4c4): es un
   helper propio del motor. HIPÓTESIS funcional (contract_jni.md): ensure-
   attach/validación de env; la secuencia de llamadas es 1:1 verificada,
   la identidad del método queda PENDIENTE (§8).
3. `env->vtable[0x5c](env, obj)` blx @0x1b482 = **DeleteLocalRef(env, obj)**
   — offset 0x5c verificado idéntico en `setSecurityKey` (DeleteLocalRef
   @0x1c7f4, SUBSISTEMAS).

Papel: tras crear la textura GL desde un bitmap JNI, libera la referencia
local del bitmap. Callers (barrido BL, 11): los 10 `checkAndCreate*` del
paperdoll (Helmet @0x43700, Head @0x43900, Body @0x43afe, Sword @0x43d1e,
Shield @0x43f5c, Armor @0x4417c, Righthand @0x44398, Lefthand @0x445d8,
Boots @0x447fe, Etclayer @0x44a1c) y `GL_MakeTexture` @0x6ca28.

### 7.8 checkGatePos 0x47364 (u204, 2026-12-15 sesión 2)

0x47364..0x47482. r0 = unit (el héroe). Caller ÚNICO (barrido BL):
`setAllUnitPosition` @0x4754e — secuencia ya citada en
contract_unidades.md ("Luego checkGatePos(0x47364)(unitIndex[0])").

1. Copia 16 B de la tabla de gate-ids u32 @ELF 0x7785c a sp+0x28
   (base = literal 0x304d0 + pc → slot tabla @0x77840, +0x1c → 0x7785c;
   ldm r3!,{r0,r4,r5} + ldr @0x47374-0x4737c). Entradas:
   **{2, 3, 1, 0x07050301}** — las 3 válidas son ids de dirección; la 4ª
   es basura de padding (ver QUIRK final).
2. tx = cPtO 0x60d10(unit[+0x92]) → sp+0x1c @0x47388-0x4738e;
   ty = cPtO(unit[+0x94]) → sp+0x18 @0x47394-0x4739c.
3. board = *(slot 0x79420) (literal 0x3209c + pc @0x47380-0x47384) =
   fieldMap 0x116508; hero = *(0x11181c) (slot 0x79318, literal 0x31f74 +
   pc @0x473a0-0x473a4); type = (s8)hero[0].
4. `checkPositionMoveO 0x23728(board, tx, ty, type, 1)` @0x473b8:
   - si != 0: lee capa3[tx][ty] = `ldrsh [board + (tx*0x33 + ty + 0x196c)*2,
     +2]` @0x473d0-0x473e4 (base efectiva +0x32DA = capa3, §3). Si
     != 0xC8 → return (hero quieto). Si == 0xC8 (está SOBRE un tile de
     portal) → paso 5.
   - si == 0 (celda actual no transitable) → paso 5.
5. Loop sobre las 3 direcciones (pares (s8 dx, s8 dy) @ELF **0x7d8d2** via
   slot 0x7999c, indexados id*2 @0x473f2-0x473fa): id2 = (0,-1) ARRIBA,
   id3 = (1,0) DERECHA, id1 = (-1,0) IZQUIERDA — en ese orden:
   nx = tx+dx, ny = ty+dy @0x473ec-0x47404; descarta ny < 0 (bmi @0x47406),
   nx < 0 (@0x47408-0x4740a), nx >= (s8)board[+0x5155]=w (@0x4740c-12),
   ny >= (s8)board[+0x5156]=h (@0x47414-0x4741c);
   `checkPositionMoveO(board, nx, ny, type, 1)` @0x47432 == 0 → descarta;
   capa3[nx][ny] == 0xC8 (otro portal) → descarta (@0x4743a-0x47450).
   ÉXITO @0x47452-0x47478: unit[+0x92] = cOtP 0x60d04(nx) (v*18+9, strh
   @0x4745c); unit[+0x94] = cOtP(ny) @0x47468;
   `setUnitDirection 0x58de8(unit, getMiniDirectionOld 0x60d9c(gateId))`
   @0x4746c-0x47474 (getMiniDirectionOld = (s8)((id<<25)>>25), u197 —
   este call-site ya figuraba en su fila de SUBSISTEMAS); return.
   QUIRK: la 4ª entrada (0x07050301) indexaría 0x7d8d2 + 0x0E0A0602, fuera
   del .so — inalcanzable mientras una de las 3 direcciones sea válida;
   un héroe encerrado sin salida en las 3 crashearía el original.

### 7.9 portalVisitCheck 0x47a04 (u204)

0x47a04..0x47a40, sin args. Tabla de 9 portales @ELF **0xc3562**
(9 records × 3 B: `[s8 mapId][b1][b2]`; volcado completo:
(00,0f,1f) (09,10,20) (14,0c,08) (1c,1f,2b) (2f,06,1f) (35,1e,0e)
(45,1f,2a) (58,29,06) (68,0d,10) → mapIds {0, 9, 20, 28, 47, 53, 69, 88,
104}):

```
for i in 0..8:
    si (s8)PORTALS[i].map (ldrsb [r3], r3 = *(slot 0x7955c) = 0xc3562,
       r3 += 3 por iteración @0x47a3a)
       == (s16)currentFieldMap 0x110efe (ldrsh *(slot 0x79324) @0x47a16;
       globals.md u44):
        visited[i] = 1  (array 9 bytes @0x1164fe via slot 0x79864, strb
                         @0x47a2c)
        *(u8*)(*(slot 0x79360)) = i  (byte @0x1164fd, strb @0x47a34)
        return
```

Sin match → no hace nada (recorre los 9). Los campos b1/b2 de los records
no se usan AQUÍ (HIPÓTESIS: coords del portal en el mapa destino; verificar
con los handlers de runResult que la llaman). Callers (barrido BL, 3):
`runResult` @0x266fe y @0x2676a (dos acciones del jump table,
contract_events §5) y `gameMenuPaint` @0x43370.

### 7.10 pushFootStep 0x2507c (u204)

0x2507c..0x2515a. Sin args. Da el paso de avance al LÍDER (remove de la
celda vieja + avance px/py + set en la celda nueva del grid de unidades).
Caller ÚNICO (barrido BL): `runResult` @0x2677e — el MISMO handler que
llama portalVisitCheck (@0x266fe/@0x2676a, §7.9).

1. `leader = *(0x11181c)` (slot 0x79318); `dir = getRotateDirection
   0x60dfe((s8)leader[+0x97], 4)` → sp+0x0c @0x2508c-0x25096 (facing del
   líder; getRotateDirection PORTADA en move.c).
2. `st = (s8)leader[+0x96]` @0x25098-0x2509e:
   - st == 2: si `(u8)**(slot 0x794c8) > 0x7f` (byte @0x10ff6d, sin
     nombre en globals.md) → `dir = getRotateDirection((s8)**(0x794c8), 4)`
     @0x250b2 y dist = 0x24; si no dist = 0x12. En ambos:
     `setUnitStatus 0x58df0(leader, 0)` @0x250be.
   - st == 0xb: `setUnitStatus(leader, 0)` @0x250ce y dist = 0x24.
   - resto: dist = 0x12 (0x12 = 18 px = 1 tile; 0x24 = 2 tiles, carrera).
3. tx = cPtO 0x60d10(leader[+0x92]) → sp+0x14; ty = cPtO(leader[+0x94])
   @0x250dc-0x250ec.
4. `removeUnitPosition 0x23598(*(0x79420) = fieldMap, tx, ty, (s8)leader[0])`
   @0x25100 — libera la celda vieja del grid (u203 §7.6: pone 0xff si
   coincide el tipo).
5. Avance con la tabla directionResult **0x7d8c0** (slot 0x79490, ya
   documentada u158; pares (s8 dx, dy) indexados dir*2):
   `leader[+0x92] = (u16)(px + dx*dist)` @0x25104-0x25124 (lsls/lsrs u16
   explícito); `leader[+0x94] = py + dy*dist` @0x25126-0x25136.
6. ntx = cPtO(leader[+0x92]), nty = cPtO(leader[+0x94]) @0x25138-0x25146;
   `setUnitMapObjPosition 0x235d0(fieldMap, ntx, nty, (s8)leader[0], 1)`
   @0x25154 (PORTADA, SUBSISTEMAS 0x235d0; u203: escribe type en
   celda[+4] del grid si cond!=0 o celda libre).

### 7.11 drawMapBox 0x392ec + drawMapBoard 0x3931c (u206, 2026-12-15 sesión 2)

- **drawMapBox 0x392ec..0x39316** (r0=x, r1=y, r2=w, r3=h):
  `GRP_SetColor 0x69228(0xfffe3)` @0x392f8 (pool @0x39318, literal) y
  `GRP_FillBox 0x69370(x+0xb, y+0xb, w-0x16, h-0x16, 0, 0)` @0x39312 —
  pinta el interior del recuadro dejando un margen de 11 px sin pintar
  (el marco lo dibuja drawMapBoard encima).
- **drawMapBoard 0x3931c..0x394ce** (r0=x, r1=y, r2=w, r3=h), trazado
  completo, TODOS los rects verificados:
  1. `GRP_SetColor(0)` @0x3932a; `GRP_SetAlpha 0x69230(0xd8)` @0x39330;
     4 franjas translúcidas (alpha 216, re-set por franja):
     FillBox(x, y+3, w, 0xc) @0x39346 · FillBox(x, y+h-0xf, w, 0xc)
     @0x39362 · FillBox(x, y+0xf, 1, h-0x1e) @0x39382 ·
     FillBox(x+w-1, y+0xf, 1, h-0x1e) @0x393a2.
  2. Líneas de bisel superior (w-8 de ancho, x+4):
     color 0x2d1f04 en y+0 @0x393c0 y en y+3 @0x393d0; color 0xa68b32 en
     y+1 @0x393e6; color 0x48360d en y+2 @0x393fe (pools @0x394d0/d4/d8).
  3. `GRP_SetFlipType 0x692a0(1)` @0x39404 y @0x39496 (flip vertical para
     las esquinas inferiores).
  4. Esquinas con la imagen `t[+0x18]`, t = *(slot 0x79cbc) → 0xd8f67
     (tabla estática .data de handles de UI; handle +0x18 cargado en
     runtime): DrawImageEX 0x69736(img, x-3, y-2, 0, 0, 0) @0x39422 ·
     DrawImage 0x6964a(img, x+w-4, y-2, 0, 0) @0x39436 · tras flip:
     DrawImageEX(img, x-3, y+h-6, 0, 0, 0) @0x394aa · DrawImage(img,
     x+w-4, y+h-6, 0, 0) @0x394b8.
  5. Bisel inferior (espejo del 2): 0x2d1f04 en y+h-1 @0x3944e y y+h-4
     @0x39460; 0xa68b32 en y+h-3 @0x39478; 0x48360d en y+h-2 @0x39490.
  6. Interior: `drawMapBox(x+1, y+0xf, w-2, h-0x1e)` @0x394c8 (tail).
- Callers: drawMapBox → SOLO drawMapBoard @0x394c8 (barrido BL).
  drawMapBoard → 0 callers BL; su dirección (+1) aparece como HANDLER en
  una tabla estática de despacho de UI en .rodata ELF 0x4930..0x49bc
  (records de 4 words {0x70012, aux, handler+1, id}: drawMapBox = id 0x30,
  drawMapBoard = id 0x1c4, junto a handlers de forja —forgeCrystalCraftKey
  0x3883d/id 0x18c, forgeCrystalCraftTouch 0x389c9/0x494, forgeMeltingKey
  0x39131/0xcc, forgeMeltingTouch 0x391fd/0xf0— y GRP_SetFlipType+1/id 8).
  El dispatcher que recorre esa tabla es FALTANTE (pendiente identificar;
  probablemente el draw genérico de menús/ventanas). HIPÓTESIS: los ids
  son tipos de ventana/popup.

### 7.12 miniMapTouch 0x39bd4 + miniMapKey 0x39c78 (u207, 2026-12-15 sesión 2)

Input del minimapa del menú in-game (el mapa a pantalla del popup).
Caller único de AMBAS: `gameMenuPaint` @0x43302 (touch) y @0x43306 (key) —
tail de gameMenuPaint (0x42088..0x43504); barrido BL con decod exacta.

- **miniMapTouch 0x39bd4..0x39c58**:
  1. `t = getTouchEvent 0x22e24` @0x39bd6; GOT r4 = 0x79eb4.
     `readyTouchPress 0x22d60` @0x39be0: si t[+0x10] != 0 → return.
  2. **Caja 1** @0x39c04: `isTouchInBox 0x22fac(tx, ty, CX-0x82, CY-0x82,
     0x104, 0x104)` — CX = *(0x1ec188) via slot 0x79210 (r7=0 cuando
     FALLA, se reusa como arg de play más abajo), CY = *(0x1ec184) via
     slot 0x79214. HIT → normaliza el byte **0x10e999** (via slot
     0x79774): `*(u8*)0x10e999 = ((s8)flag >= 2 || flag < 0) ? 1 : 0`
     (idiom subs/subs/sbcs: 1 si (s8)flag>=2 o negativo, 0 si 0/1) —
     clamp del estado del minimapa a {0,1}.
  3. **Caja 2** (miss de la 1) @0x39c3a: `isTouchInBox(tx, ty,
     SCRWIDTH-0x24, CY - SCRHEIGHT/2 + 4, 0x1f, 0x1f)` — SCRWIDTH =
     *(0x1ec190) via slot 0x791f8; SCRHEIGHT = *(0x1ec18c) via slot
     0x79200 (resuelto: word @0x79200 = 0x1ec18c); asrs #1 = mitad
     inferior, +4. HIT → `setGamePlayStatus(2) 0x22850` @0x39c44 +
     `play(0x1b, 0)` @0x39c4c + `*(u8*)0x10edf1 = 2` (via slot 0x7925c)
     @0x39c56 → abre el menú in-game (misma global que la caja 2 del
     touch Select, u126/u133; 0x10edf1 = selección de menú).

- **miniMapKey 0x39c78..0x39d32**: gate @0x39c80: si
  (u8)*(0x1066f8 via slot 0x79254) == 0 → return (draw_flag del popup de
  eventos; sin popup no hay input). `k = *(int*)0x1066f4` (key global,
  via slot 0x79258) @0x39c8a. Casos (k):
  - **k == -3 o k == 0x34** → @0x39cb0: si (u8)**(slot 0x79770 →
    0x10e9a0) > 0x7f → return; cur = (u8)**(slot 0x79768 → 0x10e9a1);
    nuevo = cur - 1, pero si cur == 0 → max - 1 con max =
    (u8)**(slot 0x7976c → 0x10e9a2); store en 0x10e9a1. Cursor atrás
    con wrap.
  - **k == 0x36** → @0x39cdc: mismo gate 0x10e9a0; cur = *(0x10e9a1);
    max = (s8)**(0x10e9a2); avanza cur+1 SALVO cur == max-1 (se queda).
    Cursor adelante, wrap implícito por el máximo.
  - **k == -5 o k == 0x35** → @0x39d0a: flag = (s8)**(slot 0x79774 →
    0x10e999); mismo idiom de la caja 1 del touch → clamp
    *(u8*)0x10e999 = (flag != 0 con matiz: 1 si >=2 o <0, 0 si 0/1).
  - **k == -0x10** → @0x39d1c: `setGameStatusGamePlaying(1) 0x4a8c4`
    @0x39d1e + `setGamePlayStatus(2) 0x22850` @0x39d24 + `play(0x1c, 0)`
    @0x39d2c → abrir el menú in-game por tecla (sonido distinto: 0x1c
    vs 0x1b del touch).
  Globals 0x10e999/0x10e9a0..a2 = área de menú in-game (globals.md M3
  unidad 1; write ref: changeInGameMenu 0x3cbb0).

### 7.13 warpGateKey 0x3aa68 + warpGateTouch 0x3abbc + drawWarpGate 0x407ec (u208, 2026-12-15 sesión 2)

UI del warp-gate (viaje rápido por portales, 9 destinos; GRID 2 columnas
× 5 franjas, sel = col*5 + fila, range 0..8 — fila 4 de col 1 = hueco).
Comparte con miniMapKey el gate de popup *(u8*)0x1066f8 (slot 0x79254) y
la key global *(int*)0x1066f4 (slot 0x79258). DATOS CLAVE (cruce con u204):
- **Tabla de portales 0xc3562** (u204, 9 records × 3 B): record de
  (fila, col) = offset (sel*3); byte 0 = (s8) mapId del portal.
- **visited[] 0x1164fe** (u204, portalVisitCheck): visited[sel] = u8.

- **warpGateKey 0x3aa68..0x3ab8e**: gate popup 0x1066f8 == 0 → return;
  k = *(int*)0x1066f4. Casos:
  - **k == 0x30 o -0x10** → @0x3aac8: setGameStatusGamePlaying(1)
    0x4a8c4 + setGamePlayStatus(2) 0x22850 + play(0x1c, 0) (abrir/cerrar
    el menú in-game, igual que miniMapKey -0x10).
  - **k == 0x32** → @0x3aad8: si (s8)*(u8*)0x10ea3d (selector, slot
    0x796fc) > 0 → selector--.
  - **k == -2 o 0x38** → @0x3aae8: selector = min(selector+1, 9).
  - **k == -4 o 0x36** → @0x3ab16: si (s8)selector <= 4 → selector += 5
    (cambio de columna hacia abajo).
  - **k == 0x34** → @0x3ab04: si (s8)selector > 4 → selector -= 5
    (cambio de columna hacia arriba).
  - **k == -5, 0x35 o 0x84** → @0x3ab2a CONFIRMAR: si (s8)selector > 8 →
    return. mapId = (s8)*(0xc3562 + sel*3) (slot 0x7955c); si mapId ==
    (s16)*(0x110efe) (currentFieldMap, slot 0x79324) →
    setPopupInfo 0x2b334(0, -1, literal coreano 0x76469 "selecciona otro
    lugar distinto al actual", color 0xfff9d7, [sp]=-1, [sp+4]=1) y
    fin. Si no: si visited[sel] (tabla u8 @0x1164fe via slot 0x79864)
    != 0 → setPopupInfo(0, -1, "KEY_STR_1900" @0x7645c, 0xfff9d7, -1,
    [sp+4]=4) y fin; si no → SOLO play(0x1b, 0) (portal no visitado:
    beep sin popup). Tras setPopupInfo: *(u8*)0x10ede0 (slot 0x79238)
    = 0. QUIRK: en la rama "ya estás aquí" el KEY pasa el literal
    coreano hardcodeado y el TOUCH pasa la clave de tabla KEY_STR_1901.
    NOTA: r3 de setPopupInfo = literal de COLOR (patrón de 132 callers;
    p.ej. 0x1d2c4 pasa 0xf03300).
- **warpGateTouch 0x3abbc..0x3ad44**: t = getTouchEvent 0x22e24; sel
  (0x10ea3d) y readyTouchPress 0x22d60 (t[0x10]!=0 → return). CX/CY =
  *(0x1ec188)/(*(0x1ec184)) (slots 0x79210/0x79214). Botones 30×30:
  isTouchInBox(tx,ty, CX-0x69, CY+0x6a, 0x1e, 0x1e) → si (s8)sel > 4,
  sel -= 5 @0x3ac3c; isTouchInBox(tx,ty, CX+0x4b, CY+0x6a, 0x1e, 0x1e)
  → si (s8)sel <= 4, sel += 5. Luego barrido de 5 FRANJAS (i = 0..4):
  isTouchInBox(tx,ty, CX-0x78, CY-0x42+0x1f*i, 0xf0, 0x15) — hit:
  *(u8*)0x10ea3e (slot 0x796f0) = 0; sel = i + 5*((s8)sel_old / 5)
  (__divsi3 0x6e9b8 @0x3ac7c; conserva columna, cambia fila); si
  (s8)sel <= 8: MISMA lógica confirmar que el key (mapId==current →
  popup "KEY_STR_1901" @0x764b2 flag 1; visited → popup "KEY_STR_1900"
  flag 4; sin visited → nada); luego *(u8*)0x10ede0 = 0 y play(0x1b, 0)
  @0x3ace6. Miss de las 5 → caja X: isTouchInBox(tx,ty,
  CX+SCRWIDTH/2-0x24, CY-SCRHEIGHT/2+4, 0x1f, 0x1f) (SCRWIDTH/HEIGHT =
  slots 0x791f8/0x79200 → 0x1ec190/0x1ec18c) → setGamePlayStatus(2)
  + play(0x1b, [sp+0x10]=res franja) + *(u8*)0x10edf1 = 2 @0x3ad40
  (abrir menú in-game, igual que miniMapTouch caja 2).
- **drawWarpGate 0x407ec..0x40b2c**: col = sel/5 (__divsi3 @0x40804),
  fila = sel%5 (__aeabi_idivmod 0x6ea94 @0x4081a); base de columna =
  0xc3562 + 15*col (5 records × 3 B). drawDarkBackground 0x401b4;
  drawGameUIBox 0x61670(CX-0x8c, CY-0x7c, 0x118, 0x10e, 0, 2);
  drawGameUIWidthBox 0x61964(CX-0x88, CY-0x78, 0x64, 0x11, [sp]=0x11);
  GL_SetFontType 0x6c278(2) + drawThickString 0x61e82("KEY_STR_189"
  @0x7672c, CX-0x55, CY-0x6e, 4) + GL_SetFontType(1). Bucle 5 franjas
  (y = CY-0x47 + 0x1f*i, x = CX-0x78, 240×21): GRP_SetColor(0x233145) +
  GRP_FillBox 0x69370 fondo; si fila i == fila sel → SetColor(0x4263a6)
  + FillBox highlight. Celda (solo si sel_idx = i + 5*col <= 8):
  - visited[sel_idx] == 0: GRP_DrawImage 0x6964a(*(0x11c670), CX-0x73,
    y-2, 0, [sp]=0) (icono completo "???", objeto slot 0x792d4);
    SetColor(fila sel ? 0xffc000 : 0x6a6a6a); GL_DrawString 0x6c414(
    nombre directo, CX+0xa, y, 1).
  - visited y mapId == currentFieldMap: SetColor(fila sel ? 0xffc000 :
    0x298ad9); GRP_DrawSubImage 0x69618(0x11c670, CX-0x73, y-2, 0x10,
    0x10, [sp]=*(obj+0xe8), [sp+0x10]=1) (marcador "estás aquí");
    strcpy(buf *(0x7922c)→0x10675c, nombre) + GL_DrawString(buf, ...).
  - visited y mapId != current: SetColor(0xffc000/0x298ad9); strcpy +
    GL_DrawString. NOMBRE = *(0x796f8)→0xbad9f + 0x31*mapId (tabla de
    nombres de mapa, 49 B/mapa — nueva: resolver origen, ver §8).
  Tras el bucle: dots de columna — para i en 0..1: si i == col →
  GRP_DrawSubImage(*(0x792bc)→0x11c7b4 +0x10, CX-8+10*i, CY+0x72, 6, 6,
  [sp+4]=0, [sp+0x10]=1) (dot activo) si no mismo img con [sp+4]=6
  (inactivo) @0x40a54; GRP_DrawImage(*(dotsobj+0x98), CX-0x5a, CY+0x75,
  4, [sp]=1) y GRP_DrawImage(*(dotsobj+0x9c), CX+0x5a, CY+0x75, 4,
  [sp]=1) @0x40a7a/@0x40a8c (etiquetas izq/der como imágenes del objeto
  0x11c7b4).
- Callers: 0 BL en los tres (barrido). HANDLERS de tablas estáticas
  .rodata {handler+1, size, 0x70012, aux}: warpGateKey @0x4b98
  (size 0x154), warpGateTouch @0x4bb8 (size 0x1c8), drawWarpGate @0x4ff8
  (size 0x340) — mismo patrón de despacho UI que drawMapBox/drawMapBoard
  (u206); dispatcher FALTANTE (ver §8, cerrado en u206).

### 7.14 fieldKeyPressed 0x4f5b8 + clearMyField 0x58cd8 + closeRectBetweenRect 0x6ba94 + drawGameUIMapBox 0x61a98 (u209, 2026-12-15 sesión 2)

- **fieldKeyPressed 0x4f5b8..0x4f732** (r0 = tecla k, r6 = retorno de
  gate): `isAlert 0x4b30c` @0x4f5bc != 0 → return. Unit = *(0x11181c)
  (slot 0x79318); si (s8)*(u8*)(unit+0x96) == 0xb → return (estado que
  bloquea input). Casos (k):
  - **k == 0x30** → @0x4f5e4: `useSlot 0x4f450((u8)*(u8*)0x10ea60 << 26
    | 0x02000000)` — byte 0x10ea60 (slot 0x796c4) = selección de
    quickslot; bit 25 = modificador. useSlot NO está portada (ver §8).
  - **k == 0x2a** → @0x4f632: useSlot(byte << 26 | 0x01000000) (bit 24).
  - **k == 0x23** → @0x4f642: useSlot(byte << 26 | 0x03000000) (bits
    25+24).
  - **k == 0x37** → @0x4f61e: useSlot((s8)((u8)byte << 2 >> 24)) —
    pasa el campo de 2 bits alto del byte como VALOR (bits 6-7).
  - **k == 0x39** → @0x4f62e: useSlot(9).
  - **k == 0x31** → @0x4f5f0: *(u8*)0x10ea60 ^= 1 (toggle).
  - **k == 0x33** → @0x4f5fe: stop 0x58b48 + stopVib 0x60ca0 +
    play(0x1b, 0) + setGamePlayStatus(4) + changeInGameMenu 0x2cbb0
    (0x17, 1) — abrir menú in-game (submenú 0x17).
  - **k == -0x10** → @0x4f66e: stop + stopVib; si (s16)*(0x110efe)
    (currentFieldMap, slot 0x79324) == 1 → return (mapa 1 no permite);
    *(u8*)0x110a39 (slot 0x7938c) = 0xff; setUnitStatus 0x58df0(unit, 0)
    @0x4f68e; *(u8*)0x110f02 (slot 0x79364) = 0; setGamePlayStatus(4) +
    changeInGameMenu(0x1c, 1) + play(0x1c, 0).
  - **k == -0xa** → @0x4f6b0: stop + stopVib + play(0x1c, 0) +
    setGamePlayStatus(4) + changeInGameMenu(0x14, 1) + setPopupInfo
    0x2b334(0, -1, "KEY_STR_1898" @0x76102, color 0xfff9d7, [sp]=-1,
    [sp+4]=4) + *(u8*)0x10ede0 (slot 0x79238) = 0.
  - **k == -5 o 0x35** → @0x4f652: flag = *(u8*)0x1066ea (slot
    0x79b00); si 0 → return; flag = 0; `checkAndDo 0x4ea18` @0x4f660;
    si != 0 → return; si no `warKeyFire 0x4796c` @0x4f66c.
- **clearMyField 0x58cd8..0x58d1a** (r0 = unit): reset de campos del
  "my field" del unit: *(u8*)(unit+0x96) = 4 (estado); *(u8*)(unit+0x98)
  = 0xff; *(u32*)(unit+0xa0) = 0; *(s32*)(unit+0xa4) = -1 (strh -1 en
  +0xa2, y +0xa0 = 0 32-bit); *(u64*)(unit+0xc0..0xc7) = 0; *(s8*)
  (unit+0xc8) = -1; *(s16*)(unit+2) = -1; *(u8*)(unit+0xd8) = 0; handle
  = *(s32*)(unit+0x1dc) (offset word 0xee<<1): si >= 0 →
  `freeParticleObjectUsingIndex 0x67c10(handle)` @0x58d12; handle = -1.
  Conexión partículas del unit.
- **closeRectBetweenRect 0x6ba94..0x6bacd** (r0=x, r1=y, r2=w, r3=h,
  [sp+0x10]=x2, [sp+0x14]=y2, [sp+0x18]=w2, [sp+0x1c]=h2): test AABB.
  Si y > y2+h2 o y+h < y2 → return 0 (sin solape vertical); si no:
  disjoint_h = (x > x2+w2) | (x+w < x2); return (u8)(!disjoint_h) —
  1 si los rects SE SOLAPAN, 0 si no. (Nombre engañoso: no "cierra"
  nada, es un test de intersección.)
- **drawGameUIMapBox 0x61a98..0x61ae2** (r0=x, r1=y, r2=w, r3=h,
  [sp+0x20]=alpha): GRP_SetColor 0x69228(0x2b2b2b) + GRP_SetAlpha
  0x69230(alpha) + GRP_FillBox 0x69370(x, y, w, h, 0, 2); luego
  SetColor(0xc6c6c6) + SetAlpha(alpha) + GRP_DrawBox 0x69468(x+1, y+1,
  w-2, h-2, 0, 1) — caja de mapa del HUD: fondo oscuro + borde gris.
- Callers: 0 BL en las cuatro (barrido). HANDLERS de tablas estáticas
  .rodata {handler+1, size, 0x70012, aux}: fieldKeyPressed @0x6638
  (size 0x17a), clearMyField @0x57c8 (0x48), drawGameUIMapBox @0x61b8
  (0x88), closeRectBetweenRect @0x8ac8 (0x3a) — mismo patrón de despacho
  UI que u206/u208.

## 8. Pendientes del subsistema mapa

- [u209] `useSlot 0x4f450` (llamada por fieldKeyPressed con masks
  bit24/25 + quickslot << 26): semántica exacta de sus argumentos y del
  byte 0x10ea60 (selección de quickslot) — pertenece a QUICKSLOTS,
  cruzar con su contract cuando se abra.

### 7.15 checkMoreFieldSpawn 0x55204 (u210, 2026-12-15 sesión 2)

Spawner del modo campo (unidades enemigas periódicas alrededor del
líder + condición de VICTORIA). 0x514 B, trazado completo.

Globales (slots resueltos): byte A = *(u8*)0x110a1f (slot 0x79398);
cooldown = *(u8*)0x7d03b (slot 0x79bbc, writable); fieldSpawnId =
(s8)*(u8*)0x110a1e (slot 0x79598); tabla de records de mapa 0x24 B =
0xbe2d6 (slot 0x79508, indexada por currentFieldMap*0x24); gate ptr =
*(0x111818) (slot 0x794c4, byte +1); tick = (s16)*(0x10fdc2) (slot
0x79b94); X = (s16)*(0x10fdc0) (slot 0x79a80); tabla de spawn records
0xE B = 0xb94e0 (slot 0x795a0); P4 = 0x10fdbc, P3 = 0x10fdbe, P5 =
0x10fdba; units base = *(0x1119fc) stride 0x1E0 (slot 0x7935c); obj
campo = *(0x110020) (slot 0x79984); countdown = (s16)*(0x10ff9a) (slot
0x79988); dirTable = 0x7d8c0 (slot 0x798d8, u158); canvas = *(0x1ea100)
(slot 0x79250).

- **Entry 0x55204**: si (s8)byteA == -1 → main; si no → cooldown
  @0x55218: si (s8)cooldown < 0 → return; cooldown = (u8)(cooldown+1);
  si (s8)cooldown > 0x78 (120) → `putEvent 0x245dc(fieldMap *(0x79420),
  2, 0xa, [sp]=0)` + byteA = 0xff + cooldown = 0xff; return.
- **Main 0x5524e**: rec = base 0xbe2d6 + 0x24*currentFieldMap; si
  (s16)rec[6]... ldrsh[r2 + 0x24*cfm] == 6 → PATH A @0x5526a; si no →
  PATH B @0x5562e.
- **PATH A (rec == 6)**: gate: si (s8)*(0x111818)[+1] != 0 → return.
  Si (s16)*(0x10fdc2) (tick) != 0 → @0x55360 (tick++ y evalúa umbral).
  Segundo gate: si (s16)*(0x79a80 ptr) <= 0 → @0x55360; si no, bucle de
  unidades @0x55294: recorre array en *(0x11181c) desde base+0x140,
  paso 4 B (punteros), hasta (s8)*(0x111818)[+2] unidades: unidad con
  (s16)[+2] == 0x112 →
  [+0x1c] += [+0x20]/0xa (regen), clamp a [+0x20]; luego
  n = getRandom(3)+3 efectos @0x552d6: for: r0 = getRandom(fieldSpawnId
  - 0xa); dir = (s8)dirTable[unit[0x97]*2] / (s8)[+1]; setDropItem
  0x4e6ec(fieldMap, rand+0x300, unit[0x92]+0x5a*dirX,
  unit[0x94]+0x5a*dirY, [sp]=1) (drop alrededor del líder); play(0x1f,
  0). Tras el bloque: tick++ @0x55360; si (s16)tick <= 0x63 (99) →
  return; si no continúa.
- **Búsqueda de record 0x55376**: X = (s16)*(0x10fdc0); clave =
  fieldSpawnId - 0xa; escanea records 0xE B en 0xb94e0 (hasta offset
  0x1324 = 594 records): match si rec[0] == clave && rec[2] == X.
  SIN MATCH → **VICTORIA** @0x556aa: setGameStatusGamePlaying(0x11)
  0x4a8c4 + setPopupInfo 0x2b334(0, -1, "YOU WIN" @0x771cc, color
  0xfff9d7, [sp]=-1, [sp+4]=1) + *(u16*)0x10fdc0 = (u16)*(0x10fdba) +
  checkDefenseMode 0x53bb4. CON MATCH: *(0x10fdbe) = rec[0xc];
  tick(0x10fdc2) = 0; *(0x10fdc0) = X+1; *(0x10fdbc) = 0x50;
  play(0x18, 0). per-row: si rec[6]+rec[0xa] > 1 → (s8)fieldMap[0x5238]
  / (rec[6]+rec[0xa]) (__divsi3; fieldMap + 0x5238 = contador de spawns
  del mapa), si no 0.
- **PATH A bucle de spawn 0x55412..0x554ce**: para i = 0..
  (s8)fieldMap[0x5238], j = 0x5242-área step 0xa: t =
  (s16)fieldMap[j+0x5242]; si 0 → next; si per-row > 0 y i % per-row !=
  0 (__aeabi_idivmod) → next; si t == 1: si rec[4] > 0 → unit =
  addNewUnit 0x46df8(rec[8]), rec[4]--; si t != 1: si rec[6] > 0 →
  unit = addNewUnit(rec[4]), rec[6]-- (ojo: rec[6] es el campo tipo==6
  del gate — ver QUIRK); si unit: dropUnit 0x238cc(fieldMap,
  fieldMap[j+0x523a], fieldMap[j+0x523c], (s8)unit[0], [sp]=1) +
  setUnitStatus 0x58df0(unit, 0xa) + fieldMap[j+0x5240] = (s8)unit[0].
- **PATH B (rec != 6)** @0x5562e: [sp+0x1c] = fieldMap ptr; bucle i =
  0..(s8)fieldMap[0x5238], j step 0xa @0x55524: t =
  (s16)fieldMap[j+0x5242]; si 0 → next; cnt = (s16)fieldMap[j+0x523e];
  si cnt < 0 → timeout @0x555ea; si --cnt != 0 → store y next; al llegar
  a 0: si t == 1 → unit = addNewUnit((s16)[0xbe2d6 + 2*(0x12*
  getRandom((s16)currentFieldMap) + getRandom + 1)]) (tipo aleatorio del
  bloque del mapa); si no → unit = addNewUnit((s16)rec[6]); fieldMap
  [j+0x5242] = 0; si unit: dropUnit(fieldMap, fieldMap[j+0x523a],
  fieldMap[j+0x523c], (s8)unit[0], 1) + setUnitStatus(unit, 0xa) +
  fieldMap[j+0x5240] = (s8)unit[0]. TIMEOUT @0x555ea: id =
  (s16)fieldMap[j+0x5240]; si >= 0: u = *(0x1119fc) + 0x1E0*id; si
  (s8)u[0x96] == 4 → fieldMap[j+0x5240] = rec[0x14] (re-armar).
  QUIRK (trazado): en PATH B los slots [sp+0xc]/[sp+0x10] conservan los
  valores de la ENTRY (base 0xbe2d6 y ptr 0x110efe) — así los reads
  (s16)currentFieldMap*0x24 + 0xbe2d6 = rec[0x14] cuadran; no hay
  reinicialización en PATH B.
- **Tail común 0x5564a**: obj = *(0x110020); si *(u32)obj == 0 →
  return; d = closeUnitBetween 0x47b52(obj, *(0x11181c) primera unidad);
  si d <= 9999 → countdown(0x10ff9a)--; si countdown < 0 →
  r = *(0x1ea100) % rec[2] (__aeabi_idivmod); spawnMonster 0x4926c(obj,
  rec[2], (s8)(r+3)) @0x556a0; countdown = 0xb4 (180).


- [u208] Origen de la tabla de NOMBRES de mapas *(0x796f8) → 0xbad9f
  (49 B/mapa; primer campo = nombre; 0x31*mapId indexa). Puede venir de
  .rodata con records de 49 B (long. fija) — verificar layout completo.
- [u203] Papel exacto del global 0x10670c (la ponen a 0 clearMapTile
  @0x2334c y todas las rutas free* de objetos; 13 refs al slot 0x79458).
- [CERRADO u217] Identidad del método vtable+0x10 del helper JNI
  *(0x1062d8): es AttachCurrentThreadAsDaemon(vm, &g202620, 0) — r1 es
  &g202620 (dirección del caché del JNIEnv, slot 0x791ec), NO env por
  valor; matchea la firma estándar (contract_events §17.1). Corrige la
  lectura de §7.7.
- [CERRADO 6.3] Casos especiales de `drawMapObject`: portados con golden
  de traza (quedan abiertos los PNG de overlays, ver 6.4).
- Port C de cámara/ventana (`drawMap` con viewport +0x5178..+0x518C).
- [CERRADO en event.c] Semántica completa de los tipos de condición de
  `checkEvent` y los handlers de acción de `runResult` (jump table):
  ver `docs/contract_events.md` §4-5.
- Origen de la tabla de triples de spawn — CERRADO (Sesión 8):
  0x101 records @ELF 0xc2f5c, ver `docs/contract_npc.md` §2. Los arrays
  de spawn (0xb7) viven en .bss (runtime); portados como salida de
  `npc_load_layer3`.
- Validación contra el juego real (Frida) de la regla de colisión.

Port C: `port/src/map.c` — `map_load_file`, `map_compose_floor`
(createFullMap) y `map_compose_objects` (objetos capa3, camino por
defecto de drawMapObject). Golden 22/22 pixel-perfect vs
`tools/render_map.py` (mapas 0/1/3, floor y full).

Identificación visual de los mapas (evidencia `docs/evidencia/map_*_full.png`):
map 0 = pueblo/campo (casas, pozo, farolas, árboles); map 1 = plaza con
fuente, estatuas, farolas, edificios y cofres; map 3 = INTERIOR (escritorio,
estantería con libros, sofá azul, suelo de tablones).

## 7.10 freePigDungeonInfo() — u246 (CERRADO trazado 1:1, sin port)

dynsym #710 (0x261dd, 144 B). Reset del estado de mapa al salir de un
pig-dungeon. Anchor GOT 0x79eb4. Callers (blsweep): gameMenuPaint
0x420b8 bl @0x42180 (seguido de bl 0x4349c @0x42184) + bl @0x43274.

```
*(u16*)(0x10fdb8) = *(u16*)(0x110efc + 0x92)?? — @0x261ec/f0:
    r2 = *(u16*)(slot 0x79530 → 0x10fdb8); strh a (slot 0x79328 →
    0x110efc nextFieldMap): *(u16*)nextFieldMap = *(u16*)0x10fdb8
    (restaura el mapId guardado);
hero = *(0x79318) = 0x11181c (unitIndex base? — el puntero del héroe);
*(u16*)(hero + 0x92) = *(u16*)(slot 0x79534 → 0x10fdb6);   @0x26200-02
*(u16*)(hero + 0x94) = *(u16*)(slot 0x79538 → 0x10fdb4);   @0x2620c-0e
setUnitStatus 0x58df0(hero)                                 @0x26210
*(u16*)(slot 0x7953c → 0x110a16 pigMapStatus) = 0;          @0x2621a
*(u16*)(slot 0x7949c → 0x110dae + 0x14a (0xa5*2)) = 0;      @0x26224
   (questData[0x14a] = 0 — cf. contract_unidades:179)
*(u16*)(slot 0x7937c → 0x110af4 lastAskedQuest) = 0xa5;     @0x2622a
removeQuestReceiveData 0x46ca4(0);                          @0x2622c
endEvenPlayTime 0x261c8();                                  @0x26230 (OMITIDA red)
setGameStatusGameMenu 0x29e14(0);                           @0x26236
setGamePlayStatus 0x22850(2);                               @0x2623c
closeUI 0x4a8c4(0);                                         @0x26242
```

Patrón idéntico al reset de pueblo (contract_unidades:179, type 5/2/6):
pigMapStatus = 0, questData[0x14a] = 0, lastAskedQuest = 0xa5,
removeQuestReceiveData + a 0xa5?? — OJO: aquí lastAskedQuest = 0xa5 y
removeQuestReceiveData(0) (en el pueblo era = 0xa5 + remove(0xa5));
diferencia anotada.

## 7.16 MENÚS DE MAZMORRA (Power/Set) + saveUseFreePowerDungeon — u247 (CERRADO trazado 1:1, sin port)

Cinco funciones FALTANTES de DUNGEONS ESPECIALES trazadas (2026-12-15
sesión 2). Anchor GOT 0x79eb4 en todas. Fuente: trazado capstone propio
(trace.py/blsweep.py) + pseudocódigo del admin (pseudocode_pdc.txt
95336-95868) para resolver literales de string (mi primera aritmética
pc+lit dio direcciones de .text por acarreo perdido: 0x4005e+0x36641 =
0x7669F "KEY_STR_61", NO 0x3C69F — corrección verificada leyendo cstr).

### 7.16.1 powerDungeonMenuTouch 0x4000c (212 B, 0x4000c..0x400e0)

Caller ÚNICO: gameMenuPaint bl @0x42f94 (blsweep).

```
getTouchEvent 0x22e24 → r5 (struct touch {x,y} @+0/+4)
readyTouchPress 0x22d60 → r6:
    r3 = *(GOT 0x7932c) = 0x1066d0 (struct touch/cursor);
    return (*(u8)(0x1066d0+0x10) != 0) ? 1 : 0   (subs/sbcs @0x22d68-6c)
if (r6 != 0) return;                       @0x4001e-20 (pulsación en curso)
// Botón OK: rect (CX-0x64, CY+0x4b, 0xc8, 0x23)
r0 = touch.x; r1 = touch.y;
r2 = *(u32*)(*(GOT 0x79210)) - 0x64;       // *(0x1ec188) CX  @0x4002c-30
r3 = *(u32*)(*(GOT 0x79214)) + 0x4b;       // *(0x1ec184) CY  @0x40032-3a
sp[0] = 0xc8; sp[4] = 0x23;
closePointToRect 0x22fac(x, y, CX-0x64, CY+0x4b, 0xc8, 0x23) @0x4003e
r7 = ret;
if (r7 != 0) {                             @0x40042-44
    // popup de texto según el origen del menú (ldrsb — QUIRK signo)
    if (*(s8)0x10ea3d > 0)      key = "KEY_STR_61" @0x7669f;  (GOT 0x796fc)
    else if (*(s8)0x10ea3c > 0) key = "KEY_STR_62" @0x766aa;  (GOT 0x79738)
    else                        key = "KEY_STR_63" @0x766b5;
    sp[0] = -1 (rsbs 1); sp[4] = 4;
    setPopupInfo 0x2b334(0, -1, key, 0x13FA51, -1, 4)   @0x4007a
} else {                                   @0x40086
    // Botón cerrar: rect (SCRW-0x1f, 0, 0x1f, 0x1f) — esquina sup. dcha
    ldm r5!, {r0, r1};                     // touch.x, touch.y
    r2 = *(u32*)(*(GOT 0x791f8)) - 0x1f;   // *(0x1ec190) @0x4008a-94
    sp[0] = 0x1f; sp[4] = 0x1f; r3 = r7 (== 0 aquí — QUIRK: y del rect
    = 0 reciclada del fallo del primer closePointToRect, no touch.y);
    closePointToRect(x, y, *(0x1ec190)-0x1f, 0, 0x1f, 0x1f) @0x40098
    if (ret != 0) {                        @0x4009c-9e
        setGamePlayStatus 0x22850(2);      @0x400a2
        setGameStatusGamePlaying 0x4a8c4(1);  @0x400a8 (Ghidra lo llama
            así; u246 lo catalogó closeUI — MISMA 0x4a8c4, alias anotado)
        play 0x58a20(0x1b, r7=0);          @0x400b0
    }
}
```

setPopupInfo 0x2b334 (104 B, trazado completo): base = *(GOT 0x795d4) =
0x10edd8 (struct popup en bss); *(base) = arg1 (-1); si arg0 != 0 y
strlen(arg0) <= 0x80 → strcpy(base+4, arg0) [PLT strlen 0x1acf8, strcpy
0x1ad28]; *(base+0x84) = arg3 (0x13FA51 — puntero/flag de contexto,
fuera de PT_LOAD leído en runtime); si arg2 != 0 y strlen <= 0x200 →
strcpy(base+0x88, arg2); *(u16)(base+0x288) = (u16)sp[0]; cierra con
setGameStatusGameMenu 0x29e14(sp[1]). Aquí arg0 = 0 (r6 = 0 de
readyTouchPress reciclado) → sin primer string. Los "KEY_STR_6x" son
claves de localización: HIPÓTESIS (no verificada con datos) que
0x10ea3d/0x10ea3c son flags de qué entrada del menú in-game abrió este
popup (nombradas inGameMenuSelectIdx2/Idx3 por Ghidra).

### 7.16.2 setDungeonMenuTouch 0x400e0 (212 B, 0x400e0..0x401b4)

GEMELA de powerDungeonMenuTouch: mismo anchor 0x79eb4 (pool 0x39dc0),
mismas globals, mismos strings 0x7669f/0x766aa/0x766b5, mismo cierre
(setGamePlayStatus(2), 0x4a8c4(1), play(0x1b,0)). Difieren SOLO en los
literales de pool (0x3656d/0x36564/0x3655b vs 0x36641/0x36638/0x3662f,
mismo destino por distinto pc base). Caller ÚNICO: gameMenuPaint
bl @0x430ae. Duplicación código-compilada (no factorizada), anotada.

### 7.16.3 drawSetDungeonMenu 0x40254 (368 B, 0x40254..0x403c4)

Caller ÚNICO: gameMenuPaint bl @0x4309e. Trazado propio 0x40254..0x40330
verificado instrucción a instrucción; cola (0x40330..0x403c4) contrastada
con pseudocódigo 95595-95724.

```
drawDarkBackground 0x401b4();                     (dynsym, 160 B)
CX = *(u32*)(*(GOT 0x79210)) = *(0x1ec188); CY = *(0x1ec184); @0x40264-76
drawGameUIBox 0x61670(CX-0x8c, CY-0x78, 0x118, 0xf0, 0, 0);  @0x40282
GRP_SetColor 0x69228(0xded7de);                   @0x40288
GL_SetFontType 0x6c278(3);
GL_DrawString 0x6c414("KEY_STR_2046"@0x766c0, 0, CY-0x6e, 1); @0x4029e
GL_SetFontType(1);
drawSimpleText 0x622ac("KEY_STR_2047"@0x766cd, CX-0x6e, CY-0x50, 0xdc, 0, 2);
GRP_SetColor(0xaaaaaa); GL_SetFontType(2);
GRP_DrawBox 0x69468(CX-0x6e, CY+0xf, 0xdc, 0x32, 0, 2);
GRP_SetColor(0xc9ab76);
fmt = getLocalizedString 0x1cc74("KEY_STR_60"@0x766da);      (dynsym 312 B)
tmp = *(GOT 0x7922c) = 0x10675c (tmpBuffer);
sprintf blx 0x1ad34(tmp, fmt, (s8)*0x10ea3d);     ldrsb — QUIRK signo
GL_DrawString(tmp, 0, CY+0x14, 1);                @0x40314
getLocalizedString(*(GOT 0x792fc) + 0x8a57);      // 0xf69ad+0x8a57 =
    0xff404 "KEY_STR_1540" (offset FIJO sobre tabla ITEM_NAME 0xf69ad)
sprintf blx 0x1ad34(tmp, "%s: %d"@0x75e46, esa, (s8)*0x10ea3c);
GL_DrawString(tmp, 0, CY+0x28, 1);
drawGameUIWidthBox 0x61964(CX, CY+0x4b, 0xf0, 1, sp[0]=0xf);
GRP_SetColor(0xded7de); GL_SetFontType(3);
GL_DrawString("KEY_STR_2048"@0x766e5, 0, CY+0x50, 1);
GL_SetFontType(2); drawCancelButton 0x60bdc();
```

### 7.16.4 drawPowerDungeonMenu 0x403c4 (368 B, 0x403c4..0x40534)

Caller ÚNICO: gameMenuPaint bl @0x42f84. Mismo esqueleto que
drawSetDungeonMenu; diferencias verificadas (pseudocódigo 95730-95864 +
strings leídos): título "KEY_STR_242"@0x766f2 (no 2046); cuerpo
"KEY_STR_58"@0x766fe (no 2047); drawGameUIWidthBox width 0xc8 (no 0xf0);
pie "KEY_STR_59"@0x76709 (no 2048). Idéntico: cajas, colores, ambas
líneas sprintf (KEY_STR_60 + *(s8)0x10ea3d, "%s: %d" + KEY_STR_1540 +
*(s8)0x10ea3c), drawCancelButton.

### 7.16.5 saveUseFreePowerDungeon 0x49fd8 (48 B, 0x49fd8..0x4a008)

Callers (blsweep): gameMenuPaint bl @0x42fc6 + bl @0x430e2 (2 puntos, la
función se llama tras pulsar OK en cada uno de los dos menús — HIPÓTESIS
de emparejamiento con los touch, no verificada con flujo).

```
getCurrentTime 0x47d28();                     @0x49fda (dynsym, 80 B;
    llena *(GOT 0x794a0) = 0x10fff0 {y+1900, m, d, h, min} — resultado
    NO usado aquí: QUIRK compartido con loadJoypadFromFile u117)
r2 = *(GOT 0x7949c) = 0x110dae (questData);
r3 = *(GOT 0x799e4) = 0x11bbb0 (m_stFreeTicket {anio, mes, dia, flag},
    struct fecha persistida en joypadData — u117);
r3[0] = r2[0]; r3[1] = r2[1]; r3[2] = r2[2];  @0x49fea-f4 (copia 12 B
    questData → m_stFreeTicket[0..2])
r3[3] = 0;                                    @0x49ff6-f8 (flag = 0)
saveJoypad2File 0x49d3c();                    @0x49ffa (reescribe
    "joypadData" con la fecha de uso del ticket gratis)
return;                                       @0x49ffe
```

Lectura conjunta: el ticket gratis de power-dungeon se marca USADO
copiando en m_stFreeTicket la fecha guardada en questData y apagando el
flag, y el joypadData se reescribe inmediatamente (persistencia). La
fecha que questData[0..0xb] contenga en ese momento es la que queda
sellada — su escritor no está trazado en esta unidad (HIPÓTESIS: la fija
checkNewFreePowerDungeon 0x49f5c / checkFreePowerDungeon 0x49fbc al
otorgar el ticket; ambas PORTADAS, no re-trazadas aquí).
