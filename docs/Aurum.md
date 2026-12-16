# DOCUMENTO MAESTRO: AurumBladeEX — Modelo Completo Verificado

**Versión:** 2026-11-02  
**Reemplaza:** theory.md, paperdoll.md, sprites.md, dialogos.md  
**Principio:** Solo afirmaciones con evidencia directa (objdump, xxd, runtime). Todo lo demás marcado como [PEND].

---

## 1. ARQUITECTURA GENERAL DEL JUEGO

### 1.1 Contexto técnico
- **Plataforma original:** Android 2015
- **Motor:** Propio NDK/JNI (C++ nativo + Java shell)
- **Binario:** `libGameNDKLIB.so` (1.1 MB, ARM32, sin ofuscación)
- **Assets:** Sin cifrar, estructura de carpetas no intuitiva
- **Perspectiva:** Top-down isométrica (grid 2D ortogonal con Z-order por Y)

### 1.2 Estructura de archivos
```
assets/res/
├── <slot>Data/          # Metadata de atlas (fw, fh, n_sprites, anchors)
│   ├── <slot>Data_0.dat
│   ├── <slot>Data_13.dat
│   └── ...
├── <slot>Image/         # PNGs de sprites
│   ├── <slot>Image_0.png
│   ├── <slot>Image_13.png
│   └── ...
├── specialSave/         # DefineData globales
│   ├── bodyDefineData.dat
│   ├── headDefineData.dat
│   └── ... (10 archivos)
├── diaData/             # Diálogos coreano (419 archivos)
├── JDIADATAN.dat        # Diálogos japonés (419 archivos)
├── EDIADATAN.dat        # Diálogos inglés (419 archivos)
└── mapData/             # Datos de mapa (pendiente de analizar)
```

### 1.3 Slots de renderizado (10 capas)
[OK] Cada entidad se compone de hasta 10 capas superpuestas:

| Slot | Archivos | Uso real |
|------|----------|----------|
| bodyImage | 115 (103 únicos) | Torso+piernas de personajes, enemigos completos, props |
| headImage | 55 (55 únicos) | Cabezas de personajes jugables |
| armorImage | 55 (55 únicos) | Armaduras (torso visible) |
| helmetImage | 14 (14 únicos) | Cascos |
| bootsImage | 18 (16 únicos) | Botas/piernas |
| swordImage | 61 (61 únicos) | Armas principales |
| shieldImage | 14 (14 únicos) | Escudos |
| righthandImage | 25 (24 únicos) | Mano derecha + antebrazo |
| lefthandImage | 6 (6 únicos) | Mano izquierda + antebrazo |
| etclayerImage | 2 (2 únicos) | Capas, bufandas, efectos |

**Nota crítica:** Los nombres de carpetas NO indican contenido semántico. `bodyImage_0.png` puede ser un torso, un enemigo completo, o un cofre. El motor usa una tabla maestra para resolver qué ID va en cada slot por entidad.

---

## 2. SISTEMA DE MAPA Y Z-ORDER

### 2.1 Construcción del mapa
[OK] El mapa se construye en dos capas:

**Capa 0 — Suelo:**
- Se lee `mapData_N.dat` en orden **Column-Major** (columna por columna, de arriba a abajo)
- El motor itera linealmente sobre el buffer y dibuja tiles del suelo (`resultimage_N.png`)
- **Regla del pintor:** Al dibujar de arriba hacia abajo, los tiles de filas inferiores "pisan" a los de filas superiores

**Capa 1 — Objetos y entidades:**
- El motor itera sobre la matriz de entidades (personajes, NPCs, objetos de Capa 2 del `mapData`)
- **Ordenación por Y:** Entidades se ordenan por coordenada Y lógica (fila en el mapa)
- **Desempate por X:** Si dos entidades comparten Y, se ordenan por X
- **Dibujado secuencial:** Se dibuja primero la entidad con menor Y (más arriba en el mapa)

**Consecuencia visual:** Un personaje con Y=10 se dibuja antes que una biblioteca con Y=12, por lo que el personaje parece estar "detrás" de la biblioteca. Si el personaje camina a Y=14, se dibuja después y parece estar "delante".

### 2.2 Z-order dinámico
[OK] No hay cálculo de perspectiva isométrica. Es un grid 2D ortogonal donde la profundidad se logra mediante el orden de iteración basado en Y.

---

## 3. SISTEMA DE SPRITES Y ATLAS

### 3.1 Formato de atlas: `<slot>Data_N.dat`
[OK] Parseado por `createNewUnitImage` (0x434e4):

```
offset 0: u32 BE = header_ptr (4 o 1551)
offset header_ptr+0: u16 BE = n_sprites
offset header_ptr+2: u16 BE = frame_w
offset header_ptr+4: u16 BE = frame_h
offset header_ptr+6+i*4: u16 BE = sx (anchor x)
offset header_ptr+8+i*4: u16 BE = sy (anchor y)
```

[OK] Valores confirmados por xxd:

| slot | header_ptr | n_sprites | fw | fh | PNG real |
|------|------------|-----------|----|----|----------|
| body_0 | 4 | 9 | 36 | 32 | 180×64 |
| head_0 | 4 | 12 | 19 | 19 | 95×57 |
| helmet_2 | 1551 | 4 | 25 | 31 | 100×24 |
| armor_13 | 1551 | 14 | 15 | 17 | 95×42 |
| boots_13 | 1551 | 33 | 21 | 14 | 105×98 |
| righthand_13 | 1551 | 34 | 16 | 17 | 80×119 |

[OK] **Corte de sprites: grid de 7 columnas** (NO 5 como se asumía previamente):
```
col = i % 7
row = i / 7
cut_x = col * fw
cut_y = row * fh
```

[CORREGIDO por binario — Sesión 2 + hallazgos §15: los pares (sx, sy) del header
son el **TAMAÑO (w, h) de cada sprite**, no anclas: `createNewUnitImage` los pasa
como 3º/4º par de `GL_CreateSubTextureByImage`.]

[CORREGIDO por binario: el grid es de **5 columnas**, no 7:
`__aeabi_idivmod(iVar8, 5)` en 0x43528 (ELF 0x33528),
`dst_x = (i % 5) * fw`, `dst_y = (i / 5) * fh`]
```
col = i % 5
row = i / 5
cut_x = col * fw
cut_y = row * fh
```

### 3.2 Carga de imágenes
[OK] `checkAndCreate<Slot>(slotID)`:
```
ext = ExtendedData[slotID]  // (b0, b1)
b0 = ext[0]
b1 = ext[1]
data_path = "res/<slot>Data/<slot>Data_%d.dat" % b0
img_path  = "res/<slot>Image/<slot>Image_%d.png" % b0
palette_img = createChangePaletteImage(img_path, b1, -1)  // b1=0xFF = sin tinte
createNewUnitImage(palette_img, data_path, out_block)
```

[OK] Para Allen (charIdx=0):
- body=0: `bodyData_0.dat`, `bodyImage_0.png`
- head=0: `headData_0.dat`, `headImage_0.png`
- helmet=2: `helmetData_2.dat`, `helmetImage_2.png`
- armor=13: `armorData_13.dat`, `armorImage_13.png`
- boots=13: `bootsData_13.dat`, `bootsImage_13.png`
- sword=0: `swordData_0.dat`, `swordImage_0.png`
- shield=34: `shieldData_34.dat`, `shieldImage_34.png`
- righthand=13: `righthandData_13.dat`, `righthandImage_13.png`
- lefthand=13: `righthandData_13.dat`, `righthandImage_13.png` (MISMO atlas que righthand)
- etclayer=13: `etclayerData_13.dat`, `etclayerImage_13.png` (NO EXISTE → skip)

[OK] `lefthandImage_13.png` no existe en el APK. Para Allen, `checkAndCreateLefthand` (0x44410) carga `righthandImage_13.png` cuando b0≤13 (template A).

---

## 4. SISTEMA DE PAPERDOLL

### 4.1 Resolución de slotIDs
[OK] Para cada charIdx (u16 LE en unit[2..3]):
```
partyDefIdx = charImageDefine[charIdx].field[0]
if partyDefIdx == 0xFFFF:
    base = CHAR_DATA[charIdx]      # ruta monster
else:
    base = setPartyDefine[partyDefIdx]  # ruta party

slots = {
    helmet:    base[0],
    head:      base[1],
    body:      base[2],
    sword:     base[3],
    shield:    base[4],
    armor:     base[5],
    righthand: base[6],
    lefthand:  base[7],
    boots:     base[8],
    etclayer:  base[9],
}
```

[OK] IDs reales de gameplay para los 3 héroes (confirmado por runtime con Frida):

| Personaje | charIdx | body | head | helmet | armor | boots | sword | shield | rhand | lhand | etclayer |
|-----------|---------|------|------|--------|-------|-------|-------|--------|-------|-------|----------|
| Allen | 0 | 0 | 0 | 2 | 13 | 13 | 0 | 34 | 13 | 13 | 13 |
| Simurg | 6 | 6 | 0 | 7 | 9 | 9 | 27 | (—) | 9 | 9 | 9 |
| Enoshu | 12 | 12 | 0 | 1 | 8 | 8 | 33 | (—) | 8 | 8 | 8 |

### 4.2 Struct de unidad (offsets confirmados)
[OK] Por desensamblado de `loadMy<Slot>`:

| offset | slot | instrucción |
|--------|------|-------------|
| +6 | helmet | ldrb |
| +7 | head | ldrb |
| +8 | body | ldrsh (IDs hasta 114) |
| +10 | sword | ldrb |
| +11 | shield | ldrb |
| +12 | armor | ldrb |
| +13 | righthand | ldrb |
| +14 | lefthand | ldrb |
| +15 | boots | ldrb |
| +16 | etclayer | ldrb |

Si el valor es negativo (-1 / 0xFFFF), el slot no se instancia.

[OK] Otros offsets usados:
| offset | uso | tipo |
|--------|-----|------|
| unit[2..3] | charIdx | u16 LE |
| unit[0x96] | state | i8 (0=IDLE, 1=WALK, 2=ATTACK, etc.) |
| unit[0x97] | direction raw | i8 (0/2/4/6) |
| unit[0xac] | counter de animación | i16, global |

### 4.3 Formato de DefineData: `<slot>DefineData.dat`
[OK] Archivos en `res/specialSave/`. Contienen la tabla de offsets de anclaje por frame.

**Formato RLE:**
```
[0]        flag        (0x01 = LE, otro = BE)
[1..2]     multiplier  u16 según flag; = bytes por frame_data
[3]        count       u8 (nº de entradas; coincide con nº de IDs del slot)
[4..]      count bloques concatenados:
             [n_frames:u8]
             n_frames × frame_data
             frame_data = multiplier bytes
```

[OK] Multiplier por slot:
- **3:** helmet, armor, boots, sword, shield, righthand, lefthand, etclayer
  - byte[0] = x (i8, offset relativo al pivote)
  - byte[1] = y (i8, offset relativo al pivote)
  - byte[2] = sprite_src (u8, índice al atlas)
- **5:** head
- **19:** body

[OK] Verificación contra corpus real: los 10 archivos consumen exactamente hasta EOF con este formato (10/10 OK).

| slot | bpf | count | total_frames | size (B) |
|------|-----|-------|--------------|----------|
| armor | 3 | 55 | 366 | 1157 |
| body | 19 | 115 | 2210 | 42109 |
| boots | 3 | 18 | 1000 | 3022 |
| etclayer | 3 | 16 | 990 | 2990 |
| head | 5 | 55 | 223 | 1174 |
| helmet | 3 | 14 | 166 | 516 |
| lefthand | 3 | 20 | 735 | 2229 |
| righthand | 3 | 25 | 777 | 2360 |
| shield | 3 | 47 | 1494 | 4533 |
| sword | 3 | 61 | 2133 | 6464 |

### 4.4 Modelo completo del paperdoll (2 niveles)

**Nivel 1 — Atlas de sprites (`<slot>Data_<ID>.dat`):**
- Contiene N sprites únicos
- Cada sprite está en `(sx, sy)` dentro del PNG `<slot>Image_<ID>.png`
- Tamaño de cada sprite: `(frame_w, frame_h)`

**Nivel 2 — Secuencia de poses (`<slot>DefineData.dat`, entry[ID]):**
- Contiene M poses (M >= N)
- Cada pose `i` es `(offset_x, offset_y, sprite_src)`:
  - `offset_x, offset_y`: posición relativa al punto de anclaje del cuerpo (normalmente negativos)
  - `sprite_src`: índice `0..N-1` que referencia qué sprite del Nivel 1 usar

**Algoritmo de render de una capa:**
```
pose = DefineData[slot][ID].frames[pose_index]
sprite = Data[slot][ID].frames[pose.src]
draw(spriteImage[slot][ID], 
     x = entity_x + pose.x,
     y = entity_y + pose.y,
     sx = sprite.sx, sy = sprite.sy,
     w = Data[slot][ID].frame_w, h = Data[slot][ID].frame_h)
```

**Diferencia clave:** `data.n` NO es "frames por dirección". Es el número de sprites únicos en el atlas. `define.n_frames` NO es el mismo valor que `data.n`. Puede ser mucho mayor (body: 9 sprites, 74 poses).

### 4.5 Body como esqueleto
[OK] El record de body (19 bytes) contiene los offsets de articulación:

| byte | uso |
|------|-----|
| 0 | X del body |
| 1 | Y del body |
| 2 | dx para head |
| 3 | dy para head |
| 4 | dx para sword |
| 5 | dy para sword |
| 6 | dx para shield |
| 7 | dy para shield |
| 8 | dx para armor |
| 9 | dy para armor |
| 10 | dx para righthand |
| 11 | dy para righthand |
| 12 | dx para lefthand |
| 13 | dy para lefthand |
| 14 | dx para boots |
| 15 | dy para boots |
| 16 | dx para etclayer |
| 17 | dy para etclayer |
| 18 | sprite_src del body |

8 pares = 16 bytes + 2 posición + 1 sprite = 19 exacto.

### 4.6 Fórmula de posición por slot
[OK] Evidencia: objdump de drawNormalSizeUnit case handlers (0x45080-0x454ae).

**Body:**
```
X = x_base + body_rec[0]
Y = y_base + body_rec[1]
sprite = body_rec[18]
```

**Slots ≠ body:**
```
X = x_base + body_rec[body_off_X[slot]] + slot_rec[0]
Y = y_base + body_rec[body_off_Y[slot]] + slot_rec[1]
sprite = slot_rec[2]  (o slot_rec[4] para head)
```

Donde `body_off_X/Y[slot]`:
```
head: (2, 3)
sword: (4, 5)
shield: (6, 7)
armor: (8, 9)
righthand: (10, 11)
lefthand: (12, 13)
boots: (14, 15)
etclayer: (16, 17)
```

[OK] Verificación numérica (bodyDefineData record 0):
```
body: X=-4, Y=-17
head: dx=-1, dy=-24
boots: dx=-4, dy=+1
righthand: dx=-7, dy=-6
```

### 4.7 Orden de dibujo

**Zorder:**
[OK] Tabla `m_abyDrawPartDefine` @ 0x7cfac: 96 bytes = 24 configuraciones × 4 bytes.
[OK] Cada configuración es una permutación de {0,1,2,3} que define el orden de los 4 cases.
[OK] `zorder_idx = record[12]` (byte cross-record).

**Cases:**
[OK] Evidencia: objdump de drawNormalSizeUnit (0x44fe6-0x454a2).

**Case 0** (0x45080): head → helmet  
**Case 1** (0x45186): body → boots → etclayer → armor  
**Case 2** (0x45300): righthand → sword  
**Case 3** (0x453c6): lefthand → shield  

[OK] Orden dentro de cada case: verificado por secuencia de `cmp rN, #0` + `bl drawUnitImg`.

### 4.8 Visibilidad
[OK] `drawNormalSizeUnit` y `drawScalingUnit`:
```
b0 = ExtendedData[slotID].b0
umbral = defineRealCount[b0]
visible = pose_idx < umbral
```

[OK] `defineRealCount` es un array global indexado por b0, cargado en `checkAndCreate<Slot>`.

### 4.9 drawUnitImg (CONTRATO VERIFICADO insn a insn, u-BM5.45/47/48)
[OK] Firma real: `drawUnitImg(img r5, x r6, y r7, mode r4, COLOR/ESCALA
[sp,#0x38] = 5º arg POR STACK)`. `unit[0xc9]` = MODO de dibujado
(tinte/alpha/escala), NO flag de flip (corrección: el flip va por estado
global GL_SetFlipType 0x6ced8, ver texex.h B-M5.10). El 5º arg = u[0xcc]
(color RGB GRP) o la escala del unit en modo 9.

[OK] Modos (0x60730-0x60844, callee verificados por dynsym):
```
default (0 y >10): draw 0x69618 normal, sin estado
mode 1:  GRP_SetScale(10) -> draw EX 0x69736
mode 2:  GRP_SetColor(0xffffff) + SetScale(10) -> 0x69736
mode 3:  GRP_SetAlpha(u[0xcc]) -> draw 0x6964a
mode 4:  GRP_SetColor(color) -> 0x69668 style 1  (tinte)
mode 5:  GRP_SetColor(color) -> 0x69668 style 4  (tinte)
mode 6:  GRP_SetColor(color) -> 0x69668 style 5  (tinte)
mode 7:  sin color -> 0x69668 style 2 (texenv COMBINE)
mode 8:  sin color -> 0x69668 style 3 (texenv COMBINE)
mode 9:  GRP_SetScale(escala del unit) -> 0x69736
mode 10: GRP_SetAlpha(u[0xcc]) -> 0x69668 style 7
```

[OK] Tinte (modos 4/5/6) = MODULATE + glBlendFunc(GL_SRC_ALPHA, GL_ONE):
aditivo modulado, port 1:1 en canvas_blit_tinted (u-BM5.48). Cadena
completa: drawUnit 0x5c83c fija u[0xc9]/u[0xcc] por efecto de estado
(modo 10 = tipos {0x53-56,0x58-68,0x104-10C,0x10E-F,0x113-119} color
0x000000ff; modo 5 = estado 0xe / updateBossUnit color 0x87d2ee) ->
drawNormalSizeUnit (7 call sites de drawUnitImg) -> GRP_SetColor ->
0x6dd00 -> 0x6d288 -> glColor4f(m_f*). Los 14 callers de drawUnitImg se
reparten 7 en drawNormalSizeUnit 0x44d50-0x454b6 y 7 en drawScalingUnit
0x454b8-0x45d4a (u-BM5.49/54, corrección u-BM5.49b).

---

## 5. CADENA DE RESOLUCIÓN DE POSES

### 5.1 Algoritmo por frame
[OK] `getSetNameDefineIdx(unit, dir_raw, mode)`:
```
dir = dir_raw / 2  // 0..3
state = unit[0x96]
base = state_base[state]
n_frames = getArrayDataLength(mem[ui4] + base + dir*66, 66)
record_idx = mem[ui4 + base + dir*66 + (unit[0xac] % n_frames)]
return record_idx
```

[OK] `unit[0xac]` = contador global de animación (no se resetea en heroes).

[CORREGIDO 3 — B-F3.3 (2026-12-16, BRAVO, rev. 118), trazado insn-a-insn
del bloque completo 0x5c258-0x5c83c — la estructura de ENTRADA de §5.1
era una aproximación del camino `mode=-1`]:
- Firma real: `getSetNameDefineIdx(unit, param1, mode)` — NO hay
  `dir_raw/2` dentro de la función. `param1` lo calcula el wrapper
  0x5c83c (ver §5.3 bis): `param1 = LUT5[(s8)unit[0x97] - 2]` vía
  0x60d20 (bl @0x5c85c), LUT = {1, 2, 2, 2, 3} @0x778f4, fuera de
  2..6 → 0. La vieja `dir = dir_raw/2` daba {1,1,2,2,3} para 2..6:
  difiere en 3→2 (LUT) vs 3→1 (división).
- `mode` es un SWITCH de 4 vías por veneer de salto computado, NO una
  llamada: `bl 0x6e9a4` @0x5c276 — 0x6e9a4 es un veneer (push {r0,r1};
  ajusta lr con `lr += 2*hw_tabla[lr_base + (mode+1)*2]`; bx lr) que
  lee la tabla halfword INLINE @0x5c27a = {0x0004, 0x0242, 0x0242,
  0x029c} (crudos verificados; capstone los decodifica como
  movs/lsls — son datos). Guard @0x5c266-74: (u32)(mode+1) > 3 →
  return 0. Targets: mode -1 (0xffffffff) → caso 0 → 0x5c283
  (BLOQUE DE ESTADOS, r4 = unidad preservada por el veneer); mode
  0/1 → 0x5c6fe (L_X); mode 2 → 0x5c7b2 (L_Y).
- El bloque de estados (§5.3) es el caso mode = -1: 11 de 14 callers
  del wrapper pasan -1 (rsbs r3,r3,#0: sites 0x23cc8, 0x48254,
  0x482f8, 0x483c6, 0x484ae, 0x4852e, 0x485ae, 0x48672, 0x48722,
  0x487da, 0x5ca8a), mode 0 en 2 (0x2fdde, 0x30f68), variable en 1
  (0x40b96, r3 = r7).

### 5.2 Extracción de poses
[OK] `drawUnit`:
```
record_idx = getSetNameDefineIdx(...)
record = mem[ui4] + 2 + record_idx * 11
pose[slot] = record[slot_offset]
zorder = record[12]  // cross-record
```

[OK] Slot offsets en el record:
```
helmet: 0, head: 1, body: 2, sword: 3, shield: 4,
armor: 5, righthand: 6, lefthand: 7, boots: 8, etclayer: 9
```

### 5.3 Tabla de estados y bases
[OK] Confirmada por objdump:

| state | base | fallback |
|-------|------|----------|
| 0 (IDLE) | 0x388 | ninguno |
| 1 (WALK) | 0x490 | 0x388 |
| 2 (ATTACK) | 0x598 | 0x490 → 0x388 → 0x388 |
| 3 (WALK-var) | 0x490 | 0x388 |
| 4 (ATTACK-var) | 0x6a0 | 0x388 |
| 5 (monster idle) | 0x388 | lógica counter<=1 |
| 11 (hero skill) | getHeroSkillMotionAnimNumber | — |
| 12 (boss skill) | getBossSkillMotionAnimNumber | — |
| 14 | especial | — |
| 45 | especial | — |
| default | 0x388 | ninguno |

`dir` se suma como `dir * 0x42` dentro del bloque del estado. Constante fija: `0x42 = 66` bytes por (state, dir).

[CORREGIDO — B-F3.3 (rev. 118), tabla COMPLETA contra ASM (los estados
5, 12, 14 y 45 estaban truncados; el 12 estaba MAL en esta tabla):
`base` aquí = `fila*0x42 + 0x388` sobre `P[idx]` donde
`P = *(0x78930)` (estático 0x10f8cc) y `idx = (s16)unit[4]`;
índice devuelto = byte de la fila = record idx (×11 en el wrapper).
`len` = getArrayDataLength bl 0x45d30 (primer 0xFF, stride 0x42);
div = idivmod 0x6ea94 con divisor `len`.]

| status (u[0x96] s8) | filas probadas (fila*0x42+0x388) | índice en la fila | evidencia |
|---|---|---|---|
| 0 y 45 (0x2d) | param1 → 0 | `(s16)u[0xac] % len` | 0x5c2e2-0x5c536, despacho 45 @0x5c2dc-2e0 |
| 1, 3 | param1+4 → 4 → param1 → 0 | `(s16)u[0xac] % len` | 0x5c35a-0x5c480 (3 comparte 0x5c2ba) |
| 2 | param1+8 → 8 → param1+4 → 4 | `(s16)u[0xac] % len` | 0x5c38e-0x5c480 |
| 4 | 12 → 0 | `(s16)u[0xac] % len` | 0x5c482-0x5c4e2 (0x6a0 = 12*0x42+0x388) |
| 5 HÉROE | param1+12 → 12 → param1 → 0 | u[0xac] ≤ 1 → byte 0 (SIN div); > 1 → ÚLTIMO byte: `base + fila*0x42 + len + 0x387` (literal @0x5c830 = 0x387, no 0x388) | 0x5c5e6-0x5c698 |
| 5 NO-HÉROE | param1 → 0 | `(s16)u[0xac] % len` | 0x5c57c-0x5c5e4 |
| 11 (0xb) | param1+8 | `getHeroSkillMotionAnimNumber` 0x58d68 (héroe) / `getBossSkillMotionAnimNumber` 0x5c184; < 0 → return 0 | 0x5c31a-0x5c358 [B-F3.2] |
| 12 (0xc) | param1+16 (0x10) | `getBossSkillReadyMotionAnimNumber` 0x5c0bc; < 0 → return 0 — **CORRIJE la fila vieja que atribuía 12 a getBossSkillMotionAnimNumber** (ése es el no-héroe del 11) | 0x5c69c-0x5c6bc |
| 14 (0xe) | param1+12 → 0 | `(s16)u[0xac] % len` | 0x5c4e4-0x5c55a |
| otro > 4 | 0 | `(s16)u[0xac] % len` | 0x5c6be-0x5c6fc |

- Despacho completo del bloque de estados @0x5c28c-0x5c2e0: 4 → 0x5c482;
  ≤4: 1/3 → 0x5c35a, 2 → 0x5c38e, 0 → 0x5c2e2, negativo → default
  0x5c6be; >4: 0xc → 0x5c69c, 5 → 0x5c568, 0xb → 0x5c31a, 0xe →
  0x5c4e4, 0x2d → 0x5c2e2, resto → 0x5c6be.
- Efecto lateral (estados 0/45, 14 y default): `g_len = len` se guarda
  vía el puntero `*(0x78804)` (estático 0x106740 → el int vive en
  0x106740): str @0x5c30e (caso 0), @0x5c514 (caso 0xe), @0x5c6dc
  (default). El caso 5 (L_X/L_Y también) guarda al mismo slot.
- Global del contador héroe (vía §5.3 bis): `*(0x79d04)` (R_ARM_RELATIVE
  @0x79d04), byte [0] cicla 0..len-1 con reset a 0 @0x5c776-94;
  contador int global `*(0x79250)` (R_ARM_RELATIVE @0x79250, crudo
  0xffffffff = init runtime) usado por mode 2.

#### 5.3 bis — Wrapper 0x5c83c y modos 0/1/2 (B-F3.3, rev. 118)

- **Wrapper 0x5c83c** (único caller de 0x5c258, bl @0x5c866):
  `(unit, r1, r2, mode)` — mode es el 4º arg (r3 → [sp,0x58]
  @0x5c846). Guards: unit != 0 @0x5c848; (s16)unit[2] >= 0
  @0x5c84e-56; si no → 0x5ca3e. param1 = LUT(u[0x97]) (§5.1
  CORREGIDO 3). Resultado r0: `record = (*(0x79930))[(s16)unit[4]] +
  r0*11` (@0x5c86a-0x5c880, GOT slot 0x79930) y copia los bytes
  +2..+11 del record a stack (@0x5c882-0x5c8c0+). Confirma §5.2:
  el retorno de getSetNameDefineIdx es índice de record de 11 B.
- **L_X (mode 0/1) @0x5c6fe**: fila 0. `x`: héroe →
  `(s8)(*(0x79d04))[0]`; no-héroe mode 0 → `(s16)u[0xac]`; no-héroe
  mode 1 → 0 (r1 = [sp,4] = isHero = 0, bl 0x6ea94 saltado
  @0x5c74a-5c). byte = `(P[idx] + 0x388 + (x % len))[0]`
  (@0x5c75c-0x5c76e). Luego AVANZA el contador: héroe →
  `(*(0x79d04))[0]++` salvo `(s8)==len-1` → reset 0 (@0x5c776-0x5c794);
  no-héroe → `u16 u[0xac]++` salvo `==len-1` → reset 0
  (@0x5c796-0x5c7b0).
- **L_Y (mode 2) @0x5c7b2**: fila 4 (0x490), fallback 0
  (@0x5c7de-0x5c7f6, [sp] = 4 o 0). `x = *(int*)*(0x79250)`
  (@0x5c7f8-0x5c80a); byte = `(P[idx] + fila*0x42 + 0x388 +
  (x % len))[0]` (@0x5c80e-0x5c820). SIN avance de contador.
  Nota pila: L_Y reusa [sp] (=4/0) y [sp,4] (=P) tras consumir
  mode/isHero (@0x5c7d2-0x5c7d4).

---

## 6. LAYOUT RAM POR UNIDAD

[OK] `checkAndCreateSetAndAnim` hace `malloc(0x8b0)` = 2224 B por unidad:

| rango | contenido | tamaño |
|-------|-----------|--------|
| 0x000..0x001 | SET count + ANIM count | 2 B |
| 0x002..0x387 | 82 records x 11 B | 902 B |
| 0x388..0x7a7 | 4 states x 4 dirs x 66 B | 1056 B |
| 0x7a8..0x8af | 4 bloques skill x 66 B | 264 B |

Los 82 records (902 B) son un subset de setNameDefine.dat copiado a RAM según los bytes SET/ANIM. Los 1056 B son los bloques animDataDefine expandidos: idle (0x388, bloques 0-3), walk (0x490, bloques 4-7), attack (0x598, bloques 8-11), state4/muerte (0x6a0, bloques 12-15).

[CORREGIDO — Sesión 5 (hallazgos §16.5): los 264 B restantes son los bloques
16-19 de animDataDefine (stride 0x42 desde +0x7a8): animaciones de SKILL,
indexadas por `getBossSkillReadyMotionAnimNumber` (param_2+0x10) y
`getHeroSkillMotionAnimNumber` (getSetNameDefineIdx @0x6c258). Cada bloque se
rellena con 0xFF hasta 0x42 y la longitud efectiva la da
`getArrayDataLength` (primer 0xFF).]

[CORREGIDO 2 — B-F3.2 (2026-12-16, BRAVO, rev. 117), trazado insn-a-insn
de getSetNameDefineIdx 0x5c258 (1508 B) y los indexadores — CONFIRMA y
cierra la clasificación de los bloques 16-19]:
- Ruta insn del caso skill (status 0xb @0x5c2ce-2d4 → 0x5c31a):
  isHeroUnit bl 0x58d48 @0x5c260 guarda el flag en [sp,4] ANTES del
  switch; en el caso 0xb: r1 = (s16)*(ctx)[0] (ctx = *(GOT slot literal
  @0x5c2e2, leído @0x5c296-9a antes del switch); si isHeroUnit != 0 →
  getHeroSkillMotionAnimNumber bl 0x58d68 @0x5c326; si == 0 →
  getBossSkillMotionAnimNumber bl 0x5c184 @0x5c32c (r0=unidad,
  r1=(s16)ctx[0]). Retorno < 0 → sin nombre (0x5c822).
- getHeroSkillMotionAnimNumber 0x58d68 (44 B): gates hero byte@0x98 >
  0x3e o skill > 0x22 → -1; valor = (s8)tabla[hero*0x23 + skill];
  tabla = *(int*)0x79bb8 (GOT) = **0xd91c8**, 0x3f filas x 0x23.
- Fórmula del record @0x5c338-56: record = *(ptr_array[(u16)unidad[4]
  << 2]) + (anim + 8) * 0x42 + 0x388; valor devuelto = (s8)record[0]
  (longitud efectiva vía getArrayDataLength bl 0x45d30 — igual al
  hallazgo §16.5).
- **Clasificación cerrada (tabla 0xd91c8 volcada completa, 0x3f x 0x23
  = 2205 B)**: 12 valores distintos (0..0xb) + 0xff (1542 celdas sin
  anim). anim v → bloque (v + 8) de animDataDefine: v 0-1 → bloques
  8-9 (attack, 0x598/0x5da), v 2-3 → bloques 10-11, v 4-7 → bloques
  12-15 (state4/muerte), **v 8-0xb → bloques 16-19 (0x7a8/0x7ea/0x82c/
  0x86e)**. ÚNICO héroe con valores 8-0xb: **hero 0x0d**, patrón
  periódico: skills 0-2 → bloque 8 (anim 0); skill (3+4k) → bloque 16,
  (4+4k) → 17, (5+4k) → 18, (6+4k) → 19, k = 0..4 (skills 0x03..0x16).
  Los demás héroes con anim (00-1c) usan sólo 0-1 (bloques 8-9), 2-3
  (héroes 01/09/0a) o 4-7 (bloques 12-15); héroes 0x2c-0x3e todo anim 0
  (bloque 8); filas 1c-2b (10 héroes) = todo 0xff. Los bloques 16-19
  por tanto SÓLO se usan para las animaciones de skill del héroe 0x0d.
- Callers (barrido BL del segmento texto completo, decodificador
  verificado contra 12 sites de setShake): getHeroSkillMotionAnimNumber
  1 caller (0x5c326), getBossSkillMotionAnimNumber 1 caller (0x5c32c) —
  ambos DENTRO de getSetNameDefineIdx (caso status 0xb);
  getBossSkillReadyMotionAnimNumber 1 caller (0x5c6a2, mismo archivo de
  funciones, dentro de getSetNameDefineIdx caso 0xe → 0x5c4e4). Sin
  llamadas BL desde otros subsistemas: las tablas de skill-anim sólo
  alimentan el sistema de nombres/anim de unidad.]

[CORREGIDO 3 — B-F4.1 (2026-12-16, BRAVO, rev. 119): llenado VERIFICADO
insn-a-insn de los 0x8b0 B en checkAndCreateSetAndAnim 0x44a9c-0x44d20
(cierra el pendiente "Bloques 0x7a8..0x8af")]:
- Guard/slot: `ptr = unidades[param_1]` — array en slot GOT **0x79930**
  (literal @0x44d24, base 0x44aa8; init crudo 0xffffffff = runtime) —
  el MISMO slot que indexa el wrapper 0x5c83c (§5.3 bis): cadena
  unidad → struct → records ×11 → bloques ×0x42 cerrada. Si ptr != 0
  → return @0x44aac-0x44ab4. malloc(0x8b0) blx 0x1acb0 (PLT malloc,
  JUMP_SLOT @0x79ec8) + memset(ptr,0,0x8b0) blx 0x1ad10 (JUMP_SLOT
  @0x79ee8) @0x44ab6-0x44ac6; slot = ptr @0x44ac4.
- Recurso 1 = **"res/specialSave/setNameDefine.dat"** (path @0x76CFD,
  literal @0x44d28, loader 0x6c20c @0x44ad0; free MC_knlFree 0x6bfc4
  @0x44be2): `struct[0] = N` = byte count del record **param_1** tras
  saltar param_1 records (@0x44b26-0x44b3a, índice directo ✓). Records
  en struct+2, stride 0xb. Stream auto-descripto (format ≠ 1):
  [len][len bytes], len = u16((s8)b) con -1 → 0 (@0x44b96-0x44ba6,
  máscara mvns/asrs#31); format 1: header data[1]|data[2]<<8 = size
  de bloque, skip count*size (@0x44ae0-0x44aee). Padding 0xFF hasta
  11 B (format ≠ 1) @0x44bb2-0x44bd6.
- Recurso 2 = **"res/specialSave/animDataDefine.dat"** (path @0x76D1F,
  literal @0x44d2c; free @0x44d1a): `struct[1] = N` ídem
  (@0x44c48-0x44c52). Bloques en struct+0x388, stride 0x42: copia
  byte a byte a `struct[0x388 + 0x42*idx + j]` (@0x44c8c-0x44cae) y
  padding 0xFF mientras `(len + j') <= 0x41` → 66 B por bloque
  (@0x44cd6-0x44d0c). Mismo formato de stream y header que recurso 1.
- CONFIRMA §6 y corrige un matiz: los bloques 0-15 (0x388..0x7a7) y
  16-19 (0x7a8..0x8af) salen del MISMO recurso animDataDefine.dat con
  la MISMA pasada; el conteo de bloques NO es fijo 20: es el byte
  count (s8) del record param_1 del .dat (límite del loop
  @0x44d12-0x44d16). La partición 0-3 idle / 4-7 walk / 8-11 attack /
  12-15 state4 / 16-19 skill vive en el CONTENIDO del .dat y la
  indexación de §5.3 (filas param1+{0,4,8,12,16}), no en este llenado.

---

## 7. SISTEMA DE DIÁLOGOS

### 7.1 Estructura del corpus
[OK] 1257 archivos binarios en tres conjuntos paralelos:
- `assets/res/diaData/diaData_N.dat` (419 archivos) — coreano (EUC-KR)
- `assets/res/JDIADATAN.dat` (419 archivos) — japonés (Shift-JIS)
- `assets/res/EDIADATAN.dat` (419 archivos) — inglés (EUC-KR con ASCII)

Cada archivo corresponde a una escena del juego, identificada por el número N.

### 7.2 Formato binario
[CORREGIDO por binario — hallazgos §17: loadDialogBuffer @0x5a77c lee con
readDataShort (u16 LE). El "Esquema B" de 4 B era una lectura alternativa de
los mismos bytes; el formato real es:]

```
struct DialogFile {
    uint8  entry_count;              // readDataByte
    Entry  entries[entry_count];
};

struct Entry {
    uint16 speaker;   // u16 LITTLE-ENDIAN (readDataShort @0x59a50)
    uint16 length;    // u16 LE; el "separator 0x00" era el byte alto = 0
    uint8  payload[length];  // readDataString @0x59c60 (+ NUL)
};
```

El "flag multi-página" no existe como byte: los speakers especiales 0x6a/0x6b
(entry 0) activan la paginación en loadDialogBuffer (0x5a838-0x5a856; 0x6e
activa otra bandera y fija 0x28 = 40).

Anomalía única: EDIADATA93.dat fue escrito con speaker de 1 B (el binario
también lo lee mal: sp=0x1a00, len=0x2000). El port lo rechaza por EOF
estricto, igual que hará el motor si se pide esa escena en inglés.

Validación: `tests/dialog_test.py` — 1256/1257 archivos ok (parse C == parse
Python independiente, EOF exacto), 1 anomalía conocida.

### 7.3 Codificación del payload
[OK] Tabla resumen:

| Conjunto | Codificación de payload | Códec Python |
|----------|------------------------|--------------|
| diaData | EUC-KR | euc-kr |
| JDIADATA | Shift-JIS | shift-jis |
| EDIADATA | EUC-KR (texto ASCII + puntuación tipográfica) | euc-kr |

### 7.4 Interlocutores (speaker_id)
[OK] 38 valores distintos entre 0x00 y 0xf7. Distribución:
- 0x00 (protagonista): 1764 apariciones (34.3%)
- 0x11: 426 apariciones
- 0x1e: 345 apariciones
- ...

[OK] Identificaciones probables por contexto narrativo:
| ID | Identificación probable | Evidencia |
|----|------------------------|-----------|
| 0x00 | Protagonista (jugador) | Aparición masiva |
| 0x0d | Kremlin (hermano) | Texto: "크렘린 형?" |
| 0x42 | Kremlin el coleccionista | Se presenta como "크렘린" |
| 0x7e | Kraken (hermana mayor) | "내 이름은 크라켄" |
| 0xf7 | Wooden Forester | "숲지기 우든이다!!!" |

### 7.5 Anomalías conocidas
[OK] 3 escenas con divergencias entre idiomas:
1. Escena 82, entry 1, inglés: speaker 0x3d vs 0x3e en coreano/japonés
2. Escena 89, entry 1, japonés: speaker 0x3d vs 0x00 en coreano/inglés
3. Escena 93, entry 0, inglés: falta byte de speaker (archivo truncado)

---

## 8. PENDIENTES CRÍTICOS

### 8.1 Sin verificar
[PEND] Semántica visual de cada celda del atlas (qué representa sprite_src=0, 1, 2...).
[PEND] Por qué body no se ve en vida (si es que no se ve).
[PEND] Contenido del bloque 4..1550 en `<slot>Data_N.dat` con header_ptr=1551.
[PEND] Los 264 bytes en [0x7a8..0x8af] del RAM del unit.
[PEND] Tabla CHAR_NAME/CHAR_DATA para mapear speaker_id a personaje.
[PEND] Mecanismo exacto de la animación de muerte (qué state/record la activa).
[PEND] Uso real de (sx, sy) del header del atlas en el draw.

### 8.2 Lo que asumí sin prueba
- "Body en vida es invisible" → asunción. El código lo dibuja.
- "Piernas = boots, torso = armor" → asunción visual de un render propio.
- "Brazo izquierdo horneado en torso" → refutado por checkAndCreateLefthand.

---

## 9. IMPLEMENTACIÓN EN LÖVE2D

### 9.1 Carga
```lua
-- Por slotID:
atlas = loadAtlas(slot, b0)  -- lee .dat, corta PNG en grid 7-col
define = loadDefineData(slot)  -- parsea DefineData.dat
```

### 9.2 Por frame
```lua
record_idx = getSetNameDefineIdx(unit, dir, state)
record = set_ram[record_idx]
pose = record[slot_offset]

if pose < define[slotID].count:
    frame = define[slotID].frames[pose]
    X = x_base + body_rec[body_off_X[slot]] + frame.x
    Y = y_base + body_rec[body_off_Y[slot]] + frame.y
    sprite = frame.sprite_src
    
    col = sprite % 7
    row = sprite / 7
    draw(atlas.img, col*fw, row*fh, fw, fh, X, Y)
```

### 9.3 Orden
```lua
zorder = record[12]
for i = 0, 3:
    case = zorder_table[zorder*4 + i]
    draw_case(case)
```

---

## 10. EVIDENCIA DIRECTA

### 10.1 Objdump
- drawNormalSizeUnit: 0x44d50-0x454b8
- drawUnit: 0x5c83c-0x5ca54
- checkAndCreateSetAndAnim: 0x44a9c-0x44d1e
- checkAndCreateLefthand: 0x44410-0x445ea
- drawUnitImg: 0x60730-0x60844

### 10.2 xxd
- bodyDefineData.dat: record 0 = `fc ef ff e8 ef f5 03 ee 00 00 f9 fa 09 fa fc 01 04 00 00`
- headDefineData.dat: record 0 = `f9 f6 00 ec 00`
- armorImage_0.png: 95×42, 21 sprites de 15×17 en grid 7×3

### 10.3 Runtime
- Allen: charIdx=0, slotIDs confirmados por Frida.
- animDataDefine bloque 0 (idle-down): records [0,0,1,1,2,2,3,3].

---

**FIN DEL DOCUMENTO**

Este documento reemplaza theory.md, paperdoll.md, sprites.md y dialogos.md. Solo contiene lo verificado. Los pendientes están marcados explícitamente como [PEND].
