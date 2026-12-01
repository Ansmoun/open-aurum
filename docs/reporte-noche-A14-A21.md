# Reporte de noche — Fases A.14 a A.22 (port 1:1, sin verificación visual)

Fecha: 30 nov → 1 dic, corte 02:00 Caracas. Estrategia: solo sistemas
100% verificables con golden tests contra el asm (sin checker visual).
Todas las unidades: `cc -O2 -std=c99 -Wall -Wextra` con **cero
warnings**, golden driver C + espejo Python independiente desde
capstone, suite completa desde la raíz del repo.

## Commits de la noche (en orden, todos en `main`)

| Fase | Commit | Unidad | Dirección ELF | Checks |
|------|--------|--------|---------------|--------|
| A.14 | `02b4bba` | `drawQuestionPopup` → `popupdraw_question` | 0x27ab0 | +2 (popupdraw 10) |
| A.15 | `6abfdbf` | `getStrHalfHeight` → `strhalf.{h,c}` nuevo módulo | 0x62622 | 4 (strhalf) |
| A.16 | `7d6d299` | `cashItemPayquestionPopupKey` → `question_cash_pay_key` | **0x2042c** (no 0x2f42c: mismo desvío -0x1000 del pdc) | +2 (question 13) |
| A.17 | `762a80d` | `drawImagePopup` → `popupdraw_image` | 0x2797c | +4 (popupdraw 14) |
| A.18 | `e9b21b8` | `drawBasePopup` + `totalPopupKey` → `popupdraw_base`/`popupdraw_total_key` | 0x2b2d8 / 0x2b294 | +4 (popupdraw 18) |
| A.19 | `f9975d6` | `initPopupInfo` → `popup_init_info` | 0x2cb30 | +2 (popup 25) |
| A.20 | `cedb51e` | `setProcessingType` → `popup_set_processing_type` (reemplaza hook de A.19) | 0x27c10 | popup 25 |
| A.21 | `02942b0` | `drawProcessingPopup` → `popupdraw_processing` | 0x27c34 | +2 (popupdraw 20) |
| A.22 | (ver git log) | `keyPressed2`+`keyReleased2` → `keyevt.{h,c}` nuevo módulo | 0x22b20 / 0x22b58 | 2 (keyevt) |

Commits anteriores de la noche (A.4–A.13): `8cdef0b`, `f64892c`,
`67c8041`, `5b718c0`, `4e79a08`, `ac64923`, `e2cd2c0`, `dfcd56e`,
`3a72693`, `420b2f8`.

## Estado final

- Suite completa: **41/41 archivos PASS** desde la raíz del repo.
- Build del port (`cd port && make`): sin warnings.
- Módulos nuevos: `strhalf.{h,c}` (getStrHalfHeight; antes era hook en
  PopupDrawEnv, ahora existe el módulo canónico) y `keyevt.{h,c}
  (keyPressed2/keyReleased2: puente NDK → juego, gated por game
  status == 2; keyReleased2 borra su flag aunque el status no sea 2).
- Módulos extendidos: `popupdraw.{h,c}` (question/image/base/
  total_key/processing + PopupDrawEnv creció con grp_set_scale,
  grp_draw_image, grp_draw_subimage, grp_main, grp_anim_table,
  grp_img_array, draw_flag, key_global, get/set_popup_type,
  total_popup_touch, screen_a/b, proc_tick, draw_processing_ani),
  `question.{h,c}` (cash_pay_key + hook set_net_no_touch_time),
  `popup.{h,c}` (init_info + set_processing_type).

## Hallazgos contra el asm (pdc NO confiable, confirmado de nuevo)

- `cashItemPayquestionPopupKey` está en ELF 0x2042c; el pdc/índice
  preliminar decía 0x2f42c (desvío -0x1000). En 0x2f42c ELF hay otra
  función.
- `totalPopupKey` NO escribe el byte de confirm ni tiene toggles (a
  diferencia de `questionPopupKey`, que sí: toggle {0x34,0x36,-3,-4},
  confirm=1 con {0x30,-0x10}).
- `drawImagePopup`: label del base BG = "OK" (0x74d76), p5 es s16 en
  info+0x288; p5==2000 usa `*(main+0xac)`; si no, tabla de anims
  (*(GOT 0x792e0) = 0xeeaf0) con stride 9, entry[3] (s8) * 0x12 =
  offset, entry[8] (s8) = índice en el array de imágenes
  (*(GOT 0x792dc) = 0x11c5ec).
- `drawProcessingPopup`: GRP_SetColor recibe la constante directa
  0xff7e69 (ldr literal sin add pc). El stack protector
  (__stack_chk_fail) es artefacto del host y no se porta.
- Bug latente corregido en `tests/question_golden.c`: el `dump` no
  reseteaba `nlog` (expuesto por un dump intermedio del caso nuevo).

## globals.md

Filas nuevas: 0x1d64c8 (struct net no-touch), 0x11c670 (struct
runtime popups de imagen), 0x11c5ec (array de imágenes), 0xeeaf0
(tabla de anims), 0x10eb0d (processing type), 0x10eac0 y 0x10ea9c
(buffers memseteados por initPopupInfo), 0x106700/0x1066eb (flags de
tacla pressed/released), 0x106758 (game status).

## Pendiente de trabajo visual (deferred, requiere el checker con el video de la intro)

1. Fade-in desde negro / reveal de viñeta al iniciar la escena.
2. Eliminar NPCs incorrectos de la intro (solo Gordon, Simón, Kirie,
   Cultistas y 3 aldeanos).
3. Los aldeanos no desaparecen al transformarse en esqueletos.
4. HUD visible durante cinemáticas (debe ocultarse).
5. Retratos mal posicionados.
6. Falta efecto de estela en los ataques del héroe.
7. Enemigo/nivel de enemigo: portear bien el sistema.

## Siguientes candidatos asm-verificables (sin visual)

- `setEventPopup @0x4af8c` (dispatcher grande de 8 casos que alimenta
  setPopupInfo; structs stride 0x31; literales 0xf5b802/0x68a5f1) —
  la pieza que falta para construir popups de la intro desde el lado
  del juego.
- `getActionPopupType @0x299e8` (79 bytes).
- `drawNetNoticePopup @0x2d524`, `drawItemSelectPopup @0x4221c` y el
  resto de la familia popup.
- Cluster touch (`eventPopupTouch`, `questionPopupTouch`,
  `totalPopupTouch`): bloqueado por el motor de input touch, no por
  el visual.
