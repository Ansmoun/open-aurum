# Fase 0 — Matriz EMOTICONES + MASCOTAS (PET) (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistemas **EMOTICONES**
(6 funciones, 3 PORTADAS / 3 FALTANTE) y **MASCOTAS (PET)** (3 funciones,
1 PORTADA / 2 FALTANTE), carril B2 (BRAVO). Mismo metodo y convencion
que `docs/fase0_menu_ingame.md`. Lote combinado por ser pequegnos.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <5 nombres>` (5/5 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (5/5 FALTANTE verificadas)

| Funcion | Subsis | ELF | Bytes | Insns | pdc (lineas) | Clase |
|---|---|---|---:|---:|---:|---|
| drawEmoticon | EMO | 0x599bc | 0xb8 | 84 | 58 | draw/switch |
| loadEmoticonImgs | EMO | 0x60504 | 0x44 | 32 | 24 | logica |
| freeEmoticonImgs | EMO | 0x60548 | 0x34 | 25 | 23 | logica |
| deletePet | PET | 0x5bd10 | 0x4c | 34 | 20 | logica |
| updateAllPet | PET | 0x5ba94 | 0x38 | 28 | 30 | logica |

## 2. ASM + logica por funcion

### EMOTICONES

#### drawEmoticon @ELF 0x599bc (0xb8 B, 84 insns)
- bl: `__gnu_thumb1_case_uqi` (helper de switch del compilador),
  GRP_DrawImage, GRP_DrawSubImage
- SWITCH con jumptable de 1 byte (case_uqi @0x699dc, la unica del lote;
  Ghidra la inyecto como `switch8_r0` — pequena, decodificable a mano
  si hace falta, pero los casos del pdc cubren 0..8 completos).
- Logica (pdc 0x699bc): `if (id == -1) return; tex = tab[id]; if (!tex)
  return;` por tipo:
  - `0, 1`: imagen completa `GRP_DrawImage(tex, x, y, 0, 0)`.
  - `2, 6, 7`: frame = `counter & mask` (con fix de signo); subimagen
    desplazada `frame * 0x11`.
  - `3, 4, 8`: frame = `counter % 3`; `* 0x11`.
  - `5`: frame = `(counter % 0xf) / 5`; `* 0x11`.
  - Subimagen comun: `GRP_DrawSubImage(x, y, 0x11, 0xf, tex,
    frame*0x11, 0, 0, 0)` (celda 17x15). Animacion por contador global
    compartido.

#### loadEmoticonImgs @ELF 0x60504 (0x44 B, 32 insns)
- bl: createImage
- Logica (pdc 0x70504): 9 slots (0..8): si `tab[i] == 0`,
  `sprintf(path, fmt, i)` + `createImage(&tab[i], path)`. Carga lazy
  por indice con formato de ruta del pool.

#### freeEmoticonImgs @ELF 0x60548 (0x34 B, 25 insns)
- bl: GL_DestroyTexture
- Logica (pdc 0x70548): 9 slots (step 4 hasta 0x24): si cargado ->
  `GL_DestroyTexture()` + slot = 0; reset del contador global de
  animacion al final. Gemelo exacto del load.

### MASCOTAS (PET)

#### deletePet @ELF 0x5bd10 (0x4c B, 34 insns)
- bl: cPtO, removeUnitPosition, returnUnitToPool
- Logica (pdc 0x6bd10): `pet = pets[id]`; `removeUnitPosition(grid,
  cPtO(pet->0x92), cPtO(pet->0x94), pet->type, ...)` (libera la casilla
  del mapa con conversion pixel->casilla); `returnUnitToPool(pet)`;
  `pets[id] = 0`. Patron de pool de unidades ya visto (unitpool.c).

#### updateAllPet @ELF 0x5ba94 (0x38 B, 28 insns)
- bl: NINGUNO en el pdc
- Logica (pdc 0x6ba94): 6 slots (stride 4, `piVar5..piVar5+6`): si
  `pet != 0`: `pet->0xac++` con wrap a 0 al llegar al maximo del pool
  (u16). Contador de animacion por mascota, puro estado.
- NOTA: el ASM termina en tail-branch `b 0x5be68` a un helper fuera de
  INDEX (artifact del rango de desensamblado entre entradas, como el ya
  visto en quickslots 0x3e488); el pdc no muestra ninguna llamada —
  verificar al portar que 0x5be68 es dato/padding y no logica.

## 3. Quirks y decisiones para el port

1. drawEmoticon: 9 tipos (0..8), celdas 17x15, frame por 3 formulas de
   contador (mask / %3 / (%0xf)/5). La tabla `tab[9]` y el contador son
   globals compartidos con load/free.
2. Mascotas: slots fijos de 6 (updateAllPet) vs indexado por id
   (deletePet) — mismo array `pets[]`; 0x92/0x94 = posicion pixel,
   0xac = contador de animacion u16.
3. deletePet reutiliza el pool de unidades (cPtO/removeUnitPosition/
   returnUnitToPool) — port ordenado tras unitpool.
4. Emoticones de quest (questEmoticonCheck, setEmoticionType,
   clearAllDialogEmoticon) ya PORTADAS en questemoti.c/dialog.c.
