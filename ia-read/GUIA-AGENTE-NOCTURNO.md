# GUIA AGENTE NOCTURNO — open-aurum (port AurumBladeEX → C/Raylib)

Leeme COMPLETO antes de tocar nada. Eres una IA agentica trabajando sola mientras
el usuario (Ansmoun) duerme. **Estas completamente sola: nadie te respondera
preguntas esta noche.** No esperes opiniones ni aprobacion: decide tu, verifica
y avanza. Tu trabajo debe ser reversible, verificado y empujado a GitHub en
trozos pequenos.

---

## 0. Reglas no negociables (en orden de prioridad)

1. **NO INVENTAR NADA.** Cada elemento de UI/render/logica sale del
   pseudocodigo de Ghidra (`extracted/pdc/*.c`) o del desensamblado del .so.
   Cada port cita su direccion. **Prohibido usar primitivas genericas de
   raylib para UI** (DrawRectangle/botones propios): se usan las imagenes y
   renders reales del juego (`extracted/assets/res/...`) con posiciones y
   tamanos reales. Si algo es imposible de portear 1:1 (ej. la fuente de
   texto era la fuente del SISTEMA del telefono via JNI), se adapta lo MINIMO
   y se DOCUMENTA en un comentario junto al codigo.
2. **UN FIX A LA VEZ.** Implementalo, verificalo (seccion 6), actualiza
   `docs/FALLOS.md`/`docs/ROADMAP.md`, commit+push, y SOLO ENTONCES pasa al
   siguiente. Nunca acumules fixes sin verificar.
3. **COMMIT + PUSH cada cambio pequeno.** Trabajo directo en `main` (NO crear
   ramas, NO abrir PRs, NO borrar ramas, NO force-push). 1 fix logico = 1
   commit con mensaje descriptivo (que + direcciones). Push a `origin main`
   INMEDIATAMENTE despues de cada commit.
4. **REGLA DEL 80% DE CONTEXTO:** si tu cuota de contexto rebasa el 80%, haz
   commit + push INMEDIATAMENTE (aunque este a medias, marcalo WIP en el
   mensaje), actualiza la seccion 9 (LOG DEL TURNO) de este archivo con que
   hiciste y que queda a medias, y DETENTE. Es mejor entregar 90% verificado
   que 100% sin verificar.
5. **COMPRUEBA TUS FALLAS ANTES DE COMMITEAR** (seccion 6): suite dorada
   21/21 + UNA captura representativa + verificacion numerica. Si el fix
   rompe un test verde, se arregla en el mismo commit o se revierte. Nunca
   commitees algo que no hayas compilado y probado.
6. Si te atascas >~30 min en algo: revierte al estado verde, anotalo en el
   LOG (seccion 9) y pasa al siguiente item de la lista. NO te quedes dando
   vueltas. NUNCA imprimir/commitear secretos. NUNCA crear repos nuevos.

---

## 1. Que es este juego (contexto que necesitas)

**AurumBladeEX** es un action-RPG (hack&slash con vista isometrica/top-down)
para Android de **OddyArts** (su logo aparece en el arranque). Resolucion
virtual 480x320 (el GLSurface la escalaba al dispositivo). 3 heroes jugables:
**Allen, Enoshu y Simurg** (selección estado 8; paperdoll = sprites compuestos
por equipo). Todo el motor es propio:

- **Lenguaje/plataforma original:** app Android con shell Java + motor nativo
  en C/C++ compilado a **ARM Thumb** en `libGameNDKLIB.so` (NDK), puente via
  **JNI** (locale, save/load, audio). Render con llamadas estilo OpenGL ES
  (capa GRP/GL del motor: SetAlpha/SetColor/SetScale/SetAlign/DrawSubImage).
  Tick de logica a 20 Hz (1 frame = 50 ms, reloj virtual del GLSurface).
- **Sistema de equipo (paperdoll):** slots sword/shield/helmet/armor/boots/
  lefthand/righthand/head/body con `<slot>Data` y `<slot>Image` en
  `extracted/assets/res/` (data binaria + atlas de partes).
- **Mundo:** mapas en `res/mapData/mapData_N.dat` + `res/tileSet/`, objetos
  (`objImage`), capa etc (`etclayerData/Image`), NPCs con dialogos
  (`diaData`, `dialogHead`, corpus traducido ES ya integrado en `port/`),
  cutscenes (`cutsceneData`), eventos por mapa (EDIADATA/JDIADATA/SDIADATA).
- **Combate:** ataques cuerpo a cuerpo (sword), efectos (`img/effect`,
  `img/effects`, `img/particle`, `img/skillicon`), jefes (bossanim/boss.c),
  seguidores (f1 sigue al lider, f2 a f1), muertes, buffs.
- **Audio:** `res/sound/` = MP3; BGM 0..11 (por area) y SFX 12..31.
- **UI:** skins `res/img/base/base_0..50.png` (cajas 9-slice, barras, marcos),
  logos `res/img/open/open_0..6.png`, fuente de texto = fuente del SISTEMA
  del telefono (via JNI `getLocalizedString @0x2cc74`); el port usa la tabla
  default inglesa (`port/src/strtable_data.h`) y la fuente default de raylib.
  Menus: boot (logos/carga/titulo), principal (4 botones + Facebook),
  seleccion de personaje, opciones, save/load, ranking, help.
- **Persistencia:** save/load via JNI (`JNI_SaveData @0x2c0bc`,
  `JNI_LoadData @0x2c190`, `specialSave/` en res).

**El objetivo del proyecto:** trasladar TODO eso a **C legible y modificable**
(renderizado con Raylib), siendo la carpeta `port/` el resultado. `extracted/`
es la referencia sagrada; `port/` es la obra.

## 2. Donde esta cada cosa

```
/workspace/github__Ansmoun__open-aurum/     <- repo (GitHub: Ansmoun/open-aurum, main)
  extracted/
    pdc/          pseudocodigo Ghidra por funcion (FUENTE DE VERDAD)
    assets/res/   assets reales del juego (ver seccion 1)
  port/           el port en C
    src/          codigo del port (tabla abajo)
    build/        binarios CLI por subsistema + rayapp
    Makefile      make rayapp RAYLIB_HOME=... [RAYLIB_LDFLAGS=...]
  tests/          suite dorada (21 tests *_test.py)
  docs/
    FALLOS.md     lista de fallos por ganancia/dificultad (ACTUALIZALA)
    ROADMAP.md    rebanadas R0..R10 (ACTUALIZALA)
    evidencia/    capturas de verificacion (1 por fix)
    contract_*.md contratos de cada subsistema
  ia-read/        LO QUE ESTAS LEYENDO + herramientas de la IA
  tools/          scripts auxiliares (render_map.py, etc.)
```

Binario para RE: `/tmp/apk/lib/armeabi-v7a/libGameNDKLIB.so` (si /tmp se
limpio, regenerar segun `ia-read/ENV.md`). `extracted/pdc/INDEX.txt` (1492
lineas) es el indice de funciones con sus direcciones: BUSCA AHI PRIMERO.

**Convencion de direcciones (CRITICA):**
- Codigo: addr citada en pdc/INDEX = ELF + 0x10000 (espacio Ghidra).
- Datos: espacio Ghidra = ELF vaddr (ej. TIP table Ghidra 0xc4dac = ELF 0xc4dac).
- Las BASES computadas por `dis2.py` (pool+pc) estan en espacio Ghidra:
  restar 0x10000 para leer el ELF crudo con xxd.
- Jump tables thumb: `case_uqi @ELF 0x6e990` (target=ret+2*byte),
  `case_uhi @ELF 0x6e9a4` (halfwords). Base del tbh = insn_addr + 4.
- `dis2.py` siempre en espacio Ghidra y SIEMPRE desensamblando por funcion:
  `python3 ia-read/src/dis2.py <addr_ghidra> [nbytes]` (pip: pyelftools+capstone).
  Anota los literal pools en cada `ldr rX,[pc,...]`. Copia a /tmp/re/ si quieres.
- GOT slots = R_ARM_RELATIVE: contenido = direccion del global.
  Doble `ldr rX,[rX]` = array→elemento.
- `add rX,pc` NO alinea; `ldr rX,[pc,#imm]` SI.

**Mapa de port/src/:**
| archivo | que es |
|---|---|
| rayapp.c | bucle principal raylib: estados APP_BOOT/APP_TITLE/APP_SELECT_HERO/APP_PLAYING, presentacion (canvas 480x320 -> textura x2 = 960x640, TEXTURE_FILTER_POINT) |
| boot.c | arranque 1:1 (R0 HECHA): logos, carga, titulo animado |
| mainmenu.c | menu principal 1:1 (R1): drawMainMenuBG/drawMainMenu/mainMenuKey/mainMenuTouch/ui_width_box |
| grp.c/.h | helpers GRP/GL del motor compartidos (SetAlpha/SetColor/SetScale/SetAlign/DrawSubImage/FillBox) |
| openimgs.c/.h | global 0x11c798: open_0..6.png (BG menu, Facebook); nunca se liberan |
| hud.c | HUD 1:1 (drawWarStat @0x5bfd4, drawHPMPGage @0x37de2) |
| minimap.c | minimapa 1:1 (drawMiniMap @0x51098, createDetailMiniMap, overlay M) |
| paperdoll.c | sprites de personajes (fallbacks de getSetNameDefineIdx @0x6c258) |
| move.c/npc.c/event.c/dialog.c/camera.c | logica decompilada de gameplay |
| unitpool.c/unitstat.c/combat.c/item.c | unidades, stats, combate, items |
| strtable.c + strtable_data.h | strings (ingles, tabla default) |
| uitext.c | lista de textos overlay (UiTextList) |
| audio.c | BGM 0-11 / SFX 12-31 (play @0x68a20) |

## 3. Estado actual (no repitas trabajo)

- **R0 (arranque) HECHA** — commit b5f1b83: logos OddyArts/violencia, carga
  (barra 172->700 px, TIP_TEXT_0), titulo animado por fases, BGM 0.
- **Filtro bilinear eliminado** — commit ec73933 (TEXTURE_FILTER_POINT).
- **R1 (menu principal) HECHA salvo los botones** — commit 925cbbd: BG
  (open_0/open_1 scale 3 = factor 1.3x), 4 cajas widthBox, texto
  KEY_STR_0..3 = NEW GAME/CONTINUE/SETTINGS/HELP color 0xded7de,
  mainMenuKey/Touch con destinos {8,9,10,11,12} @Ghidra 0x87788 (leida del
  ELF), SFX 0x1b, Facebook (open_6), ESC -> estado 6 (boot_reenter_title).
- Suite dorada 21/21 verde al cierre del ultimo commit.
- Fallos #1 (render Simurg/Enoshu) y #8 (minimapa) RESUELTOS.

## 4. Como compilar y correr (sandbox)

```bash
# compilar (raylib 6 ya compilado en /workspace/raylib-src-6):
cd /workspace/github__Ansmoun__open-aurum/port
make rayapp RAYLIB_HOME=/workspace/raylib-src-6 \
  RAYLIB_LDFLAGS="-L/workspace/x11root/usr/lib/x86_64-linux-gnu -lX11 -lXrandr -lXext -lXrender -lGL -lGLX -lGLdispatch -lxcb -lXau -lXdmcp"

# entorno para ventana:
export LD_LIBRARY_PATH=/workspace/x11root/usr/lib/x86_64-linux-gnu
export DISPLAY=:99          # requiere Xvfb arriba (CHECKLIST.md seccion 2)

# captura con ventana real (mismo camino de render que el PC del usuario):
./build/rayapp ../extracted/assets/res --shot out.png 120 --screen title
# captura headless del canvas CPU (sin GL, sin texto overlay):
./build/rayapp ../extracted/assets/res --png out.png 30 --screen title

# handover boot->menu para probar la transicion:
RAYAPP_BOOT_CONFIRM_AT=131 ./build/rayapp ../extracted/assets/res --shot out.png 140
```

En la MAQUINA REAL del usuario (para comandos que le dejes al despertar):
repo `/home/ansmoun/proyectos/open-aurum`, raylib `/home/ansmoun/Descargas/raylib`,
ver `ia-read/MAQUINA-ANSMOUN.md`. Cuando el usuario despierte, dejale en el
LOG (seccion 9) el comando `git pull --rebase origin main` + `make` para bajar
tu trabajo.

## 5. Que ya esta incluido pero FALLA ESTREPITOSAMENTE (inventario honesto)

El port YA TIENE estas features, pero estan rotas/fechas/incompletas. Cuando
trabajes una, NO la reimplementes desde cero si su base es correcta: corrige
la base. Cada una esta en `docs/FALLOS.md` con detalles:

1. **Botones del menu principal** (FIX 1 de esta noche, ver seccion 6.1):
   se ven "desastrosos" porque `ui_width_box` (mainmenu.c) toma la piel de la
   franja inferior de base_0 (y32..55) con `srcy=0x20`, pero el caso 0xf del
   binario usa `p5[1]=0` (boton superior y0..31). La franja inferior tiene
   huecos transparentes en x30/x49 que los tiles cruzan.
2. **Overlays inventados (#2)** — rayapp.c ~1838-1854: DrawFPS, "Lv HP MP"
   duplicado, linea "mapa 0 cam=... hp=..." (la "barra de vida de enemigo"
   que el usuario llama inventada), item_msg, combat_msg, "objdraw ops",
   linea de controles. NADA de eso existe en el original: quitar (lo de debug
   detras de F1).
3. **HUD sin nivel (#3)** — las barras de vida/mana/exp se renderizan bien
   pero falta el nivel del personaje debajo (u+0x90 ya se calcula; el texto
   solo sale por la capa de ventana, no en el canvas).
4. **HUD/mapa no ajustados a pantalla (#3, queja del usuario)** — revisar
   anclajes del HUD (warstat/minimapa) contra el original (drawWarStat usa
   screenW/screenH reales).
5. **Seguidores trabados (#4)** — spawn no propicio; la cadena real (f1 ->
   lider, f2 -> f1, spawns de loadMap @0x35b6c) ya esta portada; falta
   validacion runtime larga (RAYAPP_TRACE=1).
6. **BGM por area incorrecto (#5)** + **sin sonido de ataques**: hoy solo
   BGM 0 fijo. El original: `runSound @0x68ad0` + `startSound @0x68a94` con
   id por area; SFX de ataque/impacto por portar.
7. **NPCs (#6)** — sueltan dialogos pero a veces NO devuelven el control de
   Allen (hay que cerrar y reabrir) y los que no encuentran dialogo lanzan
   uno generico. Auditar unlock del input al cerrar dialogo y el fallback.
8. **Estrellas/estelas de ataque (#7)** — los ataques del original llevan
   sprites de estrella/estela (`img/effect(s)`, `img/particle`); no hay hook
   de efectos de golpe (addHit/commonAct).
9. **Seleccion de personaje (#10, R2)** — hay un `select_draw` provisional
   que NO respeta la original (queja: "escupitajo"); hay que portear
   `drawSelectHero @0x50adc` + `selectHeroTouch @0x4a7b0` 1:1.
10. **Opciones / guardar / cargar (#11, R3)** — ausentes:
    `drawMainMenuOption @0x3d8bc`, `inGameMenuSetSystem*`, `canISave @0x44614`,
    `JNI_SaveData @0x2c0bc` / `JNI_LoadData @0x2c190`. Los destinos 9/10/11/12
    del menu principal hoy no hacen nada.

## 6. Orden de trabajo (avanza en este orden; NO esperes a nadie)

1. **FIX botones del menu** — RE ya hecho, ver seccion 5.1. Cambiar
   `srcy` de `0x20` a `0` en las 3 fases de `ui_width_box()` (mainmenu.c).
   Verificar el boton contra el boton superior de base_0.png (cap izq
   redondeado, relleno continuo sin huecos). Si el cap derecho no cuadra
   visualmente, re-verificar el desensamblado de `drawGameUIWidthBox @0x71964`
   y `drawGameUIBaseWidthBox @0x71208` y documentar lo que el binario diga.
2. **FALLO #2 — quitar overlays inventados** (seccion 5.2). Ganancia alta,
   dificultad baja.
3. **FALLO #3 — nivel bajo las barras + ajuste a pantalla del HUD/mapa.**
4. **R2 / FALLO #10 — seleccion de personaje 1:1** (`drawNewGame @0x4af70`
   es el estado 8; consume #10). El destino NEW GAME (dest=8) ya puentea a
   APP_SELECT_HERO en rayapp.c.
5. **FALLO #5 — BGM por area + SFX de ataque** (`runSound @0x68ad0`).
6. **FALLO #6 — NPCs: unlock de control + dialogo generico.**
7. **R3 — opciones 1:1** (`drawMainMenuOption @0x3d8bc` + su jumptable) y
   ADEMAS el usuario AUTORIZO anadir opciones PROPIAS del port: V-Sync
   (FLAG_VSYNC_HINT), ventana/fullscreen, escala/filtro, mapeo de controles.
   Marca en el menu que opciones son del original y cuales son del port.
8. **FALLO #7 — estrellas de ataque** (hook de efectos: addHit/commonAct).
9. **FALLO #11 — CONTINUE (load) primero, luego save** (`canISave @0x44614`).
10. **FALLO #4 — seguidores** con RAYAPP_TRACE + capturas largas.
11. Despues: continuar el ROADMAP (R4+ historia/cutscenes) y lo que quede en
    FALLOS.md, en orden ganancia/dificultad, rebanada por rebanada.

## 7. Verificacion (asi se evitan los "por cada avance se rompen 7 cosas")

1. **Suite dorada SIEMPRE antes de commit:**
   ```bash
   cd /workspace/github__Ansmoun__open-aurum
   for t in tests/*_test.py; do python3 $t >/dev/null 2>&1 || echo "FALLA: $t"; done
   ```
   Debe seguir 21/21. Si tu fix rompe un test, arreglalo o revierte.
2. **UNA captura representativa por fix (NUNCA por-frame):** `--shot` o
   `--png`, verificada NUMERICAMENTE (PIL/numpy: bbox de contenido, zonas
   esperadas encendidas, valores de color) + maximo 1-2 `analyze_image`
   puntuales. Guardarla en `docs/evidencia/` con nombre descriptivo y
   commitearla.
3. **TRAMPA CRITICA del sandbox — `--shot` sale VOLTEADO verticalmente.**
   rlsw (GL por software) entrega el framebuffer con origen arriba-izquierda
   y raylib vuelve a hacer flip-Y: las capturas de ventana salen invertidas.
   Verificado con experimento aislado. Es ARTEFACTO DEL SANDBOX: en la GPU
   real del usuario la imagen es correcta. NO "arregles" el port por esto.
   Para analizar un --shot: `im.transpose(Image.FLIP_TOP_BOTTOM)` con PIL.
   Para logica del canvas usa `--png` (sin flip, pero sin texto overlay).
   ADEMAS (2025-11-29): el `--shot` sale con CANALES R/B INTERCAMBIADOS
   (artefacto de captura rlsw; ver ENV.md seccion 7). Para comparar colores,
   intercambia R<->B del PNG.
4. **Para bugs de render:** dump del canvas en modo ventana (temporal, con
   getenv, BORRARLO antes del commit), o comparar `--png` vs `--shot`
   des-flipeado: si el canvas esta bien y el shot no, es presentacion; si
   ambos mal, es tu codigo de dibujo.
5. **Para bugs de logica:** repro minimo por CLI del subsistema
   (`port/build/hud|paperdoll|map|move|npc|...`, ver port/Makefile) + tests.
6. **Regla anti-alucinacion visual:** el analizador de imagenes ALCUCINA con
   pixel art pequeno (ej. leyo "cirilico" en la fuente de 12px). Confirmar
   SIEMPRE con crops ampliados + medicion numerica de pixeles.
7. **RE cuando el pdc no alcanza:** `python3 ia-read/src/dis2.py <addr_ghidra> [nbytes]`;
   leer tablas de datos con xxd sobre el ELF (espacio ELF = Ghidra - 0x10000
   para codigo, vaddr para datos).

## 8. Trampas y lecciones acumuladas (leer TODAS)

- **--shot volteado en sandbox** (seccion 7.3). No "arreglar". ADEMAS sale con
  canales R/B intercambiados (artefacto de captura rlsw, ENV.md 7).
- **screenW (0x1ec190) en el original = ancho virtual real del dispositivo**
  (alto fijo 320, ancho por aspect): los UI se anclan a screenW-0xfa/-0xe2/-0x1f.
  El port usa canvas 480x320 fijo (ventana 3:2 => 480, coincide en sandbox);
  para aspect distinto habria que hacer virtualW dinamico (PENDIENTE, fallo #3).
- **audio_init NULL sin dispositivo = NORMAL** (degrada a silencio). No arreglar.
- **argv**: parseo desde i=2 (argv[1] = assets_root).
- **--png/--shot con --screen title|select**: el frame counter avanza en el
  TOP del bucle (las ramas de menu hacen `continue`).
- **GRP semantica ya portada (grp.c) — reusar, no reimplantar:**
  SetScale(n)=n*0.1+1.0 (ojo: "scale 3" = 1.3x); SetAlign @0x7ccaa
  (1->x-=w/2; 2->x-=w; 3->y-=h/2; 4/5->x-=w/2,y-=h/2; 7->ambos; 8->x-=w,y-=h/2;
  0/-1->no-op); DrawSubImageEX aplica scale a w/h (trunc) + align + reset
  alpha=255/scale=1.0; mezcla out=src*A+dst*(1-A), A=alpha_img x g_alpha;
  muestreo con clamp GLES.
- **fe_draw_uitext** se llama en el camino de ventana (texto overlay raylib,
  coords canvas x2, 12px). Headless NO rasteriza el UiTextList: no confundir
  "no aparece en --png" con "no existe".
- **res/font.dat NO es una fuente**: son glifos de cajas UI (5x304). No usar como TTF.
- **strtable = ingles** (`strtable_data.h`); el "ruso" fue alucinacion visual.
  Locale real via JNI `getLocalizedString @0x2cc74` (nota en FALLOS #9).
- **El Boot persiste** (g_boot no se libera en el handover): se reusa en
  `boot_reenter_title` al volver atras desde el menu. No liberarlo.
- **openimgs nunca se liberan** (globals del original).
- **raylib 6** en sandbox y en la maquina del usuario. Compatibilidad verificada.
- **stb_image doble**: raylib y el port incrustan ambos stb; el Makefile usa
  `-Wl,--allow-multiple-definition` (no quitarlo).
- **Los globals del motor son globales en el port tambien** (cursor 0x10edf0,
  struct UIBaseBox 0x11c8b4, openimgs 0x11c798, game_play_status,
  set_game_status_game_menu, etc.): no convertirlos en locals si el original
  los persiste entre estados.

## 9. LOG DEL TURNO (actualizar con cada fix)

- [Sesiones anteriores] R0 boot 1:1 (b5f1b83), filtro POINT (ec73933), R1 menu
  1:1 (925cbbd), guia nocturna (5f8f62b). Suite 21/21.
- [Sesion actual] FIX 1 botones del menu: ui_width_box srcy 0x20->0 (caso 0xf,
  p5[1]=0); banda boton 0 60.5%->99.3% relleno; evidencia
  docs/evidencia/fix1_botones_title.png; FALLOS #9 RESUELTO.
- [Sesion actual] FIX 3 (parte 1) texto HUD: fe_draw_uitext ahora tambien en la
  rama APP_PLAYING (antes solo menu -> nombre/Lv invisibles jugando); texto
  "Lv 1" + nombre verificados por pixel-diff (color 0x009cff capturado =
  0xff9c00 con R/B de captura intercambiados); FALLOS #3 parcial.
- [Sesion actual] NUEVO GOTCHA: --shot sale ademas con R/B intercambiados
  (artefacto rlsw, documentado en ENV.md 7).
- [Sesion actual] Overlay M del minimapa VERIFICADO (FALLOS #8 cerrado del todo):
  hook RAYAPP_MM_OVERLAY=1 en rayapp.c (solo pruebas); --png: fondo 0x7d +
  caja 200x200 centrada con borde 0x715c3c en los 4 lados; evidencia
  docs/evidencia/fix8_overlay_m_canvas.png.
- [Sesion actual] RE R2 INICIADO (NO commit de codigo): drawSelectHero @0x50adc
  desensamblado completo (dis2.py reconstruido en ia-read/src/ con
  capstone+pyelftools). Constantes resueltas: r4 base = 0x89eb4 (Ghidra);
  r5 = *(0x1ec190)=screenW, r6 = *(0x1ec184)=screenH/2=160; caja preview
  drawGameUIBox @0x71670 (skin global base_imgs 0x11c7b4, edge 0xa,
  strip/slice 0x1e, src(0,0), alpha=rand()%33, color 0x040f1f, caso 0);
  widthBox caso 0x11 (titulo): edge 6, slice/strip 0x14, tile 8, src(0x3c,0),
  alpha 0xb2, color 0x172a39; caso 0x10: edge 0xe, slice 0x16, strip 0x1e,
  tile 6; bg select: GRP_DrawImage(*(*(0x798bc)), 0, *(0x1ec18c), 6, 1)
  (anclado abajo; imagen del global 0x11085c, WRITER SIN IDENTIFICAR);
  flechas = *(base_imgs+0x98)/(+0x9c) en (screenW-0xe1, screenH/2+0x46) y
  (screenW-0x37, ...); 3 puntos drawSubImage desde base_imgs+0x10, 6x6,
  offset src 6 si no seleccionado, paso 0xf desde screenW-0xa4;
  texto descripcion: drawSimpleText @0x722ac (tabla *(0x798c0)?? revisar,
  stride 0x9d, ancho 0xb4, 5 lineas?); nombre: drawThickString @0x71e82
  (tabla *(0x797a4), stride 0x10); decision abajo: widthBox caso 0xf
  (screenW-0xf0, screenH/2+0x6e, 200) + GL_DrawString @str+pc.
  FALTA: identificar bg global 0x11085c y tablas de textos; portear
  drawThickString/drawSimpleText/drawUnit/drawCancelButton;
  selectHeroTouch 1:1 (pdc completo ya leido: flechas izq/der 0x28x0x28,
  boton abajo 200x0x20 -> setLoadType(1), cancel (screenW-0x1f,0,0x1f,0x1f)
  -> setGameStatusGameMenu(8)+play(0x1c)).
- [Sesion actual] FIX 2 overlays inventados (rayapp.c): DrawFPS/LvHPMP/mapa
  cam/objdraw/item_msg/combat_msg/controles detras de F1 (debug); caja de
  dialogo de ventana CONSERVADA (sustitucion de fuente documentada);
  pixel-diff vs binario pre-fix: evidencia docs/evidencia/fix2_sin_overlays_play.png;
  FALLOS #2 RESUELTO.
- [Sesion actual] ENTORNO reconstruido desde cero (x11root + raylib6 rlsw +
  Xvfb + pip pillow/numpy/pyelftools/capstone): suite 21/21, smoke test OK.
  OJO: PIL/numpy/pyelftools/capstone se instalan con pip3 --user (se pierden
  entre sesiones, ~1 min reinstalar).
- [Pendiente al iniciar este turno] FIX botones (seccion 5.1): ui_width_box
  usa srcy=0x20 y debe ser srcy=0 (caso 0xf). Evidencia: huecos transparentes
  en base_0 franja inferior x30/x49 cruzados por tiles/caps. (HECHO, ver arriba)
- [Sesion actual] MAP_DATA CONFIRMADA byte a byte: vaddr ELF 0xbe2d6 = file
  offset 0xbd2d6 (v2o: -0x1000 en la 2a LOAD 0x790c4->0x780c4); el test
  gamedata_test ya la validaba por simbolos. Campo +0x12 = id BGM (s16,
  rango -1..11; unicos {1,4,5,6,7,10,11} en los 278 mapas). Los campos
  0x89324/0x89508 de combat.h NO son de arma: 0x89324 = ptr al short id de
  mapa actual, 0x89508 = MAP_DATA (resetstat.c:71 lo usa igual).
- [Sesion actual] FALLO #5 (pieza a) BGM por area 1:1: play2 @0x68b64
  replicado en rayapp.c (contador de setGameStatusGamePlaying caso 1
  @0x5a8c4, 0x14 ticks, gates g_dlg_open = flags 0x89844/0x89840 de
  loadDialogBuffer @0x5a77c, tipo 1 = campo); audio_get_bgm nuevo
  (BGM_GetSoundNumber @0x7c168); BGM provisional 0 eliminado. Runtime:
  "play2: BGM 4 del mapa 0 (tick 21)" con RAYAPP_TRACE=1; evidencia
  docs/evidencia/fix5a_bgm_mapa4_play.png; suite 21/21.
- [Sesion actual] FALLO #5 (pieza b) SFX 0xc espada instakill 1:1: hook
  play_sound en CombatEnv cableado a audio_play_sfx; tablas renombradas
  weapon_* -> cur_map_id_ptr (0x89324) / map_data_tbl (0x89508) y CABLEADAS
  en rayapp (&g_cur_map + MAP_DATA; el original comprueba el TIPO DE MAPA
  6, no de arma; normalHitUnit @0x61634 usa el mismo ptr: mapa != 1 ->
  game over). FIX UB latente: main.c modo CLI move no inicializaba los
  hooks on_* de MoveEnv (garbage de stack saltaba a direcciones invalidas;
  memset 0). Suite 21/21.
- [Sesion actual] FALLO #5 (pieza c) SFX de inicio de ataque enemigo 1:1
  (drawUnitEffect @0x6b464, rama param_4 == 0xffffffff): pass por frame
  sobre el pool en rayapp; boss kind 0xa con s32@0x14 < 1 -> play(0x1a)
  (latch 0x12c420), resto enemigos a6==1 -> play(0x19) (latch 0x12c320);
  frame_ac s16@0xac == 2 dispara, == 3 resetea; unidades nuestras (a6==0)
  sin SFX (el original no tiene swing del jugador). Dormido hasta que la
  IA de enemigos porte ataques (M2b). FALLO #5 nucleo RESUELTO (FALLOS.md
  actualizado; deuda: spawn SFX 0x1f/0x18 y golpes 0xd/0xe/0xf M2b).
- [Sesion actual] FALLO #6 AUDITADO (sin fix, para el siguiente turno):
  (1) Cierre 1:1 en el original = dialogKeyPressed @0x5abac: keys
  -5/0x23/0x35/0x84 avanzan (nextDialogSetting @0x5a6b8); al fin ->
  clearDialogBuffer + putEvent(2,6,9) + setGameStatusGamePlaying(status
  GUARDADO al abrir): el control vuelve restaurando el status de juego
  anterior; el port ya hace clear (g_dlg_open = 0) + putEvent(2,6,9,escena)
  pero NO tiene maquina de status que restaurar (ok mientras solo exista
  APP_PLAYING). (2) REPRO con demo scriptado (4 E en frames 80-110): escena
  3 tiene ~7 entradas -> 4 E NO la cierran; con E continuo (cada 5 frames)
  cierra y REABRE con el siguiente E: el control SÍ vuelve en el demo; el
  fallo del usuario requiere repro con NPC REAL (a6==2 -> putEvent(2,1) ->
  searchDialogCheck) y auditar si la cadena (2,6,9) post-cierre re-encadena
  dialogo/cutscene. (3) GAP detectado: el port NO bloquea el input de
  movimiento mientras g_dlg_open (el original cambia de status al abrir via
  loadDialogBuffer y el bucle pasa a dialogTouch/dialogKeyPressed):
  portear el gate de input + el bucle de dialogo es la mitad principal del
  fix del #6. Demo scriptado temporal usado para el repro REVERTIDO (no
  commiteado).
- (agrega aqui una linea por fix completado esta noche, con commit hash)
