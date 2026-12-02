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
| 6 | NPCs: dialogo generico; no devuelve el control | **RESUELTO (maquina + gate, lote BRAVO 2026-12-01 ~17:00)**: maquina de status 2 portada 1:1 en port/src/dialog.{h,c} (clearDialogVariable @0x5a008, clearDialogBuffer @0x5a71c, nextDialogSetting @0x5a6b8, dialogKeyPressed @0x5abac, rama @0x65cfc) + golden dlgkey (53 checks, constantes re-extraidas del ELF). rayapp.c: gate de input+simulacion con dialogo abierto (rama status 2), cierre via maquina (putEvent(2,6,9,escena)+setGameStatus guardado), flags de escena 0x10EAE4/E8 + close_timer 0x28 de loadDialogBuffer, encadenado de dialogos con generacion (el close no pisa una escena reabierta por el evento). Previamente PARCIAL (auditado): eventos portados (runEvent/checkEvent + searchDialogCheck/eventGateCheck/checkNpcBox), corpus ES 419 escenas, placas NPC (drawNPCName @0x57eb0). Cierre original = `dialogKeyPressed @0x5abac`: clearDialogBuffer + putEvent(2,6,9) + setGameStatusGamePlaying(status guardado al abrir) -> el control vuelve restaurando el status; el port hace clear + putEvent(2,6,9,escena) (sin maquina de status todavia). Suite 49/49 VERDE, build 0 warnings. Repro demo: escena 3 (~7 entradas) cierra y devuelve el control; repro NPC real (a6==2 -> putEvent(2,1)) y re-encadenado del (2,6,9) cubiertos por la maquina (generacion); verificacion visual en captura nativa pendiente | Media | Alta | FIX 4: gate de input en dialogo + repro NPC real + bucle dialogo 1:1 |
| 7 | Sprites de estrella/estela de ataque ausentes | AUSENTE: no hay hook de efectos de golpe. Los ataques disparan efectos (effect_*/playing_*; bloques 16-19 = anims de skill) | Media | Media | localizar el efecto por ataque en el decomp (addHit/commonAct) |
| 8 | Minimap extensor inventado | **RESUELTO y VERIFICADO**: `minimap.c` = drawMiniMap @0x51098 + createDetailMiniMap @0x494e0 + drawDetailMiniMap @0x4d30c, HUD clip 45x45 + overlay con M; overlay verificado con `RAYAPP_MM_OVERLAY=1` (hook de prueba): fondo negro 0x7d full-screen + caja 200x200 centrada (240,160) con borde 0x715c3c medido en los 4 lados; evidencia `docs/evidencia/fix8_overlay_m_canvas.png` | — | — | — |
| 9 | Menu principal inventado | **RESUELTO (texto, lote 2025-11-29)**: regresion de fuente detectada: `fe_draw_uitext` usaba `fs = 12*sy` (24px en 960x640, el DOBLE del original: 6px de canvas) -> los textos de NEW GAME/CONTINUE/SETTINGS/HELP salian desbordados del boton. Fix: `fs = 6*sy` + implementacion de la tabla de align COMPLETA de `GRP_SetAlign @0x7ccaa` en `fe_draw_uitext` y `uitext_draw_canvas` (1/2 centro-x, 3 centro-y, 4/5 centro-x+y, 6/7/8 fondo-y; GL_DrawString usa el mismo convenio via GL_DrawSubImage). Mejoras autorizadas por el usuario: texto de la opcion bajo el cursor en amarillo 0xe7ad60 (pool @ELF 0x22b1c, el mismo del TIP_TEXT de boot; el original no tenia highlight: color unico 0xded7de DAT_00039440), texto centrado en el boton (y+0x10 align 4 original -> centro de glifo 2y+31 vs centro del boton 2y+32, medido con xshot), icono de Facebook QUITADO (open_6/gotoFaceBook via JNI, sin funcion en el port). Verificado con captura X11 real (`ia-read/src/xshot.c`; TakeScreenshot/RLSW devuelve frames mezclados y no sirve); evidencia `docs/evidencia/docs_fix12_mainmenu.png`. **Leccion de metodologia**: los 2 misterios del lote anterior ("desfase vertical +26/+45" y "captura anomala de opciones") eran artefactos de verificacion, no bugs del port: (a) TakeScreenshot/RLSW devuelve contenido mezclado/obsoleto con flip vertical y R/B intercambiados, (b) los scripts de demo (`g_demo_title` frame 15, `g_demo_options` frame 20) cambian de pantalla ANTES de la captura si el frame de corte es tardio, (c) `--png/--shot` desde la raiz del repo deja el canvas NEGRO (assets_root relativo al cwd). Todo documentado en ia-read/ENV.md 7. **RESUELTO (botones)**: `ui_width_box` (mainmenu.c) usaba srcy=0x20 (franja inferior de base_0 con huecos transparentes en toda su anchura, x0..x49); el caso 0xf de `drawGameUIWidthBox @0x71964` hace `p5[1]=0` (sy=0: boton superior y0..31, solo esquinas redondeadas transparentes). Fix aplicado + verificado (banda del boton 0 pasa de 60.5% a 99.3% de relleno continuo; evidencia `docs/evidencia/fix1_botones_title.png`). El resto del menu (BG, texto, navegacion, destinos, SFX) RESUELTO: `port/src/mainmenu.c`: `drawMainMenuBG @0x392b4` (fill 0 + open_0/open_1 escala 3=1.3x); BUG del fondo distorsionado ("el fondo se distorciona tras la animacion del logo") = las dos llamadas `openimgs_get(0/1, &w, &h)` compartian las mismas variables w/h en `draw_main_menu_bg`, por lo que open_0 (322x216) se dibujaba con iw/ih de open_1 (108x108): solo se muestreaba su esquina sup-izq negra en un parche 140x140 detras del globo y el resto quedaba el fill negro. Fix: w0,h0,w1,h1 separados (como boot.c). Verificado: fila de arte puro y=60 diff 0.0 vs titulo; diff restante solo en banner/prompt (boot-only, correctamente ausentes en el menu) y botones (menu-only); evidencia `docs/evidencia/fix9_bg_menu.png`), `drawMainMenu @0x39338` (4 cajas `drawGameUIWidthBox` tipo 0xf con skin base_0: edge 0x1b, slice 0x20, tile 7, strip 0x3c; texto KEY_STR_0..3 color 0xded7de en screenW-0x7e), `mainMenuKey @0x3a324`/`mainMenuTouch @0x3a3d0` con tabla de destinos {8,9,10,11,12} @Ghidra 0x87788 leida del ELF, SFX 0x1b, open_6 (Facebook) via `GRP_DrawImage`. Adaptaciones DOCUMENTADAS: cancel button omitido (solo touch en original; tecla ESC/back -> estado 6), `gotoFaceBook` sin efecto, fuente de sistema sustituida por raylib. Destinos 9/10/11/12 sin port todavia (fallo #11); destino 8 con puente a la seleccion provisional (fallo #10/R2). Nota locale: el original resuelve strings por locale via JNI (`getLocalizedString @0x2cc74`); el port usa la tabla default (ingles) | Media | Alta | R2 (dest 8) y R3 (dest 9/10) |
| 10 | Seleccion de personaje no respeta la original | **RESUELTO (1:1, lote seleccion)**: `port/src/selecthero.{c,h}` = estado 0x17 de gameMenuStatus (jumptable de openPaint @ELF 0x40fd8: drawSelectHero @0x40adc + selectHeroTouch @0x3a7b0 + selectWeaponKey @0x3a938). Secuencia de dibujo exacta (retrato `dialogHead_<sel>.png` anclado abajo-izq + base_49 centrado con vineta real, caja titulo caso 0x11 @0x619e6 nuevo en grp_ui_width_box_case (edge 6, slice 0x14, tile 8, src 0x3c, alpha 0xb2), titulo CHARACTER 0x94a6c4 en (0x69,0x1e), panel drawGameUIBox (SCRWIDTH-0xfa, CY-0x64, 0xdc, 200) caso 0, nombre drawThickString 0xef7d6b (2 draws x+1/x), preview drawUnit top-left en (SCRWIDTH-0x8c, CY-0x14), descripcion HERO_0..2 (HERO_FEATURE_STRING @0x100241 stride 0x9d, extraida del arsc como nums negativos -1..-3) con wrap 0xb4/5 lineas 0xceb67b, flechas base_38/39, dots base_4 sx=(sel==i)?0:6, boton Select caso 0xf + KEY_STR_6). Touch 1:1 (4 zonas closePointToRect al soltar, flechas sin SFX, confirm sin SFX, cancel play(0x1c)); teclado 1:1 (-3/-4 flechas sin SFX, -5 confirm play(0x1b), -0x10 cancel play(0x1c)); entrada al estado 1:1 (case 0x17 @0x2a0b8: sel=0 + retrato 0 + addNewUnit(0)); SFX inventados del prototipo eliminados. Cadena real del motor: NEW GAME -> estado 8 = seleccion de SLOT (drawNewGame @0x4af70, sin port: fallo #11) -> slot vacio -> estado 0x17; cancel de la seleccion vuelve a estado 8 (en el port: menu principal, documentado). Canvas dinamico: en 16:9 el layout se re-ancla a SCRWIDTH/CY y las franjas laterales del overlay se rellenan con el alpha del borde de base_49 (documentado). Verificado --png --screen select 480x320 y 569x320 (match pixel-exacto del retrato con vineta; suite 21/21; regresion opciones/titulo verde); evidencia `docs/evidencia/fix14_select_hero_480.png` / `fix14_select_hero_169.png` | Media | Alta | pendiente: drawNewGame (slots) para el cancel 1:1 |
| 11 | Opciones, guardar y cargar partida ausentes | **GEOMETRIA 1:1 REAL (lote 2025-11-29, quejas: caja pequena/toggles enormes/superpuesto/KEYS inusable)**: la causa raiz era el convenio de anclas: el original ancla las filas por su CENTRO (align 4 de `GRP_SetAlign @0x7ccaa` centra X e Y, y `GL_DrawString` hereda el convenio) mientras el port anclaba por top-left con posiciones inventadas (labels centrados en box_x+0x10 se salian de la caja, toggles en +0x50). Fix: pagina GAME exacta a `drawOptionData @0x3944c` (label centrado en box_x+0x46, toggle 0x46x0x14 centrado en box_x+0xd7, valor centrado en el toggle, filas y=box_y+0x1b+i*0x24 como centros); paginas PORT/KEYS (adicion del port) a 2 columnas con el mismo ritmo 0x24, toggles 0x32 (autorizado: los 0x46 no dejan sitio a 2 columnas en la caja de 0x118), labels a la izquierda en +0x10/+0x9a, toggles centrados en +0x82/+0xf0, valor RESOLUTION sin el prefijo "2x ". Hook de verificacion RAYAPP_OPT_PAGE (pagina inicial fija). Verificado con xshot en las 3 paginas: fill 9-slice en canvas 100..380 x 76..272 (exacto), toggles ritmo 0x24, labels/valores dentro de la caja; suite 21/21; evidencia docs/evidencia/docs_fix13_options_{game,port,keys}.png. **BGM de menus (queja: BGM 0 no arranca) RESUELTO**: `audio_update` (UpdateMusicStream) solo se llamaba en gameplay; en menus el stream nunca avanzaba -> silencio. Fix: audio_update(g_audio) cada frame en la rama de menus de rayapp.c (el BGM 0 lo pide boot case 6 @0x3a1ec). **ESC cerraba el juego (queja 4) RESUELTO**: bug del backend RGFW de raylib 6 (`rcore_desktop_rgfw.c:738`): con exitKey=0 (KEY_NULL) el check `currentKeyState[exitKey]` se dispara con cualquier tecla no mapeada en RGFW_KEYMAP (entradas implicitas a 0) y cierra la ventana con flag sticky (GLFW no lo tiene: usa comparacion key == exitKey). Fix: SetExitKey(KEY_MENU)=5 (tecla Android; RGFW_keyMenu mapea a KEY_KB_MENU=348, ningun teclado fisico genera 5); el boton X sigue cerrando (RGFW_window_shouldClose). **PARCIAL (opciones RESUELTAS)**: menu de opciones portado y verificado — `port/src/settings.{c,h}` (persistencia propia magic "AUOPT", path `$RAYAPP_OPTIONS` o `$HOME/.openaurum_options.bin`; sustitucion DOCUMENTADA del save JNI del original), `port/src/optionsmenu.{c,h}` con 3 paginas: JUEGO 1:1 con `drawMainMenuOption @0x3d8bc` (caja titulo `drawGameUIWidthBox(0,0x14,0x96)`, `drawOptionData @0x3944c` caja 0x118x0xc4, 5 filas step 0x24, toggles 0x46x0x14 con `drawGameUIWidthBox @0x71208` caso 0xf promovida a `grp_ui_width_box`; confirm = optionDataKey @0x3d660: saveOption + play(0x1c) + setGameStatusGameMenu(7); vibracion +vib(500), musica BGM_StopMusic/replay, SFX play(0x1b)) + 5a fila "PORT OPTIONS >" (adaptacion documentada: la 5a fila original era touch-only), pagina PORT (fullscreen, vsync, resolucion 1x-4x, filtro POINT/BILINEAR, volumenes BGM/SFX 0-10, telemetria debug, KEY BINDINGS con captura de tecla), capa de input `sa_pressed/sa_down` sobre settings.keys (defaults raylib: ESC/ENTER/flechas/SPACE/M/E). Verificado headless: render de las 3 paginas, toggles cross-run (persistencia AUOPT), ajuste RESOLUTION "3x 1440x960" (match 0.90 por reconstruccion de glifos), handover titulo->opciones->ESC->menu, suite dorada 21/21, commit fb231a8. Pendiente runtime en maquina del usuario: vsync/fullscreen/cambio de resolucion/filtro en raylib 6 RGFW, captura GetKeyPressed, volumen audible. **UI 1:1 del menu (quejas del usuario: caja generica + toggles desalineados) RESUELTO**: la caja de datos usaba un rectangulo plano (minimap_ui_box) y los toggles el caso 0xf (32px alto) en vez del 0x14 (20px); portados 1:1 `drawGameUIBox @0x71670` + `drawGameUIBase4EdgeBox @0x70ea8` (`grp_ui_box`: 9-slice con skin 30x30 de base_1.png srcx=case*0x1e, corners 10x10 aligns 0/2/6/8, tiles 10px con restos 1px, fill plano 0x040f1f alpha 0xcc) y `drawGameUIWidthBox @0x71964` casos 0xf/0x14 (`grp_ui_width_box_case`: toggles = caso 0x14, edge 10, tile 3, src (0x1e,0x20) de base_0). Bonus: `grp_set_align` corregido a la tabla exacta de `GRP_SetAlign @0x7ccaa` (6=fondo-y, 7=centro-x+fondo-y, 8=der-x+fondo-y; antes 7/8 usaban y-=h/2 y 6 no existia). Verificado headless 3 paginas: toggle 70x20 en (180,103), skin 9-slice con esquinas redondeadas del propio PNG, fill (3,12,24)=0x040f1f@0xcc sobre negro; suite 21/21; evidencia docs/evidencia/fix11b_options_9slice_*.png. **AUN AUSENTE en #11: guardar/cargar partida** (canISave @0x44614, JNI_SaveData @0x2c0bc / JNI_LoadData @0x2c190, specialSave/) | Alta | Media | CONTINUE (load) primero |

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

## Aproximaciones activas (escena intro)

- **Revelado post-teleport (fix F1, M2x)**: tras cs5 (op6 sub1 -> negro) el
  teleport del rec 3 devuelve a playing; el original revela la escena
  gradualmente (~17-18 frames en `videoref/intro.mp4`, refs s93-95: brillo
  3 -> 86), mismo ritmo que el op6 sub0, pero el escritor de ese revelado NO
  esta identificado en .text (los unicos writers de flag @0x89480 / nivel
  @0x89488 son la nueva partida @0x52696-0x526aa, la funcion de estado de
  entrada al mapa @0x5d948-0x5d95e y el op6 @0x356cc; setGameStatusGamePlaying
  @0x5a8c4 y el handler de teleport @0x3639a no tocan el fade). El port aplica
  una aproximacion M2x: tick del sub0 (nivel -= 15 hasta 0, flag=0) cuando no
  hay cutscene activa y el overlay sigue en negro. Unica desviacion del 1:1
  del fix F1; si aparece el escritor real en el decomp, sustituir.

## Cola de la escena intro (prioridad del usuario)

- F2: los 3 heroes del party no deben existir en la escena inicial (solo
  Gordon/Simon/Kirie + cultistas + 3 aldeanos; el lider entra caminando desde
  abajo en cs4 y el teleport del rec 3 lo deja en (13,11)). Seguidores = deuda
  del fallo 4.
- F3: sistema de enemigos y niveles (guia/byte 0x19 de cs5, tablas lado DEX;
  ligado al fallo D: cs5 se dispara por quest en vez de al matar los 3
  esqueletos).
- F4: deleteGroupUnit de cs3 S16-18 (aldeanos -> esqueletos) no elimina la
  unidad del pool/draw.
- F5: HUD siempre visible en cinematicas (verificar contra original).
- F6: posicion de los retratos de dialogo (necesita captura nativa).
- F7: estela del arma no visible jugando (wiring fuera del path demo).

## F4 (diagnostico 30/11 nocturno): aldeanos -> esqueletos de la escena 1

Sintoma: en el port los aldeanos (grupo 212) siguen visibles tras la
explosion de cs5.

Evidencia (sin visual, por logs y asm):
- cs5 = 7 steps: dialogo 6, efecto (op11 sub1, img_b=1), dialogo 7,
  fade-out, setUnitDirection(heroe,4), dialogos 8/9. SIN ops de unidad.
- rec 4 (fin cs3) = 3x GROUP-add grupo 212 (spawnpoints 0/1/2) + cs4.
- rec 2 (guia quest) = quest 13 estado 3 + cs5. Sin GROUP ops.
- rec 3 (fin cs5) = teleport heroe (13,11).
- deleteGroupUnit @0x59088: unicos llamadores = runCutScene @0x354bc (op0
  sub5; cs5 no lo usa) y handler 8 @0x371ee (no hay instrucciones GROUP
  delete en el mapa 1).
- Los 3 esqueletos (char 239) los coloca capa3 desde la carga del mapa y
  quedan en status 3 (traza: f1623 e13[239](225,279) e14[239](261,315)
  e15[239](315,297), st3).

Hipotesis a verificar (PENDIENTE, requiere asm): la activacion/borrado
ocurre en la finalizacion del efecto op11 (0x3591c..0x359e6) o en un cambio
de imagen de los grupos (setUnitImageNumber/createChangePaletteImage). No
cablear nada sin ese analisis (regla: nada inventado).

## F8 (2026-12-02, BRAVO): writeDataLong @ELF 0x496b8 corrompe los bytes con hi < 0

Sintoma: el serializador de longs del original NO escribe el LE64 del par
(lo=r0, hi=r1) cuando el high word es negativo: los bytes 1-7 salen con
mascaras de signo (0xff/0xffff/0xffffff/0xffffffff sumadas a lo, carry en
hi y correcciones -1 por byte cuando hi+C < 0). Ej.: lo=0x89abcdef hi=-1
escribe `ef cc aa 89 00 00 00 00` en vez de `ef cd ab 89 ff ff ff ff`.

Estado: VERIFICADO a nivel instruccion (adds/adcs/bpl en 0x496d2-0x498d4)
y reproducido 1:1 en save_write_data_long (port) + espejo Python
(tests/save_test.py S2L). Para hi >= 0 equivale al LE64 plano (0/100000
vectores aleatorios difieren; self-check de 1000 vectores en el espejo).

Impacto: potencialmente nulo: en extracted/pdc/ NO hay ningun llamador de
writeDataLong (solo INDEX.txt y su propio pdc; los slots 16-18 de saveData
son writeDataInt de 4 bytes @0x5d1xx). Funcion muerta del original; el port
preserva el quirk por fidelidad 1:1 (regla 1 de ORDENES).
