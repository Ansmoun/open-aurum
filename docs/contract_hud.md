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

## 3. PENDIENTES

1. u202: intención de la fórmula Y de drawUDCursor (`idx>>1` +
   `(idx+arg5)*arg6`) y del arg2 de las flechas (¿ancla/align?) — A/B
   visual contra el APK según contract_jni.md.
2. u202: nombrar el byte 0x110f01 (vecino inmediato de firePressed
   0x110f02) y el word 0x10ee18 (estados 2/3 usados por checkReturnKey)
   — grep en pdc al portear.
3. u202: frames del atlas baseImg +0x14/+0x58/+0x5c/+0x18 — dump de
   rodata 0x11c7b4 (200 B) al portear el atlas.
