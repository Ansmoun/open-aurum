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
loadEvent(this)         resto del archivo = eventos (PENDIENTE de portar)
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
  (mapData_0: 48% libre, pueblo con caminos; mapData_1: 13% libre,
  mazmorra de salas y corredores; mapData_3: paso de montaña en diagonal).

## 6. Capa3 (eventos) — semántica de valores (loadMap)

| Valor | Significado |
|---|---|
| `0xFFFF` (−1) | vacío |
| `< 0x91` | objeto de tile: marca `tileUsed[v] = 1`; si `tileInfo[v*5+4]==0`, marca flags=2 en su footprint |
| `0xB4` | objeto de lista: entrada `[x][y][0][1]` en la lista +0x523A; la celda pasa a 0xFFFF |
| `0xB5` | portal: entrada `[x][y][0][2]` en la MISMA lista; la celda pasa a 0xFFFF |
| `0xB7` | spawn de coordenadas: guarda (x,y) en los arrays globales spawnX/spawnY (máx 20) |
| `>= 0x91` | spawn de unidad: busca `v` en la tabla de triples `(id, charIdx, dir)` global (count 0x101); si hay match y `triple[1] >= 0`: `addNewUnit(triple[1], triple[2])` + `setUnitObjPosition(unit, x, y)`; la celda pasa a 0xFFFF. Solo si `param_3 != 0` |

## 7. Orden de carga (updateGamePlaying @0x65718, caso 0)

Máquina de estados de carga (state byte en global 0x893D8; la jumptable
de 0x65730 no fue recuperada por Ghidra, casos leídos del desensamblado):

1. paso 0: init general (0x5b4b4, 0x579f0, 0x5d76c/0x5d9b0, 0x57330, 0x5e038, 0x57a54, 0x33300)
2. paso 1: `loadMap(map, mapId, 1)` — llamada en 0x657c2 (map en global 0x89420, mapId short en 0x89328)
3. paso 2: `loadTile(map)` — llamada en 0x657d2
4. paso 3: 0x706a0
5. paso 4: 0x572a4(map), 0x34658(map)
6. paso 5: 0x57ab8(map)

`loadMap` ANTES que `loadTile`: por eso los flags=1 de rango de loadTile
sobreviven (loadMap ya limpió los flags al parsear).

## 8. Pendientes del subsistema mapa

- `loadEvent` (cola de eventos del .dat) — parser y semántica.
- `drawMapObject` @0x56094 y `loadImageGameObject` @0x55d4c: structs
  0x10 B, rutas de sprites de objetos, sombras.
- Origen de la tabla `tileInfo` (5 B/tile) — probablemente cargada al
  inicio desde otro .dat o embebida en el .so.
- Port C del loader + compositor (pendiente; la referencia Python es
  `tools/render_map.py`).
- Validación contra el juego real (Frida) de la regla de colisión.
