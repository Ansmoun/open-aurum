# FALLOS de la demo actual (ordenados por ganancia/dificultad)

**Baseline re-escaneado (post-fusion):** `main` = 4f0c5d3 + sesiones 6-13 de la
rama `dialogos-es` (eventos/NPCs/combate/movimiento/HUD/minimapa/strtable/audio/
titulo/seleccion) + FIX 1. Suite de tests: 21/21 verdes. Capturas headless
(`rayapp --png`, sin GL) en `docs/evidencia/` cuando aplica.

Principio: nada inventado; 1:1 con el binario salvo imposibilidad justificada
(p.ej. GL_DrawString @0x7c414 del original crea texturas con la fuente del
SISTEMA via GL_CreateTextTexture; el port usa la fuente por defecto de raylib
como sustitucion documentada — no es un invento de composicion).

## Lista (orden ganancia/dificultad, de mayor a menor ratio)

| # | Fallo (queja del usuario) | Estado tras re-escaneo | Dificultad | Ganancia | Siguiente paso |
|---|---|---|---|---|---|
| 1 | Render roto de Simurg/Enoshu en gameplay | **RESUELTO** (commit 0da7e4a): `paperdoll_block_frames`/`draw_frame_core` ahora resuelven el bloque con la cadena de fallbacks de `getSetNameDefineIdx @0x6c258`; 3 heroes x 4 estados renderizan; goldens verdes | — | — | hecho |
| 2 | Overlays inventados: "barra de vida de enemigo" en texto, FPS, ops, controles | **RESUELTO**: DrawFPS, "Lv HP MP", "mapa 0 cam=...", item_msg, combat_msg, "objdraw ops" y linea de controles ahora solo visibles con F1 (debug); normal = solo el HUD real (drawWarStat canvas + UiTextList). Verificado por pixel-diff contra binario pre-fix (zonas de overlay limpias); evidencia `docs/evidencia/fix2_sin_overlays_play.png`. La caja de dialogo de ventana se CONSERVA (sustitucion documentada de la fuente de sistema) | Baja | Alta | — |
| 3 | HUD: barras sin nivel debajo / no ajustadas a pantalla | **PARCIAL RESUELTO (texto)**: `fe_draw_uitext` no se llamaba en la rama APP_PLAYING (solo en menu) -> nombre y "Lv" de `drawWarStat @0x5bfd4` invisibles jugando. Fix: rasterizar la UiTextList en la capa de ventana tambien jugando (sustitucion de fuente documentada); verificado por pixel-diff (texto "Lv 1" + nombre aparecen; evidencia `docs/evidencia/fix3_hud_texto_play.png`). Anclaje: el canvas virtual 480x320 llena la ventana 1:1, screenW/screenH = 480/320 como el original a esa resolucion. PENDIENTE: decidir si el texto del nivel debe ir al canvas CPU (--png no lo rasteriza) | Baja | Alta | — |
| 4 | Seguidores trabados por spawn | PARCIAL: cadena real portada (f1->lider, f2->f1), spawns de capa3 reales (loadMap @0x35b6c), movimiento decompilado con tests (move_test verde). Falta validacion runtime larga | Baja | Media | traza RAYAPP_TRACE + captura larga; si se traba, repro y fix |
| 5 | Sin audio / BGM del area incorrecto | **RESUELTO (nucleo)**: `audio.c` (BGM 0-11, SFX 12-31, play @0x68a20). **BGM por area 1:1**: `play2 @0x68b64` (via `paintGame2 @0x32ec4`) replicado: contador de `setGameStatusGamePlaying caso 1 @0x5a8c4`, 0x14 ticks, gates de dialogo 0x89844/0x89840 (-> `g_dlg_open`), `play(MAP_DATA[mapa*0x24+0x12], 1)` si `BGM_GetSoundNumber @0x7c168 < 0`; runtime: `play2: BGM 4 del mapa 0 (tick 21)`, evidencia `docs/evidencia/fix5a_bgm_mapa4_play.png`. **SFX de ataque armados 1:1**: 0x1a boss / 0x19 enemigos con latches globales de `drawUnitEffect @0x6b464` (frame_ac 2 dispara, 3 resetea; a6==1; dormido hasta que la IA de enemigos porte ataques, M2b); 0xc muerte por espada en `hitSwordAttack @0x63f04` via hook `play_sound` (check = TIPO DE MAPA 6, no arma; tablas 0x89324/0x89508 corregidas y cableadas). Deuda: SFX de spawn 0x1f/0x18 (`checkMoreFieldSpawn`), golpes 0xd/0xe/0xf (`hitWeaponAttack @0x6340c`, M2b) | Media-Baja | Alta | deuda M2b: IA de ataque enemigo + arma del lider (0xd/0xe/0xf) |
| 6 | NPCs: dialogo generico; no devuelve el control | PARCIAL (auditado): eventos portados (runEvent/checkEvent + searchDialogCheck/eventGateCheck/checkNpcBox), corpus ES 419 escenas, placas NPC (drawNPCName @0x57eb0). Cierre original = `dialogKeyPressed @0x5abac`: clearDialogBuffer + putEvent(2,6,9) + setGameStatusGamePlaying(status guardado al abrir) -> el control vuelve restaurando el status; el port hace clear + putEvent(2,6,9,escena) (sin maquina de status todavia). GAP: el port no bloquea el input de movimiento con dialogo abierto. Repro demo: escena 3 (~7 entradas) cierra y devuelve el control; falta repro con NPC real (a6==2 -> putEvent(2,1)) y auditar re-encadenado del (2,6,9) | Media | Alta | FIX 4: gate de input en dialogo + repro NPC real + bucle dialogo 1:1 |
| 7 | Sprites de estrella/estela de ataque ausentes | AUSENTE: no hay hook de efectos de golpe. Los ataques disparan efectos (effect_*/playing_*; bloques 16-19 = anims de skill) | Media | Media | localizar el efecto por ataque en el decomp (addHit/commonAct) |
| 8 | Minimap extensor inventado | **RESUELTO y VERIFICADO**: `minimap.c` = drawMiniMap @0x51098 + createDetailMiniMap @0x494e0 + drawDetailMiniMap @0x4d30c, HUD clip 45x45 + overlay con M; overlay verificado con `RAYAPP_MM_OVERLAY=1` (hook de prueba): fondo negro 0x7d full-screen + caja 200x200 centrada (240,160) con borde 0x715c3c medido en los 4 lados; evidencia `docs/evidencia/fix8_overlay_m_canvas.png` | — | — | — |
| 9 | Menu principal inventado | **RESUELTO (botones)**: `ui_width_box` (mainmenu.c) usaba srcy=0x20 (franja inferior de base_0 con huecos transparentes en toda su anchura, x0..x49); el caso 0xf de `drawGameUIWidthBox @0x71964` hace `p5[1]=0` (sy=0: boton superior y0..31, solo esquinas redondeadas transparentes). Fix aplicado + verificado (banda del boton 0 pasa de 60.5% a 99.3% de relleno continuo; evidencia `docs/evidencia/fix1_botones_title.png`). El resto del menu (BG, texto, navegacion, destinos, SFX) RESUELTO: `port/src/mainmenu.c`: `drawMainMenuBG @0x392b4` (fill 0 + open_0/open_1 escala 3=1.3x); BUG del fondo distorsionado ("el fondo se distorciona tras la animacion del logo") = las dos llamadas `openimgs_get(0/1, &w, &h)` compartian las mismas variables w/h en `draw_main_menu_bg`, por lo que open_0 (322x216) se dibujaba con iw/ih de open_1 (108x108): solo se muestreaba su esquina sup-izq negra en un parche 140x140 detras del globo y el resto quedaba el fill negro. Fix: w0,h0,w1,h1 separados (como boot.c). Verificado: fila de arte puro y=60 diff 0.0 vs titulo; diff restante solo en banner/prompt (boot-only, correctamente ausentes en el menu) y botones (menu-only); evidencia `docs/evidencia/fix9_bg_menu.png`), `drawMainMenu @0x39338` (4 cajas `drawGameUIWidthBox` tipo 0xf con skin base_0: edge 0x1b, slice 0x20, tile 7, strip 0x3c; texto KEY_STR_0..3 color 0xded7de en screenW-0x7e), `mainMenuKey @0x3a324`/`mainMenuTouch @0x3a3d0` con tabla de destinos {8,9,10,11,12} @Ghidra 0x87788 leida del ELF, SFX 0x1b, open_6 (Facebook) via `GRP_DrawImage`. Adaptaciones DOCUMENTADAS: cancel button omitido (solo touch en original; tecla ESC/back -> estado 6), `gotoFaceBook` sin efecto, fuente de sistema sustituida por raylib. Destinos 9/10/11/12 sin port todavia (fallo #11); destino 8 con puente a la seleccion provisional (fallo #10/R2). Nota locale: el original resuelve strings por locale via JNI (`getLocalizedString @0x2cc74`); el port usa la tabla default (ingles) | Media | Alta | R2 (dest 8) y R3 (dest 9/10) |
| 10 | Seleccion de personaje no respeta la original | PARCIAL: `select_draw` (drawSelectHero @0x50adc) con paperdoll real y charIdx=sel*6 (selectHeroTouch @0x4a7b0). Captura headless: preview central correcto, faltan etiquetas/nombres de la original | Media | Alta | comparar con drawSelectHero y ajustar 1:1 |
| 11 | Opciones, guardar y cargar partida ausentes | AUSENTE: drawMainMenuOption @0x3d8bc, inGameMenuSetSystem*, canISave @0x44614, JNI_SaveData @0x2c0bc / JNI_LoadData @0x2c190, specialSave/ | Alta | Media | port por partes: CONTINUE (load) primero |

## Regla de trabajo

- Trabajo directo en `main` (decision del usuario); 1 fix por commit.
- Verificar (golden/screenshot headless) ANTES de pasar al siguiente; si el fix
  rompe otro golden, se arregla en el mismo commit.
- Todo 1:1 citando direccion del binario. Solo si es imposible, sustituir por
  lo mas cercano y documentarlo (ej.: fuente de texto = fuente del sistema
  en el original -> fuente default de raylib, comentario en el codigo).

## Herramientas del sandbox (para reproducibilidad)

- raylib 5.5 compilado en `/workspace/raylib-src`; raylib 6.2 (rgfw + rlsw
  software) en `/workspace/raylib-src-6` (el usuario usa raylib 6:
  compatibilidad verificada, ver docs/ROADMAP.md).
- Stack X11/GL local (sin root) en `/workspace/x11root` (dpkg -x de .deb).
- Este sandbox NO tiene GLX (el modulo glx de Xvfb no se puede cargar sin
  root) -> `InitWindow` con GLFW falla. Por eso existe `rayapp --png
  out.png N [--screen title|select|play]`: captura 100% headless del canvas
  por software (verificacion). `--shot` TAMBIEN funciona headless ahora: con
  raylib 6 + backend RGFW + rlsw (renderer OpenGL por software) la ventana
  renderiza en CPU sin GLX; requiere 2 parches locales a raylib (no del
  repo): timeout en `RGFW_waitForShowEvent_X11` y no pedir contexto GLX en
  modo software (detalles en docs/ROADMAP.md).
