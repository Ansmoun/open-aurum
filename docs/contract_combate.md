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
| 0x79490 | 0x7d8c0 | directionResult: tabla s8 de pares dx/dy por dirección (idx*2 / idx*2+1) — corregido u158 |
| 0x79a3c | 0x1303c4 | tabla de imágenes de efecto (m_cEffectImage; cache de texturas idx<<2; grenade usa idx 0x37+frame%3 — §5.3) |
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

### 1.7 drawLaser(img, x1, y1, x2, y2, color_line, color_seg) — ELF 0x67260 / G 0x77260

ASM 0x67260..0x673da. Sin literales GOT: todo por registro/pila.
CORREGIDO en B-M5.7 (rev. 141, §36.86) contra dump insn-a-insn — la
versión anterior tenía erratas (r0 = handle de imagen, no x1; dx/dy
intercambiados; flag mal; args de DrawLine mal).

1. `adx = |x1 - x2|` (r5, abs por asr/eor @0x67262-6c); `ady =
   |y1 - y2|` (r4, @0x67274-7a); `flag = (y1 > y2) ? -1 : 1`
   (@0x6727c-84, idioma subs/asr con `1|t`).
2. `GRP_SetColor(color_seg)` (bl 0x69228 @0x6728c, r0 = [sp+0x50]).
3. Si `adx > ady` (@0x67292-94): itera adx veces con x = x1 + i e
   y = y1 + flag*(acc/adx), acc += ady por iteración (`blx 0x6e9b8`
   __divsi3 @0x672ae/0x672f8 — Bresenham por división).
   `decideRunByRandomRate(100)` (r0=0x64 @0x67290, bl 0x6bb80
   @0x67296; consume rand_less(10000)): con rate=100 devuelve
   SIEMPRE 1 (100%100==0 → rand % 1 == 0 @0x6bba4-bbb8), así que el
   camino vivo es el trazo GRUESO (0x6729e: GRP_DrawSubImageEX
   0x69668 con args (x, y, 1, 0x10, img, 0, 1, 3, 7, 1)) y el FINO
   (0x672ea: GRP_DrawSubImage 0x69618 con (x, y, 1, 0xc, img, 1, 2,
   4, 1)) es código muerto para este caller.
4. Si `adx <= ady` (0x67330): itera ady veces con y = y1 + flag*i y
   x = x1 + i*adx/ady (cociente del acumulador REZAGADO una
   iteración: r0 se carga en la fase de update 0x6736e/0x673aa).
   Quirk: x SOLO avanza desde x1 (con x2<x1 se aleja de x2). Mismo
   decideRunByRandomRate(100) (bl @0x67330): gruesa = 0x67344
   (EX(x, y, 0x10, 1, img, 0, 0, 4, 7, 1)), fina = 0x67386
   (DS(x, y, 0xc, 1, img, 1, 1, 4, 1)). Entrada al bucle por la cola
   (b 0x673b6/0x6737a: cmp ANTES del cuerpo) — con ady==0 no itera
   ni divide.
5. Cierre (0x673c0): `GRP_SetAlpha(100)` (r0=0x64, bl 0x69230);
   `GRP_SetColor(color_line)` (r0=[sp+0x4c], bl 0x69228);
   `GRP_DrawLine(x1, y1, x2, y2)` (bl 0x69368; r0=r6=x1, r1=r7=y1,
   r2=[sp+0x2c]=x2, r3=[sp+0x48]=y2).

Confirmado (ya no hipótesis): renderiza un rayo Bresenham de (x1,y1)
a (x2,y2) con img, color_seg para los segmentos y color_line para la
línea final; el rand solo decide el grosor (y con rate=100, siempre
grueso). Port 1:1 en effectobj_draw_laser (§36.86).

### 1.8 drawLaserEffect(img, frame) — ELF 0x673dc / G 0x773dc

ASM 0x673dc..0x67554. CORREGIDO en B-M5.8 (rev. 142, §36.87) contra
dump insn-a-insn — la versión anterior decía (obj, tipo) y contaba mal
los rayos por caso. Firma real: (img r0 → r6, frame r1); el dispatcher
(0x67880-84) llama con r0=img y r1=[sp+0x10] = frame crudo obj[0x24].
Anchor 0x79eb4 (lit 0x12acc @0x67558 + pc 0x673e8); slot Y
*(0x79200) (off −0xcb4, lit @0x6755c) → V = **(0x79200); slot X
*(0x791f8) (off −0xcbc, lit @0x67564) → W = **(0x791f8); r5 = lit
0xffffff @0x67560 = color_line de TODAS las llamadas; r7 = 0xff<<16 =
0xff0000 (@0x673f2-96) = color_seg de los casos 0-3.

Switch por frame: cmp #3 + bhi (SIN signo) 0x674e6 = default; 0..3 via
case_uqi 0x6e990, tabla s8 @0x673fc = 02 15 40 40 → caso 0 → 0x67400,
1 → 0x67426, 2 y 3 → 0x6747c (COMPARTIDO, bytes 0x40/0x40). Rayos
drawLaser 0x67260 (x1, y1, x2, y2; color_line=0xffffff siempre):

- caso 0 (2 rayos): (0,0x3c,0x32,0) @0x67410; (0,0x1e,0x69,V)
  (b 0x6754e @0x67424).
- caso 1 (4): + (0,0x10e,W,0xdc) @0x67466; (0x5a,V,0xa0,0)
  (b 0x6754e @0x6747a; r2=[r4]=V).
- casos 2 y 3 (5, mismo handler 0x6747c): + (0,0x6e,W,0x122)
  (b 0x67548 @0x674e4: r1=0/r2=0x6e en 0x67548-4c, sp[0]=0x122).
- default frame>3 o negativo (0x674e6): los MISMOS 5 rayos pero con
  color_seg = 0xffffff (sp[8]=r5: 0x674f2/0x67506/0x67522/0x67536/
  0x67546).

Confirmado (ya no hipótesis): ráfaga de 2/4/5 rayos según frame de
carga, con V (slot 0x79200) como coordenada viva y W (slot 0x791f8)
como extremo; frame >= 4 dispara la variante blanca. Port 1:1 en
effectobj_draw_laser_effect (§36.87).

### 1.9 drawBossSkillLaser(obj, img) — ELF 0x67568 / G 0x77568

ASM 0x67568..0x67616. CORREGIDO en B-M5.8 (rev. 142, §36.87): la firma
es (obj r0, img r1 → r6) — el dispatcher @0x6788a-8c pasa r1 VIVO con
el handle del pool (r1 se carga en 0x6784a para el check img==0 y no se
toca hasta la llamada); no es "(obj, arg1)" con arg1 indefinido. Lee
obj[+0x1c] (r3), obj[+0xc] (r1), obj[+0x10] (r7), obj[+0x20] (sp+0x1c).
Cámaras: A = **(0x79468) (lit 0x11ef2 @0x67618 + pc 0x67576), B =
**(0x7946c) (lit 0x11ede @0x6761c + pc 0x6758e); el struct del port ya
guarda el puntero del slot, *camera_x/y = A/B. Colores: sp[4] = lit
0xffffff @0x67620, sp[8] = lit 0xffff @0x67624 (ambas llamadas).

- Si obj[+0x1c] > obj[+0x0c] (cmp/ble @0x67594-96): dos drawLaser con
  (x1,y1) = (obj0c−A, obj10−B) fijos y x2 = obj1c−A∓0xa, y2 =
  obj20−B−0x7d en AMBAS (bl @0x675be y b 0x67610 @0x675d4): los ±0xa
  van sobre el par x; el −0x7d es común, no "±".
- Si no: dos drawLaser con (x2,y2) = (obj0c−A, obj10−B) fijos y
  x1 = obj1c−A∓0xa, y1 = obj20−B−0x7d (bl @0x675fc y @0x67610).

Exacto (bl 0x67260): rama vertical → (obj0c−A, obj10−B, obj1c−A−0xa,
obj20−B−0x7d) y (obj0c−A, obj10−B, obj1c−A+0xa, obj20−B−0x7d); rama
contraria → (obj1c−A−0xa, obj20−B−0x7d, obj0c−A, obj10−B) y
(obj1c−A+0xa, obj20−B−0x7d, obj0c−A, obj10−B). Port 1:1 en
effectobj_draw_boss_skill_laser (§36.87).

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

ASM 0x676bc..0x67760. Mismo switch 0x6e990 sobre obj[+0x24] con los
MISMOS constantes que 1.6 (0x0f/0x60/0xff/0x52, 0x06/0x06/0xff/0x12,
0x25/0x5a/0xff/0xca, 0x25/0x5a/0x7d/0xca, default 0) y misma cola
(SetAlpha → DrawImage 0x6964a → bucle DrawSubImage 0x69618). Recibe la
imagen por r1 como drawYellowFocusBeam. CORRECCIÓN B-M5.6 (verificación
contra dump fresco): NO lee tabla de tipos NINGUNA — el redactado
anterior ("la tabla de tipos NO es 0x79490: usa lits 0x11da0/0x11d92")
era erróneo; los lits 0x11da0/0x11d92 (@0x67764/0x67768) son los slots
de cámara 0x79468/0x7946c y x/y relativos son DIRECTOS:
x_rel = obj[+0xc] − **(0x79468); y_rel = obj[+0x10] − **(0x7946c)
(sin el 0x3c*t de 1.6), igual que 1.10 drawBossCanonBeam.

### 1.12 Callers observados

- freeEffectImage ← updateAllEffectObject (contract_paperdoll §8.3).
- loadEffectImage ← createEffectObject (contract_paperdoll §8.2).
- freeAttackEffectImages ← (pendiente grep de xrefs al portear).
- drawLaser ← drawLaserEffect, drawBossSkillLaser.
- drawRedRushBeam / drawYellowFocusBeam / drawBossCanonBeam /
  drawBossMardukBeam ← updateBossUnit / skills de boss (verificar
  xrefs al portear).

## 2. Clúster menú blade / skill-info — u153 (CERRADO 1:1, sin port)

Región ELF 0x29974..0x32da4. Cierra 4 FALTANTES: checkRegistQuickSlotSkill,
drawBladeSimpleInfo, bladeSimpleInfoKey, bladeSimpleInfoTouch.

### 2.0 Globals (anchor GOT 0x79eb4, regla (addr+4)&~1 verificada)

| slot ELF | *slot | papel |
|---|---|---|
| 0x79200 | 0x1ec18c | SCRHEIGHT (int) |
| 0x79210 | 0x1ec188 | CX / ancho pantalla (int) |
| 0x7922c | 0x10675c | tmpBuffer (char[]) |
| 0x79550 | 0x11bc09 | bladeLevel (u8[?] por blade, idx directo) |
| 0x79568 | 0x7d686 | BLADE_NAME (rodata, strings, stride 0x40 (<<6) y 0x39) |
| 0x7958c | 0x7d808 | selectBlade (u8) |
| 0x79590 | (bss) | bladePoints (u8 por blade, ACCESO idx*3 + (s8)idx2 — CORRECCIÓN §2.3, antes "stride 4") |
| 0x795c4 | 0x106f0c | tabla quickslots (bss, filas 0xa: u8 tipo + s16 id — §2.1) |
| 0x796f0 | 0x10ea3e | inGameMenuSelectIdx (u8) |
| 0x796fc | 0x10ea3d | inGameMenuSelectIdx2 (u8) |
| 0x795bc | 0x100418 | BLADE_SUMMON_DATA (ptr; record por blade: stride 0xa, u16 step @+2, u16 skill @+8) |
| 0x795cc | 0xe339e | SKILL_DATA (rodata; s16 @+0x1a leído directo — quirk §2.2) |
| 0x793e8 | 0x106978 | game_locale (u8) |
| 0x797dc | 0x11c5e0 | skillIconImg (array de imágenes, idx<<2) |
| 0x797e0 | 0x102210 | CHAR_NAME (rodata, stride 0x39) |
| 0x797e4 | 0x7d2b4 | BLADE_SKILL_NAME (rodata, stride 0x40 (<<6)) |
| 0x797e8 | 0x7d134 | BLADE_SKILL_EXP (rodata, stride 0x40 (<<6)) |
| 0x792d4 | 0x11c670 | gamePlayingImg (struct; +0x8c, +0x18, +0xc0, +0xcc, +0xe8 imágenes) |

Primitivos usados: GL_SetFontType, GRP_DrawImage 0x6964a,
GRP_DrawSubImage 0x69618, GRP_SetColor 0x69228, drawSimpleText,
drawThickString, getLocalizedString, getBladeDataValue (0x58096, PORTADA),
getBladeSkillValue (0x584c4, PORTADA), setPopupType 0x29e14, play 0x58a20,
getTouchEvent 0x22e24, readyTouchPress 0x22d60, closePointToRect 0x22fac,
sprintf 0x1ad34, __aeabi_idiv.

### 2.1 checkRegistQuickSlotSkill(skillId) — ELF 0x29974 / G 0x39974 — u543 (PORTADA)

ASM 0x29974..0x2999c. Devuelve u8. PORTADA u543 en inventory.c/h como
`inven_check_regist_quickslot_skill(skill_id, quickslot)` (misma tabla
que checkQuickSlotItem §17.0 de contract_hud); golden
tests/quickslot_test.py extendido (831 checks). Contrato verificado
insn a insn SIN erratas.

Recorre 8 filas de `*(0x795c4)` (0x106f0c, .bss llenada en runtime;
fila 0xa bytes): `tipo = (s8)row[0]`; si `tipo == 3` y
`*(s16*)(row+2) == skillId` → 1. Si agota (offset 0x50) → 0.
Tabla en .bss: contenido no visible en el binario (HIPÓTESIS: la llena
la lógica de registro de quickslots al asignar; verificar caller
getActionPopupType @0x29a68 que la consulta para el menú de acción).

Caller: getActionPopupType (uso en rama tmpSkillId, pdc línea ~47718).

### 2.2 drawBladeSimpleInfo() — ELF 0x32810 / G 0x42810

ASM 0x32810..0x32c9c (0x48c B). Sin args relevantes (todo por globals).
Callers: gameMenuPaint @0x422b2, drawInGameMenuSkillTree @0x336fc.

1. `idx = *(u8*)0x10ea3e` (inGameMenuSelectIdx); `CX = *(int*)0x1ec188`
   (via 0x79210); `GL_SetFontType(1)`.
2. Record blade: `sum = *(0x795bc) + idx*0xa`; `step = *(u16*)(sum+2)`.
3. Fondo: `GRP_DrawImage(*(gamePlayingImg(0x792d4)+0x8c), 0xc, 0x30, ...)`.
4. Icono skill: `id = *(s16*)(*(0x795cc) + 0x1a)` — QUIRK: la id se lee
   de SKILL_DATA+0x1a fija (no depende de idx en este acceso); icono =
   `skillIconImg[id]` (idx<<2); `GRP_DrawSubImage(icon, 0xf, 0x33,
   0x12, 0x12, ...)`.
5. Fila y=0x36 (título): `getLocalizedString(BLADE_NAME + idx*0x40)`
   (BLADE_NAME via 0x79568, idx<<6); sprintf en tmpBuffer:
   locale==2 → fmt "%s\n(STEP %d)" @0x75f3c; resto → "%s (STEP %d)"
   @0x75f49; args (nombre, bladeLevel[idx] via 0x79550/0x11bc09).
   drawSimpleText(tmpBuffer, x=CX+0xf, 0x36, 0xb4?, sp: 3, 0, 0xffffff).
6. Fila y=0x5e: locale==2 → "%s LV %d" @0x75f56 con
   getBladeDataValue(idx,9); resto → "KEY_STR_171" @0x75f5f +
   CHAR_NAME + step*0x39 (CHAR_NAME via 0x799e0/0x102210) + fmt
   "%s [%s] LV %d" @0x75f6b con getBladeDataValue(idx,9).
   drawSimpleText y=0x5e color 0xf0.
7. Fila y=0x72: "ATK:%d DEF:%d HP:%d" @0x75f79 con
   getBladeDataValue(idx,3/4/5). color 0xf0.
8. Fila y=0x86: fmt "%s [%d] %s [%d sec]" @0x75fa5 con
   getLocalizedString(KEY_STR_161 @0x75f8d) + getBladeDataValue(idx,1)/0xa
   y getLocalizedString(KEY_STR_160 @0x75f99) + getBladeDataValue(idx,0)/0xa
   — QUIRK: ambos valores divididos por 10 (__aeabi_idiv con divisor 0xa).
   color 0xf0.
9. Fila y=0x9a (skill): `skillId2 = *(s16*)(sum+8)`;
   locale==2 → drawSimpleText directo con
   BLADE_SKILL_NAME + skillId2*0x40 (via 0x799e4/0x7d2b4), color 0xfee86d;
   resto → sprintf "%s [%s]" @0x75fc5 con getLocalizedString(KEY_STR_162
   @0x75fb9) + getLocalizedString(BLADE_SKILL_NAME + skillId2*0x40);
   color 0xf0. Ambas y=0x9a.
10. Fila y=0xae (exp del skill): si `0 <= skillId2 <= 5`:
    `flags = 1 << skillId2`;
    - `flags & 0x24` (bits 2,5) → "%s [%d]" @0x75fd7 con
      getLocalizedString(BLADE_SKILL_EXP + skillId2*0x40, via
      0x799e8/0x7d134) y getBladeSkillValue(idx).
    - `flags & 0x1b` (bits 0,1,3,4) → "%s [%d%s]" @0x75fcd igual +
      literal "%" @0x75fcd+0x... (rodata "%") como 3er arg.
    - QUIRK: los bits que muestran PORCENTAJE son 0,1,3,4; los que
      muestran valor plano 2,5.
    Si skillId2 > 5 (unsigned) → fila vacía. drawSimpleText y=0xae
    color 0xdc.
11. Fila y=0xc2 (peso): "KEY_STR_167" @0x75fdf + fmt "%s : %d" @0x75feb
    con getBladeDataValue(idx,8). x=CX+0xe1 (¡no +0xf!), y=0xc2,
    color 0xf0, sp[0]=2.
12. Fila y=0xd6 (nivel): `lvl = bladeLevel[idx]`;
    nombre = getLocalizedString(BLADE_NAME + idx*0x40);
    - lvl <= 0x13 → KEY_STR_169 @0x75ff3, fmt "%s %s" @0x75d7e,
      color 0xfee86d.
    - lvl > 0x13 → KEY_STR_170 @0x75fff, fmt "%s %s" @0x75d7e,
      color 0x878181.
    drawSimpleText y=0xd6 color 0xdc.
13. Pie: `GRP_DrawImage(*(gamePlayingImg+0xc0), x=CX+0x78,
    y=SCRHEIGHT-0x3c, 1, ...)` (SCRHEIGHT via 0x79200/0x1ec18c);
    `GRP_SetColor(0x443419)`; `drawThickString(KEY_STR_259 @0x7600b,
    x=CX+0x78, y=SCRHEIGHT-0x30, 4)`.

### 2.3 bladeSimpleInfoKey() — ELF 0x32c9c / G 0x42c9c

ASM 0x32c9c..0x32d48. Caller: gameMenuPaint @0x422ba.

1. `bKey = *(u8*)0x1066f8` (via 0x79254); si 0 → exit.
2. `kc = *(int*)0x1066f4` (keyCode, via 0x79258):
   - `kc == -5 || kc == 0x35` → bloque 0x32cc8 (CORRECCIÓN u524:
     `adds #5` beq @0x32cb2 y `cmp #0x35` beq @0x32cc6 caen AMBOS en
     0x32cc8; el reparto seleccionar/subir-nivel lo hace `idx2 == 3`
     dentro del bloque, NO la tecla; antes se decía "0x35 → rama
     subir nivel").
   - `kc+5 > 0`: si `kc == 0x30` ('0') → cerrar; resto → exit.
   - `kc+5 < 0`: si `kc == -0x10` → cerrar; resto → exit.
3. Cerrar (0x32d16): `setPopupType(0)` (0x29e14); `play(0x1c, 0)`.
4. Bloque 0x32cc8: `idx2 = *(u8*)0x10ea3d`;
   `idx = *(u8*)0x10ea3e` (inGameMenuSelectIdx, via 0x796f0);
   - `idx2 == 3` → `*(u8*)0x7d808 = idx` (selectBlade, via 0x7958c);
     `setPopupType(0)`; `play(0x1b, 0)`.
   - `idx2 != 3` (0x32cea) → subir nivel:
     `base = *(0x79550)` (bladeLevel, 0x11bc09); `lvl = base[idx]`;
     si `lvl > 1`: `pts = *(0x79590)` (bladePoints);
     `pts[idx*3 + (s8)idx2] += 1` — CORRECCIÓN u524 (errata del
     "quirk stride 4"): asm @0x32d04-08
     `lsls r5,r2,#1; adds r5,r5,r2; adds r1,r5,r1` donde
     r1 = (s8)idx2 desde 0x32cd0 → offset = idx*3 + (s8)idx2
     (el doc u153 leyó el último add como +idx); `base[idx] -= 1`.
     `play(0x1b, 0)`.

### 2.4 bladeSimpleInfoTouch() — ELF 0x32d48 / G 0x42d48

ASM 0x32d48..0x32da4. Caller: gameMenuPaint @0x422b6.

1. `t = getTouchEvent()` (0x22e24) → r4 = &t (x,y en 2 words, ldm).
2. `press = readyTouchPress()` (0x22d60); si != 0 → exit.
3. `y = *(int*)0x1ec18c - 0x41` (SCRHEIGHT-65, via 0x79200);
   `closePointToRect(t.x, t.y, 0x136, y, 0x64, 0x23)` (0x22fac) —
   rect x=0x136, y=SCRHEIGHT-0x41, w=0x64, h=0x23 (botón "elegir").
   RESUELTO u524: orden de args confirmado (t.x, t.y, 0x136,
   SCRHEIGHT-0x41, 0x64, 0x23); r2 = 0x9b<<1 = 0x136,
   r3 = SCRHEIGHT-0x41.
4. Si dentro: `idx = *(u8*)0x10ea3e`;
   `*(u8*)0x7d808 = idx` (selectBlade, via 0x7958c);
   `setPopupType(0)`; `play(0x1b, press=0)`.

## 3. drawSkillSimpleInfo(x, y, skillIdx) — u154 (CERRADO 1:1, sin port)

ELF 0x32da4..0x333f8 (0x654 B). Caller: drawInGameMenuSkillTree @0x33c2a
(args 0xa, 0x1e, skillIdx — pdc). Anchor 0x79eb4 verificado
(`add r6,pc` @0x32db4 → base 0x32db0 + 0x470fc).

### 3.0 Globals

| slot ELF | *slot | papel |
|---|---|---|
| 0x795cc | 0xe339e | SKILL_DATA (rodata): record por skillIdx, stride 0x1a. Campos s16: +0 tipo (0 = ACTIVA, !=0 = PASIVA), +2 (usado *0x12), +0x10 req?, +0x12 s16, +0x14 s16, +0x16 s16 |
| 0x797ec | 0x11c31d | addSkillLevel (u8 por skillIdx) |
| 0x797f0 | 0xdd19e | ACTIVE_SKILL_DETAIL_DATA (rodata): record por detailIdx (r7), stride 0xe. s16: +0, +2 coste MP/nivel, +4 extra, +6, +8, +0xa, +0xc |
| 0x797f4 | 0xdfbba | SKILL_FRONT_EXPLANATION (rodata strings, offset skillIdx*0x6b) |
| 0x797f8 | 0xdd0ee | PASSIVE_SKILL_DETAIL_DATA (rodata): record por detailIdx, stride 5. u8: +0 id, +1, +2, +3, +4 |
| 0x79790 | 0xe24b0 | SKILL_KOREAN_NAME (rodata strings, offset skillIdx*0x27) |
| 0x7922c | 0x10675c | tmpBuffer |
| 0x793e8 | 0x106978 | game_locale (u8) |
| 0x792d4 | 0x11c670 | gamePlayingImg (+0x8c fondo) |
| 0x797dc | 0x11c5e0 | skillIconImg (icono = slot[s16 id<<2]) |
| 0x79318 | 0x11181c | unitIndex (ptr; +0x90 s16 leído) |
| 0x795ec | 0x11c37f | mySkillLevel (u8 por skillIdx) |

Primitivos: drawButtonInfoWindow2 0x29cf0, getActiveSkillDetailDataIndex
0x569b8, getPassiveSkillDetailDataIndex 0x569e0, GRP_DrawImage 0x6964a,
GRP_DrawSubImage 0x69618, GRP_SetColor 0x69228, GL_DrawString 0x6c414,
drawSimpleText, sprintf 0x1ad34, __aeabi_idiv 0x6e9b8,
getLocalizedString.

### 3.1 Flujo (cuerpo citado por instrucción)

1. `rec = SKILL_DATA + skillIdx*0x1a` (0x32db6..0x32dbc);
   `tipo = (s16)rec[0]` (0x32dba); si tipo == 0 →
   `detailIdx = getActiveSkillDetailDataIndex(skillIdx)` (0x569b8),
   si no → `getPassiveSkillDetailDataIndex` (0x569e0). r7 = detailIdx.
2. `drawButtonInfoWindow2(x, y, 1, ...)` (bl 0x29cf0 @0x32dd6).
3. Fondo: `GRP_DrawImage(*(gamePlayingImg+0x8c), x+5, y+0x10, 0)`
   (0x32dda..0x32df2).
4. Icono: `id = (s16)rec[0]` otra vez (0x32e18..0x32e1e);
   `icon = skillIconImg[id*4]` (r0 = id<<2);
   `GRP_DrawSubImage(icon, x+8, y+0x13, 0x12, 0x12, ...)`;
   QUIRK: usa rec[0] (campo tipo) como id de icono — para activas
   tipo==0 → icono 0. (HIPÓTESIS: rec[0] guarda el id de icono y el
   flag activo/pasivo se deduce por otro campo; verificar en A/B.)
5. `lvl = mySkillLevel[skillIdx]`; `lvlEff = lvl ? lvl : 1`
   (0x32ea4..0x32eb8).
6. Título (y+0x16): `getLocalizedString(SKILL_KOREAN_NAME +
   skillIdx*0x27)`; sprintf tmpBuffer:
   - addSkillLevel[skillIdx] > 0 → "%s (%d/%d) + %d" @0x76017 con
     (nombre, lvlEff, *(s16*)(rec+0x10), addSkillLevel[skillIdx]).
   - si no → "%s (%d/%d)" @0x76027 con (nombre, lvlEff, rec[0x10]).
   `drawSimpleText(tmpBuffer, x+0x24, y+0x16, 0xb9, sp: 5, 0, 0)`;
   `GRP_SetColor(0xffffff)` antes (0x32e30).
7. Fila nivel (GL_DrawString x+6, y+0x41): `GRP_SetColor(0x12c709)`
   (0x32ec0). Casos:
   - addSkillLevel[skillIdx] > 0: locale==2 → "Lv%d + %d" @0x76032
     (lvlEff, add); resto → "%s Lv%d + %d" @0x7603c (nombre, lvlEff,
     add).
   - addSkillLevel == 0 y lvl > 0: locale==2 → "Lv%d" @0x76049 (lvl);
     resto → "%s Lv%d" @0x7604e (nombre, lvl).
   - addSkillLevel == 0 y lvl == 0 → no dibuja nada.
8. Fila MP (GL_DrawString x+0xc9, y+0x41, align 2) — solo activas
   (tipo == 0, 0x32f6a..0x32f6c): `GRP_SetColor(0xffff)` (0x32f6e);
   `det = ACTIVE_SKILL_DETAIL_DATA + detailIdx*0xe`;
   `mp = lvlEff * (s16)det[+2] + (s16)det[+4]` (0x32f80..0x32f90,
   verificado en crudo); sprintf "MP %d" @0x76056.
9. Explicación 1 (drawSimpleText x+6, y+0x55, color 0xd7):
   `GRP_SetColor(0xffffff)` (0x32fa6);
   `getLocalizedString(SKILL_FRONT_EXPLANATION + skillIdx*0x6b)`
   (via 0x797f4). Valores:
   - ACTIVA y det[+4] == 0: arg = lvlEff*(s16)det[+6] + (s16)det[+8]
     (0x32ffc..0x33012).
   - ACTIVA y det[+4] != 0: arg = (lvlEff*(s16)det[+0xa] + (s16)det[+0xc])
     / 0x12 (__aeabi_idiv) + lvlEff*(s16)det[+6] + (s16)det[+8]
     (0x32fd2..0x3303c).
   - PASIVA y 0 <= (skillIdx-0x58) <= 8 (u8): b = PASSIVE_SKILL_DETAIL_DATA
     + detailIdx*5; arg = lvlEff*b[1] + b[2] + lvlEff*b[3] + b[4]
     (0x33050..0x33080).
   - PASIVA resto: b = ...*5; arg = lvlEff*b[1] + b[2] (0x32fbe..0x32fda).
10. Fila KEY_STR_109 (GL_DrawString x+0x5d, y+0xaa, align 1) — solo
    si lvl == 0 (0x33134..0x33138): req = (s16)rec[0x12];
    `heroVal = *(s16*)(*(0x11181c) + 0x90)`; si req > heroVal →
    `GRP_SetColor(0xff0000)` (0x3314c: r0 = 0xff<<16), si no 0xffffff;
    sprintf "%s: %d" @0x75e46 con getLocalizedString(KEY_STR_109 @0x75bbd)
    y req.
11. Fila KEY_STR_110 (GL_DrawString x+0x5d, y+0xbe, align 1) — si
    `rec[0x14] >= 0` y `mySkillLevel[rec[0x14]] < (s16)rec[0x16]`
    (0x331a8..0x331c2): `GRP_SetColor(0xff0000)`;
    sprintf "%s (LV %d) %s" @0x7605c con
    getLocalizedString(SKILL_KOREAN_NAME + rec[0x14]*0x27),
    (s16)rec[0x16], getLocalizedString(KEY_STR_110 @0x75e4d).
    QUIRK: rec[0x14] se usa como ÍNDICE de skill (skill requerido) y
    rec[0x16] como nivel requerido.
12. Fila siguiente nivel (GL_DrawString x+6, y+0x8c) — solo si
    lvl > 0 (0x33206) y `lvl < (s16)rec[0x10]` (0x3321e):
    `GRP_SetColor(0x12c709)`; locale==2 → "Lv%d" @0x76049 con lvl+1;
    resto → "%s Lv%d" @0x7604e con (nombre, lvl+1). Y MP siguiente
    (x+0xc9, y+0x8c, align 2) si tipo==0: `GRP_SetColor(0xffff)`;
    `mpNext = (lvl+1)*(s16)det[+2] + (s16)det[+4]`; "MP %d" @0x76056.
    Explicación 2 (drawSimpleText x+6, y+0xa0, color 0xd7): mismo
    cálculo que §3.1-9 pero con lvl+1 en vez de lvlEff.
13. Fin: sp += 0x44; pop.

## 4. drawInGameMenuSkillTree() — u155 (CERRADO 1:1, sin port)

ELF 0x333f8..0x3477c (0x1384 B). Caller: gameMenuPaint @0x42286.
Anchor 0x79eb4 (`add r5,pc` @0x33404, base 0x33400 + 0x46ab0).

### 4.0 Globals (nuevos respecto a §2/§3)

| slot ELF | *slot | papel |
|---|---|---|
| 0x791f8 | 0x1ec190 | SCRWIDTH (int) |
| 0x79200 | 0x1ec18c | SCRHEIGHT (int) |
| 0x79210 | 0x1ec188 | CX (int) |
| 0x79214 | 0x1ec184 | CY (int) |
| 0x79704 | (ptr) | simpleInfoStatus (int) |
| 0x79674 | 0x10e9d3 | select_active_skill_select (u8): 0=lista blades, 1/2= árbol activas/pasivas |
| 0x79678 | (u8) | tmpSkillId |
| 0x797fc | (ptr) | PASSIVE_SKILL_TREE_DATA (bss/runtime) |
| 0x79800 | (ptr) | ACTIVE_SKILL_TREE_DATA (bss/runtime) |
| 0x79804 | (ptr) | length (int, ancho del tooltip) |
| 0x794a4 | (u8) | heroID |

Reutilizados de §2/§3: inGameMenuSelectIdx 0x796f0/0x10ea3e,
inGameMenuSelectIdx2 0x796fc/0x10ea3d, SKILL_DATA 0x795cc/0xe339e,
SKILL_KOREAN_NAME 0x79790/0xe24b0 (stride 0x27), skillIconImg 0x797dc,
gamePlayingImg 0x792d4 (+0x8c, +0x18, +0xcc, +0xe8), mySkillLevel
0x795ec, addSkillLevel 0x797ec, unitIndex 0x79318 (+0x90 s16, +0xc4
int = skill points), tmpBuffer 0x7922c, bladeLevel 0x79550, BLADE_NAME
0x79568, selectBlade 0x7958c, game_locale 0x793e8.

Primitivos: memset, drawGameUIBox, drawGameUIWidthBox,
drawGameUIActiveBox, drawCancelButton, GRP_FillBox, GRP_SetColor,
GRP_SetAlpha, GRP_SetScale, GRP_DrawImage 0x6964a, GRP_DrawSubImage
0x69618, GRP_DrawImageEX 0x69736, GRP_DrawSubImageEX 0x69668,
GL_SetFontType, GL_DrawString 0x6c414, drawThickString, drawSimpleText,
getImageStringLength, strcpy, sprintf 0x1ad34, getBladeDataValue 0x58096
(PORTADA), drawBladeSimpleInfo (§2.2), drawSkillSimpleInfo (§3).

### 4.1 Flujo

1. `W = *(int*)0x1ec190` (SCRWIDTH); `H = *(int*)0x1ec18c`; memset
   buffer 0x30; construye en pila los strings "Blade" (0x33420..0x33440,
   literales 0x64616c42/0x69746341/0x6576/0x73736150/0x657669).
2. `drawGameUIBox(0, 0, W, H)`; `drawGameUIWidthBox(4, 4, 0x44, ...)` —
   si select == 0..2 pestaña.
   `GRP_SetColor(0x94a6c4)`; `GL_SetFontType(2)`;
   `drawThickString(KEY_STR_228 @0x7606a, 0x22, 0xe, 4)`;
   `GL_SetFontType(1)`.
3. Pestañas (loop r6 = 0..2, 0x33478..0x334c0):
   `drawGameUIWidthBox(0x18 + r4, 0x1e, 0x40, ...)` (r4 empieza 0x18,
   += 0x45); color 0x1d8ff si `r6 == *(u8*)0x10e9d3` (pestaña activa),
   0x99b2da resto; `GL_DrawString(buf + r6*0x10, x, 0x29, 4)`.
4. `GRP_SetColor(0x313958)`;
   `GRP_FillBox(CX+0xa, 0x28, W/2-0x14, H-0x41)`;
   `drawCancelButton()`.
5. Si `*(u8*)select_active_skill_select != 0` → ÁRBOL (6), si no →
   LISTA DE BLADES (7).
6. ÁRBOL (0x3350c..0x33c2a):
   a. `GL_SetFontType(0)`; `GRP_SetColor(0x283951)`;
      `GRP_FillBox(0x7d, 0x37, 0x72, 0xe)`;
      `GRP_SetColor(0xf97968)`;
      `GL_DrawString("SKILL POINT" @0x7609f, 0x8d, 0x38, 0)`;
      `GRP_SetColor(0xf1cf0c)`; sprintf(tmpBuffer, "%d" @0x7609d?,
      `*(int*)(*(unitIndex) + 0xc4)`);
      `GL_DrawString(tmpBuffer, 0xeb, 0x38, 2)`.
   b. Cruz central: FillBox 0x30436f (0x7f,0x39,0xa,0xa), 0x3b4c6d
      (0x80,0x3a,0x8,0x8), 0x8a95b8 (0x83,0x3a,0x2,0x8) y
      (0x80,0x3d,0x8,0x2).
   c. 4 cajas del árbol: drawGameUIBox en (0x14,0x50), (0x88,0x50),
      (0x14,0xc4), (0x88,0xc4), todas 0x5f x 0x64.
   d. Loop de 0x10 nodos (r6 = 0..0xf, 0x3389a..0x33ba2):
      - `tree = (select==1) ? PASSIVE_SKILL_TREE_DATA (0x797fc)
        : ACTIVE_SKILL_TREE_DATA (0x79800)` — wait: 1 → 0xfffff948,
        2 → 0xfffff94c (ambas ramas en 0x33896..0x338a6);
        `hero = *(u8*)0x798c4`;
        `skillId = (s16)*(tree + hero*4 + (r6/4)*0xc + (r6&3))`
        (byte leído, s16 extendido — árbol de 12 bytes por héroe,
        4 nodos por bloque de 0xc, 3 bloques).
      - coords: `col = r6 & 3`; x = col<=1 ? 0x24 + col*0x2d
        : 0x97 + (col-2)*0x2d (0x338d8..0x338f0, r7);
        `row = r6/4`; y = 0x25*row + 0x67 (r2; rama >7 inalcanzable
        con 0x10 nodos).
      - si `skillId == (s8)*(u8*)inGameMenuSelectIdx` (nodo
        seleccionado): `drawGameUIActiveBox(x, y, 0x22, 0x22)`;
        `GRP_DrawImage(*(gamePlayingImg+0x18), x+0x16, y+0x11)`;
        si `simpleInfoStatus == 1`: strcpy(tmpBuffer,
        SKILL_KOREAN_NAME + skillId*0x27);
        `*length = getImageStringLength(tmpBuffer)`;
        SetColor(0); SetAlpha(0x64);
        `GRP_FillBox(x+0xd - *length/2 - 2, y-0x11, *length+4, 0x10)`;
        SetColor(0xffffff);
        `GL_DrawString(tmpBuffer, x-0xf, y+0xb, 1)`;
        si no: `GRP_SetScale(3)`;
        `GRP_DrawImageEX(*(gamePlayingImg+0x8c), x, y, 4)`.
      - si `skillId >= 0` y NO seleccionado: `GRP_SetScale(3)`;
        `icon = skillIconImg[(s16)SKILL_DATA[skillId*0x1a] << 2]`;
        `GRP_DrawSubImageEX(icon, x, y, 0x12, 0x12, 4)`.
      - overlay atenuado: `rec = SKILL_DATA + skillId*0x1a`; si
        `(s16)rec[0x12] > *(s16*)(*(unitIndex)+0x90)` O (`(s16)rec[0x16]
        >= 0` Y `mySkillLevel[rec[0x14]] < (s16)rec[0x16]`):
        SetColor(0); SetAlpha(0x96); `GRP_FillBox(x, y, 0x18, 0x18)`.
      - etiqueta de nivel: `myLvl = mySkillLevel[skillId]`;
        `GRP_SetColor(0x1e1f2f)`;
        `GRP_FillBox(x+0x18 o x+0x1e (según myLvl<=9), y+0xc, 7 u 0xd,
        0xb)` (0x33a74..0x33a96);
        si `addSkillLevel[skillId] > 0`: segunda caja
        (x+0x24/0x2a, y+0xc, 0x12/0x18, 0xb) y
        sprintf(tmpBuffer, "%d+%d" @0x760ab, myLvl, add);
        si no: sprintf(tmpBuffer, "%d" @0x760b1 (lit 0x412b2), myLvl);
        SetColor(0xffffff);
        `GL_DrawString(tmpBuffer, x+0x12, y+0xb, 0)`.
      - fin loop: r6 == 0x10.
   e. `tmpSkillId = tree[hero*4 + (sel/4)*0xc + (sel&3)]` (mismo
      índice con inGameMenuSelectIdx, división SIGNED por 4 con
      corrección de signo 0x33bd0..0x33bf8, citada: r1 = sel<<0x18 >>
      0x1f >> 0x1e + sel >> 2).
      Si `simpleInfoStatus == 1` y `tmpSkillId <= 0x7f`:
      `GL_SetFontType(0)`;
      `drawSkillSimpleInfo(CX+0xa, 0x1e, tmpSkillId)` (bl 0x32da4
      @0x33c2a).
7. LISTA DE BLADES (0x3350c rama else..0x33700):
   `arg_2ch = 0x276` (lit @0x33744); y0 = 0x4c; loop r7 = 0..5:
   - `GRP_SetColor(0x233145)`; `GRP_FillBox(0x14, y0-3, 0xdc, 0x15)`;
     si `inGameMenuSelectIdx == r7` → `GRP_SetColor(0x4263a6)` y
     repite FillBox (fila seleccionada).
   - `lvl = bladeLevel[r7]` (via 0x79550);
     si `lvl < 0`: `GRP_DrawImage(*(gamePlayingImg+0xcc), 0x19, y0)`
     y `GL_DrawString(BLADE_NAME + r7*0x40, ..., 0xaaaaaa)` (bloqueado).
   - si no: si `selectBlade == r7` (via 0x7958c):
     `GRP_DrawSubImage(*(gamePlayingImg+0xe8), 5, y0+2, 0x10, 0x10)`;
     color 0xffc000; si no: color 0xaaaaaa si lvl==0, 0x298ad9 resto.
     `GRP_SetColor(<elegido>)`;
     `GRP_DrawImage(*(gamePlayingImg+0x8c), 0x16, y0-5)`;
     icono: `icon = skillIconImg[(s16)*(SKILL_DATA+0x1a) << 2]` —
     QUIRK 1:1: aquí el índice es `SKILL_DATA[0x1a]` FIJO (sin
     multiplicar por r7: `ldrsh r2,[r2,r1]` con r1=0x1a sobre la base,
     0x335ec..0x335f8); `GRP_DrawSubImage(icon, 0x19, y0, 0x12, 0x12)`.
   - `val = getBladeDataValue(r7, 9)`; si `val <= 0`:
     strcpy(tmpBuffer, BLADE_NAME + r7*0x40) (texto gris); x=0x8c.
     Si no: locale==2 → `GL_DrawString(nombre, 0xb4, 0x4e)` y
     sprintf "Lv %d" @0x76076 (x=0xbe); resto →
     `GL_DrawString(nombre, 0x96, 0x4e, 2)` y sprintf "Level %d"
     @0x7607c (x=0xa0).
   - `GL_DrawString(tmpBuffer, x, 0x4e, 0)`.
   - y0 += 0x25; fin loop r7 == 6.
   - Cierre (0x336aa..0x33700): `idx = *(u8*)inGameMenuSelectIdx`;
     `lvl = bladeLevel[idx]`; `lvlS = (s8)lvl` (r4 = lvl<<0x18);
     - `lvlS < 0` → drawSimpleText(KEY_STR_1896 @0x76085, 0,
       CY-0x28, CY/2-0x50, 5, 1, color 0xfff9d7).
     - `lvl == 0` → drawSimpleText(KEY_STR_1897 @0x76092, ídem).
     - resto → `*(u8*)0x10ea3d = 3` (inGameMenuSelectIdx2);
       `drawBladeSimpleInfo()` (§2.2).

### 4.2 Quirks

- Índice del árbol: byte por héroe con layout `hero*4 + (i/4)*0xc +
  (i&3)` — tabla de 0xc bytes por héroe, 4 nodos s16 por bloque;
  división con signo corregida a mano en 0x33bdc..0x33bf8.
- skillId 0xff/negativo = nodo vacío (no dibuja icono).
- Los dos árboles (activas/pasivas) comparten estructura; el flag
  select_active_skill_select decide la tabla (1 → 0x797fc, 2 → 0x79800).
- Icono de la lista de blades usa SKILL_DATA[0x1a] fijo (igual que
  §2.2 paso 4) — mismo patrón que apoya la HIPÓTESIS de §3.1-4.

## 5. Clúster HUD de combate: daño, crítico, grenade, missile — u156 (CERRADO 1:1, sin port)

Funciones sin args, llamadas desde gamePlayingPaint (0x462/0x466/0x46a/
+0x46e). Anchor 0x79eb4 verificado en las 4 (add rX,pc con literales
positivos y negativos — ojo: el offset NEGATIVO es 0x100000000-lit, no
lit&0xffff; u156 corrigió varias filas de §2/§3/§4 por esto).

### 5.0 Globals

| slot ELF | *slot | papel |
|---|---|---|
| 0x79eb0 | 0x11009c | damagePrint (array de records 0xc, 0xf0/0xc = 20 entradas) |
| 0x79970 | 0x110024 | criticalPrint (array de records 0xc, 0x78/0xc = 10 entradas) |
| 0x7941c | 0x1d649c | canvas del suelo compuesto 1024×1024 u16 (CORREGIDO u204: NO es fieldMap/alias — el word en reposo del slot es 0x1d649c, buffer .bss; ver contract_map §3 Globals) |
| 0x799ac | 0x10feec | grenadeSlot (2 records de 0x24) |
| 0x79250 | 0x1ea100 | g_nGameCounter (int) |
| 0x79a3c | 0x1303c4 | m_cEffectImage (tabla de imágenes; ver §1.0) |
| 0x79968 | 0x11c62c | combatEffectImg (tabla; +0x10, +0x14, +0x38 imgs) |
| 0x792d4 | 0x11c670 | gamePlayingImg |
| 0x79420 | 0x116508 | fieldMap (struct; +0x519e s16 scroll X, +0x51a0 s16 scroll Y; UNIQUE slot, corregido u204) |
| 0x79a38 | 0x1106d0 | missileData (15 records de 0x14; el 0x79a34 del trazado u156 era errata, corregido u547) |
| 0x7935c | 0x1119fc | directPoint (celdas; +0xa4 + idx*0x1e0, s16 @+2; el 0x79358 del trazado u156 era errata, corregido u547) |
| 0x792d4 | 0x11c670 | gamePlayingImg (drawMissile usa este slot; el 0x793dc del trazado u156 era errata, corregido u547) |

Corrección (u547): missileData slot = 0x4b62e + 0x2e40a = 0x79A38 →
0x1106d0 (add rX,pc → base insn+4). directPoint (drawMissile): lit
0x2dd0e, add r3,pc @0x4b64a → base 0x4b64e → slot 0x7935c → 0x1119fc.
gamePlayingImg (drawMissile): lit 0x2dc70, add r2,pc @0x4b660 → base
0x4b664 → slot 0x792d4 → 0x11c670.

Primitivos nuevos: drawImageNumber 0x6084c, GRP_SetAlphaTable 0x69240,
setShake, createParticleObject, __aeabi_idivmod 0x6ea94,
__gnu_thumb1_case_uhi 0x6e9a4.

### 5.1 drawDamagePrint() — ELF 0x467c8 / G 0x567c8 — u545 (PORTADA, 6 correcciones)

ASM 0x467c8..0x46b60. Bucle de 20 records de 0xc sobre damagePrint
(0x11009c): fin en r7 == damagePrint+0xf0 (0x46b42..0x46b4c). PORTADA
u545 en combat.c/h como `combat_draw_damage_print(DamagePrintEnv*)`
(hooks de handles crudos); golden tests/dmgprint_test.py (70 casos).
Anchor verificado: r1 = 0x79eb4 (lit 0x336e0 @0x46a68, add @0x467d0);
damagePrint = *(0x79eb4 + 0x78) (lit 0xfffffab8 @0x46a6c); fieldMap =
*(0x79eb4 - 0xa94 = 0x79420); gamePlayingImg = *(0x79eb4 - 0xbe0 =
0x792d4) (lit 0xfffff420 @0x46a84); combatEffectImg = *(0x79eb4 - 0x54c
= 0x79968) (lit 0xfffffab4 @0x46a90/0x46b64). Cámara u16 con resta
truncada a u16 y sxth en cada uso. Jumptable uhi @0x46812 verificada
word a word (los 16 targets del contrato son correctos).

Record: +0 u8 tipo (<0 o >0xf = skip; A DIFERENCIA de §5.2 aquí
tipo == 0 SÍ dibuja), +2 s16 x, +4 s16 y, +6 u8 subtipo, +8 u32 valor.

CORRECCIONES u545 (re-traza capstone insn a insn):
a. **Tipos 12/13 NO llevan bloque extra**: son SetColor(0xe8bb00 /
   0x12c709) + draw común (0x468e6-ec; el contrato los enviaba al
   bloque 0x468bc). El bloque extra es EXCLUSIVO de los casos 14 y 15.
b. **Bloque extra** (0x468bc..0x468e4): GRP_DrawSubImageEX(x - 0x1e, y,
   0xb, 0xb, gamePlayingImg[0], 0x8b, 0, 3, 4, 0) — r3 = 0xb (h), no
   0x8b; el img es gamePlayingImg[0] (ldr r3,[r3] @0x468ca, no el slot
   directo) y la firma real es (x, y, w, h, img, srcx, srcy, p8, p9,
   p10). El número previo: drawImageNumber(valor, x-0xf, y, 3, sp0=4,
   0, 3, 0) — r3 = 3, sp0 = 4 (el contrato no especificaba).
c. **Caso 0**: la tabla del bl 0x69240 es GRP_SetScale (no "alpha"):
   {8→5, 7→0xf, 6→0xa, 5→8, 4→5, resto→0}. Con sub <= 2 el
   `strh rec[4] -= 6` MUTA el record persistente (0x11009c) pero el
   draw usa el y YA cargado (r5 @0x467f4): efecto diferido al
   siguiente frame — el port replica la escritura. SetAlpha(0x28*
   (sub+1)) para sub <= 2 (incluye sub < 0) y SetAlpha(0xc8) para
   sub 3..4. El draw final tiene sp0 = 0 (no el 4 del común: el
   `b 0x46956` @0x46956 salta el `str r3,[sp]` @0x46850).
d. **Caso 8**: GRP_DrawImageEX(img, x, y, 4, 7, 1) — r3 = 4 y el 7 va
   en sp0 (el contrato decía "r3=7/sp: 4,1"). idx = {7:1, 6:2, 5:3,
   4:4, resto:5} sobre combatEffectImg; SetAlpha(0xc8) para sub > 3
   (alcanzado por 4/5/6/7 vía 0x46a3e) y SetAlpha(0x32*sub) para
   sub <= 3 (muls SIGNED: sub < 0 da alpha negativa).
e. **Caso 9**: la cruz usa SIEMPRE y ± ox (la 1ª rama es (x-ox, y-ox),
   no (x-ox, y)) y las 4 ramas traen srcy propio (0, 0xc, 0x18, 0x25)
   con tamaños (0xc,0xc)x2, (0xd,0xc), (0xa,0xc) y spc=4; img =
   combatEffectImg[0xe] ([r5,#0x38]). Skip si (s8)sub <= 4 y sub
   impar (bit0 del byte).
f. **Casos 2/4**: GRP_DrawSubImage(x, y, 0x2f, 0x15,
   gamePlayingImg[4], sp4 = 0x2f en el caso 2 y 0 en el 4) — el
   contrato no distinguía el sp4.

Sin cambios: draw común de 1/5/6/10/11/12/13 = drawImageNumber(valor,
x, y, 4, sp0=4, sp4=0, sp8=3, spc=0) tras el SetColor del caso;
SetAlpha(0x32*sub + 0x37) si sub <= 2 en los casos 2/4/7 (muls
signed); caso 7 usa gamePlayingImg[5] ([r5,#0x14]) y GRP_DrawImage
(bl 0x6964a) con r3=0, sp0=0.

QUIRK: los casos 2/4/7 leen gamePlayingImg (0x792d4), NO
combatEffectImg — el "icono" viene de la imagen de juego en +0x10/0x14.

### 5.2 drawCriticalPrint() — ELF 0x48c50 / G 0x58c50 — u544 (PORTADA, 4 correcciones)

ASM 0x48c50..0x48d20. Bucle de 10 records de 0xc sobre criticalPrint
(0x110024), fin en +0x78 (0x48d16..0x48d1c). PORTADA u544 en combat.c/h
como `combat_draw_critical_print(const CombatPrintEnv*)` (hooks de
handles crudos, patrón DropDrawEnv); golden tests/critprint_test.py
(15 casos). Anchor CORREGIDO: NO es el universal 0x79eb4 — literal
0x30d16 @0x48d24 con `add r4,pc` @0x48c56 (base 0x48c5a) → GOT slot
0x79970 (→ 0x110024; §5.0 ya lo listaba).

Record: +0 u8 tipo, +2 s16 x, +4 s16 y, +6 u8 subtipo, +8 u32 valor.

CORRECCIONES u544 (re-traza capstone insn a insn):
1. **Solo tipo == 0 dibuja**: `bmi` @0x48c66 salta tipo < 0 y el
   `cmp r5,#0; bne` @0x48c7e-80 salta TODO tipo != 0 (el contrato
   decía ">= 0 dibuja"; el tipo actúa como flag de activo).
2. **El -0x2d es sobre Y, no sobre X**: x' = (s16)((u16)rec[2] -
   camx) @0x48cc0-c2; y' = (s16)((u16)rec[4] - camy) - 0x2d
   @0x48cc4-cc (el `str r3,[sp,#0x14]` @0x48ccc sobrescribe el y
   crudo que había en [sp+0x14]).
3. **El icono es combatEffectImg[0]**: `ldr r0,[r3]` @0x48cdc SIN
   offset de registro. El QUIRK "índice scale*2 sobre el array" del
   trazado u156 es en realidad la cuenta r2 = (scale - scale*4) << 1
   = -6*scale @0x48cd0-da, que es el OFFSET Y del icono:
   GRP_DrawImageEX(icon, x', y' - 6*scale, 4, 0, 0) (bl 0x69736
   @0x48cec).
4. **drawImageNumber @0x6084c con r3 = 4**: (valor, x', y', 4, sp0=0,
   sp4=0, sp8=3, spc=0) — el `movs r3,#3` @0x48d00 va a [sp+8]
   (@0x48d06), no a r3; el contrato decía "r3=3 var_8h".

Sin cambios: subtipo (s8)rec[6] == 9 → setShake(7,5) (bl 0x48124) +
createParticleObject((s16)rec[2], (s16)rec[4], 1, 0, 0) (bl 0x67b50,
r3/sp0 = tipo = 0); scale = 0xa - subtipo; GRP_SetScale(scale)
(0x69240) con GRP_SetAlpha(0x96) (0x69230) si scale > 6, repetido con
GRP_SetScale(5) antes del número; cámara ldrh u16 de fieldMap
(GOT 0x79420, literal 0x307ae @0x48d28 → el 0x7941c del trazado u156
era errata) +0x519e/+0x51a0.

### 5.3 drawGrenade() — ELF 0x4b5a8 / G 0x5b5a8

(u546 PORTADO: `combat_draw_grenade` en port/src/combat.{c,h}, golden
tests/grenadedraw_test.py. Verificado insn-a-insn 0x4b5a8..0x4b606; el
% de g_nGameCounter es SIGNED via __aeabi_idivmod — resto con signo del
dividendo — y las cámaras son ldrsh SIN truncado u16 posterior, a
diferencia de los prints §5.1/5.2.)

ASM 0x4b5a8..0x4b620. Anchor 0x79eb4 (add r5,pc @0x4b5ae, base 0x4b5b2
+ 0x2e3fa).

Bucle: 2 records de 0x24 en grenadeSlot (0x10feec): r7 = 0, 0x24; fin
0x48 (0x4b600..0x4b606).

Por record: si `rec[0] != 0` y `(s8)rec[1] > 2`:
1. `frame = *(int*)g_nGameCounter(0x1ea100 via 0x79250) % 3`
   (__aeabi_idivmod 0x6ea94 @0x4b5d2; resto en r1).
2. `img = *(m_cEffectImage(0x1303c4 via 0x79a3c) + (frame+0x37)*4)`
   (0x4b5d6..0x4b5da).
3. `x = (s16)rec[+6] - *(s16*)(fieldMap(0x116508 via 0x79420)+0x519e)`;
   `y = (s16)rec[+8] - *(s16*)(fieldMap+0x51a0)`.
4. `GRP_DrawImage(img, x, y, 4, sp0: 1)` (0x4b5f4..0x4b602).

### 5.4 drawMissile() — ELF 0x4b620 / G 0x5b620

(u547 PORTADO: `combat_draw_missile` en port/src/combat.{c,h}, golden
tests/missiledraw_test.py. Verificado insn-a-insn 0x4b620..0x4b6d4 con
literales crudos. ERRATAS del trazado original, corregidas: el slot de
missileData es 0x79a38 — 0x4b62e + 0x2e40a; add r4,pc → base insn+4 —
no 0x79a34; directPoint es 0x7935c (0x4b64e + 0x2dd0e), no 0x79358;
gamePlayingImg es 0x792d4 (0x4b664 + 0x2dc70) → 0x11c670, no 0x793DC;
son 15 records de 0x14 (0x12c/0x14 = 15), no 10; el y -= 0x12 es parte
del setup de argumentos ANTES del bl, no "tras el draw".)

ASM 0x4b620..0x4b6e4. Anchor 0x79eb4 (add r4,pc @0x4b62a, base 0x4b62e
+ 0x2e40a = 0x79a38).

`GRP_SetColor(0xff0000)` al inicio (0xff<<16, 0x4b62c..0x4b632).

Bucle: 15 records de 0x14 en missileData (0x1106d0 via 0x79a38): r5 =
0..0x12c step 0x14 (0x4b6c8..0x4b6d0).

Por record (r1 = missileData + r5):
1. `id = (s16)rec[0]`; si `id + 0x64 == 0` (id == -0x64 = libre) →
   skip (0x4b63c..0x4b640).
2. `celda = directPoint(0x1119fc via 0x7935c) + ((s16)rec[0xa]*16 -
   (s16)rec[0xa])*32 + 0xa4` — o sea
   `directPoint + (rec[0xa]<<4 - rec[0xa])<<5 + 0xa4`
   (0x4b644..0x4b656); `r6 = (s16)celda[+2]` (0x4b65a).
3. Si `r6 == 0` (0x4b668): `x = (s16)rec[+2] - *(s16*)(fieldMap+0x519e)`;
   `y = (s16)rec[+4] - *(s16*)(fieldMap+0x51a0) - 0x12` (el -= 0x12 en
   0x4b690, antes del bl);
   `img = *(gamePlayingImg(0x11c670 via 0x792d4) + 0xe8)` (0x4b684);
   `GRP_DrawSubImage 0x69618(img, x, y, r2=0x10, r3=0x10, sp0=img,
   sp4=0x10, sp8=0, sp0xc=1, sp0x10=1)` (0x4b686..0x4b698).
4. Si `r6 != 0` (0x4b66a rama else 0x4b69a..0x4b6c2): mismas x/y de
   rec[2]/rec[4] (ldrsh) e img; `GRP_DrawSubImage(img, x, y, 0x10,
   0x10, sp0=img, sp4=0, sp8=0, sp0xc=1, sp0x10=1)` — única diferencia
   con la rama 3: sp4 = 0 en vez de 0x10.

QUIRK: la celda de directPoint se indexa con rec[0xa] (tile objetivo)
y el tipo de proyectil viene de celda[+2] (r6): 0 → variante de imagen
recortada de gamePlayingImg+0xe8, !=0 → otra; ambas DrawSubImage 0x10x0x10.

## 6. Imgs de skill/combate + tipo de daño elemental — u157 (CERRADO 1:1, sin port)

### 6.1 freeCombatEffectImgs() — ELF 0x604d0 / G 0x704d0

ASM 0x604d0..0x60502. Caller: freeGamePlayingImgs @0x606be.

Bucle 17 entradas (offset 0..0x44 step 4) sobre
`*(combatEffectImg slot 0x79968)` (= 0x11c62c): si entrada != 0 →
`GL_DestroyTexture` (0x6cc84) y entrada = 0. Al final
`**(g_nFreeMemory slot 0x79458)` (= 0x10670c) = 0.
(Lit combatEffectImg 0x1948c @0x604fc, add @0x604d8 → base 0x604dc;
lit g_nFreeMemory 0x18f60 @0x60500, add @0x604f6 → base 0x79458..)

### 6.2 freeSkillIconImgs() — ELF 0x60638 / G 0x70638

ASM 0x60638..0x6066a. Caller: freeGamePlayingImgs @0x606ca.

Idéntico patrón: 3 entradas (0..0xc step 4) sobre
`*(skillIconImg slot 0x797dc)` (= 0x11c5e0); `g_nFreeMemory = 0`.
(Lit 0x19198 @0x60664, add @0x60642 → base 0x60644; g_nFreeMemory lit
0x18df8 @0x60668, add @0x6065c → base 0x60660.)

### 6.3 loadSkillIconImgs() — ELF 0x605f4 / G 0x705f4

ASM 0x605f4..0x6062e. Caller: loadGamePlayingImgs @0x606b2.

Bucle i = 0..2: si `skillIconImg[i] == 0`:
`sprintf(tmpBuffer(0x10675c via 0x7922c), fmt, i)` con
`fmt = "res/img/skillicon/skillicon_%d.png" @0x773b3`
(lit 0x16db5, add r7,pc @0x605fa → base 0x605fe);
`createImage(&skillIconImg[i], tmpBuffer)` (bl 0x60280).
(Lit skillIconImg 0x191d8 @0x60630, add @0x60602 → base 0x60604;
lit tmpBuffer 0x18c16 @0x60634, add @0x60614 → base 0x60616.)

### 6.4 getElementDamageType(d1, d2, d3, d4, elem) — ELF 0x47698 / G 0x57698

ASM 0x47698..0x476de. Devuelve u8 (r5). d1..d4 s16 (r0..r3);
`elem = (s8)arg5` (stack [sp+0xc] — 5º argumento, leído con
`add r0,sp,#0xc; ldrb` @0x4769c).

Switch `elem-1` (0..3, tabla uqi @0x476b0 = bytes 02 08 0c 11,
targets = 0x476b0 + 2*byte; default/bhi → 0x476da con r5 = 0):

| elem | target | retorno |
|---|---|---|
| 1 | 0x476b4 | `3` si `d1 < 0`, si no `0` (asrs/ands sobre signo de r4=d1) |
| 2 | 0x476c0 | `1` si `d3 < 0`, si no `0` |
| 3 | 0x476c8 | `4` si `d2 < 0`, si no `0` |
| 4 | 0x476d2 | `2` si `d4 < 0`, si no `0` |
| resto | 0x476da | `0` |

QUIRK: mapeo cruzado 1:1 (elem1 examina d1→tipo 3, elem2 → d3→1,
elem3 → d2→4, elem4 → d4→2). Tipos de daño elemental: 0=ninguno,
1..4. Caller: fcn.00051d30 @0x51fa4 (lógica de golpe).
HIPÓTESIS: d1..d4 son los daños de los 4 elementos y devuelve el
tipo del que sea negativo (convención de "daño absorbido/menos"),
verificar en el port con normalHitUnit/skillHitUnit.

## 7. Clúster skill effects/buffs de combate — u158 (CERRADO trazado 1:1, sin port)

5 funciones FALTANTES → ENTENDIDO: `createSkillScreenEffect` (ELF
0x56ad8), `createSkillEffect` (0x56b5c), `setSkillAffectedBuff`
(0x57838), `setSkillAllAffectedBuff` (0x57958), `setSkillBuff`
(0x57b18). Cuerpos leídos íntegros del pdc
(aurum_pseudocode_pdc.txt ~líneas 133715-136050) y anchors verificados
en crudo con capstone THUMB. Anchor GOT 0x79eb4 verificado en las 5.

### 7.0 Globals y tablas (anchor 0x79eb4, add r6,pc @0x56b7e → base 0x56b82 + lit 0x23332; lit @0x56c7c)

| slot ELF | *slot | papel |
|---|---|---|
| 0x79bec | 0xdc634 | SKILL_EFFECT_FRAME_DATA: u8[0x28] por skill — frame de disparo de cada uno de los 0x28 efectos (u158) |
| 0x79bf0 | 0xdb284 | SKILL_EFFECT_FRAME_TYPE_DATA: s16 por efecto, bloque 0x50 (0x28*2) por skill (u158) |
| 0x79bf4 | 0xd9ed4 | SKILL_EFFECT_FRAME_MOVING_DATA: u8[0x28] por skill — modo de duración (u158) |
| 0x79bf8 | 0xd9a66 | SKILL_HIT_DATA: stride 0x12 por skill (ya usado por setSkill*Buff) (u158) |
| 0x79bfc | 0xda8ac | SKILL_EFFECT_FRAME_VIEW_DATA: u8[0x28] por skill — índice de vista (u158) |

Tablas rodata accedidas directa (sin GOT) por createSkillScreenEffect:
SCREEN_EFFECT_SKILL_DATA 0xd91a5 (3 filas de 5 bytes),
SCREEN_EFFECT_START_FRAME_DATA 0xd9196 (5 bytes/fila),
SCREEN_EFFECT_COLOR_DATA 0xd9178 (colores, idx<<2),
SCREEN_EFFECT_ALPHA_DATA 0xd915a (s16), SCREEN_EFFECT_TOTAL_FRAME_DATA
0xd9187. m_anScreenEffectColorSet 0x7d864 (slot 0x79bdc, ver §8.0).

Otros slots heredados usados por el clúster (ya en §1.0): mySkillLevel
0x795ec, addSkillLevel 0x797ec, SKILL_DATA 0x795cc (rodata 0xe339e,
stride 0x1a), directionResult 0x79490→0x7d8c0 (CORREGIDO §1.0 en u158:
tabla s8 de pares dx/dy por dirección, idx*2 / idx*2+1 — la usaba
también drawYellowFocusBeam §1.6), unitIndex 0x79318,
unitIndexCount→0x111818/0x11181c.

### 7.1 createSkillScreenEffect(unit, frame) — ELF 0x56ad8 / G 0x66ad8

Busca si la skill `unit` tiene efecto de pantalla asociado y lo activa.
Recorre SCREEN_EFFECT_SKILL_DATA (3 filas de 5 bytes): si la skill está
en la fila r3 y `frame` coincide con SCREEN_EFFECT_START_FRAME_DATA
(5 bytes/fila), llama `setScreenEffect(color, alpha, totalframes)`
con color = m_anScreenEffectColorSet / SCREEN_EFFECT_COLOR_DATA
[colorIdx*5 + frame..], alpha = SCREEN_EFFECT_ALPHA_DATA (s16) y
totalframes = SCREEN_EFFECT_TOTAL_FRAME_DATA.

`setScreenEffect` escribe el estado global m_stScreenEffect 0x1303a8:
+0 int (color/effect), +4 u8, +8 int, +0xc int, +0x10 = -1 (contador
o flag "activo"), +0x14 stack/frame restante. Caller: solo
createSkillEffect (0x56b88).

### 7.2 createSkillEffect(unit, frameArg, arg3=flags por frame) — ELF 0x56b5c / G 0x66b5c

Crea los objetos de efecto de la skill `unit` en el frame `frameArg`.
Caller: updateSkill @0x57c04 (bl 0x56b5c).

1. r7 = *(u8*)(unit+0x30) (contador de efectos activos del unit).
2. bl createSkillScreenEffect(*(u16*)(unit+4) [skill id], frameArg)
   @0x56b88.
3. Si skill id == 3 o 0x14 → r7 = 0 (esas skills resetean el contador).
4. Loop i = 0..0x27 sobre SKILL_EFFECT_FRAME_DATA[skill*0x28 + i]
   (byte = frame de disparo del efecto i):
   - si frame != frameArg → siguiente.
   - type = (s16)SKILL_EFFECT_FRAME_TYPE_DATA[skill*0x50 + i*2].
   - Si *(u8*)(unit+0xd) > 0 → llama skipMakeEffect (gate de creación).
   - QUIRK type 0x7b: solo crea si (unit[+0xc] & 1) == 0; type 0x7c:
     solo si (unit[+0xc] & 1) != 0 (efectos espejados por orientación,
     unit[+0xc] = dirección/bit bajo).
   - moving = SKILL_EFFECT_FRAME_MOVING_DATA[skill*0x28 + i]: si <= 1
     → total = (s16)SKILL_HIT_DATA[skill*0x12] - frame (duración desde
     el hit data); si no → total = getEffectTotalFrame(type) (PORTADA).
   - view = SKILL_EFFECT_FRAME_VIEW_DATA[skill*0x28 + i].
   - bl createEffectObject(*(unit+0x20), *(unit+0x24), view, total,
     type) (PORTADA) → handle.
   - Si handle ok y (arg3[i] & 1): guarda handle en
     unit[((r7+0xc)<<2) + 4] (array de handles de efectos del unit,
     entrada 0xc + r7). Si r7 != 9 → r7++; si no r7 = (arg3[i] & 1)
     (tras 10 efectos, recicla según flag). *(u8*)(unit+0x30) = r7.
5. Fin del loop en i == 0x28.

### 7.3 setSkillAffectedBuff(target, skillIdx, ...) — ELF 0x57838 / G 0x67838

Aplica el buff de la skill `skillIdx` a `target`.
r6 = getUnitAffectedBuffIndex(target, skillIdx) (slot de buff, stride
0xc). Si >= 0:
- lvl: isHeroUnit(target) → lvl = mySkillLevel[skillIdx] +
  addSkillLevel[skillIdx]; si no → lvl base (1).
- total = getActiveSkillDetailDataTotalCounter(skillIdx, 1).
- Escribe el buff: base = target + 0xc*r6;
  *(base+0x1a8) = 1 (activo); *(base+0x1ac) = -1 (timer sin expirar);
  *(base+0x1b0) = total (contador del buff; struct de buff = activo u8
  +0, timer s32 +4, total s32 +8 — ver §8.7).
- QUIRK casos skillIdx 0x37/0x38 (buffs con visual): crea efectos
  visuales createEffectObject con imgs 0xb4/0xb5 (0x37) o 0xb4/0xb6
  (0x38) vía getEffectTotalFrame, coordenadas de
  target+0x92 / +0x94 / +0x97.

### 7.4 setSkillAllAffectedBuff(unit, skillIdx) — ELF 0x57958 / G 0x67958

Buff de área: aplica el buff a todos los targets que toque el área de
la skill. Lee SKILL_HIT_DATA[skillIdx*0x12]: +6 s16 (alcance/dir), +8
u8 (modo), +0xa s16 (radio), +0xc s16, +0xe u16 (tipo de búsqueda).

1. x/y del centro: directionResult (0x7d8c0 via slot 0x79490 — ver
   corrección §1.0): x = unit[+0x92] + hit[+6]*dirRes[dir*2];
   y = unit[+0x94] + hit[+6]*dirRes[dir*2+1].
2. Si hit[+8] == 0 → setHitNewPos(x, y, hit[+0xa], hit[+0xc]).
3. Según hit[+0xe]:
   - 0 → searchCloseTargetInsideRange(...); si hay target →
     setSkillAffectedBuff(target, skillIdx, ..., 0x28).
   - 1 → itera unitIndex (0x11181c via 0x79318, unitIndexCount
     0x111818): salta unit[+0x96] == 4 y tipo > 0x7f; si hit[+8] impar
     → withinRange(...) → setSkillAffectedBuff(..., 0x640); si par →
     closeUnitBetweenPoint(...) → setSkillAffectedBuff(..., 0x50).

### 7.5 setSkillBuff(unit, skillIdx) — ELF 0x57b18 / G 0x67b18

Dispatch del buff de la skill `skillIdx` sobre `unit`.
type = SKILL_DATA (rodata 0xe339e, stride 0x1a)[+4] (u8, clase de
buff). buffSlot = getUnitUseBuffIndex(unit, skillIdx).

- Gate sobre byte 0 del registro SKILL_DATA (rec[0], var_4h en pdc):
  si != 1 no entra a las ramas de buff propio (HIPÓTESIS: rec[0] es el
  tipo de activación — verificar contra el port).
- type == 3 → setSkillAllAffectedBuff(unit, skillIdx) (buff de área).
- type == 1 → buff propio: base = unit + 0xc*buffSlot + 0x160;
  *(base) = 1; *(base+4) = -1; *(base+8) = total
  (getActiveSkillDetailDataTotalCounter). CORRECCIÓN u159: la región
  +0x160 son los 6 structs de initUnitUseSummon (§8.7), layout
  initBuffStruct activo/timer/total.
- type == 2 → buff propio alternativo: base = unit + 0xc*buffSlot
  + 0xdc; *(base) = 1; *(base+4) = -1; *(base+8) = total. CORRECCIÓN
  u159: la región +0xdc son los 11 structs de initUnitUseBuff (§8.7).

Callers: lógica de golpe de skill (skillHit / normalHitUnit — xref
exacto pendiente de grep al portear, §20).

## 8. Clúster infra de skills/efectos/buffs — u159 (CERRADO trazado 1:1, sin port)

9 funciones FALTANTES → ENTENDIDO: `updateAllSkillObject` (ELF
0x6b990), `skipMakeEffect` (0x56a9c), `getEffectTotalFrame` (0x66b58),
`setScreenEffect` (0x67904), `getScreenEffect` (0x67924),
`updateScreenEffect` (0x67930), `initUnitUseBuff` (0x56948),
`initUnitUseSummon` (0x56964), `initUnitAffectedBuff` (0x56982).
Cuerpos leídos del pdc y anchors verificados con capstone.

### 8.0 Slots GOT nuevos

| slot ELF | *slot | papel |
|---|---|---|
| 0x79e44 | 0x1e8a37 | m_bCallSortSkill (u8 flag; manda re-sort de skills) (u159; slot CORREGIDO en u168, antes 0x79e24) |
| 0x79e40 | 0x1e8a38 | m_nCurrentSkillCount (int) (u159; slot CORREGIDO en u168, antes 0x79e28) |
| 0x79e3c | 0x1e8a3c | m_pstSkill (array de ptrs a skill object) (u159; slot CORREGIDO en u168, antes 0x79e2c) |
| 0x79e38 | 0x1e8b04 | m_stSkillObject: pool de 50 records de 0x5c bytes (0x11f8/0x5c; +0 = -1 libre) (u168, verificado por doble vía: releaseAllSkillObjects 0x6b928 e initSkillObject 0x6b828) |
| 0x79bd0 | 0xd91a8 | SKILL_OBJECT_DATA: 4 records de 8 bytes (s16 skill, s16 frame inicio skip, s16 frame excepción) (u159) |
| 0x79bd4 | 0xd91a5 | SCREEN_EFFECT_SKILL_DATA (3 filas de 5 bytes) (u159, verificado en createSkillScreenEffect) |
| 0x79bd8 | 0xd9196 | SCREEN_EFFECT_START_FRAME_DATA (5 bytes/fila) (u159) |
| 0x79bdc | 0x7d864 | m_anScreenEffectColorSet (u159) |
| 0x79be0 | 0xd9178 | SCREEN_EFFECT_COLOR_DATA (u159) |
| 0x79be4 | 0xd915a | SCREEN_EFFECT_ALPHA_DATA (s16) (u159) |
| 0x79be8 | 0xd9187 | SCREEN_EFFECT_TOTAL_FRAME_DATA (u159) |
| 0x79d88 | 0x7f360 | m_anEffectTotalFrameData: u32 por tipo de efecto (u159) |
| 0x79db0 | 0x1303a8 | m_stScreenEffect (struct, ver §8.4) (u159) |
| 0x79468 | 0x131008 | g_nCameraX (u159) |
| 0x7946c | 0x131004 | g_nCameraY (u159) |

Anchors: updateAllSkillObject sobre el anchor universal 0x79eb4
(add r5,pc @0x6b998, base 0x6b99c + lit 0xe518); skipMakeEffect
(add r2,pc @0x56aa4, base 0x56aa8 + 0x23128); getEffectTotalFrame
(add r3,pc @0x66b5c, base 0x66b60 + 0x13228); set/getScreenEffect
(add @0x67908 / @0x67926 → base 0x6790c / 0x6792a + 0x124a4 / 0x12486
→ 0x79db0 en ambos); updateScreenEffect (adds @0x67936/0x6793e/0x67946
→ 0x79468 / 0x7946c / 0x79db0).

### 8.1 updateAllSkillObject() — ELF 0x6b990 / G 0x7b990

Actualiza todas las skills activas. Caller: updateGamePlaying @+0x4ce.

1. Loop i < m_nCurrentSkillCount sobre m_pstSkill[i] (snapshot del
   count al inicio en var_4h):
   - s = m_pstSkill[i]; si NULL → sale (loc_0x6ba58).
   - s[+0x28]++ (contador de frames de la skill); updateSkill(s)
     (0x57bc4, PORTADA).
   - Si s[+0x28] >= s[+0x2c] (frame fin): s[+0] = -1 (marca muerta,
     rsbs 1) y m_bCallSortSkill = 1.
2. Si m_bCallSortSkill: lo limpia y hace sort estable ascendente por
   s[+0] entre los vivos (burbujeo: para i, si m_pstSkill[i][0] < 0,
   empuja hacia atrás comparando con los siguientes; swap si
   *j < *i). QUIRK: el bucle de ordenación usa el count SNAPSHOT
   (var_4h), no el actual.
3. Compacta: recorre de nuevo con el snapshot; si m_pstSkill[i][0] < 0
   → m_pstSkill[i] = NULL y m_nCurrentSkillCount--.

### 8.2 skipMakeEffect(skillId, frame) — ELF 0x56a9c / G 0x66a9c

Gate de creación de efectos. Caller: createSkillEffect @0x56bcc.
Recorre SKILL_OBJECT_DATA (0xd91a8, 4 records de 8: +0 s16 skill,
+4 s16 frame inicio skip, +6 s16 frame excepción). Si record.skill ==
skillId: retorna 0 si frame == rec[+6] (excepción: se crea igual); si
frame > rec[+6] (comparación unsigned del carry, sbcs @0x56ac6) →
retorna 1 (skip). Sin match o frame < rec[+6] → 0. El valor rec[+4]
solo interviene en la artimética del sbcs (se cancela): no afecta al
resultado final.

### 8.3 getEffectTotalFrame(type) — ELF 0x66b58 / G 0x76b58

Retorna m_anEffectTotalFrameData[type] (u32 por tipo de efecto, tabla
0x7f360, índice <<2). Callers xref (pdc): 0x2306c, 0x2589e, 0x258d0,
0x51754, 0x5211a, 0x5219c, 0x52732, 0x52efe, 0x52f80, 0x56c10
(createSkillEffect §7.2), 0x578ba, 0x578e2, 0x5790c, 0x57934
(setSkillAffectedBuff §7.3), 0x5cae0, 0x5cb12 (callBossReadyAttackEffect),
0x5d04a.

### 8.4 setScreenEffect(arg1, arg2, color, alpha, totalFrames) — ELF 0x67904 / G 0x76904

Escribe m_stScreenEffect 0x1303a8 (slot 0x79db0) — struct definitiva:
+0 s32 estado (arg1; createSkillScreenEffect pasa 0), +4 u8 (arg2,
siempre 0 en ese caller), +8 s32 color (arg3), +0xc s32 alpha (arg4),
+0x10 s32 contador (init -1), +0x14 s32 frames totales (stack arg).
Caller: createSkillScreenEffect @0x56b2e (§7.1).

### 8.5 getScreenEffect() — ELF 0x67924 / G 0x76924

Retorna el puntero m_stScreenEffect 0x1303a8 (slot 0x79db0). Callers:
drawMap @0x23b42, gamePlayingPaint @0x55f84.

### 8.6 updateScreenEffect() — ELF 0x67930 / G 0x76930

Tick del efecto de pantalla. Caller: updateGame2 @0x22d1a.
1. g_nCameraX 0x131008 = 0; g_nCameraY 0x131004 = 0 (reset del offset
   de cámara cada frame — el shake lo aplica otro).
2. st = m_stScreenEffect; si st[+0] >= 0: st[+0x10]++ (contador).
   - estado 1 (fundido de entrada): alpha efectiva = si st[+0xc] <=
     305 y st[+0xc] > 0x31 → st[+0xc] - 0x32; si <= 0x31 → 0; si > 305
     → 0xff.
   - estado 2 (fundido de salida): si st[+0xc] <= 0xcd →
     st[+0xc] + 0x32 (cap 0xff implícito por el paso); si > 0xcd →
     0xff. Escrito en st[+0xc] @0x6798a.
   - Si st[+0x10] >= st[+0x14] → st[+0] = -1 (fin).
   QUIRK: quién pone estado 1/2 no está en este clúster (HIPÓTESIS:
   el pintado/cutscene via getScreenEffect en drawMap/gamePlayingPaint).

### 8.7 initUnitUseBuff / initUnitUseSummon / initUnitAffectedBuff — ELF 0x56948 / 0x56964 / 0x56982

Los tres llamados por initUnitAllBuffInfo 0x569a0 (PORTADA; callers:
updateLoad @0x22c88, setNewUnitAndItem @0x4d944, updateGamePlaying
@+0x564, setMyStat @0x5fe1e). Todos itera i y llama initBuffStruct
(0x6ba6c, PORTADA) que inicializa el struct de buff de 0xc bytes:
+0 u8 activo = 0, +4 s32 timer = -1, +8 s32 total = 0.

- initUnitUseBuff(unit): 11 structs @ unit + 0xdc + 0xc*i → región de
  buffs propios (setSkillBuff §7.5 type==2 escribe aquí: +0xdc activo,
  +0xe0 timer, +0xe4 total).
- initUnitUseSummon(unit): 6 structs @ unit + 0x160 + 0xc*i → región
  que escribe setSkillBuff type==1 (+0x160/+0x164/+0x168).
  OBSERVACIÓN: el nombre "summon" sugiere uso para invocaciones;
  setSkillBuff type==1 también escribe aquí (misma región) —
  HIPÓTESIS: los buffs type==1 de skill y los de summon comparten
  pool; verificar con getUnitUseBuffIndex al portear.
- initUnitAffectedBuff(unit): 4 structs @ unit + 0x1a8 + 0xc*i →
  región de buffs recibidos (setSkillAffectedBuff §7.3: +0x1a8 activo,
  +0x1ac timer, +0x1b0 total) — RESUELVE pendiente de u158 (ver §20.5).

## 10. Clúster boss ready-attack + buffs: iconos, abilities y save/load — u160 (CERRADO trazado 1:1, sin port)

6 funciones FALTANTES → ENTENDIDO: `callBossReadyAttackEffect` (ELF
0x5caa0), `getPlusAbilityByBuf` (0x58018), `writeDataBuff` (0x577bc),
`readDataBuff` (0x577d4), `drawHeroBuffIcon` (0x57e50),
`drawMonsterBuffIcon` (0x57f20). Cuerpos del pdc + anchors verificados
con capstone.

### 10.0 Slots GOT nuevos

| slot ELF | *slot | papel |
|---|---|---|
| 0x79c00 | 0x7d80c | m_anSkillIconPosNumber: 22 entradas u32, índices de skill con icono de buff, en orden de dibujo (u160) |
| 0x79c7c | 0x11c444 | bossSkillNum (int) (u160) |

Anchors: callBossReadyAttackEffect (add r3,pc @0x5caa8, base 0x5caac +
0x1d1d0 → 0x79c7c); drawHeroBuffIcon (add r5,pc @0x57e58, base 0x57e5c
+ 0x22058 → 0x79eb4, lits relativos); drawMonsterBuffIcon (adds
@0x57f34/0x57f38/0x57f50/0x57fd0 → 0x79420 fieldMap / 0x79c00 /
0x795cc SKILL_DATA / 0x797dc skillIconImg). getPlusAbilityByBuf usa
0x795ec mySkillLevel / 0x797ec addSkillLevel (ya en §1.0, con ldrsb
s8).

### 10.1 callBossReadyAttackEffect(boss, arg2) — ELF 0x5caa0 / G 0x6caa0

(u549 PORTADO: `combat_call_boss_ready_attack_effect` en
port/src/combat.{c,h} con BossReadyEnv — hooks createEffectObject
0x66c64 y getBossDataValue 0x5becc (via boss_data_value de bossanim.c),
getEffectTotalFrame via EffectState; golden tests/bossready_test.py,
7 casos. Verificado insn a insn 0x5caa0..0x5cb2e: anchor literal
0x1d1d0 @0x5cb30, base 0x5caac → 0x79c7c ✓. El orden del createEffect
es (x, y, flag, dir, type, total) — mismo layout corregido en §7.2/u548.)

Efecto de preparación de ataque del boss. Caller: updateBossUnit
@+0xb0 (0x5cd68, PORTADA).

1. v0 = getBossDataValue(boss, 3*bossSkillNum + 7) (bl 0x5becc;
   bossSkillNum vía slot 0x79c7c).
2. Si boss[+2] (s16) == 0x72:
   - v0 == 0x23 y arg2 == 1 → createEffectObject(x = boss[+0x92],
     y = boss[+0x94] + 0x3c, flag = 0, dir = (s8)boss[+0x97],
     type = 0x14, total = getEffectTotalFrame(0x14)).
   - v0 == 0x24 y arg2 ∈ {5, 2} → createEffectObject(x = boss[+0x92]
     - 0x3c, y = boss[+0x94] - 0x73, flag = 1, dir = (s8)boss[+0x97],
     type = 0x5b, total = getEffectTotalFrame(0x5b)).
   QUIRK: los offsets +/-0x3c/-0x73 desplazan el efecto respecto al
   centro del boss (dos puntos de anclaje distintos por tipo 0x23/0x24
   = ¿caster/melee?).

### 10.2 getPlusAbilityByBuf(unit, buf) — ELF 0x58018 / G 0x68018

Bonus de ability por buff activo. XREFS(25) callers (getMyStat y
derivados). Retorno en r0.

1. isHeroUnit(unit) → lvl = (s8)mySkillLevel[buf] + (s8)addSkillLevel[buf]
   (ldrsb, slots 0x795ec/0x797ec); si no hero → lvl = 1.
2. Si lvl > 0:
   - buf ∈ {0x2c, 0x2f, 0x30, 0x31, 0x32, 0x35} → si
     checkActivatedSkillBuff(unit, buf) != 0 → return
     getSkillDetailDataValue(buf, lvl).
   - buf ∈ {0x51, 0x52, 0x53} → si unit[+0x1c] <= 0x28*unit[+0x20]/0x64
     (40% del valor de +0x20) → return getSkillDetailDataValue(buf,
     lvl); si no → 0. HIPÓTESIS: +0x1c/+0x20 = HP actual/máxima (gate
     "por debajo del 40% de vida").
   - otros buf → 0.

### 10.3 writeDataBuff(buff) — ELF 0x577bc / G 0x677bc

Serializa un struct de buff (§8.7): writeDataBoolean(buff+0 activo),
writeDataInt(buff+4 timer), writeDataInt(buff+8 total). Callers:
writeDataUnit @0x5aa94/0x5aaac/0x5aac4 — 11x región +0xdc, 6x +0x160,
4x +0x1a8 (confirma las 3 regiones de §8.7); writeDataUnit ← saveData
@0x4cff2.

### 10.4 readDataBuff(buff) — ELF 0x577d4 / G 0x677d4

Deserializa espejo de §10.3: buff+0 = readDataBoolean(), buff+4 =
readDataInt(), buff+8 = readDataInt(). Callers: readDataUnit
@0x5ace0/0x5acf8/0x5ad10 (mismas 3 regiones).

### 10.5 drawHeroBuffIcon(unit, arg2) — ELF 0x57e50 / G 0x67e50

Iconos de buffs del héroe en la pantalla de stats. Caller: drawWarStat
@0x4ca0c. Recorre m_anSkillIconPosNumber (slot 0x79c00, 22 entradas
u32 = skill idx). Por skill: type = (s8)SKILL_DATA[skill*0x1a + 4]
(mismo campo type de §7.5):
- type == 3 → idx = getUnitAffectedBuffIndex(unit, skill); dibuja si
  unit[0x1a8 + 0xc*idx] != 0 (byte activo del struct §8.7).
- type ∈ {1, 2} → dibuja si checkActivatedSkillBuff(unit, skill) != 0.
- type <= 0 o type > 3 → lvl = (u8)mySkillLevel[skill] +
  (u8)addSkillLevel[skill]; dibuja si lvl > 0 y unit[+0x1c] <=
  0x28*unit[+0x20]/0x64 (misma condición 40% que §10.2).
Dibujo: GRP_DrawSubImage(2, x = 0x41 + 0x14*i, 0x12, 0x12, 0, 0, 0,
skillIconImg[8] (slot 0x797dc, imagen @+8), 0) — iconos 0x12x0x12 en
fila, máx 22 (r6 de 0 a 0x18c step 0x12).

### 10.6 drawMonsterBuffIcon(unit) — ELF 0x57f20 / G 0x67f20

Iconos de buffs sobre un monstruo en el campo. Caller: drawUnitEffect
@0x5b49a. Dos fases:
1. Recolección: memset(buffer local 0x58 bytes, 0) — capacidad 22 u32.
   Loop r7 = 0..0x15 (22) leyendo skill = m_anSkillIconPosNumber[r7]:
   - type == 3 → getUnitAffectedBuffIndex + byte activo != 0 → guarda.
   - type ∈ {1, 2} → checkActivatedSkillBuff(unit, skill) != 0 → guarda.
   - type <= 0 o > 3 → NO se muestra (a diferencia del héroe §10.5,
     sin rama de nivel).
   Guarda el ÍNDICE de iteración r7 en buffer[r6++], no el skill idx.
2. Dibujo: x0 = unit[+0x92] - fieldMap.scrollX (0x519e, slot 0x79420) +
   1 - 9*r6; y0 = unit[+0x94] - fieldMap.scrollY (0x51a0) - 0x3c. Loop
   i < r6: GRP_DrawSubImage(1, x0 + 0x14*i, y0, 0x12, 0x12, 0, 0, 0,
   skillIconImg[8], 0x12*buffer[i]).
   QUIRK/HIPÓTESIS: el último arg es 0x12 * índice guardado (vs 0x12
   fijo en el héroe) — probablemente sub-frame del spritesheet de
   iconos; verificar con A/B visual.

## 11. Clúster summon buffs — u161 (CERRADO trazado 1:1, sin port)

2 funciones FALTANTES → ENTENDIDO: `setSummonBuff` (ELF 0x586b8),
`setSummonAffectedBuff` (0x5867c). Cuerpos del pdc + anchor verificado
con capstone (add r4,pc @0x586c2 → base 0x586c6 + 0x217ee = 0x79eb4,
anchor universal; sin slots nuevos: 0x79318 unitIndex, 0x79bf8
SKILL_HIT_DATA, 0x79490 directionResult, 0x794c4 unitIndexCount).

### 11.1 setSummonBuff(arg1) — ELF 0x586b8 / G 0x686b8

Buff del summon del blade sobre los enemigos. Caller: updateOurUnit
@0x5bb22. arg1 = total (se pasa como arg2 a setSummonAffectedBuff).

1. hero = *unitIndex (0x11181c); dir = (u8)hero[+0x97].
2. Lee SKILL_HIT_DATA de la skill FIJA 85 (offset 0x3f6 = 85*0x12):
   +0 u16 (var_14h, alcance/dirección), +2 u8 (modo), +4 s16 (radio),
   +6 s16, +8 u16 (tipo). QUIRK: a diferencia de §7.4 (que leía
   +6/+8/+a/+c/+e de skillIdx*0x12), aquí los campos son +0/+2/+4/+6/+8
   del record — re-verificar el layout de SKILL_HIT_DATA al portear.
3. skill = getBladeSkill(4) (bl 0x586cc); si <= 0 → nada.
4. x = hero[+0x92] + (alcance != 0 ? alcance * (s8)directionResult[dir*2]
   : 0); y = hero[+0x94] + alcance * (s8)directionResult[dir*2+1].
5. Si modo == 0 → setHitNewPos(x, y, radio, +6, (s8)dir).
6. Según tipo (+8):
   - == 1 (área): itera unitIndex (tabla según hero[+0xa6]: 1 → count
     [0], base unitIndex; si no count [1], base unitIndex+0xa0);
     salta unit[0] > 0x7f y unit[+0x96] == 4;
     - modo == 1 → si withinRange(unit.x, unit.y, x, y, radio, ..., dir)
       <= radio^2 → setSummonAffectedBuff(hero, unit, arg1).
     - modo == 0 → si closeUnitBetweenPoint(x, y, radio, +6, unit.x,
       unit.y, ...) != 0 → setSummonAffectedBuff(hero, unit, arg1).
     - modo == 2 → sin loop (solo el flujo del punto 5).
   - != 1 → si searchCloseTargetInsideRange(x, y, radio, +6, (s8)dir)
     != 0 → setSummonAffectedBuff(hero, target, arg1).

### 11.2 setSummonAffectedBuff(target, total) — ELF 0x5867c / G 0x6867c

Aplica el buff de summon (skill FIJA 0x3c) a `target`.
idx = getUnitAffectedBuffIndex(target, 0x3c); si >= 0:
getBladeSkill(4) (lvl — QUIRK: el pdc no muestra su uso; re-verificar
con capstone al portear si lvl o `total` cae en +0x1b0). Escribe el
struct affected (§8.7): target[0x1a8 + 0xc*idx] = 1 (activo), +4 = -1
(timer), +8 = total. Callers: setSummonBuff @0x58798/0x58810/0x5885a.

## 12. Clúster unidades en campo: proximidad y limpieza — u162 (CERRADO trazado 1:1, sin port)

5 funciones FALTANTES → ENTENDIDO: `checkAndRemoveWarUnitToTarget`
(ELF 0x47088), `clearUnitPosition` (0x23624), `closeUnitBetweenO`
(0x47b22), `closeUnitBetweenUP` (0x47cd0), `destroyMonster` (0x49338).
Cuerpos del pdc + anchors verificados con capstone. Sin slots nuevos:
0x794c4 unitIndexCount y 0x79318 unitIndex (ya en §7.4/§11).

### 12.1 checkAndRemoveWarUnitToTarget() — ELF 0x47088 / G 0x57088

Devuelve al pool las unidades de guerra de la segunda tabla. Caller:
updateLoad @+0x108. Loop i < (u8)unitIndexCount[1]: u = unitIndex[0xa0
+ 4*i]; returnUnitToPool(u). Al final unitIndexCount[1] = 0.
Anchors: add @0x4708e → 0x794c4; add @0x4709a → 0x79318.

### 12.2 clearUnitPosition(board) — ELF 0x23624 / G 0x33624

Limpia el tablero de ocupación de unidades. Caller: resetMapBoard
@0x23684. Estructura board (sin GOT, offsets directos): +0x5155 u8
(filas), +0x5156 u8 (cols). Loop: por fila i < board[+0x5155] (avance
0x33/fila), por col j < board[+0x5156]: board[0x472c + 0x33*i + j] =
0xff (libre). QUIRK: el pdc muestra el bucle exterior con r2 = 2
(dos pasadas idénticas sobre el mismo buffer) — posible capa perdida
por r2dec; re-verificar con capstone al portear. CORRECCION u537
(capstone, portado): las DOS pasadas son REALES — `movs r2,#2`
@0x23628, `subs r2,#1; cmp; beq pop` @0x23652-0x23656; idempotente
(escribe 0xff dos veces). w = (s8)board[+0x5155] se lee UNA vez
(mov ip,r6 @0x2362c, nunca re-leído); h = (s8)board[+0x5156] se
re-lee en cada iteración exterior (ldrsb @0x2364c).

### 12.3 closeUnitBetweenO(unit, x, y, radio) — ELF 0x47b22 / G 0x57b22

Test de proximidad: retorna 1 si radio^2 >= (unit[+0x92] - x)^2 +
(unit[+0x94] - y)^2, si no 0 (truco adcs: r0 = d2>>0x1f + r1 +
carry de cmp d2, d1; ambas distancias son no negativas → carry ==
(d2 >= d1)). Sin GOT.

### 12.4 closeUnitBetweenUP(unit, x, y, radio) — ELF 0x47cd0 / G 0x57cd0

QUIRK: cuerpo idéntico byte a byte a closeUnitBetweenO (§12.3) —
duplicado/alias histórico del binario. Portear como una sola función
con dos símbolos.

### 12.5 destroyMonster(arg1) — ELF 0x49338 / G 0x59338

Marca todas las unidades de la segunda tabla con estado 4. Caller:
updateBossUnit @+0x2b2. Loop i = 1.. (u8)unitIndexCount[1]:
u = *(unitIndex + 0xa4) (post-incremento 4); setUnitStatus(u, 4).
Anchors: add @0x49340 → 0x79318; add @0x49344 → 0x794c4. arg1 sin uso
visible en el pdc (QUIRK, re-verificar).

## 13. Clúster shake/halo/alpha de unidad — u163 (CERRADO trazado 1:1, sin port)

4 funciones FALTANTES → ENTENDIDO: `updateShake` (ELF 0x48fa8),
`drawUnitHalo` (0x46eb8), `drawAlphaUnit` (0x5ca54),
`resetCutSceneAlphaEffect` (0x466a4). Cuerpos del pdc + anchors
verificados con capstone.

### 13.0 Slots GOT nuevos

| slot ELF | *slot | papel |
|---|---|---|
| 0x799c0 | 0x10ff9c | shakeDelay (u16) (u163) |
| 0x7939c | 0x110a0e | shakeFlag (u8) (u163) |
| 0x799bc | 0x110a10 | shakeTime (u8) (u163) |
| 0x77840 | (rodata) | tabla de halos: u8 por tipo-0x53 (0x53..0x68), -1 = sin halo (u163) |

Anchors: updateShake (adds @0x48faa/0x48fb8/0x48fd0 → 0x799c0/0x7939c/
0x799bc); drawUnitHalo (adds @0x46ed0/0x46ede/0x46f16 → 0x77840 /
0x79250 g_nGameCounter / 0x79968 combatEffectImg, ambos ya en §1.0);
drawAlphaUnit (add @0x5ca70 → 0x79420 fieldMap).

### 13.1 updateShake() — ELF 0x48fa8 / G 0x58fa8

Tick del shake de cámara. Callers: runCutScene @+0x3ee, updateDrawWar
@0x4efba. Si shakeDelay > 0: shakeDelay--, shakeFlag = 0. Si
shakeFlag != 0: shakeTime--; si (s8)shakeTime < 0 → shakeFlag = 0 y
shakeDelay = 0x1e (30 frames de cooldown). QUIRK: el pdc deja ambigua
la condición de fin (v<0 heredada vs signo de shakeTime); re-verificar
con capstone al portear.

### 13.2 drawUnitHalo(unit, x, y) — ELF 0x46eb8 / G 0x56eb8

Halo bajo la unidad. Caller: drawUnit @0x5c8ca. Si unit != 0 y
(u16)unit[+2] ∈ [0x53, 0x68]: idx = tablaHalos[unit[+2] - 0x53]
(slot 0x77840). Para tipo != 0x68: pulso de alpha con
t = ((s8)unit[0] + g_nGameCounter) % 0x14; alpha = 0xa*t + 0x64 si
t <= 9, si no 0x12c - 0xa*t; GRP_SetAlpha(alpha, 200); img =
combatEffectImg[(idx+6)] (u32 por entrada, slot 0x79968);
GRP_DrawImageEX(x, y, img, 4, 7, 1). Para tipo == 0x68: no dibuja
(r3 = idx+1 calculado sin uso — QUIRK).

### 13.3 drawAlphaUnit(unit) — ELF 0x5ca54 / G 0x6ca54

Dibuja la unidad semitransparente (¿fantasma/preview?). Caller:
drawMap @0x23d80. unit[+0xc9] = 3; unit[+0xcc] = 0x64 (alpha 100);
x = unit[+0x92] - fieldMap.scrollX (0x519e); y = unit[+0x94] -
fieldMap.scrollY (0x51a0); drawUnit(unit, x, y, -1) — CONFIRMADO
insn a insn (u-BM5.53): r0=unit intacto, r1=x (subs con scrollX
@0x5ca78), r2=y (ldrsh [u+0x94] @0x5ca82), r3=-1 (movs #1 + rsbs
@0x5ca86-0x5ca88); el pdc decía "(unit, x, y, 2, -1)" — no: 4 args
por registro, r3=-1. Al final unit[+0xc9] = 0.

### 13.4 resetCutSceneAlphaEffect() — ELF 0x466a4 / G 0x566a4

cutSceneEffectGray 0x106994 = 0; cutSceneEffectAlpha 0x106995 = 0
(ambos u8, slots vía lits 0x32e44/0x32dcc — anchor 0x79eb4: 0x466ac +
0x32e44 = 0x795F0?? verificar al portear; el pdc cita los *slot).
Callers: updateLoad @+0x104, updateGamePlaying @+0x556.

## 14. Clúster granada + arma actual — u164 (CERRADO trazado 1:1, sin port)

2 funciones FALTANTES → ENTENDIDO: `updateGrenade` (ELF 0x525ec),
`getCurrentWeaponType` (0x5b338). Cuerpos del pdc + anchors
verificados con capstone (updateGrenade sobre el anchor universal
0x79eb4: add @0x525f4, base 0x525f8 + 0x278bc).

### 14.0 Slots GOT nuevos

| slot ELF | *slot | papel |
|---|---|---|
| 0x79b68 | (global) | tmpGrenadeX (s16) (u164) |
| 0x79b6c | (global) | tmpGrenadeY (s16) (u164) |
| 0x79a70 | (global) | launcherBulletCount (u164) |
| 0x79ea8 | 0x11e872 | equipItemInven (u164; +0x13e s16 arma 1, +0x1a8 s16 arma 2) |
| 0x792e0 | 0xeeaf0 | ITEM_DATA (stride 9; +0 u8 tipo) (u164) |
| 0x79ec4 | 0x7d040 | currentWeaponType (u8) (u164) |

(Los demás slots son heredados: 0x799ac grenadeSlot (errata §5.0 corregida en u546), 0x79318
unitIndex, 0x794c4 unitIndexCount, 0x79490 directionResult, 0x794a4
heroID.)

### 14.1 updateGrenade() — ELF 0x525ec / G 0x625ec

(u548 PORTADO: `combat_update_grenade` en port/src/combat.{c,h} con
GrenadeUpdateEnv (hooks de handles crudos; lista de unidades del env
con ENTRADAS = PUNTEROS crudos a record de unidad — ldm + uso directo,
a diferencia de hitTargetByLauncher que indexa), golden
tests/grenadeupd_test.py, 7 casos. CORRECCIONES/precisiones: (1) vel y
es (s8)rec[+5] (ldrsb), no (u8); (2) createEffectObject real = (x, y,
r2=1, r3=0, sp0=0x18, sp4=total) — el "(1, total, 0x18, 0)" del
trazado mezclaba el orden; (3) el -0x14 de la cámara de impacto aplica
TAMBIÉN en la rama del objetivo (ldrsh + subs #0x14); (4) historial:
+0x12 = sub[+6] (x del tick anterior, copiada ANTES de refrescar
sub[+6] = rec[+6]), +0x14 = +0x10, +0x10 = sub[0] (y actual).
DEPENDENCIA CORREGIDA: getTargetDirection 0x60da2 (G 0x70da2) — el dx
== 0 usa lsrs (shift lógico → +4 si dy < 0); el port devolvía -4
(shift aritmético de C), corregido en skill.c + skill_test.)

Tick de las granadas en vuelo. Caller: updateGamePlaying @+0x4a0.
grenadeSlot 0x10feec: 2 records de 0x24. Por record (r4 = base,
r5 = base+8 = pos actual, r7 = base con historial):
- Campos: +0 u8 activo, +1 u8 timer, +2 u8 pasos restantes, +3 u8 dir,
  +4/+5 u8 vel x/y, +6 s16 x; sub (+8): +0 s16 y, +2 s16, +4 s16,
  +6 u16; record: +0x10/+0x12/+0x14 s16 historial de pos, +0x18 y
  +0x1c (ptr objetivo).
- Si activo == 0 → siguiente.
- Guarda historial: +0x12 = sub[+6]; +0x14 = +0x10; +0x10 = sub[+0].
- Detección de impacto (r6 = 1): itera tabla 2 de unidades
  (unitIndex+0xa0, count[1]); salta unit[+0x96] == 4;
  withinRange(x = +6, y = sub[+0], unit.x, unit.y - 0x14) <= 0x270
  (0x9c<<2) → hit. Si no: si +0x1c (objetivo) != 0: si
  target[+0x96] == 4 → +0x1c = 0, si no mismo withinRange; si +0x1c
  == 0 → closeUnitBetweenPoint(sub[0], sub[2], 0x26, 0x26, sub[4],
  ...) != 0 → hit.
- timer (+1)++; si timer <= 0x1e:
  - hit → explota (abajo).
  - no hit → avanza: +6 += (u8)+4 * directionResult[dir*2];
    sub[0] += (s8)dirY * (u8)+5; +2--; si (s8)+2 < 0 → +3 =
    getTargetDirection(x+0xf, y+0xf, target.x, target.y) y +2 =
    getRandom(2)+1.
  - timer > 0x1e → explota siempre.
- Explota: setShake(2, 4); tmpGrenadeX = +6; tmpGrenadeY = sub[0];
  total = getEffectTotalFrame(0x18); createEffectObject(x, y, 1,
  total, 0x18, 0); hitTargetByLauncher(x, y, 0x1081, [+0x18]);
  +0 = 0 (libera); launcherBulletCount = 1.

### 14.2 getCurrentWeaponType() — ELF 0x5b338 / G 0x6b338

Estilo de arma combinado de las dos armas equipadas. Callers:
unitWarMove @0x54840, stripItemInven @0x5f982, stripItem @0x5fa4e,
wearItemWithData @0x666a0.
1. w1 = (s16)equipItemInven[+0x13e]; si >= 0 → t1 = (u8)ITEM_DATA[w1*9]
   (stride 9, campo +0 = tipo); si no t1 = 0xff. Ídem w2 =
   equipItemInven[+0x1a8] → t2.
2. Combina getItemWeaponStyle(t1) / (t2) en r4 ∈ {0..4} (0xff =
   ninguna): style1 == 2 y style2 ∈ {2,3} → 4; style1 == 0 → 0;
   style1 == 1 y style2 ∈ {1,3} → 4... (combinación fina: re-verificar
   las ramas 0x5b3a0..0x5b3d0 con capstone al portear; HIPÓTESIS:
   r4 = "estilo de attack effect" para el sprite de ataque dual).
3. Si (s8)r4 != (s8)currentWeaponType (0x7d040): 
   freeAttackEffectImages(heroID[0]*5 + old) (heroID slot 0x794a4);
   setWeaponEffectDataIndex(heroID[0]*5 + r4); loadAttackEffectImages().
   Si r4 == 0xff: solo freeAttackEffectImages(heroID[0]*5 + old) si
   old >= 0.
4. Retorna (s8)r4.

## 15. Clúster boss: init de evento y validación de movimiento — u165 (CERRADO trazado 1:1, sin port)

2 funciones FALTANTES → ENTENDIDO: `initEventBoss` (ELF 0x5bd5c),
`checkPositionMoveBoss` (0x23810). Cuerpos del pdc + anchors
verificados con capstone.

### 15.0 Slots GOT nuevos

| slot ELF | *slot | papel |
|---|---|---|
| 0x799a0 | 0x11c448 | bossHitStatus (u8[4], init 0xe) (u165) |
| 0x79c74 | 0x11c450 | bossArea (16 s16: {315, 0x78, 0x46, 0x46} x4) (u165) |
| 0x79c78 | 0x11c44c | bossAreaIndex (init -1) (u165) |
| 0x7935c | 0x1119fc | directPoint (slot canónico; §5.0 corregido en u547) (u165) |

(0x79c7c bossSkillNum ya en §10.0.) Anchors: initEventBoss
(adds @0x5bd64/0x5bd78/0x5be9a/0x5bea2, base 0x5bd68 / 0x5be9e);
checkPositionMoveBoss (adds @0x23856/0x2389a, base 0x2385a / 0x2389e).

### 15.1 initEventBoss(bossId) — ELF 0x5bd5c / G 0x6bd5c — u296 (PORTADO, u165 corregido)

Inicializa el estado del boss de evento. Caller: createEventBoss
@0x5bfbc. idx = bossId - 0x6f (válidos 0x6f..0x74 → 0..5):
1. bossHitStatus[0..3] = 0xe (@0x5bd60..0x5bd6e, GOT 0x799a0).
2. Si (u32)idx <= 5 (@0x5bd70 bls): bossArea (0x11c450, GOT 0x79c74) =
   tabla fija de 16 s16 (4 zonas {x,y,rx,ry}) del boss. Jumptable uqi
   @0x5bd80 (helper __gnu_thumb1_case_uqi @0x6e990: target =
   (lr&~1) + 2*tabla[idx]; tabla = bytes en 0x5bd80 = [03,07,25,36,70,
   51,4b]) → casos 0x6f..0x74 en 0x5bd86/0x5bd8e/0x5bdca/0x5bdec/
   0x5be60/0x5be22. Tablas decodificadas insn a insn (u296, golden
   tests/bossevt_test.py):
   - 0x6f: {315, 0x78, 0x46, 0x46} ×4 (bloque 0x5bd86 + cola 0x5bdd0).
   - 0x70: {245,120, 299,150, 250,130, 290,10, 250,120, 100,170, 440,
     120, 100,170} (bloque 0x5bd8e..0x5bdc8; lits 0x12b @0x5beb4,
     0x91<<1, 0xdc<<1).
   - 0x71: {243, 0xb4, 0x46, 0x46} ×4 (bloque 0x5bdca, cae a la cola).
   - 0x72: {300,100, 120,20, 250,150, 20,220, 250,200, 300,20, 350,120,
     250,40} (bloque 0x5bdec..0x5be20, cola 0x5be90).
   - 0x73: {265,150, 280,120, 265,150, 120,50, 265,150, 495,50, 380,50,
     200,50} (bloque 0x5be60..0x5be92, lits 0x109/0x1ef @0x5bebc/
     0x5bec0).
   - 0x74: {250,120, 300,230, 100,180, 230,320, 100,180, 420,100,
     350,100, 300,300} (bloque 0x5be22..0x5be5e, cola 0x5be92).
   CORRECCIÓN a la hipótesis de u165: las 6 tablas NO son iguales —
   solo 0x6f y 0x71 comparten patrón, y el resto tiene zonas propias.
3. bossAreaIndex = -1; bossSkillNum = -1 (@0x5be94..0x5bea6, cola
   incondicional — también para idx > 5).

### 15.2 checkPositionMoveBoss(board, x, y, arg4, dir) — ELF 0x23810 / G 0x33810 — u542 (RESUELTO, corrige u295a)

Valida el movimiento del boss a la celda (x, y) del tablero. Caller:
moveBoss2Target @0x5cca4 (único BL a 0x23810, verificado por scan).
Tablero: +0x5155 u8 filas, +0x5156 u8 cols, celda = board + 0x33*x + y
+ 0x4728, unidad en celda[+4] (u8). occ = (s8)unidad.
- Fuera de rango (x < 0, y < 0, x >= filas o y >= cols) → 0.
- occ == 0xff → 1 (celda libre; @0x23884 adds r2,occ,#1 + beq).
- occ ∈ [0,0x7e] y tipo de unit_idx (@0x23864, s16 @directPoint +
  unit_idx*0x1e0 + 0xa6) == 1 → exige interior (y > 0, x > 0,
  x < filas-1, y < cols-1; fallo → 0). occ == 0x7f u occ < 0 saltan
  esta consulta (@0x23848 beq / @0x2384e bpl).
- Cola común (@0x23888..0x238b2): occ == unit_idx → 1; occ == 0x7f → 0;
  tipo de occ (@0x238a6, s16 @directPoint + occ*0x1e0 + 0xa6) == 2 → 0;
  resto → retorno = carry del sbcs @0x238b0.
- CORRECCIÓN u542 (re-traza capstone del epílogo; la hipótesis u295a
  "sbcs = carry de cmp tipo,#2 → (u32)tipo > 2" era INCORRECTA): el
  carry del sbcs r0,r3 viene del `subs r3, r0, #1` @0x238ae
  INMEDIATAMENTE anterior, que pisa el carry del cmp @0x238a8. Con
  r0 = (u8)dir (5º arg) y C = (dir != 0): r0 = dir - (dir-1) - !C = C.
  Retorno final = (dir != 0); el tipo SOLO veta por igualdad (beq == 2).
  El único caller pasa dir = 0 (@0x5cc7c movs r5,#0; @0x5cca2 str
  [sp]) → la cola devuelve 0. Port: boss.c
  boss_check_position_move_boss; espejo: tests/bosstgt_test.py.

### 15.3 createEventBoss — ELF 0x5bf4c — u296 (PORTADO)

Crea la unidad del boss de evento y prepara cámara/globals. Deps
(GOT verificados): specialBattleNumber (slot 0x79398 → 0x110a1f),
fieldMap (→ 0x116508), unitIndex (slot 0x79318), lastHitTargetNumber
(slot 0x7938c → 0x110a39), addNewUnit @0x46df8, setUnitObjPosition
@0x58d94, setAllUnitPosition @0x474a0 (solo usa r0), setCamera @0x23fe4,
updateCamera @0x24098, setBossGuardOff @0x5bf3c.
1. sbn = (s8)specialBattleNumber[0] (@0x5bf58 ldrsb); si (u32)sbn <= 6
   (@0x5bf5a bhi): jumptable uqi @0x5bf62 (tabla = bytes en 0x5bf62 =
   [04,0b,12,19,27,20,27]) → u = addNewUnit(id, 1) con
   id = {0x71,0x70,0x72,0x6f,0x74,0x73,0x74}[sbn] (sbn 4 y 6 → 0x74) +
   initEventBoss(id) (@0x5bfbc).
2. Escaneo del mapa de objetos (@0x5bfc0..0x5c012): para x < (s8)
   board[0x5155] (lazo externo, stride 0x66 por fila @0x5bff8), para y
   en 1..(s8)board[0x5156] (QUIRK @0x5bfcc: `adds r3,#1` antes de
   usarse → y=0 no se escanea y y=h se lee una vez; el límite del lazo
   externo es 0x5155 y el del interno 0x5156 — el array de objetos es
   [x][y]): si (s16)objeto[x*0x66 + y*2 + 0x32d8] == 0xb6 (@0x5bfd8;
   con y≥1 la primera lectura cae en 0x32da, la base real del array) →
   setUnitObjPosition(u, x, y) (r1=x → u[0x92] = x*18+9 vía cOtP
   @0x60d04, r2=y → u[0x94]) y corta el lazo interno; el externo sigue
   (la ÚLTIMA fila con match gana).
3. setAllUnitPosition(board) @0x474a0; setCamera(board, 2, -1, (s8)
   *unitIndex[0]) @0x23fe4 (unitIndex[0] = unidad del jugador, tipo 0);
   updateCamera(board) @0x24098; lastHitTargetNumber = u[0] (@0x5c03a
   ldrb [r5]); setBossGuardOff(0) (@0x5c044, r0=0 → *0x11c43f = 0).
4. El binario con sbn > 6 deja u=0 y crashea en el scan/lastHit:
   contrato de caller (solo se invoca con sbn 0..6); el port omite el
   uso de u si no hay unidad. Golden: tests/bossevt_test.py (29
   escenarios; addNewUnit via el Sim de unitpool_test.py).

## 16. Clúster drop items — u166 (CERRADO trazado 1:1, sin port)

4 funciones FALTANTES → ENTENDIDO: `getDropItem` (ELF 0x4e7f8),
`getAutoLootState` (0x4ee08), `handleRemoveDropItem` (0x4ee18),
`clearDropItem` (0x4e038). Cuerpos del pdc + anchors verificados con
capstone.

### 16.0 Slots GOT nuevos y struct stDropItem

| slot ELF | *slot | papel |
|---|---|---|
| 0x79ab4 | 0x1101e4 | stDropItem (u166) |
| 0x79ab8 | 0x10fedf | dropItemCheckFlag (u8) (u166) |
| 0x79af4 | 0x1101e1 | m_bAutoLoot (u8) (u166) |
| 0x79400 | 0x11c444 | myGEM (int) (u166) — CONFLICTO de nombre con bossSkillNum (§10.1, mismo *slot por vía distinta): resolver al portear |
| 0x79a44 | 0x110efe | currentFieldMap (u166) |
| 0x79860 | 0xbe2d6 | MAP_DATA (u166) |
| 0x797f0 | 0x11bbec | bladeMoney (u166) |
| 0x799e8 | 0x110938 | **CORREGIDO (u213)**: word(0x799e8) = 0x110938 = dialogueCounter (contract_paperdoll §9, gate de dialogTouch); NO myMoney. El objeto myMoney 0x110aec sigue válido; su slot GOT por re-verificar |
| 0x79a84 | 0x10fdba | resuelto (u213): word(0x79a84) = 0x10fdba, no 0x1109c4 (nombre pendiente de re-verificar) |
| 0x79a80 | 0x10fdc0 | resuelto (u213): word(0x79a80) = 0x10fdc0, no 0x1109c0 (nombre pendiente de re-verificar) |

stDropItem 0x1101e4: 15 records de 0x54 (0x4ec/0x54). Campos: +0 s16
id (-1 = libre; 0 = nada; -2 = dinero; 0x311 = GEM; >0 = item),
+0xc s16 cantidad, +0x10 u8 tipo de item, +0x18 s32 timer de vida
(countdown), +0x1c s32 índice de partícula (-1 = ninguna), +0x22
string nombre. (Campos +4/+8/+0x20 usados por drawDropItem §5 /
handleRemoveDropItem.)

Anchors: getDropItem add @0x4e800 → base 0x4e804 (anchor universal
0x79eb4); getAutoLootState add @0x4ee0a → 0x79af4;
handleRemoveDropItem adds @0x4ee24/0x4ee36 → 0x79ab8/0x79ab4;
clearDropItem adds @0x4e040/0x4e062 → 0x79ab4/0x79ab8.

### 16.1 getDropItem(record, arg2) — ELF 0x4e7f8 / G 0x5e7f8 — PORTADA u291

Recoge un drop. Callers: handleLootDropItem @0x4e9e0 (FALTANTE,
siguiente unidad), handleRemoveDropItem @0x4ee72. Port: drop.c
drop_get_item(rec, arg2, DropGetEnv) con globals inyectados verificados
word-a-word en el ELF (my_money 0x110aec via GOT 0x79380 — fila de
globals re-verificada, blade_money 0x11bbec via GOT 0x79578, my_gem
0x110ae8 via GOT 0x79400, MAP_DATA 0xbe2d6 via GOT 0x79508, sysmsg
0xb877c/0xb875c via GOT 0x79ae8/0x79aec — strings rodata, name_buf
0x10675c, mainInven cnt/base via GOT 0x792e4/0x792e8) y hooks
(0x1cc74 loc_str, 0x48ff8 display, 0x4bf24 setSimpleInfo, 0x4cf0c
saveGemData, 0x29b40 getItemStrColor, 0x63bb0 setItemLevel, 0x67c10
free). Golden: tests/dropget_test.py (13 escenarios, stubs de
putItemToInven/getWeaponItemType).

CORRECCIONES u291 (asm re-verificado insn-a-insn):
- El gate inicial es SOLO id == -1 (0x4e80e: adds r2,r0,#1; el asm NO
  chequea id == 0).
- putItemToInven se llama como putItemToInven(id, 1, (s8)rec[+0x10])
  (0x4e89c; r0 = id sin recargar) — el contrato anterior decia
  putItemToInven(record[+0x10], 1, ...).
- GEM: si myGEM > 0x3e7 salta DIRECTAMENTE al tail (0x4e880 bgt
  0x4e950): el drop se consume (id = -1 + free particula) y return 1
  SIN dar gema ni aviso.
- getWeaponItemType(id) == -1 (0x4e8fe..904) consume el drop (tail,
  return 1) SIN copia al inventario.
- El mod del ret 3/4 es sobre rec[+0x18] (el TIMER del drop):
  (int)rec[+0x18] % 0xdc (0x4e8b0..b6 via __aeabi_idivmod 0x6ea94).
- Los 3 avisos de display usan settingDisplayTxt 0x48ff8 con color
  0xb3b3c4 (dinero), 0xff0000 (ret 3/4) y getItemStrColor(rec+0x22
  -> nombre, 0xbdb6ce → 0xb3b3c4).

El gate de dinero: maptype = (s16)MAP_DATA[0x24*(s16)**(0x79324)]
(0x4e82a..34); == 1 → bladeMoney += cant (0x4e83e..44); si no →
myMoney += cant + aviso (0x4e84c..74).
- id == -2 (dinero): cant = (s16)record[+0xc]; si
  MAP_DATA[0x24*currentFieldMap[0]] == 1 → bladeMoney += cant; si no →
  myMoney += cant + aviso getLocalizedString(KEY_STR_1958 0xb879c) via
  settingDisplayTxt(tmpBuffer 0x10675c).
- id == 0x311 (GEM): si *myGEM <= 0x3e7 (999): setSimpleInfo
  (KEY_STR_2044 0x7716f), (*myGEM)++, saveGemData().
- item: ret = putItemToInven(record[+0x10], 1, ...):
  - ret == 3/4 (inventario lleno / error): aviso SYSTEM_MSG 0xb877c
    (settingDisplayTxt 0xff0000); ret 4 con arg2 != 0 → chequeo
    record[+0x18] % 0xdc.
  - ok: color = getItemStrColor(record[+0x10]) (0xbdb6ce → 0xb3b3c4 si
    coincide); settingDisplayTxt(record+0x22, color); copia al slot de
    mainItemInven (stride 0x6a): setItemLevel(...), strncpy(nombre,
    record+0x22, 50) a +0x2a, level byte a +0x5b = 0.

### 16.2 getAutoLootState() — ELF 0x4ee08 / G 0x5ee08 — PORTADA u290

Retorna (u8)m_bAutoLoot 0x1101e1 (slot 0x79af4). Caller:
handleRemoveDropItem @0x4ee1c. Port: drop.c drop_get_auto_loot +
global drop_auto_loot.

### 16.3 handleRemoveDropItem() — ELF 0x4ee18 / G 0x5ee18 — PORTADA u290

Tick de los drops en el suelo. Caller: updateDrawWar @0x4efb6 (bl
0x4ee18 @0x4efb6). Port: drop.c drop_handle_remove + hooks
drop_hook_get_item (0x4e7f8, sin port) / drop_hook_create_particle
(0x67b50) / drop_hook_free_particle (0x67c10); golden
tests/droptick_test.py (48 seeds).

Flujo insn-a-insn (re-verificado u290): getAutoLootState se lee
PRIMERO (@0x4ee1c, antes del gate del flag); si dropItemCheckFlag
(0x10fedf, GOT 0x79ab8) == 0 → return; flag = 0; loop 15 records
(stride 0x54, r7 += 0x54 hasta 0x4ec): si id == -1 → siguiente;
flag = 1 (@0x4ee4e); timer = rec[+0x18] - 1, store (@0x4ee52..54);
si autoLoot != 0: r1 = (u32)(timer tras decremento) % 0x14 via
__aeabi_idivmod 0x6ea94 (@0x4ee5e; CORRECCIÓN u290: el contrato
decia (timer+1) % 0x14 — es el timer YA decrementado); si mod == 0 →
getDropItem(rec, 1) (@0x4ee72; r2 = 1 sobrante, r3 basura del
idivmod — getDropItem solo lee record y arg2 según §16.1) y si
ret != 0 → createParticleObject(rec[+4], rec[+8] - 0x12, 1, 1, 0)
(@0x4ee88; retorno IGNORADO); en tick de pickup el chequeo
timer < 0 NO se ejecuta (ambas ramas saltan al siguiente record
@0x4eea6 — CORRECCIÓN u290). Si no (autoLoot == 0 o mod != 0,
@0x4ee8e): si timer < 0 → id = -1 (strh @0x4ee98) y si rec[+0x1c]
>= 0 → freeParticleObjectUsingIndex(rec[+0x1c]) (bl 0x67c10
@0x4eea0) y rec[+0x1c] = -1 (@0x4eea4).

### 16.4 clearDropItem() — ELF 0x4e038 / G 0x5e038

Limpia todos los drops (cambio de mapa). Caller: updateGamePlaying
@0x55792 (call-site ya cableado en zone.c, cuerpo sin port — ver fila
SUBSISTEMAS). Loop 15 records: id = -1; si +0x1c >= 0 →
freeParticleObjectUsingIndex, +0x1c = -1. dropItemCheckFlag = 0.

### 16.5 setAutoLootState + checkAutoLootItem — PORTADAS u300

- setAutoLootState @0x4edcc / G 0x5edcc — PORTADA u300: 4 insns
  (ldr r3,[pc,#8] @0x4edcc, pool 0x4edd8 = 0x2ad22; add r3,pc
  @0x4edce con pc = insn+4 SIN alinear = 0x4edd2 → ancla GOT 0x79af4,
  R_ARM_RELATIVE, word 0x1101e1; ldr r3,[r3]; strb r0,[r3]; bx lr).
  Port: inventory.c inven_set_auto_loot_state (nombre ya planeado en
  contract_inventory SS11). SUSTITUCION (patron hook del repo, cf.
  drop_hook_*): el asm escribe el byte compartido m_bAutoLoot
  directamente; el port escribe via hook global
  inven_hook_auto_loot_state (NULL = no-op neutro) porque el estado
  vive en drop.c (drop_auto_loot, u290) y los sets de link de
  inventory/drop son disjuntos; wiring real en la capa de integracion
  (golden dropaloot; rayapp.c del COORD despues).
- checkAutoLootItem @0x4f070 / G 0x5f070 — PORTADA u300: 11 insns +
  pool 0x4f094..9f (fin 0x4f092; función nueva tras updateDrawWar
  @0x4eec5 size 0x1ac, symof confirma). GOTs: r3 = slot 0x792e4 →
  &currentMainInvenSize 0x123b49 (pool 0x4f094 = 0x2a268 + pc 0x4f07c);
  r0 = slot 0x792e8 → mainItemInven 0x123b4a (pool 0x4f098 + pc
  0x4f080); r2 = 0x312 (pool 0x4f09c). r1 = (s8)*currentMainInvenSize
  (ldrsb @0x4f080); bl getItemTotalCount 0x65018 @0x4f084 (ya portada,
  inven_get_item_total_count); (r0 != 0) ? 1 : 0 via asrs r3,r0,#31 /
  subs r0,r3,r0 / lsrs r0,r0,#31 (@0x4f088..8c); bl setAutoLootState
  @0x4f08e; pop {r3,pc}. Semántica: m_bAutoLoot = (el inventario main
  contiene el item fijo 0x312 (786) con suma de cantidades > 0).
  NOTA u300: el slot 0x792e4 NO es bKey/keyCode — hipótesis previa
  descartada; los slots guardan punteros directos a globals .bss.
  Caller: updateDrawWar paso 8 @0x559d4 (zone.c hook
  check_auto_loot_item, aún NULL en el demo — rayapp.c del COORD).
  Port: inventory.c inven_check_auto_loot_item(void) — SIN params:
  usa los globals reales del port inven_main (0x123b4a) e
  inven_main_cur_size (0x123b49), como el asm (ldr r0,[slot]).
  Golden tests/dropaloot_test.py (12 escenarios: vacío, qty 0, suma
  múltiple, count u16 0x100, size (s8) negativo, id vecino 0x311,
  id fuera de cur, setter siempre escribe, strb 0xff).

## 17. handleLootDropItem — u167 (CERRADO trazado 1:1, sin port)

1 función FALTANTE → ENTENDIDO: `handleLootDropItem` (ELF 0x4e9b0).
Cierra el clúster de drops (§16). Anchor: add @0x4e9b8, base 0x4e9bc +
0x2b0f8 → 0x79ab4 (stDropItem, ya en §16.0); slot nuevo 0x79a54 →
0x7d02a currentComboType (u8) — CORREGIDO u555 con words crudos (lit
0x2b064 @0x4ea10 + add r3,pc @0x4e9ec con pc = insn+4 = 0x4e9f0 →
0x79a54; la rev. anterior citaba 0x79a56, desalineado).

### 17.1 handleLootDropItem(x, y) — ELF 0x4e9b0 / G 0x5e9b0

Recoge los drops que estén al alcance del héroe. Caller: checkAndDo
@0x4eaa6 (0x4ea18, PORTADA en rayapp.c). Loop 15 records de stDropItem
(stride 0x54): si withinRange(record[+4], record[+8], x, y) <= 0x384
(0xe1<<2) → ret = getDropItem(record, 0, 0, 0) (§16.1); si ret != 0 y
(u8)currentComboType > 0x7f → play(0x1e, 0) (sonido de recogida).
Retorna 1 si recogió algo, 0 si no.

## 18. Clúster infra de efectos/partículas: carga, liberación y dibujo — u168 (CERRADO trazado 1:1, sin port)

14 funciones FALTANTES → ENTENDIDO: `loadAllEffectImages` (0x66ce8),
`freeAllEffectImages` (0x66e84), `releaseAllEffectObjects` (0x66b80),
`loadAttackEffectImages` (0x66ebc), `getWeaponEffectDataIndex` (0x66d60),
`drawBackAllEffect` (0x68ed8), `drawBackScreenEffect` (0x679ac),
`drawFrontAllEffect` (0x68e64), `drawFrontScreenEffect` (0x67a04),
`releaseAllParticleObjects` (0x67c28), `freeAllParticleImages` (0x67ce0),
`loadAllParticleImages` (0x67c7c), `getMapParticleIndex` (0x23b2c) y
`setMapParticleIndex` (0x23b1c). Todos los anchors resueltos con capstone y
los *slot iniciales contrastados contra el binario (v2o = 0x780c4 +
vaddr − 0x790c4 en el segundo LOAD).

CORRECCIÓN u168 sobre u159 (§8.0): los tres slots de skill de §8.0 estaban
desplazados +0x20 (error de anchor en u159). Verificado por doble vía
independiente (valor inicial del slot + releaseAllSkillObjects 0x6b928 +
initSkillObject 0x6b828): 0x79e44 → 0x1e8a37 m_bCallSortSkill,
0x79e40 → 0x1e8a38 m_nCurrentSkillCount, 0x79e3c → 0x1e8a3c m_pstSkill,
y slot nuevo 0x79e38 → 0x1e8b04 m_stSkillObject (pool de 50 records de
0x5c bytes, 0x11f8/0x5c; +0 = -1 libre). Los slots 0x79e24/28/2c del
binario contienen 0x1d64b8/0x1d64b0/0x1e89a8 (otros globals, sin relación
con skills; 0x79e2c sí es el slot legítimo de start data de getStartDataP
@0x6b3a4, u121 — sin conflicto).

### 18.0 Slots y globals nuevos

| slot ELF | *slot / var | papel |
|---|---|---|
| 0x79a3c | 0x1303c4 | m_cEffectImage: array de 398 ptrs a textura de efecto (0xc7<<1 = 0x18e entradas) |
| 0x79448 | 0xc2826 | COMBO_EFFECT_TYPE: 41 s16 (0x52/2), índice de tipo de combo → fila |
| 0x79da0 | 0x1303c0 | m_nWeaponEffectDataIndex (int) |
| 0x79d8c | 0x130a84 | m_stEffectObject: pool de 32 records de 0x2c bytes (0xb0<<3 = 0x580) |
| 0x79d98 | 0x1309fe | m_bCallSortEffect (u8) |
| 0x79db4 | 0x1269ac | m_cParticleEffectImage: array de 37 ptrs a textura de partícula |
| 0x79db8 | 0x126aa8 | m_stParticleObject: pool de 24 records de 0x660 bytes |
| 0x79dbc | 0x126a48 | m_pstParticle: array de 24 ptrs a partícula activa |
| 0x79dc0 | 0x126a44 | m_nCurrentParticleObjectCount (int) |
| 0x79dc4 | 0x126a40 | m_bCallSortParticleEffect (u8) |
| 0x79458 | 0x10670c | g_nFreeMemory (int) |
| 0x79464 | 0x10e970 | m_nMapParticleIndex (int; var BSS inicializada en carga) |
| 0x791f8 | 0x1ec190 | SCRWIDTH (ptr var) |
| 0x79200 | 0x1ec18c | SCRHEIGHT (ptr var) |

### 18.1 loadAllEffectImages() — ELF 0x66ce8 / G 0x76ce8

Carga las 398 imágenes de efecto. Stack guard slot 0x792f4; buffer local de
0x40 bytes; loop i = 0..0x18d (bound 0xc7<<1 = 0x18e): si
m_cEffectImage[i] (0x1303c4, slot 0x79a3c) == 0 → sprintf(buf,
"res/img/effect/effect_%d.png", i) y createImage(&m_cEffectImage[i], buf).
RESUELVE el pendiente 1 del antiguo §18 (hoy §19.1): la dirección 0x773ea
es exacta y par (rodata verificada byte a byte: 0x773ea =
"res/img/effect/effect_%d.png"; 0x77407 =
"res/img/particle/particle_%d.png").

### 18.2 freeAllEffectImages() — ELF 0x66e84 / G 0x76e84

Caller: updateLoad @0x22c7e. Loop sobre las 398 entradas de m_cEffectImage
(0x1303c4, slot 0x79a3c; bound 0xc7<<3 = 0x638 con paso 4): si [ptr] != 0 →
GL_DestroyTexture(ptr) y [ptr] = 0. Al final g_nFreeMemory (0x10670c, slot
0x79458) = 0.

### 18.3 releaseAllEffectObjects() — ELF 0x66b80 / G 0x76b80

Caller: clearAllUiEffects @0x4b4c6 (que llama a continuación a
releaseAllSkillObjects 0x6b928, PORTADA en skill.c). Resetea el pool
m_stEffectObject (0x130a84, slot 0x79d8c): 32 records de 0x2c bytes (bound
0xb0<<3 = 0x580), campo +8 = -1 (libre) en cada record; m_pstEffect[i] = 0
para los 32 (0x130a04, slot 0x79d90); m_nCurrentEffectCount (0x130a00, slot
0x79d94) = 0; m_bCallSortEffect (0x1309fe, slot 0x79d98) = 0. Espejo exacto
de releaseAllSkillObjects (m_stSkillObject 0x1e8b04, 50 records de 0x5c;
+0 = -1 libre).

### 18.4 loadAttackEffectImages() — ELF 0x66ebc / G 0x76ebc

Caller: getCurrentWeaponType @0x5b41a (PORTADA, §14). Carga el grupo de
imágenes del efecto del arma actual: idx = getWeaponEffectDataIndex()
(m_nWeaponEffectDataIndex 0x1303c0, slot 0x79da0); fila =
COMBO_EFFECT_TYPE[idx] (0xc2826, slot 0x79448, s16 stride 2, 41 entradas);
grupo = m_anEffectImageGroupData + fila*0x20 (0xb5dd4, slot 0x79d9c; 8 u32
por grupo); para cada id del grupo con m_cEffectImage[id] == 0 (0x1303c4,
slot 0x79a3c) → sprintf con el mismo fmt @0x773ea y createImage.

### 18.5 getWeaponEffectDataIndex() — ELF 0x66d60 / G 0x76d60

Getter puro: return m_nWeaponEffectDataIndex (0x1303c0, slot 0x79da0).
Anchor: ldr @0x66d60 (lit @0x66d6c = 0x1303a), add @0x66d62 → slot 0x79da0
(verificado: *0x79da0 = 0x1303c0). NOTA: el prólogo real está en 0x66d60
(pdc lista 0x66d64 por el patrón ldr/add/ldr); SUBSISTEMAS ya lo registra
como PORTADA (combat.c). Callers: freeEffectImage @0x66d7a,
loadAttackEffectImages @0x66eca.

### 18.6 drawBackAllEffect() — ELF 0x68ed8 / G 0x78ed8

Caller: drawMap @0x23c40. 1) Llama drawBackScreenEffect() (§18.8). 2) Bucle
de efectos: i = 0..m_nCurrentEffectCount (0x130a00, slot 0x79d94): e =
m_pstEffect[i] (0x130a04, slot 0x79d90); si e != 0 y *(u8)(e+4) == 0 (capa
trasera) y *(s32)(e+0x24) >= 0 (frame activo) → fcn.0006776c(e) (draw de un
effect object; cabecera 0x6776c: r4 = r0, lee [r0] y [r0+5], con lo que el
arg es el puntero al objeto). 3) Bucle de partículas: j = 0..
m_nCurrentParticleObjectCount (0x126a44, slot 0x79dc0): p = m_pstParticle[j]
(0x126a48, slot 0x79dbc); si p != 0 y *(u8)(p+8) == 0 → drawParticleObject(p)
(0x68d74; cabecera: r6 = r0, lee [r0+4] tipo). QUIRK: en el bucle de
partículas, p == 0 corta el bucle (break), no salta el elemento (m_pstParticle
se asume compacto); el bucle de efectos sí salta (continue).

### 18.7 drawFrontAllEffect() — ELF 0x68e64 / G 0x78e64

Caller: drawMap @0x23d96. Espejo de §18.6 con capa frontal: efecto con
*(u8)(e+4) != 0 y partícula con *(u8)(p+8) != 0. Mismos globals y slots
(0x79d94/0x79d90/0x79dc0/0x79dbc), mismo quirk de break con p == 0.

### 18.8 drawBackScreenEffect() — ELF 0x679ac / G 0x779ac

Caller: drawBackAllEffect @0x68edc. GRP_Get16bitColor(); st = m_stScreenEffect
(0x1303a8, slot 0x79db0); si *(s32)st >= 0 y *(u8)(st+4) == 0 (capa trasera):
GRP_SetColor(*(st+8)); GRP_SetAlpha(*(st+0xc)); GRP_FillBox(0, 0, SCRWIDTH
(0x1ec190, slot 0x791f8), SCRHEIGHT (0x1ec18c, slot 0x79200), 0, 0) — en esta
rama la capa vale 0 y el compilador pasa esa capa (r5 = 0) en los 4 args
sueltos, con lo que el rect efectivo es (0,0,W,H) tinte a pantalla completa;
GRP_Set16bitColor(color guardado) al salir.

### 18.9 drawFrontScreenEffect() — ELF 0x67a04 / G 0x77a04

Caller: paintGame2 @0x22f2e. Idéntico a §18.8 pero con gate *(u8)(st+4) != 0
(capas frontales; aquí r1 = 0 explícito en vez de reusar la capa). Mismo slot
0x79db0 y SCRWIDTH/SCRHEIGHT vía 0x791f8/0x79200.

### 18.10 releaseAllParticleObjects() — ELF 0x67c28 / G 0x77c28

Resetea el pool de partículas: m_stParticleObject (0x126aa8, slot 0x79db8):
24 records de 0x660 bytes (bound lit 0x990c desde base+0xc;
(0x990c − 0xc) / 0x660 = 24), campo +0 = -1 (libre) y byte +0xc = 0 en cada
record; m_pstParticle[i] = 0 (0x126a48, slot 0x79dbc);
m_nCurrentParticleObjectCount (0x126a44, slot 0x79dc0) = 0;
m_bCallSortParticleEffect (0x126a40, slot 0x79dc4) = 0.

### 18.11 freeAllParticleImages() — ELF 0x67ce0 / G 0x77ce0

Loop sobre las 37 entradas (0x94/4) de m_cParticleEffectImage (0x1269ac,
slot 0x79db4): si [ptr] != 0 → GL_DestroyTexture(ptr) y [ptr] = 0. Al final
g_nFreeMemory (0x10670c, slot 0x79458) = 0.

### 18.12 loadAllParticleImages() — ELF 0x67c7c / G 0x77c7c

Caller: loadBaseImg @0x60314. Stack guard 0x792f4; buffer local de 0x40
bytes; loop i = 0..0x24 (37): si m_cParticleEffectImage[i] (0x1269ac, slot
0x79db4) == 0 → sprintf(buf, "res/img/particle/particle_%d.png" @0x77407, i)
y createImage(&m_cParticleEffectImage[i], buf).

### 18.13 getMapParticleIndex() / setMapParticleIndex(v) — ELF 0x23b2c / 0x23b1c (G 0x33b2c / 0x33b1c)

Par getter/setter trivial de m_nMapParticleIndex (var BSS 0x10e970 vía slot
0x79464; verificado *0x79464 = 0x10e970). Callers: get ← loadMap @0x25b8e;
set ← initFunction @0x2274e y loadMap @0x25ba0/0x25bd6 (con -1 y valores del
mapa). HIPÓTESIS de rol: índice que selecciona el tipo de partícula ambiental
del mapa actual, coherente con los callers en loadMap — verificar al portear.

## 19. fcn.0006776c — dispatcher de dibujo de effect object — u169 (CERRADO trazado 1:1, sin port)

Función sin nombre en el pdc (no figura en el inventario de
ia-read/SUBSISTEMAS.md); es la dependencia de dibujo de §18.6/§18.7.
Cierra el pendiente 13 de §20 junto con drawParticleObject (0x68d74), ya
entendido en docs/contract_paperdoll.md §8.8 (u150); sus refs de cámara
pendientes quedan resueltas aquí: g_nCameraX vía GOT 0x79468 y g_nCameraY
vía GOT 0x7946c (u159 §8.0 / u168 §18.0).

### 19.0 Slots y tablas nuevas

| slot ELF | *slot | papel |
|---|---|---|
| 0x79da4 | 0x7f694 | m_anEffectAnimationData: u32 por (tipo*0x50 + dir*0x14 + frame%total) → action id |
| 0x79da8 | 0x8f6d4 | m_anEffectActionSetData: records de 0x14; index action*0x14 + tipo*0x1E0 |
| 0x79dac | 0xa7734 | m_anEffectImageSetData: records de 0xc; index as[+0]*0xc + tipo*0x120 |

Verificación: la base de accesos es r6 = 0x79eb4 (add r6,pc @0x67784, base
0x67788 + lit 0x1272c) con offsets negativos -0x110/-0x10c/-0x108;
*slot inicial contrastado con el binario (v2o = 0x780c4 + vaddr − 0x790c4).

### 19.1 fcn.0006776c(pEffectObject) — ELF 0x6776c / G 0x7776c

Dibuja un effect object activo (llamado desde §18.6 con capa trasera y
§18.7 con capa frontal, con *(s32)(obj+0x24) >= 0). Layout del object
(consolidado con §18.3/§18.6): +0 tipo (u32, índice de tablas), +4 capa
(u8: 0 back / !=0 front), +5 mini-dirección (s8), +0xc x base (s32),
+0x10 y base (s32), +0x14/+0x18 x/y de pantalla (escritas aquí),
+0x24 frame actual (s32).

1. dir = getMiniDirectionOld((s8)[obj+5]) @0x60d20; si el byte [obj+5]
   es IMPAR (test de bit0: lsls r1,r3,#0x1f; bpl @0x67786-8a, bytes
   crudos 07 d9 verificados; CORRECCIÓN B-M5.5 — antes decía "< 0") se
   re-llama con dir ajustada ((s8)[obj+5] == 7 → 0; si no →
   (u8)([obj+5]+1) sign-extend, wrap s8).
2. total = m_anEffectTotalFrameData[tipo] (0x7f360, slot 0x79d88, u159);
   frame = [obj+0x24]; idivmod(frame, total) → cociente q, resto f.
3. action = m_anEffectAnimationData[tipo*0x50 + dir*0x14 + f] (0x7f694,
   slot 0x79da4; u32; 20 entradas por tipo = 4 dirs × 5 frames).
4. as = &m_anEffectActionSetData[action*0x14 + tipo*0x1E0] (0x8f6d4, slot
   0x79da8), records de 0x14 (5 u32): +0 id de ImageSet, +4 flipType
   (→ GRP_SetFlipType), +8 alpha base, +0xc scale, +0x10 selector
   (0 → flag sp+8 = 1 y flip sp+0x18 = 0; 2 → sp+8 = 0 y flip sp+0x18 = 7;
   otro → 0/0).
5. is = &m_anEffectImageSetData[as[+0]*0xc + tipo*0x120] (0xa7734, slot
   0x79dac), records de 0xc: +0 id de imagen, +4 offset X, +8 offset Y.
6. Posición en pantalla: [obj+0x14] = [obj+0xc] + is[+4] − g_nCameraX
   (0x131008, slot 0x79468); [obj+0x18] = [obj+0x10] + is[+8] − g_nCameraY
   (0x131004, slot 0x7946c).
7. img = m_cEffectImage[is[+0]] (0x1303c4, slot 0x79a3c); si 0 → return
   (0x678e0) sin dibujar.
8. Switch por tipo (0x67850..0x678a0): 0x62 → drawRedRushBeam(img, dir)
   @0x67158; 0x8a → drawYellowFocusBeam(obj) @0x67190; 0xb9 →
   drawLaserEffect(img, frame) @0x673dc; 0xba → drawBossSkillLaser(obj)
   @0x67568; 0xc5 → drawBossCanonBeam(obj) @0x67628; 0xca →
   drawBossMardukBeam(obj) @0x676bc.
9. Default (0x678a2): GRP_SetAlpha(((as[+8]*255)/10) ^ 0xff) — alpha
   invertido escalado del campo +8 de ActionSet; scale = as[+0xc], y si
   scale > 0xa → scale = 0xa − scale (QUIRK: escala negativa para valores
   > 0xa, flip por escala); GRP_SetScale(scale); GRP_SetFlipType(as[+4]);
   GRP_DrawImageEX(img, [obj+0x14], [obj+0x18], 0, flip = sp+0x18 (0/7),
   flag = sp+8 (1/0)) @0x69736.

Los 6 draws especiales (lasers/beams de boss y rush) ya están entendidos
1:1 en §1.5-§1.11 (u152): drawRedRushBeam (§1.5), drawYellowFocusBeam
(§1.6), drawLaserEffect (§1.8), drawBossSkillLaser (§1.9),
drawBossCanonBeam (§1.10), drawBossMardukBeam (§1.11).

## 21. updateEnemyParty (0x54710) — dispatcher de update de unidad enemiga — u185 (CERRADO trazado 1:1, sin port)

`void updateEnemyParty(UnitRecord* unit)` (capstone 0x54710..0x547fa completo; caller: updateGamePlaying +0x4b4). TODAS las funciones llamadas ya PORTADAS.

**Gate de pausa** (0x54712..0x54730): `pauseUpdate (0x110a0d) = (u8)*[0x793a0]` (base = 0x5471a + lit 0x24c86 @0x547fc); si != 0 → solo continúa si `(s8)skillUnitNumber (0x110a0c) == (s8)unit[+0x00]` (ambos ldrsb, cmp con signo @0x5472e; base 2ª = 0x54728 + lit 0x25350 @0x54800 = 0x79a78) — durante la pausa de skill SOLO se actualiza la unidad que ejecuta el skill; si no → return. Si pauseUpdate == 0 → continúa siempre.

**Cuerpo** (0x54732): `updateUnitActionCount (0x58ecc)(unit)`; switch sobre `(u8)unit[+0x12]` (estado/acción):
- **== 6** → `updateBossUnit (0x5cd68)(unit)`; return (0x54754).
- **< 6** → `updateSkillBuff (0x57dd8)(unit)` + `updateEnemyUnitCommon (0x54260)(unit)`; return (0x547ee).
- **∈ {9,10}** (estados de muerte; `subs #9; cmp #1; bhi` @0x54746-4a → otro valor ≥6 cae al caso <6):
  - `st = (s8)unit[+0x96]`:
    - **st == 5** (0x54768): `c = (s16)unit[+0xac]`: c > 3 → `setUnitStatus (0x58df0)(unit, 0)`; c == 3 → si `(s8)unit[+0xc9] == 4` → `unit[+0xc9] = 0`; c < 3 → nada. (0x5477c ldrsb con signo.)
    - **st == 4** (0x54788): `c = (s16)unit[+0xac]`: c == 1 → `setDamagePrint (0x466c0)(9, (s16)unit[+0x92], (s16)unit[+0x94], 8)` (0x547a4: r0=9, r1=x, r2=y, r3=8 — SIN unit, PDC garbled corregido). Después (0x547a8): c > 5 → si `(s8)unit[+0x12] == 0xa`: `d = closeUnitBetween (0x47b52)(unit, unitIndex[0])` (unitIndex (0x11181c) = \*[0x79318], base = 0x547c6 + lit 0x24b52 @0x54804; r1 = \*unitIndex = primer word = grupo 0; `unit[+0x14]` = u32 ldr @0x547c0) y si `unit[+0x14] >= d` → `normalHitUnit (0x51634)(unit, unitIndex[0])`. Al salir SIEMPRE → `deleteUnit (0x4911c)(1, (s8)unit[+0x00])` (0x547d8..0x547de: r0 = 1, r1 = (s8)unit[0]).
    - **st otro** (≠4, ≠5) → `setUnitStatus (0x58df0)(unit, 0)` (0x547e4).

**QUIRK**: unit[+0x14] se compara como word contra el retorno de closeUnitBetween (distancia) — es un contador/requisito de aproximación, no posición. deleteUnit(1, type): el 1 en r0 (¿flag de grupo/bool?) — ver row de deleteUnit al portear.

- Anchors: 3 slots: 0x793a0 (pauseUpdate ptr), 0x79a78 (skillUnitNumber ptr), 0x79318 (unitIndex). Literal pool 0x547fc..0x54806.

## 22. updateOurUnit (0x5bacc) — update del seguidor/invocación (unidades nuestras ≠ héroe) — u186 (CERRADO trazado 1:1, sin port)

`void updateOurUnit(UnitRecord* unit)` (capstone 0x5bacc..0x5bcf6 completo; caller ÚNICO: updateGamePlaying 0x55b84). OJO capstone lineal desincronizado en la case table (los 6 bytes de la tabla @0x5bb40 decodifican como instrucciones "movs r4,#3 / subs r2,#0x85 / add r1,sp,#0x2fc" — ARTEFACTO, el PDC heredó el fantasma "arg_2fch"; bytes reales verificados con elfread). TODAS las funciones llamadas ya PORTADAS/ENTENDIDAS.

**Caller (0x55b72..0x55b90, updateGamePlaying):** `for k = 1; k < (s8)unitIndexCount (0x111818)[0]; k++: updateOurUnit(unitIndex[k])` — unitIndex (0x11181c, \*[GOT 0x79318]) es array de PUNTEROS a unidad (héroe en [0], EXCLUIDO del loop); count byte = \*[0x794c4] = 0x111818[0] (nuestros). El port rayapp.c tiene una desviación consciente (seguidor multi vs 1) — con este trazado el comportamiento ORIGINAL queda documentado.

**Prólogo (0x5bace..0x5bb36):** r5 = \*unitIndex = unitIndex[0] = HÉROE (record); `updateUnitActionCount (0x58ecc)(unit)`; `if ((s16)--unit[+0x1da] <= 0)` (halfword, 0xed<<1): `setDamagePrint (0x466c0)(8, (s16)unit[+0x92], (u16)unit[+0x94] + 0x28, 8)` (r0=8, r1=x, r2=y+40, r3=8) + `deleteUnit (0x4911c)(0, (s8)unit[+0x00])` (r0 = 0) → RETURN. Si timer > 0: `getBladeDataValue (0x5809c)((s8)selectBlade[0], 2)` (selectBlade 0x7d808, \*[GOT 0x7958c]); `setSummonBuff (0x586b8)()`; `unit[+0x83] = hero[+0x83]` (byte). `st = (s8)unit[+0x96]`; si > 5 → RETURN; switch st 0..5, **case table @0x5bb40 = bytes crudos `03 24 85 3a bf a9`** (lr = 0x5bb40, dest = lr + byte*2):
- **st0 → 0x5bb46**: `unit[+0xc9] = 0`; `t = searchAndSetEnemyTarget (0x47b80)(unit, 1, 0x11cc4)` (arg3 = PUNTERO directo 0x11cc4, lit @0x5bd00): t != 0 → `setUnitStatus (0x58df0)(unit, 3)`; t == 0 → `d = closeUnitBetweenP (0x47ae8)(unit, hero, 0xb64)` (0xb64 = 2916 = 54², dist² umbral, lit @0x5bd04): d != 0 → RETURN; d == 0 → `setNewTarget (0x5a870)(unit, 1, (s8)hero[+0x00], hero, 8)` (5º arg = 8 en stack @0x5bb7a) → `setUnitStatus(unit, 1)`.
- **st1 → 0x5bb88**: `r6 = (s16)unit[+0xa0]`; r6 != 1 → `setUnitStatus(unit, 0)`. r6 == 1: `closeUnitBetweenP(unit, hero, 0xb64)` != 0 → `setUnitStatus(unit, 0)`; == 0 → `moveFieldUnitToTarget (0x5a2b4)(unit, 1)` → `setUnitStatus(unit, 1)`.
- **st2 → 0x5bc4a (auto-ataque)**: `off = (getMiniDirectionOld (0x60d20)((s8)unit[+0x97]) + 8) * 0x42 + 0x388`; `base = *(u32*)(0x10f8cc + (s16)unit[+0x04]*4)` (\*[GOT 0x79930] = 0x10f8cc, tabla indexed por unit[+4]); `len = getArrayDataLength (0x45d30)(base + off)`; len <= 0 → RETURN; `(q, rem) = __aeabi_idivmod (0x6ea94)((s16)unit[+0xac], len)`; `rem == len−1` (último frame) → `ACTION_ATTACK_commonAct (0x54070)(unit)`.
- **st3 → 0x5bbb4 (seguir target)**: `ti = (s16)unit[+0xa2]`; ti == −1 → `setUnitStatus(unit, 0)` + `unit[+0xa0] = 0` + `unit[+0xa2] = −1` → RETURN. `target = directPoint (0x1119fc, \*[GOT 0x7935c]) + ti*0x1e0` (muls r5*15, lsls 5 → *480 ✓ stride 0x1e0); `(s8)target[+0x96] == 4` (muerto) → mismo reset → RETURN. `d = closeUnitBetweenP(unit, target, unit[+0x14])` (unit[+0x14] word): d != 0 → `setUnitDirection (0x58de8)(unit, getTargetDirectionU (0x60d3c)(unit, target))`; si `(s16)unit[+0xae] <= 0` → `setUnitStatus(unit, 2)`; d == 0 → `c = (s16)unit[+0xac]`: c > 0x3b → `setUnitStatus(unit, 0)`; c ≤ 0x3b → `moveFieldUnitToTarget(unit, 1)`.
- **st4 → 0x5bcbe (expiración de invocación)**: `r5 = (s16)unit[+0xa6]`; != 0 → RETURN; `(s16)unit[+0xac] > 5` → `setDamagePrint(8, (s16)unit[+0x92], (u16)unit[+0x94]+0x28, 8)` + `deleteUnit(r5=0, (s8)unit[+0x00])` (r0 = r5 = 0, 0x5bcf0).
- **st5 → 0x5bc92**: `(s16)unit[+0xac] <= 1` → RETURN; `unit[+0xc9] = unit[+0xca]`; `unit[+0xcc] = unit[+0xd0]` (word u32); `setUnitStatus(unit, 0)`.

**Campos del record usados:** +0x00 type (deleteUnit), +0x04 (s16 índice de tabla de anim 0x10f8cc), +0x14 word (umbral dist² de st3), +0x92/+0x94 pos px, +0x83 byte copiado del héroe, +0x96 estado (0..5), +0x97 dir, +0x1da halfword timer de vida (expira → damage print + delete), +0xa0 half (flag activo == 1), +0xa2 half (índice de target en directPoint), +0xac half (contador/frames), +0xae half, +0xc9/+0xca bytes, +0xcc/+0xd0 words.

- Anchors: slots: 0x79318 (unitIndex), 0x7958c (selectBlade), 0x7935c (directPoint), 0x79930 (tabla anim 0x10f8cc), 0x794c4 (unitIndexCount, en el caller); lits @0x5bcf8 (0x1d842→0x79318), @0x5bcfc (0x1da70→0x7958c), @0x5bd00 (0x11cc4 literal), @0x5bd04 (0xb64 literal), @0x5bd08 (0x1d77e→0x7935c), @0x5bd0c (0x1dcd2→0x79930); tabla de casos @0x5bb40 (6 bytes); literal pool 0x5bcf8..0x5bd0e.

## 23. warKeyFire (0x4796c) — petición de disparo del héroe — u199 (CERRADO trazado 1:1, sin port)

`void warKeyFire(void)` — sin args (capstone 0x4796c..0x479c0 completo, ~0x54 B;
Ghidra 0x5796c; exportada en .dynsym #? — globals.md la lista en la tabla de
exportaciones). NO es la ejecución del ataque: solo deja la PETICIÓN escrita
en dos flags que el loop de juego/updateCombo consumen. Función mínima:
7 pools + 6 globals + 2 stores; todo lo demás son guards.

**Trazado insn a insn** (base GOT r3 = 0x32540 + pc@0x47974 = **0x79eb4**,
la MISMA base que updateAllParticleObject; offsets negativos de pool
verificados por relocations R_ARM_RELATIVE):

1. **Guard líder vivo** (0x4796c..0x47980): `r2 = *(GOT 0x79318) =
   unitIndex (0x11181c)`; `lider = *(u32*)unitIndex` (una deref — el héroe
   es unitIndex[0]); `st = (s8)lider[+0x96]`; `if (st == 4) return`
   (estado 4 = muerto/expirando, mismo guard que updateGrenade §14.1 y
   updateEnemyParty §21 usan para saltar unidades muertas).
2. **Guard arma válida** (0x47982..0x4798c): `r2 = (s8)*currentWeaponType`;
   slot **0x799a4 → 0x7d040** (currentWeaponType u8, ya resuelto en §14/u164
   via otro slot 0x79ec4 — DOS slots apuntan al mismo global);
   `if (currentWeaponType < 0) return` (arma no inicializada).
3. **Guard combo libre** (0x4798e..0x47998): `r1 = *(GOT 0x799a8) = 0x7d028`;
   `comboDataIdx = (s16)*0x7d028 (ldrsh)`; `if (comboDataIdx >= 0) return`
   (combo en curso → no encolar otro golpe). CORRECCIÓN de la nota M2b en
   globals.md ("0x899a8 = weapon_combo_short, -1 = sin arma"): el -1 significa
   **SIN COMBO EN CURSO**, no "sin arma" — resetCombo 0x4b976 escribe
   -1 (rsbs r0,0 → halfword @0x4b9cc-4b9d0) y setCombo 0x4b84c escribe el
   índice de combo >= 0 (verificado en PDC 112836..112844 y 112927..112932).
   PDC nombra el global `comboDataIdx`.
4. **Guard granada** (0x4799a..0x479ae): `if (currentWeaponType == 2)`
   (arma lanzadora): `if (*(u8*)grenadeSlot[0].activo == 1) return`
   (slot 0x799ac → **0x10feec grenadeSlot**, 2 records de 0x24, campo +0
   u8 activo según §14.1); `if (*(u8*)(0x10feec+0x24) == 1) return`
   (segunda granada activa → return). Con currentWeaponType != 2 salta
   directo al disparo.
5. **DISPARO** (0x479b0..0x479be): `*(u8*)0x110f02 = 1` (slot 0x79364;
   **firePressed**, nombre PDC 22286 — el "queue byte" que rayapp.c emula
   como g_attack_chain; updateCombo @0x5be14 lo consume al terminar el swing
   para el encadenado); `*(u8*)0x110004 = 0` (slot 0x79440;
   **shotReleased**, nombre PDC 2853 — el disparo nuevo NO es "released",
   el swing lo marcará). `bx lr`.

**Pools** (0x479c4..0x479dc): 0x479c4 = 0x32540 (const base GOT);
0x479c8 = 0xfffff464 → slot 0x79318 (unitIndex 0x11181c);
0x479cc = 0xfffffaf0 → slot 0x799a4 (0x7d040 currentWeaponType);
0x479d0 = 0xfffffaf4 → slot 0x799a8 (0x7d028 comboDataIdx);
0x479d4 = 0xfffffaf8 → slot 0x799ac (0x10feec grenadeSlot);
0x479d8 = 0xfffff4b0 → slot 0x79364 (0x110f02 firePressed);
0x479dc = 0xfffff58c → slot 0x79440 (0x110004 shotReleased).

**Callers** (barrido BL sobre los 2 PT_LOAD ejecutables, patrón
f000-f800 verificado): UNO solo — **fieldKeyPressed 0x4f5b8** (ella misma
FALTANTE, exportada) en 0x4f668: caso de tecla `r5 == -5` (0x4f6f4:
`adds r3,r5,#5; beq 0x4f652`) o `r5 == 0x35` (0x4f712:
`cmp r5,#0x35; beq 0x4f652`): lee `*(u8*)0x11018c` (skill-usable-en-mapa
byte, u36 A3 en globals.md; slot 0x79afc con r4 = GOT base 0x79eb0 del
caller); si == 0 → exit SIN disparar; si != 0 → lo pone a 0
(0x4f65c..0x4f65e), `bl checkAndDo (0x4ea18)` (PORTADA en rayapp.c);
solo si devuelve 0 → `bl warKeyFire` → exit (0x4f66c b 0x4f730). La
segunda llamada visible cerca (0x4f760) es a fieldKeyPressed, no a
warKeyFire. Quirk del caller: el disparo depende del flag 0x11018c, que
otra lógica pone a 1 (seteo no trazado aquí — ver PENDIENTES).

**Semántica neta** (para el port): "pulso de ataque" = encolar
firePressed=1 si (líder no en estado 4) && (arma inicializada) && (sin
combo en curso) && (si arma 2: ninguna granada activa); y resetear
shotReleased=0. Sin sonido, sin estado propio.

**Nota rayapp.c**: el emulado parcial (g_attack_chain / g_attack_pending,
líneas ~231 y ~2949) coincide en intención (un golpe por pulsación, cola
de encadenado) pero añade un guard de status 2 que el binario NO tiene
(warKeyFire no consulta unit[+0x96] == 2, solo != 4) — al portear M2b,
ajustar al trazado.

- Anchors: slots 0x79318/0x799a4/0x799a8/0x799ac/0x79364/0x79440; globals
  0x11181c (unitIndex), 0x7d040 (currentWeaponType), 0x7d028
  (comboDataIdx), 0x10feec (grenadeSlot), 0x110f02 (firePressed),
  0x110004 (shotReleased), 0x11018c (skill-usable, caller); pool
  0x479c4..0x479dc. Pseudocódigo PDC 107440..107490 (warKeyFire),
  112915..112932 (resetCombo), 112836..112844 (setCombo).

## 24. shootGrenade 0x4ba0c..0x4bb2c — corroboración de trazado — u227 (PORTADA; corrección de atribución)

CORRECCIÓN u227: la unidad u227 trazó por error la dirección GHIDRA
0x4ba68 como ELF. La función ELF 0x4ba0c..0x4bb2c documentada ahí es
shootGrenade (PORTADA combat.h), NO drawInGameBagButton. El trazado y el
análisis son válidos y REFUERZAN el port existente: firma
fn(unidad, (s8)*(0x7d024) [IGNORADO], ptr_proyectil), retorno SIEMPRE 1,
estado one-shot en *(GOT 0x799ac) = 0x10feec (gate +0, dir +3 desde
[raiz+0x97], pos inicial (u16)([raiz+0x92/0x94] − 0x14), paso 0x90*dx/dy
de la tabla 0x7d8c0 + getfluctuantNumber(0x12), records B 0x24 en +0x0/
+0x24, array A en +0xe, [0x18]=arg2), path A 0x4ba6e-8c código muerto,
caller hitWeaponAttack 0x5340c bl @0x535de → setShake(4,4) = el par
env->shoot_grenade + set_shake(4,4) del port. Ver docs/globals.md 0x10feec.
drawInGameBagButton real: ver contract_hud §4 (u228).

## 20. PENDIENTES

1. fmt de loadEffectImage @0x773EA: RESUELTO en u168 (§18.1) — rodata
   verificada: 0x773ea = "res/img/effect/effect_%d.png" (dirección exacta
   y par) y 0x77407 = "res/img/particle/particle_%d.png".
2. Roles exactos de arg5/arg6/arg7 de drawLaser (puntos de anclaje vs
   colores) — A/B visual contra el APK según contract_jni.md.
3. xrefs de callers de las 5 funciones draw* (grep en pdc al portear).
4. u158: xref exacto de callers de setSkillBuff (0x57b18) y
   setSkillAffectedBuff (0x57838) — grep en pdc al portear.
5. u158/u159: HIPÓTESIS §7.5 (rec[0] de SKILL_DATA como tipo de
   activación) y HIPÓTESIS §8.7 (pool compartido skill/summon en la
   región +0x160) — verificar contra el port con getUnitUseBuffIndex.
   RESUELTO en u159: offsets de buff structs (+0xdc, +0x160, +0x1a8
   con layout activo/timer/total) confirmados por initBuffStruct.
6. u160: HIPÓTESIS §10.2/§10.5 (unit+0x1c/+0x20 = HP actual/máxima en
   el gate del 40%) y §10.6 (arg 0x12*índice = sub-frame del
   spritesheet) — A/B visual contra el APK.
7. u161: layout de SKILL_HIT_DATA (§7.4 +6/+8/+a/+c/+e vs §11.1
   +0/+2/+4/+6/+8) y si el total de setSummonAffectedBuff es arg2 o
   getBladeSkill(4) — re-verificar con capstone al portear.
8. u162: doble pasada de clearUnitPosition (§12.2) y arg1 sin uso de
   destroyMonster (§12.5) — re-verificar con capstone al portear.
9. u163: condición de fin de updateShake (§13.1), orden de args de
    drawUnit en drawAlphaUnit (§13.3) y slots de §13.4 — verificar con
    capstone al portear.
10. u164: ramas finas de combinación de estilos en getCurrentWeaponType
    (§14.2 paso 2) y significado de 0x1081 en hitTargetByLauncher —
    re-verificar con capstone / A/B al portear.
11. u165: jumptable de initEventBoss (¿áreas distintas por boss?,
    §15.1) y lógica fina de retorno de checkPositionMoveBoss (§15.2) —
    RESUELTO en u295 (§15.2) y u296 (§15.1: tablas por boss, no hay
    "mismas coords"; ver §15.3 createEventBoss). RE-RESUELTO en u542:
    el retorno fino de §15.2 es (dir != 0) (sbcs con el carry del subs
    dir-1 previo), no (u32)tipo > 2 como portó u295a.
12. u166: conflicto de nombre en *slot 0x11c444 (bossSkillNum §10.1 vs
    myGEM §16.0) y *slot exactos de currentMainInvenSize/mainItemInven
    — resolver con relocations al portear.
13. u168/u169: RESUELTO — `fcn.0006776c` (0x6776c) trazado en §19
    (dispatcher de dibujo de effect object) y `drawParticleObject`
    (0x68d74) ya entendido en contract_paperdoll.md §8.8 (u150), con sus
    refs de cámara resueltas (GOT 0x79468/0x7946c). Los 6 draws especiales
    de §19.1 paso 8 ya estaban entendidos en §1.5-§1.11 (u152).
14. u168: significado de la capa (u8 +4 en effect object, u8 +8 en partícula)
    y rol de m_nMapParticleIndex (§18.13) — A/B visual contra el APK.
15. u199: quién pone a 1 el byte 0x11018c (skill-usable-en-mapa) que
    habilita la rama de disparo de fieldKeyPressed 0x4f652 — grep en pdc
    / capstone al portear (el guard de warKeyFire está completo, el del
    caller no).
16. u199: CORREGIR en globals.md la nota de 0x899a8 ("weapon_combo_short,
    -1 = sin arma"): -1 = SIN COMBO EN CURSO (resetCombo 0x4b976; ver §23.3).

## 25. updateDrawWar() — ELF 0x4eec4 / G 0x5eec4 (428 B) — u269 trazado / PORTADA u289 (war.c/war.h, golden war_test 60 seeds)

- Tick de animaciones de UI de guerra: timers de popup flotante (3 slots),
  timers de drop/shake, y contador de evento de war. Sin args.
- GOT base r5 = 0x89eb4 Ghidra (pool @0x4f03c, `add r5,pc` @0x4eecc —
  slots ELF-land: base ELF 0x79eb4 + word con signo). Slots:
  timersPtr 0x79388→0x110ad0 (array de structs {s32 +0, +4, +8} ×3,
  stride 4 en puntero), msgBase 0x799c4→0x110a3a (s32 puntero? ver
  nota), 0x79384→0x110adc, 0x7938c→0x110a39, 0x79390→0x110a38,
  0x79a88→0x10fee2, unitIndex 0x79318→0x11181c, 0x79420→0x116508,
  0x7931c→0x10fee0, 0x79a34→0x110afe, 0x7954c→0x110af2,
  0x79548→0x110af0.
- Flujo insn-a-insn:
  1. @0x4eecd-d4: r4 = *(u32*)0x110adc (contador global); sp0x10 = r3 =
     mismo puntero; r7 = 0 (índice de loop 0..2).
  2. Loop ×3 @0x4eed8-90 (por cada struct de timer en array base
     *(u32*)0x110ad0 con stride 4 sobre el PUNTERO — sp0x10 += 4 por
     iteración, i.e. itera sobre un array de punteros/sp0x10 apuntando a
     un array de structs):
     - t = (s32)*cur; si t <= 0x1d → *cur = t+1; siguiente.
     - si t != 0x1e → siguiente (solo actúa en t == 0x1e).
     - p = *(u32*)0x110a3a (base de mensajes) → sp0xc.
     - r7 == 0: q = p + 0x32; si *(u8*)q == 0 → *(u8*)p = 0 (sp0xc[0]=0),
       contador (r4)++ ; si no: strcpy(p, q) (blx 0x1ad28); p2 = p+0x64
       → sp0xc; r5b = *(u32*)0x110adc-struct: r5b[0] = r5b[4] (shift de
       campos); r4[0] = r4[4]; si *(u8*)p2 == 0 → *(u8*)(p+0x32) = 0...
       insn: strb r7,[r0] con r0 = sp0x14 = p+0x32 → *(p+0x32) = 0; →
       0x4ef5a (r3 = r4[4]; r3++; r4[4] = r3).
       Si *(u8*)p2 != 0: strcpy(p2, sp0xc=p+0x64)?? insn: ldr r0,[sp,
       #0x14] (=p+0x32... no: sp0x14 = p+0x32 del paso anterior? re-leído
       @0x4ef0c: r1 = sp0x14; blx strcpy(r0=sp0x14=p+0x32?? — secuencia:
       0x4ef0a ldr r0,[sp,#0xc] (=p); 0x4ef0c ldr r1,[sp,#0x14] (=p+0x32);
       blx strcpy → strcpy(p, p+0x32)); p+0x64 → sp0xc; r5b[0] = r5b[4];
       r4[0] = r4[4]; si *(u8*)(p+0x64) == 0 → *(u8*)(p+0x32) = 0 → 0x4ef5a;
       si no: strcpy(p+0x64, p+0xc8)?? RESUELTO u289 insn @0x4ef30:
       r1 = sp0xc (=p+0x64), r0 quedó = p+0x32 (seteado @0x4ef16 ldr
       r0,[sp,#0x14]) — strcpy(p+0x32, p+0x64); p+0xc8 NO se toca; luego r5b[4] = r5b[8]; *(u8*)(p+0x64) = 0
       (strb r7,[r1], r1 = p+0x64); r4[4] = r4[8]. → 0x4ef82
       (r4[8]++).
     - r7 == 1 @0x4ef48: p = sp0xc; r5b = *(u32*)0x110adc-struct;
       p2 = p+0x64; r0 = p+0x32; si *(u8*)p2 == 0 → *(u8*)(p+0x32) = 0;
       r3 = r4[4]; r3++; r4[4] = r3 → siguiente. Si no: strcpy(p+0x32,
       p+0x64) (r1 = p+0x64, r0 = p+0x32 — RESUELTO u289); r5b[4] =
       r5b[8]; r4[4] = r4[8];
       *(u8*)p2 = 0 (movs r2,#0; strb r2,[r5], r5 = p+0x64) → 0x4ef82
       (r4[8]++).
     - r7 == 2 (else) @0x4ef78: *(u8*)(sp0xc + 0x64) = 0; r4[8]++? insn:
       ldr r3,[r4,#8]; → 0x4ef82 r3++; r4[8] = r3.
     - Cola: sp0x10 += 4 (siguiente struct del array); r7++; loop mientras
       r7 < 3.
  3. @0x4ef92-b4: r2 = *(u32*)0x110a39 (u8*); si *(u8*)r2 <= 0x7f →
     r1 = *(u32*)0x110a38; c = (u8)*r1; c--; *r1 = c; si (s8)c <= 0 →
     *(u8*)r2 = 0xff.
  4. @0x4efb6: handleRemoveDropItem() (bl 0x4ee18); updateShake()
     (bl 0x48fa8).
  5. @0x4efbe-f4: insn: ldr r1,[r5,r3] slot 0x79a88 → var 0x10fee2;
     u16 v = *r1; si (s16)v > 0 → *r1 = v-1 (u16); luego r2 =
     *(u32*)0x79318 = *(u32*)0x11181c (una sola desreferencia —
     CORRECCIÓN u289); rec = r2 + 0x90; si (s16)rec[0] == 2 Y
     (v-1) == 5 → putEvent(*(u32*)0x116508, 2, 0xd, 0, 0)
     (bl 0x245dc @0x4eff2; CORRECCIÓN u289: r1 = 2 — es el valor del
     record que pasó el cmp y no se toca hasta la llamada; sp0=0,
     r2=0xd, r3=0).
  6. @0x4eff6: r3 = *(u32*)0x10fee0; si (s8)*(u8*)r3 > 0 → (*(u8*)r3)--.
  7. @0x4f006: r2 = *(u32*)0x110afe; u16 v2 = *r2; si (s16)v2 > 0 →
     *r2 = v2-1 (u16).
  8. @0x4f018: r2 = *(u32*)0x110af2; si (s8)*(u8*)r2 > 0 → (*(u8*)r2)--;
     si llega a 0 (bne falla) → *(u16*)(*(u32*)0x110af0) = 0xffff
     (strh r2,[r3], r2 = -1, r3 = *(u32*)0x110af0).
  9. Return @0x4f038.
- NOTAS (actualizado u289): (a) la secuencia strcpy del paso 2
  implementa una cola de 3 líneas de texto de anuncio de guerra (p,
  p+0x32, p+0x64; cada línea 0x32 bytes; p+0xc8 NO se accede en esta
  función) con rotación de campos {+0,+4,+8} del struct 0x110adc y
  timers por línea en r4 = array 0x110ad0 (+0/+4/+8); (b) el array de
  timers ES 0x110ad0 (3 s32): sp0x10 arranca en el mismo puntero r4 y
  avanza de 4 en 4 (sp0x10 += 4) — no hay structs anidados; (c) los
  clears de línea (p[0], p[0x32], p[0x64] = 0) son strb de 1 byte: el
  strcpy NUNCA limpia el resto de la línea destino; (d) QUIRK: el slot
  recién vaciado SIEMPRE incrementa su timer (timer2++ también en la
  rama que acaba de copiar timer1 = timer2).
