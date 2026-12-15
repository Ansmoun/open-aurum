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
