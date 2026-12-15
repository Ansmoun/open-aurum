# Contract HUD/UI COMÚN — trazados 1:1 (lane ALFA)

Contrato del subsistema HUD/UI COMUN (58 funciones). Los primitivos GL/GRP
que usa (GRP_DrawImage 0x6964a, GRP_DrawSubImage 0x69618, GRP_SetColor
0x69228, drawGameUIBox 0x61670, drawCancelButton 0x60bdc…) ya están
PORTADOS en port/src (grp.h, hud.c). Este archivo documenta los cuerpos
FALTANTES/ENTENDIDOS 1:1 con capstone (ELF = Ghidra − 0x10000).

NOTA TÉCNICA general: para `add rX, pc` (T2, registro) el PC leído es
instrucción + 4 SIN alinear a 4 (solo bit0 a 0) — verificar con slots
conocidos: 4 usos en §1 resuelven todos *(0x792bc) = baseImg 0x11c7b4;
error de alineación daría 0x792ba/0x792b6 (slots falsos).

## 1. Flechas y cursor del HUD — u202 (CERRADO trazado 1:1, sin port)

Cinco wrappers diminutos sobre GRP_DrawSubImage 0x69618 / GRP_DrawImage
0x6964a que recortan frames del atlas `baseImg = *(0x792bc) → 0x11c7b4`
(OBJECT ~200 B "skin de las cajas"; mismo que drawSelectHero usa en
contract_unidades §12). Todas pasan `r2` (3er arg) como penúltimo arg y
terminan con constante 1.

### 1.1 drawLeftArrow(x /*r0*/, y /*r1*/, arg2 /*r2*/, mode /*r3*/) — ELF 0x60aa8 / G 0x70aa8

0x60aa8..0x60ae6. `img = baseImg` (r4 = 0x1880a + pc@0x60ab2 = 0x792bc;
ldr [r4]).
- mode != 0 (0x60ab6): DrawSubImage(x, y, w=0xf, h=0xd, *(baseImg+0x14),
  0, 0, arg2, 1).
- mode == 0 (0x60acc): DrawSubImage(x, y, w=0x10, h=0xe, *(baseImg+0x58),
  0, 0, arg2, 1).

### 1.2 drawRightArrow(x, y, arg2, mode) — ELF 0x60aec / G 0x70aec

0x60aec..0x60b2e. Mismo atlas:
- mode != 0: DrawSubImage(x, y, w=0xe, h=0xd, *(baseImg+0x14), sx=0xf,
  0, arg2, 1).
- mode == 0: DrawSubImage(x, y, w=0x10, h=0xe, *(baseImg+0x58), sx=0x10,
  0, arg2, 1).

QUIRK de espejo: la flecha derecha recorta el frame vecino (sx 0xf/0x10)
en lugar de otra fila del atlas — el frame izquierdo (sx=0) y el derecho
(sx=0xf) comparten la misma fila de 0x10 px... el frame derecho con
w=0xe parte de 0xf (se solapa 1 px con el izquierdo, ASM literal).

### 1.3 drawUpArrow(x, y, arg2) — ELF 0x60b34 / G 0x70b34

0x60b34..0x60b58. SIN mode (r3 se ignora): DrawSubImage(x, y, w=0xd,
h=0xb, *(baseImg+0x5c), 0, 0, arg2, 1).

### 1.4 drawDownArrow(x, y, arg2) — ELF 0x60b5c / G 0x70b5c

0x60b5c..0x60b84. SIN mode: DrawSubImage(x, y, w=0xd, h=0xb,
*(baseImg+0x5c), sx=0xd, 0, arg2, 1) — segunda columna del atlas
(arriba sx=0, abajo sx=0xd).

### 1.5 drawUDCursor(x /*r0*/, y /*r1*/, w /*r2*/, idx /*r3*/, arg5 /*stack 0x18*/, arg6 /*stack 0x1c*/) — ELF 0x60c10 / G 0x70c10

0x60c10..0x60c3a. 6 pushes → args 5/6 en stack.
- `img = *(baseImg + 0x18)` (baseImg = *(0x792bc), ldr [r1,#0x18]).
- `DrawImage(img, x + w - 0x14, y + (idx >> 1) + (idx + arg5) * arg6, 0, 0)`
  (GRP_DrawImage 0x6964a; r3=0, sp[0]=0).
- Fórmula Y ASM literal: `y + (idx >> 1) + (idx + arg5) * arg6` — el
  `idx>>1` suma solo la mitad del índice; intención no inferida (ver
  PENDIENTES). El X es el borde derecho menos 0x14 (ancho del cursor).

### 1.6 checkReturnKey() — ELF 0x60b88 / G 0x70b88 (INPUT, fila propia)

0x60b88..0x60bce. Devuelve (u32 en r0):
1. `state = *(u32*)0x10ee18` (via r4 = *(0x792b4) = 0x10ee18, ldr word):
   `if (state == 3) return 1`.
2. `if (getPopupType (0x277c8)() == 0x14) return 1` (r5 arrancó en 1
   @0x60b8c y no se toca en esta rama).
3. `r5 = 0`; `if (state != 2) return 0`.
4. `flag = (s8)*(0x110f01)` (via r3 = *(0x79374) = 0x110f01 — byte
   vecino de firePressed 0x110f02): `if (flag != 1) return 0`.
5. `st = (s8)lider[+0x96]` (lider = \*(\*(0x79318)) = \*unitIndex):
   `return (st == 0xb) ? 1 : 0` (idioms subs/rsbs/adcs @0x60bc4-c8 = 1
   solo con igualdad exacta).

Callers (barrido BL): 0x2310e y 0x2320e (cluster optionData/menu de
sistema). Semántica: "¿se pidió volver/confirmar?" — 3 estados del word
0x10ee18 (2/3) + popup 0x14 + estado del líder 0xb.

## 2. Callers de §1 (barrido BL sobre PT_LOAD)

- drawLeftArrow 0x60aa8: 0x1e358, 0x1f8c6, 0x2064e, 0x3f1c0 (cuatro
  draws de menús/popup FALTANTES, cluster in-game-menu).
- drawRightArrow 0x60aec: 0x1e36c, 0x1f8de, 0x20666, 0x3f1d8 (los mismos
  4 sitios, +0x14 después de cada llamada a la izquierda — parejas
  izq/der).
- drawUpArrow 0x60b34: 0x1d5dc, 0x1e820, 0x1e82c.
- drawDownArrow 0x60b5c: 0x1d5f4, 0x1eac8, 0x1ead4.
- drawUDCursor 0x60c10: 0x1d80c, 0x1da72, 0x1edb4, 0x1f39a, 0x1f82e,
  0x27e8e (este último dentro del cluster setPressNumberButton 0x27d00).
- checkReturnKey 0x60b88: 0x2310e, 0x2320e.

## 4. drawInGameBagButton (0x3ba68..0x3bc16, 216 hw) — botón de aviso de inventario — u228 (CERRADO trazado 1:1, sin port)

CORRECCIÓN u227: la unidad u227 trazó la dirección GHIDRA 0x4ba68 como ELF
(duplicó shootGrenade, ver contract_combate §24). Esta §4 es la función
verdadera (INDEX ELF 0x3ba68). Caller ÚNICO (blsweep): gameMenuPaint
0x420b8 bl @0x4226c. GOT: r4 = 0x79eb4. Slots: 0x79210→0x1ec188 (CX),
0x792f8→0x123b48 (count cat 0), 0x792e4→0x123b49 (count cat 0 pág 2?),
0x79250→0x1ea100 (contador de parpadeo), 0x792dc→0x11c5ec (itemIconImg),
0x792e0→0xeeaf0 (ITEM_DATA), 0x795d4→0x10edd8 (gate popup), 0x79400→
0x110ae8 (umbral), 0x79238→0x10ede0. Textos: "KEY_STR_2032" @0x76522,
"KEY_STR_2033" @0x7652f, "KEY_STR_2034" @0x7653c.

1. Gates de VISIBILIDAD (si fallan → return sin dibujar):
   `(s8)*0x123b48 > 0x6f` → return @0x3ba84-8; `(s8)*0x123b48 − (s8)
   *0x123b49 > 0xa` → return @0x3ba94-8. (El botón solo se dibuja con
   count ≤ 111 y count−count2 ≤ 10.)
2. Caja de alerta: `GRP_SetAlpha 0x69230(0x96)` @0x3ba9e +
   `GRP_SetColor 0x69228(0x172a39)` @0x3baa4 + `GRP_FillBox 0x69370
   (CX−0x8c, 4, 0x118, 0x1a, 0, 2)` @0x3babe (caja 280×26 arriba).
3. Parpadeo: `q = *(0x1ea100) / 12` (__aeabi_idivmod 0x6ea94, resto r1)
   @0x3bad0; `alpha = (q<=5) ? 0x14*q : 0xf0 − 0x14*q` @0x3bad4-e6;
   `GRP_SetAlpha 0x69230(alpha)` — diente de sierra 20..120/20.
4. Borde: `GRP_DrawBox 0x69468(CX−0x8c, 4, 0x118, 0x1a, 0, 2)` @0x3bafc.
5. Icono 18×18: b1 = (s8)ITEM_DATA[0x1be9] (offset fijo 0x1be9, byte
   marker), b2 = (s8)ITEM_DATA[0x1be4];
   `GRP_DrawSubImage 0x69618(CX−0x78, 0x11, 0x12, 0x12,
   *(0x11c5ec + 4*b1), 0x12*b2, 0, 4, 0)` @0x3bb2c.
6. Texto: `GRP_SetColor 0x69228(0xadc6bd)` @0x3bb32 + `GL_DrawString
   0x6c414("KEY_STR_2032", CX+0x14, 9, 1)` @0x3bb42.
7. Gate popup: `if (*(0x10edd8) != 0) return` @0x3bb4a-4e.
8. Touch: `getTouchEvent 0x22e24` + `readyTouchPress 0x22d60` (!=0 →
   return) @0x3bb50-62; `isTouchInBox 0x22fac(x, y, CX−0x8c, 4, 0x118,
   0x1e)` @0x3bb76 (re-check gates count ≤ 0x6f y diff ≤ 0xa
   @0x3bb7e-94). Hit @0x3bb96-c4:
   - si `*(0x110ae8) > 8` → `setPopupInfo 0x2b334(0, −1, "KEY_STR_2033",
     0x1b, −1, 0x1b)` ([sp]=−1, [sp+4]=0x1b) @0x3bba8-c0;
   - si no → `setPopupInfo 0x2b334(0, −1, "KEY_STR_2034", 0x1c, −1,
     0x1c)` @0x3bbb4-c0;
   - `(u8)*0x10ede0 = 0` @0x3bbc4. Return.

Semántica: botón/aviso de "mochila" en el HUD del menú in-game: cuando el
inventario principal se acerca al límite (count ≤ 111 y count−count2
≤ 10) dibuja una caja parpadeante con icono fijo (bytes marker de
ITEM_DATA en 0x1be4/0x1be9) y el texto KEY_STR_2032; al tocarlo abre el
popup 0x1b (KEY_STR_2033 si *(0x110ae8) > 8, si no KEY_STR_2034) y
limpia 0x10ede0. HIPÓTESIS anotada: los umbrales exactos (0x6f, 0xa, 8)
dependen del significado de 0x123b48/0x123b49/0x110ae8 (counts y
capacidad), no verificado contra el flujo de juego.

## 5. Mini-funciones HUD — u231 (CERRADAS trazado 1:1, sin port)

### setPressNumberButton 0x27d00..0x27d08 (5 hw)

Setter puro, sin stack:
```
r3 = *(GOT 0x795e8)      ; pool @0x27d0c = 0x518e2, add pc(0x27d06) -> 0x795e8
*(int*)r3 = r0           ; str @0x27d06 -> escribe 0x10eb08
bx lr
```
Global nueva **0x10eb08** (int, .bss): valor del "botón numérico
presionado" (según nombre INDEX `setPressNumberButton`; sin función
getPressNumberButton en SUBSISTEMAS — el lector queda sin identificar,
anotado como pendiente). Callers (blsweep, 3):
- networkSendGiftKey 0x1f484 bl @0x1f4fc (OMITIDA red): reset a -1
  (movs r0,#1 + rsbs @0x1f4f8-fa).
- netInputPhoneNumberPopupTouch 0x27d10 bl @0x27d82 (OMITIDA red).
- handleItemInvenPopup 0x3e4ac bl @0x3ea2a (FALTANTE): reset a -1 en el
  epílogo @0x3ea26-2a.

### initUIBaseBox 0x60e90..0x60ea0 (9 hw)

```
r0 = *(GOT 0x79d30)      ; pool @0x60ea4 = 0x18e94, add pc(0x60e9c) -> 0x79d30
                         ; valor estático del slot = 0x11c8b4
memset(r0, 0, 0x2c)      ; PLT 0x1ad10 @0x60e9c
```
Pone a 0 la struct cfg del 9-slice UI base box (44 B, 0x11c8b4 — la
misma familia documentada en contract_events §14.1: campos +0/+4 src xy,
region, tile, pasos, gate +0x20, alpha +0x24, color +0x28). Caller ÚNICO
(blsweep): initFunction 0x225b0 bl @0x22742 — la cadena de init del juego
(junto a initItemFunction 0x6263c, initSkillObject 0x67ad0/0x6b838,
0x4eddc). Semántica: reset de la cfg al inicializar; los draw la rellenan
por copia antes de cada uso.

## 3. PENDIENTES

1. u202: intención de la fórmula Y de drawUDCursor (`idx>>1` +
   `(idx+arg5)*arg6`) y del arg2 de las flechas (¿ancla/align?) — A/B
   visual contra el APK según contract_jni.md.
2. u202: nombrar el byte 0x110f01 (vecino inmediato de firePressed
   0x110f02) y el word 0x10ee18 (estados 2/3 usados por checkReturnKey)
   — grep en pdc al portear.
3. u202: frames del atlas baseImg +0x14/+0x58/+0x5c/+0x18 — dump de
   rodata 0x11c7b4 (200 B) al portear el atlas.


## 14. drawTouchEffect 0x22e6c (88 B) — u244 (CERRADO trazado 1:1, sin port)

dynsym #522 (0x22e6d, 88 B). Efecto visual del toque en pantalla.

```
drawTouchEffect():
if (*(u8*)(*(0x793cc) = 0x106750 load_type) - 1 > 3) return;  @0x22e76-86
   (solo load_type 1..4)
eff = *(0x79328) = 0x110efc nextFieldMap (u32);
if (*(u32*)eff == 4) return;                     @0x22e72-78
obj = *(0x792b8) = 0x10ee04 (struct draw, cf. contract_events §0x10ee04);
switch (trampolín __gnu_thumb1_case_uqi 0x6e990) sobre *(u8*)obj:  @0x22e8e
    0 → img = obj[0x30];
    1 → img = obj[0x34];
    2 → GRP_SetAlpha 0x69230(0x7d); img = obj[0x38];  @0x22e9e-a4
    default → return;
GRP_DrawImageEX 0x69736(img, r1, r2 (ldm r5! {r1,r2} de obj+0x??),
    r3=1, [sp]=7, [sp+4]=4);                   @0x22eb2
```

Caller ÚNICO (blsweep): paintGame2 0x22ec4 (PORTADA, boot.c región
paint) bl @0x22f5e — justo antes del par de strb 0 sobre
*(0xfffff558-slot)/y epílogo @0x22f40-5e.

## 15. freeOpenImgs 0x60398 (52 B) + freePlayingImgs 0x60454 (56 B) — u245 (CERRADOS trazado 1:1, sin port)

dynsym: freeOpenImgs #446 (0x60399, 52 B), freePlayingImgs #1958
(0x60455, 56 B). Liberadores de los arrays de imágenes de pantalla.

### 15.1 freeOpenImgs() — 0x60398..0x603cc

```
arr = *(0x79664) = 0x11c798;              /* @0x603a0-a4 */
for (i = 0; i < 7; i++) {                  /* r6 += 4 hasta 0x1c */
    if (arr[i] != 0) { GL_DestroyTexture 0x6cc84(arr[i]); arr[i] = 0; }
}
*(0x79458) = 0x10670c = 0;                 /* @0x603c0 — contador a 0 */
```

7 imágenes (0x1c/4) del array open 0x11c798 + contador *(0x10670c)=0
(la misma global que u239 documentó como g_nFreeMemory — reutilización
como contador de imágenes abiertas, ver QUIRK u239).
Callers (blsweep): 2 BL — @0x228b4 y @0x228dc (initFunction 0x225b0,
PORTADA mystat.h, rama load_type 8 / reset de juego).

### 15.2 freePlayingImgs() — 0x60454..0x6048c

```
arr = *(0x792d4) = 0x11c670 gamePlayingImg;
for (i = 0; i < 0x25; i++) {               /* r6 += 4 hasta 0x94<<1=0x128 */
    if (arr[i] != 0) { GL_DestroyTexture(arr[i]); arr[i] = 0; }
}
*(0x10670c) = 0;                            /* @0x60480 mismo contador */
```

0x25 = 37 imágenes del struct gamePlayingImg (el mismo que usan los
drawInGameMenu* via offsets 0x8c/0xb0/0xc0/0xcc/0xfc/0x18...).
Caller ÚNICO: bl @0x606ba (dentro de la región de carga/changeMap,
función contigua a createPlayingImgs).

HIPÓTESIS de denominación (contenidos verificados, nombres por
simetría con los arrays usados por los draw*): open = pantallas de
menú (7), playing = en-juego (37). No corregir sin A/B.

## 16. handlePressButton 0x3477c..0x3507e (2424 B, 1100 hw) — dispatcher central de botones de item del HUD — u253 (CERRADO trazado 1:1, sin port)

Firma: `handlePressButton(int buttonType)` (r0 = tipo de boton, gate
`> 0x12` -> default). Caller (u252): updateGamePlaying bl @0x562fc.
Prologo @0x3477c: canary (`[sp+0xac]`, falla -> __stack_chk_fail 0x1ad40);
`r5 = &selectItem (0x10ea58, slot 0x79624)`; `r3 = *selectItem` (puntero a
record 0x6a); `r7 = (s16)r3[0]` = **itemTypeId**; `r6 = GOT base 0x79eb4`.
`*selectItem == 0` -> epilogo. Jumptable uhi @0x347a8 (`__gnu_thumb1_case_uhi`
0x6e9a4, tabla 19 entradas u16 @0x347ac..d1, target = 0x347ac + t[i]*2) —
decodificada por BRAVO (fase0_handlepressbutton_jt.md), corroborada insn-a-insn.

### 16.0 Helpers internos (ELF)

- **0x35002 default/tail**: `setSelectedButtonType(buttonType)` (0x29b7c,
  escribe 0x10eb00) + b epilogo. Destino de cases 9-12, 17 y de todos los
  tails `bl 0x35002`.
- **0x3500a re-guard bifurcada** (solo caso 0): `if ((s8)itemRec[0] == 1)
  goto 0x34860 else goto 0x348a0` — reevalua con el record seleccionado.
- **0x3501a popup dos-manos**: setPopupInfo 0x2b334(0, -1, "KEY_STR_1985"
  @0x76263, 0xfff9d7, [sp]=-1, [sp+4]=0xa); `*(u8*)selectKeyType
  (0x10ede0, slot 0x79238) = 0`; epilogo. Llamado cuando el arma equipada
  choca con restriccion de dos manos.
- **0x3503a popup nombre-de-item**: `sprintf(sp+0x2c, "%s%s",
  getLocalizedString(0x76270 "KEY_STR_1993"),
  getLocalizedString(ITEM_NAME (0xf69ad, slot 0x792fc) + itemTypeId*0x2d))`
  (blx 0x1ad34 = sprintf); luego setPopupInfo(0, -1, buf, 0xfff9d7,
  [sp]=-1, [sp+4]=4) via 0x34ca2 + reset selectKeyType=0 (0x34ca8) +
  forgeStatus(0x10e9d1)=1 (0x34eac). Prefijo de mensaje + nombre localizado
  del item (tabla ITEM_NAME stride 0x2d, misma que los draw* de item).
- **0x3506c epilogo**: canary check + `add sp,#0xb4; pop {r4-r7,pc}`.

### 16.1 Casos (target ELF / tamano / semantica)

**Caso 0 EQUIPAR @0x347d2 (240 B)**: rec = *selectItem.
1. `checkWearItem(rec, -1)` (0x2b888) == 0 -> epilogo.
2. `pos = getEquipItemPosFromInvenItem(rec)` (0x639c4) -> [sp+0x14].
3. `t = getWeaponItemType((s16)rec[0])` (0x63894); `t != 0` -> 0x348a0
   (wear directo). t == 0 (no-arma) -> validaciones two-hand:
4. `w = (s16)equipItemInven[0x13e]` (0x11e872 + 0x9f*2, slot mano actual);
   `w < 0` -> 0x348a0.
5. Guards via helper 0x3500a (que exige `(s8)rec[0] == 1` para seguir en
   0x34860): `(s8)*heroID (0x11c5a1) != 0`; `(s8)mySkillLevel[0x42]
   (0x11c37f+0x42) > 0`; `getItemWeaponStyle((s8)ITEM_DATA[9*t]) (0x638c0)
   != 0`. Cualquiera que falle salta la bifurcacion.
6. `(u8)ITEM_DATA[9*t] <= 3` -> 0x3501a (popup dos-manos) y fin.
7. Bloque 0x34860 (doble arma): `(s8)mySkillLevel[0x44] > 0` si no -> wear;
   `getItemWeaponStyle(ITEM_DATA[9*w]) == 1` si no -> wear;
   `(u8)ITEM_DATA[9*t]` en 4..6 -> 0x3501a y fin.
8. **0x348a0 wear**: `wearItem(*unitIndex (0x11181c, slot 0x79318),
   (s8)getSortIndex((s8)*selectItemIdx (0x10ea51, slot 0x796cc)) (0x630d4),
   pos)` (0x5fa70); tail 0x35002.

**Caso 1 INFO @0x348c2 (74 B)**: kind6 = (s8)ITEM_DATA[9*t+6].
- kind6 != 0 -> popup "KEY_STR_1986" @0x76129 via 0x34f40 (setPopupInfo
  0,-1,str,0xfff333,[sp]=-1,[sp+4]=1).
- kind6 == 0: kind5 = (s8)ITEM_DATA[9*t+5]; si 0 -> setPopupType(0xf)
  (0x29e14) + `*(s16*)popupSelectItemCount (0x10ea52) = 1` + tail;
  si no -> setPopupInfo(0,-1,"KEY_STR_1909" @0x7611c, 0xfff9d7, -1, 4) +
  `*(u8*)0x10ede0 = 0` + tail.

**Caso 2 DESEQUIPAR @0x3490c (124 B)**: idx = (s8)*inGameMenuSelectIdx
(0x10ea3e, slot 0x796f0).
- `stripItemInven(*unitIndex, idx)` (0x5f874) == 0 -> popup "KEY_STR_1987"
  @0x76136 via 0x34c1c (0xfff333).
- idx != 3 -> tail. idx == 3 (arma): `getWeaponItemType((s16)
  equipItemInven[0x1a8]) != 0` -> tail; `memcpy(equipItemInven+0x13e,
  equipItemInven+0x1a8, 0x6a)` (blx 0x1ad04); `stripItem(*unitIndex, 4)`
  (0x5f9b8); `*(s16*)(equipItemInven+0x1a8) = -1`;
  `wearItemWithData(*unitIndex, equipItemInven+0x13e, idx)` (0x665e0); tail.
  (0x1a8 = 0xd4*2 = slot arma secundaria; 0x13e = primaria.)

**Caso 3 USAR ITEM @0x34988 (586 B)**: t = itemTypeId;
kind = (u8)ITEM_DATA[9*t].
- **Pre-switch**: kind == 0x18 (scroll de retorno) -> 0x34b3e:
  `r = canISave()` (0x34614); si `t == 0x309 (777)` y `(s16)*currentFieldMap
  (0x110efe, slot 0x79324) == 0` -> popup "KEY_STR_1996" @0x76143 via
  0x34d84 (0xfff333); elif r != 0 -> `checkInvenItemUse(t)` (0x4f224):
  ok -> `useItem(t, *unitIndex, -1)` (0x63150, orden r0=id/r1=unit/r2=n,
  corregido en contract_events §24.3): ok ->
  `setInvenSameGroupTypeCooltime(t)` (0x4f294) + tail; fallo -> popup
  "KEY_STR_1994" @0x76183; no-ok -> popup "KEY_STR_1995" @0x76190; r == 0
  -> popup "KEY_STR_1996".
  kind == 0x1e (30, pergaminos especiales) -> 0x349a6: con
  `id = t + (-0x314)` (pool @0x34ab4 = 0xfffffcec, QUIRK literal): si
  `(u16)id <= 0xb` y `(1 << id) & 0x99d` (bits 0,2,3,4,7,8,11) y
  `canISave() == 0` -> popup "KEY_STR_1996" (no se puede usar aqui).
  NOTA: t == 0x309/0x314..0x31f son ids de scrolls del rango alto de la
  tabla (ITEM_NAME idx*0x2d).
- **Comun**: `setPopupNextStepType(0)` (0x277d8) @0x349d6;
  `u = getItemUseDataType(t) (0x630f8) - 7`; `(u8)u > 0xd` -> popup comun
  "KEY_STR_200" @0x76177 via 0x34b34/0x34f40; si no, tabla uqi 16 entradas
  @0x349ee (0x6e990). Sub-casos:
  - 0/1/2 -> `setPopupNextStepType(5/6/7)` + popup
    prefijo KEY_STR_1993 + ITEM_NAME[t] (helper 0x3503a; el sub-caso 2
    pasa por 0x34a2e, el 0 por 0x349fc).
  - 3 -> `getItemList(0)` (0x643b4) + `setPopupType(0x12)` + epilogo.
  - 4 -> `checkFullInven(0x284, 1)` (0x65074) == 2 ->
    setPopupNextStepType(4) + popup nombre; != 2 -> popup "KEY_STR_2003"
    @0x76150.
  - 5/9/10 -> popup comun "KEY_STR_200".
  - 6 -> `checkUseStatInit(t)` (0x635b4) != 0 -> popup nombre; == 0 ->
    popup comun.
  - 7 -> si existe `i en 0..0x61` con `(s8)mySkillLevel[i] > 0` -> popup
    nombre; todos 0 -> popup comun.
  - 8 -> `(s8)*mainInvenMaxSize (0x123b48, slot 0x792f8) <= 0x6f` -> popup
    nombre; si no popup "KEY_STR_1988" @0x7615d (inventario lleno).
  - 11 -> `useItem(t, *unitIndex, -1)` + epilogo (uso directo).
  - 12 -> `checkOpenPackageItem(rec)` (0x668ec) != 0 ->
    setPopupNextStepType(8) + popup nombre; == 0 -> popup "KEY_STR_1989"
    @0x7616a.
  - 13 -> `(s8)*stashInvenMaxSize (0x11ebc2, slot 0x79828) <= 0x3f` ->
    popup nombre; si no "KEY_STR_1988".
  - 14 -> entra en 0x349f8 (byte compartido, realinea al camino del
    sub-caso 0: mismo popup nombre).
  - 15 -> directo a 0x34a2e -> popup nombre (sin setPopupNextStepType).

**Caso 4 POPUP ACCION @0x34bd2 (94 B)**: `*(u8*)popupSelectIdx2
(0x10ea56, slot 0x795c8) = 0`; `setPopupType(0xd)`;
`st = (s8)*inGameStatus (0x10ea41, slot 0x793d4)`.
- st == 4: `*(u8*)tmpQuickSlotType (0x10ea61, slot 0x796c8) = 3`; si
  `(s8)mySkillLevel[(s8)*tmpSkillId (0x10ea39, slot 0x79678)] <= 0` ->
  popup "KEY_STR_1969" @0x7619d (0xfff333); si no tail.
- st != 4: `*(u8*)tmpQuickSlotType = getItemInvenType((s16)t)` (0x62930);
  tail.

**Caso 5 LIMPIAR QUICKSLOT @0x34c30 (98 B)**: skill = (s8)*tmpSkillId;
scan 8 records de 0xa de `quickSlot (0x10ff9e, slot 0x795c4)`:
match si `(st == 4 && (s8)rec[0] == 3 && (s16)rec[2] == skill)` o
`((s8)rec[0] en {0,1} && (s16)rec[2] == (s16)t)`; al match:
`*(s16*)(quickSlot + i*0xa + 2) = -1`; tail.

**Caso 6 CONFIRMAR FORJA @0x34c92 (30 B)**: setPopupInfo(0,-1,
"KEY_STR_1997" @0x761aa, 0xfff9d7, -1, 0x10); `*(u8*)0x10ede0 = 0`;
`*(u8*)forgeStatus (0x10e9d1, slot 0x79558) = 1`; tail.

**Caso 7 LISTA @0x34cb0 (20 B)**: `getItemList((s8)*inGameMenuSelectIdx)`;
`setPopupType(0xb)`; tail.

**Caso 8 SUBIR NIVEL DE SKILL @0x34cc4 (364 B)** (BRAVO lo llamo "reset de
stats"; el binario muestra level-up con gasto de punto):
lvl = (u8)mySkillLevel[s]; sd = SKILL_DATA (0xe339e, slot 0x795cc) + 0x1a*s.
- `(s8)s != (s16)sd[0x10]` -> popup "KEY_STR_1964" @0x761b7 (0xfff333).
- `pts = *(u32*)(*unitIndex + 0xc4)`; `pts <= 0` -> "KEY_STR_1965" @0x761c4.
- `(s16)sd[0x12] > (s16)sd[0x0]` -> popup "Not Enough Level!" @0x75bab
  (UNICO string en ingles, literal @0x34e18).
- `(s16)sd[0x16] >= 0 && (s8)mySkillLevel[(s8)sd[0x14]] < (s16)sd[0x16]` ->
  "KEY_STR_1967" @0x761d1.
- `req = (s16)sd[0x18] > 0 && (s8)skillStylePoint[(s8)tmpSkillStyle[s]]
  (0x10e9d4 / 0x10e9d7, slots 0x7982c/0x79830) < req` -> popup
  "선행 스킬 스타일 포인트가 필요합..." (coreano inline @0x761de, NO
  KEY_STR) via 0x34d84.
- Todo ok: `*(u32*)(*unitIndex+0xc4) = pts - 1`;
  `mySkillLevel[s] = lvl + 1`; `resetMyStat()` (0x5d174); popup exito
  "KEY_STR_1968" @0x76215 (0xfff9d7).

**Caso 13 SHOP @0x34eb0 (72 B)**: n = (u8)*shopNumber (0x11c918, slot
0x79554); `id = (n-3 <= 1) ? t : (u16)tmpItemIdInven[(s8)*selectTmpInvenItemIdx
(0x10ea4f, slot 0x79638)] (0x11c944)`; kind5 = (s8)ITEM_DATA[9*id+5];
kind5 != 1 -> setPopupType(0xf) + popupSelectItemCount=1; == 1 -> popup
"KEY_STR_1914" @0x76222 (0xfff9d7, -1, 4).

**Caso 14 @0x34ef8 (82 B)**: kind6 = (s8)ITEM_DATA[9*t+6]; != 0 -> popup
"KEY_STR_1998" @0x7623c via 0x34f40; == 0: kind5 == 1 -> popup "KEY_STR_1913"
@0x7622f (0xfff9d7, -1, 4) via 0x34f24; kind5 != 1 -> setPopupType(0xf) +
popupSelectItemCount = 1 + tail.

**Caso 15 GUARDAR EN STASH @0x34f4a (130 B)**: sel = (s8)*inventorySelectidx
(0x10ea3a, slot 0x79730); base = sel==1 ? stuffInven (0x122e06, slot
0x7961c) : sel==2 ? cardInven (0x120646, slot 0x79314) : mainItemInven
(0x123b4a, slot 0x792e8) (segun categoria 0/1/2, misma tabla que
removeItemFromInvenUseIdx, contract_inventory §11).
- kind6 = (s8)ITEM_DATA[9*t+6] != 0 -> popup "KEY_STR_2000" @0x76256
  (no se puede guardar).
- `moveItemInvenToStash(base, (s8)*selectItemIdx)` (0x65750) != 0 ->
  `removeCopyItem(t, (s8)*selectItemIdx)` (0x62d60) -> 0x34fc8;
  == 0 -> popup "KEY_STR_1999" @0x76249 (0xfff333). Luego
  `resetSlotSumItemId((s16)t)` (0x28548) + tail.

**Caso 16 SACAR DEL STASH @0x34fcc (54 B)**: idx = (s8)*selectStashItemIdx
(0x10ea4d, slot 0x79778); `moveItemStashToInven(idx)` (0x6537c) != 0 ->
`removeStashItem(idx)` (0x627d8); == 0 -> popup "KEY_STR_2001" @0x751da
(0xfff333). Luego `resetSlotSumItemId((s16)t)` + tail.

**Caso 18 CERRAR FORJA @0x34e30 (128 B)**: `memset(forgeItem (0x11cc42,
slot 0x79834), 0, 0x6a)` (blx 0x1ad10); st = (u8)*inGameStatus:
- st == 1: `memcpy(equipItemInven + (s8)*inGameMenuSelectIdx*0x6a,
  forgeItem, 0x6a)`; `*(u8*)crystalEquipInven (0x10ea92, slot 0x796e4) =
  (u8)*inGameMenuSelectIdx`.
- st == 2: `memcpy(mainItemInven + (s8)*selectItemIdx*0x6a, forgeItem,
  0x6a)`; `removeCopyItem((s16)*(u16*)(mainItemInven + idx*0x6a), idx)`.
Luego `changeInGameMenu(0x16, 1)` (0x2cbb0); `*(u8*)forgeStatus = 1`; tail.

**Casos 9-12, 17**: default (0x35002, sin efecto).

### 16.2 Colores y convenciones

- r3 de setPopupInfo = color literal (u208): 0xfff9d7 (amarillo suave,
  popups de info/exito), 0xfff333 (rojo-amarillo, popups de error). Caso
  8 usa un color por literal del pool en cada rama.
- [sp] = -1 y [sp+4] = paso del popup (0xa/4/1/0x10) en todas las
  llamadas; r0 = 0, r1 = -1 constantes.
- Globals usadas (slots GOT): selectItem 0x10ea58, selectItemIdx 0x10ea51,
  inGameMenuSelectIdx 0x10ea3e, inventorySelectidx 0x10ea3a,
  selectStashItemIdx 0x10ea4d, selectTmpInvenItemIdx 0x10ea4f,
  popupSelectIdx2 0x10ea56, popupSelectItemCount 0x10ea52,
  unitIndex 0x11181c, heroID 0x11c5a1, mySkillLevel 0x11c37f,
  tmpSkillId 0x10ea39, tmpSkillStyle 0x10e9d7, skillStylePoint 0x10e9d4,
  SKILL_DATA 0xe339e, ITEM_DATA 0xeeaf0, ITEM_NAME 0xf69ad,
  equipItemInven 0x11e872, forgeItem 0x11cc42, forgeStatus 0x10e9d1,
  crystalEquipInven 0x10ea92, mainItemInven 0x123b4a, stuffInven 0x122e06,
  cardInven 0x120646, mainInvenMaxSize 0x123b48, stashInvenMaxSize 0x11ebc2,
  shopNumber 0x11c918, tmpItemIdInven 0x11c944, tmpQuickSlotType 0x10ea61,
  inGameStatus 0x10ea41, currentFieldMap 0x110efe, quickSlot 0x10ff9e,
  selectKeyType 0x10ede0.
- blx 0x1ad04 = memcpy, 0x1ad10 = memset, 0x1ad34 = sprintf,
  0x1ad40 = __stack_chk_fail.
- Trazado completo anotado: ia-read/TRAZADO-u146-handlePressButton.asm
  (crudo) + /tmp/hpb.txt (anotado capstone, sesion).

## 17. QUICKSLOTS: checkQuickSlotItem + drawQuickSlot/4iPad/Popup — u256 (CERRADOS trazado 1:1, sin port)

Records de quickslot: `quickSlot (0x10ff9e, slot 0x795c4)`, 8 records de
0xa: `[0] = tipo (u8: 0/1 item, 3 skill)`, `[2] = (s16) id (item t o skill)`,
`[4] = (s16) count`, `[6] = (u16) cooltime restante`, `[8] = (u16) cooltime
total (skills)`. 4 slots visibles empiezan en `qsPos*4` donde
`quickSlotPos (0x10ea60, slot 0x796c4)` = página (0..1).

### 17.0 checkQuickSlotItem(id) 0x299a4..0x299e2 (62 B)

```
for (rec = quickSlot; rec != quickSlot+0x50; rec += 0xa) {
    t = (u8)rec[0];
    if (t == 0 && (s16)rec[2] == id) return 1;      /* item: flag */
    if ((s8)t == 1 && (s16)rec[2] == id) return 1;  /* skill: flag */
}
return 0;
```
QUIRK **CORREGIDO u282** (re-verificación insn-a-insn con capstone): la
versión anterior decía "skill devuelve el id", pero el return de la rama
skill es `adds r0,r2,#0` @0x299de con r2 = (s8)rec[0] = 1 — TAMBIÉN
devuelve 1, no el id (el id queda en r1 @0x299ca y no se propaga). Item y
skill devuelven 1; el caller solo distingue != 0.

PORTADA en u282: `inven_check_quickslot_item(id, quickslot)` en
port/src/inventory.c (quickSlot inyectado como param; 0x10ff9e =
inven_copy_tab). Golden: tests/quickslot_golden.c + quickslot_test.py
(826 checks).

### 17.1 drawQuickSlot(x0, y0) 0x3ddf8..0x3e302 (1324 B)

- `isPad()` (0x6c090) != 0 -> `drawQuickSlot4iPad(x0, y0)` y fin.
- Fondo: `GRP_DrawImage(gamePlayingImg (0x11c670, slot 0x792d4)
  [(s8)*quickSlotPos - 1 + 0x14], SCRWIDTH-0xe3, SCRHEIGHT-0x34, 0, 0)`.
- Posición base por variante (sólo isThisTouchPhone (0x691b4), si no x =
  SCRWIDTH/2 - 0x73, y = SCRHEIGHT-0x32): `(s8)*quickSlotPos` 1 ->
  (SCRWIDTH-0x93, SCRHEIGHT-0x69); 2 -> (SCRWIDTH-0x69, SCRHEIGHT-0x93);
  3 -> (SCRWIDTH-0x32, SCRHEIGHT-0xa8); otro -> (SCRWIDTH-0xa8, default).
- Popup 0xd (asignación) activo (`*(s32*)ePopupType (0x10edd8, slot
  0x795d4) == 0xd`) -> alpha/scale especial del fondo (DrawImage con
  scale r0).
- Loop q = 0..3 (y += 0x30 por slot), slot s = (u8)(q + (u8)*quickSlotPos*4),
  rec = quickSlot + s*0xa:
  - `ct = (s16)rec[6] > 0` -> `GRP_SetAlpha(0x96)`.
  - Marco: `GRP_DrawImage(gamePlayingImg[31], x, y, 1, 0)`.
  - `t = (s16)rec[2]`; `t < 0` o `(s8)rec[0]` <0 o >2 y !=3 -> siguiente.
  - **Item (tipo <= 2)**: `GRP_SetScale(3)`;
    `icon = itemIconImg (0x11c5ec, slot 0x792dc)[(s8)ITEM_DATA (0xeeaf0,
    slot 0x792e0)[9*t+8]]`; `off = (s8)ITEM_DATA[9*t+3] * 0x12`;
    `GRP_DrawSubImageEX (0x69668)(x+0x13, y+0x13, 0x12, 0x12, icon, off,
    0, 4, 0, 0)`; `count = (s16)rec[4]`: >1 -> color 0xf6fbf8 +
    `drawImageNumber (0x6084c)(count, x+0x20, y+0x1a, 2, 1,0,0,1)`;
    ==0 -> redibujado apagado (color 0, DrawImageEX del marco).
  - **Skill (tipo 3)**: `GRP_SetScale(3)`; `skillId = (s16)rec[2]`;
    `icon = skillIconImg (0x11c5e0, slot 0x797dc)[(s16)SKILL_DATA
    (0xe339e, slot 0x795cc)[0x1a*skillId]]`; `off = (s16)SKILL_DATA
    [0x1a*skillId+2] * 0x12`; `DrawSubImageEX(x+0x13, y+0x13, 0x12, 0x12,
    icon, off, 0, 4, 0, 0)`; `GRP_SetColor(0xdddddd)`;
    `GRP_DrawBox (0x69468)(x+0x13, y+0x13, 0x18, 0x18, 4, 1)`;
    `checkCanUseSkillMap() (0x4f440) == 0` -> DrawImageEX apagado.
  - **Cooltime (rec[2] >= 0)**: `ct = (u16)rec[6]`; `total = 0x3c`; si
    skill: `ct = (u16)rec[8]`; `total = *(u32*)(*unitIndex + 0x24)`; si
    `getActiveSkillRequireMp ((0x575f0)(mySkillLevel[skillId] +
    addSkillLevel[skillId]) (0x11c37f/0x11c31d, slots 0x795ec/0x797ec)) >
    *(u32*)(*unitIndex+0x24)` (MP actual) -> `ct = total = (u16)
    (SKILL_DATA[0x1a*skillId+6] * 0xa)`; si `ct >= 1`: `frac = ct * 0x26 /
    total` (__aeabi_idiv); `GRP_SetColor(0)`; `DrawSubImageEX(x,
    (y+0x26) - frac, 0x26, frac, ..., [sp]=marco, 0, 0, 1, 0, 0)` —
    sombra proporcional desde abajo.
- **Blade gauge (tras los 4 slots)**:
  - `GRP_DrawImage(gamePlayingImg[32], SCRWIDTH-0x32, SCRHEIGHT-0xdc, 1, 0)`.
  - `b = (u8)*selectBlade (0x10e9d1?? NO: slot 0x7958c)` — ver abajo;
    `b > 0x7f` -> fin.
  - `GRP_SetColor(0xff00)`; `GRP_SetScale(3)`;
    `icon = skillIconImg[(s16)SKILL_DATA[0x1a]]`; `off = b*0x12 + 0x276`;
    `DrawSubImageEX(SCRWIDTH-0x1f, SCRHEIGHT-0xc9, 0x12, 0x12, icon, off,
    0, 0, 0x12, 0, 0)`; `SetColor(0xdddddd)`; `DrawBox(SCRWIDTH-0x1f,
    SCRHEIGHT-0xc9, 0x18, 0x18, 1)`; `SetColor(0xff00)`;
    `drawKeyInfo (0x3d2bc)(0x39, SCRWIDTH-0x30, SCRHEIGHT-0xda)`.
  - `req = getBladeDataValue ((0x5809c)((s8)*selectBlade, 8))`;
    `cur = *(u32*)(*unitIndex + 0x24)`; `cur < req` -> slot gris completo
    (DrawSubImageEX 0x26x0x26, color 0); si no -> `total = (s16)
    *bladeCoolTimeTotalCounter (0x10fddc?? NO, ver abajo)`; si total > 0:
    `frac = (s16)*bladeCoolTimeCounter * 0x26 / total`; barra
    `DrawSubImageEX(SCRWIDTH-0x32, (SCRHEIGHT-0xb6) - frac, 0x26, frac,
    ..., 1, 0, 0)`.

CORRECCIÓN de slots (resueltos de contract_combate §tables y
contract_unidades §133): `selectBlade (slot 0x7958c, 0x11c5e1 u8)`;
`bladeCoolTimeTotalCounter (slot 0x79898)`; `bladeCoolTimeCounter (slot
0x7989c)`. Los literales de pool eran fffff6d8/fffff9e4/fffff9e8.

### 17.2 drawQuickSlot4iPad(x0, y0) 0x3d840..0x3ddda (1464 B)

Variante iPad del mismo pipeline (llamada por 17.1). Diferencias:
- Posiciones desde los structs de layout del pad: `joypadData (0x10fe1c,
  slot 0x796d4)` (offsets por variante de quickSlotPos: default +0x24/0x28,
  1 -> +0x30/0x34, 2 -> +0x3c/0x40, 3 -> +0x48/0x4c) y `joypadTouchData
  (0x10fddc, slot 0x796d0)` (+0x18/0x1c, +0x20/0x24, +0x28/0x2c,
  +0x30/0x34) — misma pareja de structs que inicializa el loader de
  joypad (contract_unidades §133-136, QUIRK de layouts paralelos).
- Todo el dibujado usa `GRP_DrawImageEX (0x69736)` (escalado) en lugar de
  DrawImage, y `calcScaledSize (0x4fa5c)` para escalar cajas/iconos.
- Mismo bucle de 4 slots (mismos records, iconos, counts con
  drawImageNumber, skills con marco + checkCanUseSkillMap + MP gate +
  cooltime wedge) y mismo blade gauge final (selectBlade > 0x7f -> fin;
  getBladeDataValue(...,8); barra con bladeCoolTimeCounter/Total).

### 17.3 drawQuickSlotPopup() 0x3e324..0x3e466 (322 B)

Overlay de asignación de quickslot (llamado cuando ePopupType == 0xd):
1. `GRP_SetColor(0)`; `GRP_SetAlpha(0xc8)`; `GRP_FillBox (0x69370)(0, 0,
   SCRWIDTH, SCRHEIGHT, 0, 0)` — velo oscuro 200.
2. `drawQuickSlot(0, 0)` (los slots visibles debajo del velo).
3. `GRP_SetColor(0xaaaaaa)`; `GRP_DrawBox(CX-0x96, CY-0x28, 0xc8, 0x64,
   0, 2)`.
4. `drawSimpleText (0x622ac)("KEY_STR_2030" @0x7656d, CX-0x8c, CY-0x1e,
   0xb4, 2, 2, 0, 0xe7ad60)`.
5. Parpadeo: `(g_nGameCounter (0x1ea100) % 5) <= 2` -> `GRP_SetScale(3)`
   e icono del item/skill en curso: si `(s8)*tmpQuickSlotType (0x10ea61,
   slot 0x796c8) == 3` -> `skillIconImg[(s16)SKILL_DATA[0x1a*(s8)*tmpSkillId
   (0x10ea39)]]`, off = (s16)SKILL_DATA[+2]*0x12; si no ->
   `itemIconImg[(s8)ITEM_DATA[9*(s16)*selectItem[0]+8]]`, off =
   (s8)ITEM_DATA[+3]*0x12; `GRP_DrawSubImageEX(CX-0x32, CY+0x23, 0x12,
   0x12, icon, off, 0, 4, 0, 0)`.
6. `GRP_SetColor(0xaaaaaa)`; `GL_DrawString("KEY_STR_2031" @0x7657a,
   SCRWIDTH-0xeb, SCRHEIGHT-0x24, 2)`.
7. `drawCancelButton()` (0x60bdc).

## 18. drawCharInfoBox(x /*r0*/, y /*r1*/, w /*r2*/, h /*r3*/) 0x2fa9c..0x2fc08 (364 B) — u265 (CERRADO trazado 1:1, sin port)

- Leaf: solo `GRP_SetColor` (bl 0x69228) y `GRP_FillBox` (bl 0x69370; los 12
  calls pasan stack args 0,0). r6=x, r5=y, sp[0x18]=w, sp[0x1c]=h.
- Secuencia insn-a-insn (color, luego FillBox(x, y, w, h)):
  1. 0x392b20 @0x2faa4: `FillBox(x+2, y+2, w-2, h-3)` @0x2fac8 (fondo);
     `FillBox(x+2, y+h-1, w-3, 1)` @0x2fae4 (franja inferior).
  2. 0x36291e @0x2fae8: `FillBox(x+2, y+2, 1, 1)` @0x2fafa.
  3. 0x110d0a @0x2fafe: `FillBox(x+1, y, 1, 1)` @0x2fb14;
     `FillBox(x, y+1, 1, 1)` @0x2fb28.
  4. 0x16110d @0x2fb2c: `FillBox(x+2, y, 1, 1)` @0x2fb3e;
     `FillBox(x, y+2, 1, 1)` @0x2fb4e.
  5. 0x1c1510 @0x2fb52: `FillBox(x+1, y+1, 1, 1)` @0x2fb64.
  6. 0x291f17 @0x2fb68: `FillBox(x+2, y+1, 1, 1)` @0x2fb7a;
     `FillBox(x+1, y+2, 1, 1)` @0x2fb8a.
  7. 0x19130e @0x2fb8e: `FillBox(x+3, y, w-4, 1)` @0x2fba4 (borde superior
     interior); `FillBox(x, y+3, 1, h-4)` @0x2fbb8 (borde izq. interior).
  8. 0x2e231a @0x2fbbc: `FillBox(x+3, y+1, w-3, 1)` @0x2fbce;
     `FillBox(x+1, y+3, 1, h-3)` @0x2fbde.
- Semántica: marco/paño oscuro (marrones) con esquinas redondeadas por píxeles
  del panel de info de personaje; misma paleta que initUIBaseBox (§ arriba).
- Caller: drawInGameMenuCharInfo 0x2fc09 (siguiente dynsym).

## 19. drawGameUIBoardBox + drawGameUISubjectBox — u268 (CERRADOS trazado 1:1, sin port)

### 19.1 drawGameUIBoardBox(r0=x, r1=y, r2=w, r3=h, sp28=cfg?, sp2c=tipo) 0x61814..0x6189a (152 B)

- GOT/ptrs: r4base = 0x79d30 → *(u32*)0x79d30 = ptr a config struct en
  0x11c8b4; r3base = 0x792bc → *(u32*)0x792bc = ptr a struct 0x11c7b4.
  Color literal 0x576c92, 0x373f5d.
- Flujo insn-a-insn:
  1. @0x6181a-30: r5=h, r6=w, sp0xc=x, sp8=y, sp0=[sp_orig+0x28] (arg5
     stack), r7=[sp_orig+0x2c] (arg6). `GRP_SetAlign(&x, &y, w, h, arg5)`
     (bl 0x6ccaa; r0=sp+0xc, r1=sp+8 — punteros, ajusta x/y in situ).
  2. @0x61834-3e: r4 = *(u32*)0x11c8b4; *(u8*)(r4+0x20) = 0;
     *(u32*)(r4+0x24) = 0xff.
  3. @0x61840-5e: si r7 (tipo) == 0xd: *(u32*)(r4+8) = 0x1e;
     *(u32*)(r4+4) = 0; *(u32*)(r4+0xc) = 0x23; *(u32*)(r4+0x10) = 5;
     *(u32*)(r4+0x14) = 5; *(u32*)(r4+0x18) = 0xd; *(u32*)(r4+0x1c) = 0xd;
     *(u32*)(r4) = 0x14; *(u32*)(r4+0x28) = 0x576c92 (color).
  4. @0x61860-74: r3 = *(u32*)0x11c7b4; r3 = *(u32*)(r3+8);
     `drawGameUIBase4EdgeBox(x, y, w, h, sp0=r3, sp4=r4)` (bl 0x60ea8).
  5. @0x61878-94: GRP_SetColor(0x373f5d); GRP_FillBox(x, y + h -
     *(u32*)(r4+0x14) - 0xc, w, 0xc, 0, 0) (barra inferior de 12 px).
  6. Return @0x61898.
- NOTA: el struct 0x11c8b4 solo se inicializa si tipo==0xd; con otro tipo
  usa los valores ya presentes (insns verbatim).

### 19.2 drawGameUISubjectBox(r0=x, r1=y, r2=w, r3=h, sp0=alpha) 0x61aec..0x61c2e (340 B)

- Colores: 0x3b4667 (marco sup), 0x7187b5 (cuerpo), 0x333b53 y 0x7483b5
  (borde interior). r6 = 0 constante; r7 = alpha (arg5).
- Flujo insn-a-insn (todas GRP_FillBox con sp0=0, sp4=0 salvo indicación):
  1. @0x61afc: GRP_SetAlpha(alpha).
  2. @0x61b00-16: GRP_SetColor(0x3b4667); GRP_FillBox(x, y, w, 0x13, 0, 2)
     (cabecera).
  3. @0x61b1a-30: GRP_SetAlpha(alpha); GRP_FillBox(x, y+0x11, 1, 1, 0, 0).
  4. @0x61b34-4c: GRP_SetAlpha(alpha); GRP_FillBox(x, y+0x12, 2, 1, 0, 0)
     (sp0x20 = y+0x12).
  5. @0x61b50-6e: GRP_SetAlpha(alpha); r5 = x+w; sp0x24 = x+w-1;
     GRP_FillBox(x+w-1, y+0x11, 1, 1, 0, 0); r5 -= 2.
  6. @0x61b72-86: GRP_SetAlpha(alpha); sp0x28 = x+w-2;
     GRP_FillBox(x+w-2, y+0x12, 2, 1, 0, 0).
  7. @0x61b8a-ba: GRP_SetAlpha(alpha); GRP_SetColor(0x7187b5); r5 = y+0x13;
     r3 = h-0x13; GRP_FillBox(x, y+0x13, w, h-0x13, 0, 2) (cuerpo).
  8. @0x61bae-c0: GRP_SetAlpha(alpha); GRP_FillBox(x, y+0x13, 2, 1, 0, 0).
  9. @0x61bc4-da: GRP_SetAlpha(alpha); r4 = y+0x14;
     GRP_FillBox(x, y+0x14, 1, 1, 0, 0).
  10. @0x61bde-f6: GRP_SetAlpha(alpha);
      GRP_FillBox(x+w-2, y+0x13, 2, 1, 0, 0) (r0 = sp0x28).
  11. @0x61bf4-c08: GRP_SetAlpha(alpha);
      GRP_FillBox(x+w-1, y+0x14, 1, 1, 0, 0) (r0 = sp0x24, r1 = r4).
  12. @0x61c0c-28: r4 = 0x333b53 (literal); `GRP_FillBorderBox(x+0xb,
      y+0x1a, w-0x16, h-0x1f, sp0=0x333b53, sp4=0x7483b5, sp8=0, sp0xc=1)`
      (bl 0x694ea; r2 = w-0x16, r3 = h-0x1f).
  13. Return @0x61c2c.
- NOTA: las esquinas/píxeles sueltos (pasos 3-6 y 8-11) dibujan el
  redondeo de las esquinas del panel en y+0x11..y+0x14; literal
  sp0x24/sp0x28 = x+w-1 / x+w-2 (insn verbatim).
