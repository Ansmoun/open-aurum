# FALLOS de la demo actual (ordenados por ganancia/dificultad)

Auditoria sobre `main` (commit 4f0c5d3, working tree limpio) + pseudocodigo
`extracted/pdc/` + assets `extracted/assets/res/`. Cada fallo se resuelve uno
por uno, con prueba (golden/screenshot) antes de pasar al siguiente.
Principio: nada inventado; 1:1 con el binario salvo imposibilidad justificada.

Estado de la auditoria inicial: la demo de `main` (`port/src/rayapp.c`) NO tiene
menu principal, ni seleccion de personaje, ni HUD con barras, ni minimapa, ni
opciones/save/load: lo unico dibujado sobre el viewport son overlay de texto de
raylib (FPS, "mapa/cam/fase boss hp", "objdraw ops", linea de controles y la
caja de dialogo). Las quejas del usuario se mapean a: overlays inventados por
arreglar + subsistemas enteros ausentes que hay que portar 1:1.

## Lista (orden ganancia/dificultad, de mayor a menor ratio)

| # | Fallo (queja del usuario) | Causa raiz (evidencia) | Dificultad | Ganancia | Estado |
|---|---|---|---|---|---|
| 1 | Render roto de Simurg/Enoshu en gameplay | `rayapp.c:837/976` y `draw_frame_core` eligen bloque `base+dir` directo; el original resuelve con la cadena de fallbacks de `getSetNameDefineIdx @0x6c258` (portada en `paperdoll_state_block_full`) y los bloques attack/death de entry 6/12 estan vacios -> unidad invisible. Repro: `paperdoll ... attack 3 6 6` dice "bloque vacio"; `attack/death` de 12 igual | Baja | Muy alta | **RESUELTO**: `paperdoll_block_frames`/`draw_frame_core` ahora resuelven via `paperdoll_state_block_full`; 3 heroes x 4 estados renderizan; goldens (pixel, scaled, frame) verdes |
| 2 | Overlays inventados: barra de vida de enemigo en texto, FPS, ops, controles | `rayapp.c:1053-1065` dibujan "fase boss hp=..." (la "barra de enemigo inventada"), FPS y ayuda. Nada de eso existe en el original | Baja | Alta | pendiente |
| 3 | HUD 1:1: barras hp/mp/exp con las imagenes reales + nivel del personaje debajo de las barras + ajuste a la resolucion | No existe HUD; el original lo dibuja con `res/img/playing/base_*` + cajas `drawGameUIWidthBox`/`drawGameUIBox`; nivel = u[0x34] del heroe | Media | Alta | pendiente |
| 4 | Seguidores trabados por spawn no propicio | Spawn fijo (12,10)/(10,12) puede caer en tile bloqueado/ocupado; el original suelta via `dropUnit @0x238cc` (espiral 4 bordes radios 1..4) | Baja | Media | pendiente |
| 5 | Sin audio: sin BGM del area, sin SFX de ataque | `sound/*.mp3` existen; `JNI_LoadBGMResource @0x2c398`; MAP_DATA tiene campo de BGM; ataque usa sonidos cargados (`JNI_loadEffectSound @0x2c5bc`) | Media-Baja | Alta | pendiente |
| 6 | NPCs: dialogo generico cuando no encuentra el dialogo; a veces no devuelve el control a Allen | La demo usa UNA escena fija (escena 3) para cualquier NPC; faltan triggers por NPC de capa3/eventos y el lock/unlock del input de lider (pause byte / estado de dialogo) | Media | Alta | pendiente |
| 7 | Sprites de estrella/estela de ataque ausentes | Los ataques disparan efectos (`effect_*` / `playing_*` + bloques 16-19 de animData = anims de skill). Falta hook de efectos de golpe | Media | Media | pendiente |
| 8 | Minimap extensor inventado / minimapa no ajustado | No existe minimapa; el original es `drawMiniMap @0x51098` (caja 200x200 + `drawDetailMiniMap2`) | Media | Media | pendiente |
| 9 | Menu principal inventado con botones de raylib | No existe menu; el original: `drawGameTitle @0x38ee0` (logo con zoom/alpha por fases) + `drawMainMenu @0x39338` (4 opciones con `drawGameUIWidthBox`, sin botones) | Alta | Alta | pendiente |
| 10 | Seleccion de personaje no respeta la original | No existe; original: `drawSelectHero` + `selectHeroTouch @0x4a7b0` (charIdx = seleccion*6) | Alta | Alta | pendiente |
| 11 | Opciones, guardar y cargar partida ausentes | Original: `drawMainMenuOption @0x3d8bc`, `inGameMenuSetSystem*`, `canISave @0x44614`, `JNI_SaveData @0x2c0bc`/`JNI_LoadData @0x2c190`, `specialSave/` | Alta | Media | pendiente |

## Regla de trabajo

- 1 fix por commit; verificar (golden/screenshot PNG headless) ANTES de pasar
  al siguiente; si el fix rompe otro golden, se arregla en el mismo commit.
- Todo 1:1 citando direccion del binario. Solo si es imposible (p.ej. fuente
  de texto del motor), sustituir por lo mas cercano y documentarlo.
