# port/ — Port C99 del motor de AurumBladeEX (x86, offline)

Primer subsistema porteado: **paperdoll** (render de unidades). Compila en PC
sin Android ni OpenGL; rasteriza por software y saca PPM.

## Estado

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

## Pendiente

- Variantes 0-4 (paletas `createChangePaletteImage`).
- Flip (dirs 1-2), `drawScalingUnit`, modos `drawUnitImg` 0-10.
- Paletas (`createChangePaletteImage`).
- Mapa: casos especiales de `drawMapObject` (animados), semántica completa
  de `checkEvent`/`runResult`, cámara/`drawMap` con viewport (+0x5178..+0x518C),
  footprints flags=2.
