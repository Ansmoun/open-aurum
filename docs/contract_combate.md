# CONTRATO COMBATE/SKILLS — port 1:1 de AurumBladeEX

Documento maestro del subsistema COMBATE/SKILLS (59 FALTANTES en
ia-read/SUBSISTEMAS.md). Metodología: NORMAS.md §METODOLOGÍA/§PIPELINE —
trazado ASM 1:1 con direcciones ELF citadas (Ghidra = ELF + 0x10000),
globals por GOT, callers, quirks; hipótesis marcadas como tales.
El binario manda sobre este documento.

## 1. Clúster efectos de ataque y haces — u152 (CERRADO 1:1, sin port)

Región ELF 0x66be0..0x67734. Cierra 11 FALTANTES: freeAttackEffectImages,
freeEffectImagesByEffectType, loadEffectImage, freeEffectImage,
drawRedRushBeam, drawYellowFocusBeam, drawLaser, drawLaserEffect,
drawBossSkillLaser, drawBossCanonBeam, drawBossMardukBeam.

### 1.0 Globals y primitivos compartidos

Anchor de literales GOT en todo el clúster: 0x79eb4 (G 0x89eb4), con la
regla `add rX, pc` → base = (addr+4) & ~1 (verificada en las 8 funciones).

| slot ELF | apunta a | papel |
|---|---|---|
| 0x79210 | 0x1ec188 | pantalla: ancho (int) |
| 0x79214 | 0x1ec184 | pantalla: alto (int) |
| 0x79200 | 0x1ec18c | tercer valor de pantalla/global (pasado a drawLaser) |
| 0x79448 | rodata 0xc2826 | tabla weapon-effect → 41 s16 (tipos de efecto) |
| 0x79468 | 0x131008 | CAMARA_X (int, .data) |
| 0x7946c | 0x131004 | CAMARA_Y (int, .data) |
| 0x79490 | (rodata) | tabla de tipos de beam (pares s8) — drawYellowFocusBeam |
| 0x79a3c | (array) | CACHE de texturas de efecto (ptrs, índice = img id) |
| 0x79a48 | rodata 0xc417d | tabla de liberación: filas 0x52 B (41 s16) por weapon-effect y filas de 8 words por tipo de efecto |
| 0x79a58 | (int) | contador/flag de imágenes de efecto cargadas |
| 0x79d90 | (lista) | lista de activos de EFECTO (32 ptrs) — §8 contract_paperdoll |
| 0x79d94 | (int ptr) | contador de activos de EFECTO |
| 0x79d9c | rodata 0xb5dd4 | tabla tipo de efecto → 8 ids de imagen (32 B/tipo) |
| 0x79da0 | (int ptr) | weaponEffectDataIndex (set/get 0x66d50/0x66d60, PORTADAS) |
| 0x792f4 | (int) | stack canary value |

Primitivos (todos PORTADAS en SUBSISTEMAS.md): GRP_SetColor 0x69228,
GRP_SetAlpha 0x69230, GRP_SetFlipType 0x692a0, GRP_DrawLine 0x69368,
GRP_DrawSubImage 0x69618, GRP_DrawImage 0x6964a,
GRP_DrawSubImageEX 0x69668, GRP_DrawImageEX 0x69736,
GL_DestroyTexture 0x6cc84, createImage 0x60280,
decideRunByRandomRate 0x6bb80, __divsi3 0x6e9b8,
trampolines de switch __gnu_thumb1_case_uqi 0x6e990 / _uhi 0x6e9a4.

### 1.1 freeAttackEffectImages(tipoWeaponEffect) — ELF 0x67038 / G 0x77038

ASM 0x67038..0x67058. `fila = **(0x79448) + 0x52 * param` (0x52 B =
41 s16). Bucle: por cada s16 >= 0 (stride 2) → `bl 0x66f60`
(freeEffectImagesByEffectType(s16)). Los s16 de la fila son TIPOS de
efecto (índices de la tabla 0x79d9c), no ids de imagen.

### 1.2 freeEffectImagesByEffectType(tipo) — ELF 0x66f60 / G 0x76f60

ASM 0x66f60..0x6701e. Anchor 0x79eb4.

1. `copia[8] = *(u32*)(*(0x79d9c) + tipo*32)` (8 words → pila sp+0x18;
   memset(sp+0x18, 0, 0x20) antes de copiar).
2. `count = **(0x79d94)`; recorre `*(0x79d90)[i]` (activos de EFECTO):
   si `rec[0] == tipo` → RETURN (el tipo sigue en uso por un efecto
   activo; no libera nada).
3. Por cada otro activo rec2 (rec2[0] != tipo): `fila2 = *(0x79d9c) +
   rec2[0]*32`; por j 0..7: si `copia[j] >= 0 && fila2[j] == copia[j]`
   → `copia[j] = -1` (la imagen sigue referenciada por rec2).
4. Por cada `copia[j] >= 0` restante: si `cache = *(0x79a3c)[j]`... —
   concretamente `id = copia[j]; r0 = *(0x79a3c + id*4)`; si != 0 →
   `GL_DestroyTexture(r0)` (0x6cc84) y `*(0x79a3c + id*4) = 0`.
5. `**(0x79a58) = 0`.

### 1.3 loadEffectImage(rec) — ELF 0x66be0 / G 0x76be0

ASM 0x66be0..0x66c52. Canary *(0x792f4) → sp+0x4c (check al salir,
__stack_chk_fail 0x1ad40).

Por i = 0..7: `id = **(0x79d9c)[rec[0]*8 + i]` (rec[0] = tipo de
efecto, campo +0x00 del record de 0x2c — ver contract_paperdoll §8.0);
si `id >= 0` y `*(0x79a3c + id*4) == 0`: `sprintf(buf_sp0xc,
fmt@0x773EA, i)` (blx 0x1ad34) y `createImage(&cache[id], buf)`
(bl 0x60280 — escribe el ptr de imagen en la caché). Quirk: el nombre
se genera con el índice del SLOT (i), no con el id de imagen.

PENDIENTE menor: contenido exacto del fmt @0x773EA (leer rodata al
portear; r2dec lo marca como string, offset par 0x773EA impar →
revisar base: posible fmt en 0x773E8/0x773EA).

### 1.4 freeEffectImage(rec) — ELF 0x66d70 / G 0x76d70

ASM 0x66d70..0x66e66. Anchor 0x79eb4. Llamada desde
updateAllEffectObject (contract_paperdoll §8.3).

1. `v = getWeaponEffectDataIndex()` (bl 0x66d60 → **(0x79da0)).
2. Si `v >= 0`: `fila41 = *(0x79a48) + v*0x52`; escanea sus 41 s16:
   si alguno `== rec[0]` → RETURN (el weapon effect actual referencia
   el tipo; no libera).
3. `copia[8] = *(u32*)(*(0x79a48) + rec[0]*32)` (8 words, misma tabla
   base 0x79a48 que la fila 41 — nota: la carga usa la tabla 0x79d9c
   (1.3) y la liberación la 0x79a48; asimetría 1:1 del binario).
4. Recorre activos `*(0x79d90)[i]` con `count = **(0x79d94)`:
   - `rec2[2] == rec[2]` (mismo record) → skip.
   - `rec2[0] == rec[0]` (otro efecto vivo del mismo tipo) → RETURN.
   - Si no: `fila2 = *(0x79a48) + rec2[0]*32`; por j 0..7: si
     `copia[j] >= 0 && fila2[j] == copia[j]` → `copia[j] = -1`.
5. Por cada `copia[j] >= 0`: `GL_DestroyTexture(cache[j])` con
   `cache = *(0x79a3c) + j*4`; slot = 0.
6. `**(0x79a58) = 0`.

### 1.5 drawRedRushBeam(obj, flags) — ELF 0x67158 / G 0x77158

ASM 0x67158..0x67186 (0x2e B).

1. Si `flags & 1` → `GRP_SetFlipType(3)` (bl 0x692a0, r0 = 3).
2. `GRP_DrawImageEX(obj, **(0x79210), **(0x79214), 4, sp[0]=7,
   sp[4]=1)` (bl 0x69736) — r1/r2 = ancho/alto de pantalla
   (0x1ec188/0x1ec184). Los registros r1/r2 de entrada del caller son
   basura (push {r0,r1,r2,...} en el prólogo).

### 1.6 drawYellowFocusBeam(obj, img) — ELF 0x67190 / G 0x77190

ASM 0x67190..0x67252. Anchor: tabla de tipos = *(0x79490) (pares s8
por byte obj[+5]); cámaras **(0x79468) / **(0x7946c).

1. `idx = (s8)obj[+0x05]`; `t0 = tabla.s8[idx*2]`; `t1 = tabla.s8[idx*2+1]`.
2. `x_rel = obj[+0x0c] + 0x3c*t0 - CAMARA_X` → sp+0x1c.
3. `y_rel = obj[+0x10] + 0x3c*t1 - CAMARA_Y`.
4. Switch `obj[+0x24]` (0..3, trampolín 0x6e990; >3 → default):
   | caso | y_rel += | alpha(r6) | r4 | r7 |
   |---|---|---|---|---|
   | 0 | 0x0f | 0xff | 0x60 | 0x52 |
   | 1 | 0x06 | 0xff | 0x06 | 0x12 |
   | 2 | 0x25 | 0xff | 0x5a | 0xca |
   | 3 | 0x25 | 0x7d | 0x5a | 0xca |
   | default | 0 | 0 | 0 | 0 |
5. `GRP_SetAlpha(r6)`; `GRP_DrawImage(img, x_rel, y_rel, 7, sp[0]=1)`
   (bl 0x6964a; r2 = y_rel, r4 = y_rel - r4 → [sp+0x20] = y final).
6. Bucle i < [sp+0x20]: `GRP_SetAlpha(r6)`; `GRP_DrawSubImage(img,
   x_rel, y, r7, 1, sp[0]=img?, sp[4]=0, sp[8]=0, sp[0xc]=1,
   sp[0x10]=1)` (bl 0x69618) decrementando y (r5--) — estela del haz.

### 1.7 drawLaser(x1, y1, x2, y2, arg5, arg6, arg7) — ELF 0x67260 / G 0x77260

ASM 0x67260..0x673da. Sin literales GOT: todo por registro/pila
(sp+0x48 = arg5, sp+0x4c = arg6, sp+0x50 = arg7).

1. `dx = |x2 - arg5|` (r4, abs por eors); `dy = |y1 - y2|` (r5, abs);
   `flag = (x2 - arg5) | 1` (r2, no-cero).
2. `GRP_SetColor(arg7)` (bl 0x69228, r0 = [sp+0x50]).
3. `r0 = 100`; si `dy > dx`:
   - `decideRunByRandomRate()` (bl 0x6bb80): si 0 → variante A
     (0x672ea: bucle sobre |dy| con GRP_DrawSubImage bl 0x69618, args
     r2=1?? — r3=2, sp[8]=2, sp[0xc]=4, r2=1, r3=0xc: segmentos finos),
     si != 0 → variante B (0x6729e: bucle con GRP_DrawSubImageEX
     bl 0x69668, r3=0x10, sp[8]=1, sp[0xc]=3, r3=7: segmentos gruesos).
   - En ambas, por iteración: `blx 0x6e9b8` (__divsi3) para el paso y
     `r2 += dx` / `r3 += dy` acumulado (línea por Bresenham con
     división por eje mayor).
4. Si `dy <= dx` (0x67330): simétrico sobre |dx| (r4): variante A
   (0x67344: GRP_DrawSubImageEX r2=0x10, sp[0xc]=4) o variante B
   (0x67386: GRP_DrawSubImageEX r2=0xc, sp[4]=1), avanzando y por dy.
5. Cierre (0x673c0): `GRP_SetAlpha(100)` (r0=0x64, bl 0x69230);
   `GRP_SetColor(arg6)` (r0=[sp+0x4c], bl 0x69228);
   `GRP_DrawLine(y1, x2, y2, arg5)` (bl 0x69368; r0=r6=y1, r1=r7=x2,
   r2=[sp+0x2c]=y2, r3=[sp+0x48]=arg5).

HIPÓTESIS de alto nivel (marcada): renderiza un rayo con ruido entre
(x1,y1) y (x2,arg5), con el eje mayor dividido en segmentos y
variación aleatoria por segmento (dos grosores según rand).

### 1.8 drawLaserEffect(obj, tipo) — ELF 0x673dc / G 0x773dc

ASM 0x673dc..0x67554. r6 = obj; anchor 0x79eb4 (lit 0x12ACC);
r4 = *(0x79200) (slot → 0x1ec18c); r5 = 0xffffff (color, literal
puro @0x67560). Switch `tipo` (cmp #3, bhi default):

- caso 0 (0x673f2): rand (0x6e990 trampolín → asrs r2,r0,#0x14);
  `drawLaser(obj, 0, 0x3c, 0x32, sp[0]=0, sp[4]=0xffffff,
  sp[8]=0xff0000)`; luego `drawLaser(obj, 0, 0x1e, 0x69, sp[0]=**0x79200,
  ...)`.
- caso 1 (0x67426): dos drawLaser (0,0x3c,0x32) y (0,0x1e,0x69) +
  tercero con sp[0]=0xdc, r2=0x10e (0x87<<1) — coords fijas distintas.
- caso 2 (0x6747c): tres drawLaser + cuarto con r1=0x5a, r3=0xa0,
  sp[0]=**0x79200.
- caso 3 (0x674e6/default): igual que caso 2 pero sp[4]=sp[8]=0xffffff
  (color blanco en vez de r5) y cierre con r2=0x122 (0x91<<1).
- Todos terminan en `drawLaser(obj, 0, 0x6e, ...)` común (0x67548/
  0x6754e).

HIPÓTESIS: compone 3-5 rayos (1.7) por tipo de laser effect; los
colores arg6/arg7 distinguen variante.

### 1.9 drawBossSkillLaser(obj, arg1) — ELF 0x67568 / G 0x77568

ASM 0x67568..0x67616. r6 = arg1; lee del obj: r3 = obj[+0x1c],
r1 = obj[+0x0c], r7 = obj[+0x10], r0 = obj[+0x20] (→ sp+0x1c);
cámaras: **(0x79468) (ip), **(0x7946c) (r2); colores r4 = *(0x79210)?? —
no: r4/r5 = lits @0x67558/0x6755c = 0x12ACC/0xfffff34c... — con base
(addr+4)&~1: r4 = 0x12ACC + 0x6756E?? — verificado: r2/cámara usan
0x11EF2/0x11EDE (@0x67618/0x6761c) → slots 0x79468/0x7946c; los r4/r5
del cierre son lits @0x67620 = 0xffffff y @0x67624 = 0x0000ffff
(colores blanco/0xffff pasados como sp[4]/sp[8] a drawLaser).

- Si `obj[+0x1c] > obj[+0x0c]` (0x67594 ble → rama 0x675d6): traza dos
  drawLaser verticales desde (x=obj[+0x0c]-CAM_x, y=obj[+0x10]-CAM_y)
  con extremos desplazados ±0xa/±0x7d (subs #0x7d, #0xa en r0/r1).
- Si no: dos drawLaser horizontales simétricos.
- Ambas ramas: 2 llamadas a drawLaser (bl 0x67260) con sp[4]=0xffffff,
  sp[8]=0xffff.

### 1.10 drawBossCanonBeam(obj, arg1) — ELF 0x67628 / G 0x77628

ASM 0x67628..0x676b2. Cámaras: **(0x79468) (lit 0x11e34),
**(0x7946c) (lit 0x11e28). x_rel = obj[+0x0c] - CAM_x → sp+0x18;
y_rel = obj[+0x10] - CAM_y.

Switch `obj[+0x24]` (cadena cmp explícita, sin trampolín):
| caso | y_rel += | r4 | r6 |
|---|---|---|---|
| 0 | 0x0f | 0x60 | 0x52 |
| 1, 2 | 0x06 | 0x06 | 0x12 |
| resto | 0 | 0 | 0 |

1. `GRP_SetAlpha(0xff)` (movs r0,#0xff; bl 0x69230).
2. `GRP_DrawImage(arg1, x_rel, y_rel, 7, sp[0]=1)` (bl 0x6964a;
   r4 = y_rel - r4 → límite).
3. Bucle i < límite: `GRP_SetAlpha(0xff)`;
   `GRP_DrawSubImage(arg1, x_rel, y, r6, 1, sp[0]=arg1, sp[4]=0,
   sp[8]=0, sp[0xc]=1, sp[0x10]=1)` (bl 0x69618), y decreciente.

### 1.11 drawBossMardukBeam(obj, arg1) — ELF 0x676bc / G 0x776bc

ASM 0x676bc..0x67760. Idéntico a 1.6 drawYellowFocusBeam (mismo
switch 0x6e990 sobre obj[+0x24] con los MISMOS constantes 0x0f/0x60/
0xff/0x52, 0x06/0x06/0xff/0x12, 0x25/0x5a/0xff/0xca, 0x25/0x5a/0x7d/
0xca, default 0), con dos diferencias 1:1:
- la tabla de tipos NO es 0x79490: usa lits 0x11da0/0x11d92 → mismos
  slots de cámara 0x79468/0x7946c para x/y rel;
- sub sp de 0x2c (vs 0x2c) y sin el campo [sp+0x24] de img: recibe la
  imagen por r1 como drawYellowFocusBeam.

### 1.12 Callers observados

- freeEffectImage ← updateAllEffectObject (contract_paperdoll §8.3).
- loadEffectImage ← createEffectObject (contract_paperdoll §8.2).
- freeAttackEffectImages ← (pendiente grep de xrefs al portear).
- drawLaser ← drawLaserEffect, drawBossSkillLaser.
- drawRedRushBeam / drawYellowFocusBeam / drawBossCanonBeam /
  drawBossMardukBeam ← updateBossUnit / skills de boss (verificar
  xrefs al portear).

## 2. PENDIENTES de §1

1. fmt de loadEffectImage @0x773EA: confirmar dirección exacta y
   contenido (la base `add r6,pc` da 0x773EA impar para string: leer
   rodata 0x773E8..0x77400 al portear).
2. Roles exactos de arg5/arg6/arg7 de drawLaser (puntos de anclaje vs
   colores) — A/B visual contra el APK según contract_jni.md.
3. xrefs de callers de las 5 funciones draw* (grep en pdc al portear).
