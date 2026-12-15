# Fase 0 — Matriz TEXTO/FUENTE (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **TEXTO/FUENTE**
(SUBSISTEMAS.md detalle: 17 funciones, 9 PORTADAS / 8 FALTANTE), carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <8 nombres>` (8/8 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (8/8 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Clase |
|---|---|---:|---:|---:|---|
| calculTextImage | 0x623c4 | 0x100 | 106 | 89 | logica |
| drawCharString | 0x624c4 | 0x144 | 156 | 61 | logica/draw |
| drawChars | 0x61eb8 | 0x3f4 | 487 | 214 | draw |
| getDecimalNumber | 0x6bcae | 0x28 | 17 | 16 | pura |
| getSubImageStringLength | 0x61e74 | 0xe | 6 | 9 | wrapper |
| specialFont | 0x61ea0 | 0x18 | 12 | 14 | pura |
| writeDataNumberToString | 0x4961c | 0x9c | 73 | 51 | pura |
| writeDataString | 0x49c9c | 0x34 | 22 | 17 | pura |

Sin jumptables. Las 9 PORTADAS del subsistema ya viven en port
(drawImageAlphabet, drawSimpleText, drawThickString, etc.).

## 2. ASM + logica por funcion

### Purezas y wrappers

#### specialFont @ELF 0x61ea0 (0x18 B, 12 insns)
- prologo leaf `adds r2,r0,#0`, epilogo `bx lr`, sin bl
- Logica (pdc 0x71ea0): tabla de anchos por caracter: si
  `0x21 <= c < 0x7f` retorna `widths[c - 0x21]` (signed char); si no,
  retorna `0x20` (ancho de espacio por defecto). Pura (golden directo).

#### getSubImageStringLength @ELF 0x61e74 (0xe B, 6 insns)
- tail-call a GL_GetSubStringWidth. Wrapper 1:1 (misma firma); el pdc la
  muestra con args perdidos — el ASM preserva r0-r3.

#### getDecimalNumber @ELF 0x6bcae (0x28 B, 17 insns)
- bl: ninguno (2 `__divsi3` + `__aeabi_idivmod` del compilador)
- Logica (pdc 0x7bcae): separa parte entera y primer decimal:
  `out[0] = n / div`; `out[1] = (n * div * 10 / div) % (div * 10)`
  (el pdc muestra la multiplicacion por param_4 en el numerador —
  artifact de decompilacion del paso intermedio; semantica observada:
  entero + 1 decimal, usar ASM como referencia al port).

#### writeDataNumberToString @ELF 0x4961c (0x9c B, 73 insns)
- bl: ninguno (divisiones del compilador inline)
- Logica (pdc 0x5961c): append de numero a buffer compartido
  (global `buf_ptr` + cursor `buf_len`):
  `n == 0` -> escribe '0'; `n < 0` -> escribe '-' y `n = -n`; cuenta
  digitos dividiendo entre 10; escribe los digitos en orden inverso
  desde `buf_ptr + buf_len + digits - 1` hacia atras; `buf_len += digits`.
  Retorna (len escrita, puntero final). Gemelo del sprintf manual; el
  buffer es el mismo que usa writeDataString (serializador de DAT).

#### writeDataString @ELF 0x49c9c (0x34 B, 22 insns)
- bl: ninguno
- Logica (pdc 0x59c9c): copia `param_2` bytes de `param_1` al buffer
  compartido en `buf_ptr + buf_len`; `buf_len += param_2`. Sin
  terminador. Pura respecto a globals.

### Renderizado

#### calculTextImage @ELF 0x623c4 (0x100 B, 106 insns)
- bl: GL_GetStringWidth
- Logica (pdc 0x723c4): calculador de word-wrap: recorre el string
  char a char acumulando una subcadena temporal; `w =
  GL_GetStringWidth(sub, 2, 1)`; si `w > max_width` o se agoto el
  string -> `lines++`; en overflow salta espacios/saltos de linea y
  reanuda; '\n' explícito tambien corta linea; el pdc muestra una
  division entre 0xf (15) y `/2` para metricas iniciales.
- NOTA port: pdc DEGRADADO (artifacts `register0x00000054`,
  `aiStack_7ffffffc`, canario `__stack_chk_fail`): el ASM usa un buffer
  local en stack con canario; verificar offsets de locals contra ASM al
  portar. La semantica (wrap por anchura GL + saltos) es estable.

#### drawCharString @ELF 0x624c4 (0x144 B, 156 insns)
- bl: getSubImageStringLength, drawChars, GRP_SetAlpha
- Logica (pdc 0x724c4): renderizado "maquina de escribir" con cursor
  en 2 globals `(shown_off, shown_len)`; avance por caracter:
  `adv = 2 - (byte(c + 0x50) < 0x19)` (lead byte KS -> 2, ASCII -> 1);
  `'|'` o ancho `getSubImageStringLength > max` -> salto de linea
  (`shown_off += shown_len - adv; shown_len = 0; line++`); dibuja el
  tramo revelado con `drawChars(str, off, len, x, y + line*line_h)` y
  despues los tramos de las lineas siguientes ya reveladas; resetea
  `GRP_SetAlpha(0xff)`; retorna 0 (en curso) o `3 - (g_flag == 1)`
  (1 o 2, terminado, segun flag global). Buffer de texto con estado
  persistente entre frames.

#### drawChars @ELF 0x61eb8 (0x3f4 B, 487 insns) — la mayor del lote
- bl: GRP_SetColor, GRP_DrawFontImage, specialFont, KStoJohabBytes
- Logica (pdc 0x71eb8): renderizador por caracter, atlas de 9px
  (`GRP_DrawFontImage(x, y+h, 5, 9, atlas, 0, offset)`):
  - `0x60` (backtick): set color — `GRP_SetColor(palette[(c-0x30)*4])`
    del siguiente char y swap de globals de color (`cur <-> prev`).
  - `0x24` ('$'): restaura color previo (swap inverso).
  - Digitos `0x30-0x39`: offset atlas `c*9 - 0xb1 - 0xff`.
  - Mayusculas `0x41-0x5a`: offset `c*9 - 0xf0`.
  - Minusculas `0x61-0x7a`: offset `c*9 + K` con descenso `+2` si el
    char pertenece al bitmask de descendentes (`g`-rango, tabla
    `DAT_000721e4`), si no `+1`.
  - Coreano (`(c + 0x50) < 0x19`, KS lead byte): `KStoJohabBytes()` ->
    3 subindices de 5 bits (`>>10`, `>>5`, `&0x1f`) sobre 3 tablas
    (choseong/jungseong/jongseong) + 3 bitmasks de composicion para
    decidir `+2 / +1 / -1` de avance vertical; compone jamo con
    multiplicadores (`10 * idx`, `* idx`) y casos especiales
    (idx `0xf` -> 1). Interaction con specialFont para anchos.
  - Literales en pool: `0x1000ff` (alpha/color base).
- NOTA port: la mitad coreana depende de tablas del binario
  (KStoJohab + 6 tablas de jamo); para el port 1:1 extraer las tablas
  del ELF (son datos en .rodata, addresses via pool del ASM).

## 3. Quirks y decisiones para el port

1. Estado de texto en globals compartidos: drawCharString usa 2 globals
   de cursor persistentes entre frames (typewriter); writeData* usan un
   buffer+cursor global propio. No mezclar los pares en port.
2. Avance por caracter: `2 - (byte(c+0x50) < 0x19)` (KS lead -> 2).
   Idempotente en los 3 renderizadores (drawCharString y drawChars).
3. Colores inline: backtick + digito = paleta de 10 colores
   (`(c-0x30)*4`), '$' restaura. Mismo convenio que GRP pool de 8
   colores visto en HUD/UI.
4. calculTextImage: pdc degradado por canario de stack — portar contra
   ASM, no contra el pdc.
5. Tablas jamo/Johab: datos en .rodata; extraer del ELF con las
   addresses del pool del ASM (no reinventar composicion).
