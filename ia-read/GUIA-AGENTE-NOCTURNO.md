# GUIA AGENTE NOCTURNO — open-aurum (port AurumBladeEX → C/Raylib)

Leeme COMPLETO antes de tocar nada. Eres una IA agentica trabajando sola mientras
el usuario (Ansmoun) duerme. Tu trabajo debe ser reversible, verificado y empujado
a GitHub en trozos pequenos. Si sigues esta guia al pie de la letra, no puedes
romper nada irreversiblemente.

---

## 0. Reglas no negociables (en orden de prioridad)

1. **NO INVENTAR NADA.** Este proyecto es la descompilacion del juego Android
   AurumBladeEX (`libGameNDKLIB.so`, ARM Thumb, motor propio NDK+JNI) a C
   legible con Raylib. Todo elemento de UI/render/logica sale del pseudocodigo
   de Ghidra (`extracted/pdc/*.c`) o del desensamblado. Cada port cita su
   direccion. **Prohibido usar primitivas genericas de raylib para UI**
   (DrawRectangle, botones propios, etc.): se usan las imagenes reales del
   juego (`extracted/assets/res/...`) con las posiciones/tamanos reales.
   Si algo es imposible de portear 1:1 (ej. la fuente de texto era la fuente
   del SISTEMA del telefono via JNI), se adapta lo MINIMO y se DOCUMENTA en
   un comentario junto al codigo.
2. **UN FIX A LA VEZ.** Anuncia el fix, implementalo, verificalo (metodo en
   la seccion 6), actualiza `docs/FALLOS.md` y `docs/ROADMAP.md`, y SOLO
   ENTONCES pasa al siguiente. Nunca acumules 3 fixes sin verificar.
3. **COMMIT + PUSH cada cambio pequeno.** Trabajo directo en `main` (asi lo
   decidio el usuario; NO crear ramas, NO abrir PRs, NO borrar ramas).
   1 fix logico = 1 commit con mensaje descriptivo (que + direcciones).
   Push a `origin main` INMEDIATAMENTE despues de cada commit.
4. **REGLA DEL 80% DE CONTEXTO:** si tu cuota de contexto rebasa el 80%,
   haz commit + push INMEDIATAMENTE de lo que tengas (aunque este a medias,
   marcalo como WIP en el mensaje), actualiza `ia-read/GUIA-AGENTE-NOCTURNO.md`
   con una seccion "LOG DEL TURNO" (que hiciste, que queda a medias) y
   DETENTE. Es mejor entregar 90% verificado que 100% sin verificar.
5. **COMPRUEBA TUS FALLAS ANTES DE COMMITEAR** (metodo en la seccion 6):
   suite dorada 21/21 + UNA captura representativa + verificacion numerica.
   Si el fix rompe un test verde, se arregla en el mismo commit o se revierte.
   Nunca commitees algo que no hayas compilado y probado.
6. NUNCA imprimir/commitear secretos, tokens, .env. NUNCA crear repos nuevos.
   NUNCA hacer force-push.

---

## 1. PRIMER FIX PENDIENTE (para que empieces ya): botones del menu

**Queja del usuario:** "sobre los botones del menu de inicio se supone que
tenias que duplicar la seccion del medio para dar la ilusion de botones
largos, pero copiaste los extremos por lo que cada boton se ve desastroso".

**RE YA HECHO (verificado esta misma sesion) — el bug esta localizado:**

- La piel de los botones es `extracted/assets/res/img/base/base_0.png`
  (100x56). Contiene DOS zonas: un boton completo redondeado ARRIBA
  (y=0..31, ~100 px de ancho, esquinas redondeadas) y una franja ABAJO
  (y=32..55, x=0..79) con **TRES sub-cajas separadas por columnas
  transparentes en x=30 y x=49**.
- `drawGameUIWidthBox @0x71964` (pdc `extracted/pdc/drawGameUIWidthBox.c`)
  caso 0xf: al final hace `uVar3 = 0; goto LAB_00071a6a; puVar1[1] = uVar3;`
  → **el campo [1] del struct (sy, fila fuente) = 0**, es decir, el botón se
  recorta del boton SUPERIOR de base_0 (y=0..31), NO de la franja inferior.
  (Los casos 0x10 y 0x14 sí usan sy=0x20; el caso 0xf NO.)
- **El port actual esta MAL:** `ui_width_box()` en `port/src/mainmenu.c`
  usa `srcy = 0x20` para las 3 fases (cap izq, tiles, cap der). Con sy=32
  los recortes cruzan las columnas transparentes x30/x49 de la franja
  inferior → los botones salen con huecos y trozos de sub-cajas: el
  "desastre" que ve el usuario.
- Estructura del caso 0xf (global `0x11c8b4`, port como locals en
  `ui_width_box`): `[0]=0` (srcx), `[1]=0` (sy) ← **ESTO ES LO QUE FALTA**,
  `[2]=0x3c`, `[3]=0x20`, `[4]=0x1b` (edge), `[5]=0x20` (h=32, alto del
  boton superior), `[6]=7` (tile), `[7]=0`, `[8]=0` (align interno),
  `[9]=0xff` (alpha). `drawGameUIBaseWidthBox @0x71208`: cap izq
  (x, y, 27x32, src 0,0) + cap der (x+w-27, y, 27x32, src (0+0x3c-0x1b, 0))
  + n=(w-54)/7 tiles de 7px (src 0x1b,0) + resto %7 columnas de 1px (mismo src).

**Fix a hacer:** en `port/src/mainmenu.c`, `ui_width_box()`: cambiar `srcy`
de `0x20` a `0` en TODAS las llamadas `grp_draw_subimage` (el caso 0xf toma
todo de y=0..31). Verificar con captura (seccion 6) comparando el boton
renderizado contra el boton superior de base_0.png: el cap izquierdo debe
verse redondeado y el relleno continuo sin huecos. Si el cap derecho no te
convence visualmente, NO lo "inventes": re-verifica el desensamblado de
`drawGameUIWidthBox @0x71964` y `drawGameUIBaseWidthBox @0x71208` con
`/tmp/re/dis2.py` (seccion 5) y documenta lo que el binario diga.
Extra (opcional, mismo fix): `ui_width_box` hoy solo implementa el caso 0xf;
el original tiene 6 casos (0xf..0x14) con distinto edge/tile/src/alpha —
portar el struct completo solo cuando otro estado de menu lo necesite.

Despues de este fix: commit + push, y sigue con la lista de la seccion 7.

---

## 2. Donde esta cada cosa

```
/workspace/github__Ansmoun__open-aurum/     <- repo (GitHub: Ansmoun/open-aurum, main)
  extracted/
    pdc/          pseudocodigo Ghidra por funcion (FUENTE DE VERDAD)
    assets/res/   assets reales del juego (img/, audio/, data/, font.dat)
  port/           el port en C
    src/          codigo del port (ver tabla abajo)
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

Fuente del juego para RE: el .so esta en `/tmp/apk/lib/armeabi-v7a/libGameNDKLIB.so`
(regenerable: ver `ia-read/ENV.md` seccion de /tmp/apk si no existe).

**Convencion de direcciones (CRITICA):**
- Codigo: addr citada en pdc/INDEX = ELF + 0x10000 (espacio Ghidra).
- Datos: espacio Ghidra = ELF vaddr (ej. TIP table Ghidra 0xc4dac = ELF 0xc4dac).
- Las BASES computadas por `dis2.py` (pool+pc) estan en espacio Ghidra:
  restar 0x10000 para leer el ELF crudo.
- Jump tables thumb: `case_uqi @ELF 0x6e990` (target=ret+2*byte),
  `case_uhi @ELF 0x6e9a4` (halfwords). Base del tbh = insn_addr + 4.
- `dis2.py` siempre en espacio Ghidra y SIEMPRE desensamblando por funcion.
- GOT slots = R_ARM_RELATIVE: contenido = direccion del global.
  Doble `ldr rX,[rX]` = array→elemento.
- `add rX,pc` NO alinea; `ldr rX,[pc,#imm]` SI.

**Mapa de port/src/ (los mas relevantes hoy):**
| archivo | que es |
|---|---|
| rayapp.c | bucle principal raylib: estados APP_BOOT/APP_TITLE/APP_SELECT_HERO/APP_PLAYING, presentacion (textura 480x320 x2 = 960x640) |
| boot.c | arranque 1:1 (R0 HECHA): logos, carga, titulo animado |
| mainmenu.c | menu principal 1:1 (R1): drawMainMenuBG/drawMainMenu/mainMenuKey/mainMenuTouch |
| grp.c/.h | helpers GRP/GL del motor (SetAlpha/SetColor/SetScale/SetAlign/DrawSubImage/FillBox) compartidos |
| openimgs.c/.h | global 0x11c798: open_0..6.png (BG del menu, Facebook); nunca se liberan |
| hud.c | HUD 1:1 (drawWarStat, gauges) |
| minimap.c | minimapa 1:1 (drawMiniMap/createDetailMiniMap) |
| paperdoll.c | sprites de personajes (resuelve bloques como getSetNameDefineIdx @0x6c258) |
| move.c/npc.c/event.c/dialog.c | logica decompilada de gameplay |
| strtable.c + strtable_data.h | strings (ingles, tabla default; el original resuelve por locale JNI) |
| uitext.c | lista de textos overlay (UiTextList) |

---

## 3. Estado actual (no repitas trabajo)

- **R0 (arranque) HECHA** — commit b5f1b83: logos OddyArts/violencia, pantalla
  de carga (barra 172->700 px, TIP_TEXT_0), titulo animado por fases, BGM 0.
- **Filtro bilinear eliminado** — commit ec73933: `SetTextureFilter(screen_tex,
  TEXTURE_FILTER_POINT)` en rayapp.c (escalado puro, queja "borroseo" resuelta).
- **R1 (menu principal 1:1) HECHA salvo los botones** — commit 925cbbd:
  BG (open_0/open_1 scale 3 = factor 1.3), 4 cajas widthBox, texto
  KEY_STR_0..3 = NEW GAME/CONTINUE/SETTINGS/HELP color 0xded7de,
  mainMenuKey/Touch con tabla de destinos {8,9,10,11,12} @Ghidra 0x87788
  (leida del ELF), SFX 0x1b, icono Facebook (open_6), ESC -> estado 6
  (`boot_reenter_title` re-anima el titulo). **Los botones se ven mal:
  fix en seccion 1 de esta guia.**
- Suite dorada: 21/21 verde al cierre del ultimo commit.
- Fallos #1 (render de Simurg/Enoshu) y #8 (minimapa) RESUELTOS.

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

En la MAQUINA REAL del usuario (para comandos que le pases al despertar):
repo `/home/ansmoun/proyectos/open-aurum`, raylib `/home/ansmoun/Descargas/raylib`,
ver `ia-read/MAQUINA-ANSMOUN.md`.

## 5. Verificacion (evitara el desastre de los botones)

1. **Suite dorada SIEMPRE antes de commit:**
   ```bash
   cd /workspace/github__Ansmoun__open-aurum
   for t in tests/*_test.py; do python3 $t >/dev/null 2>&1 || echo "FALLA: $t"; done
   ```
   Debe seguir 21/21. Si tu fix rompe un test, arreglalo o revierte.
2. **UNA captura representativa por fix (NUNCA por-frame):** `--shot` o
   `--png` y verificarla NUMERICAMENTE (PIL/numpy: bbox de contenido, zonas
   esperadas encendidas) + maximo 1-2 `analyze_image` puntuales. Guardarla en
   `docs/evidencia/` con nombre descriptivo y commitearla.
3. **TRAMPA CRITICA del sandbox — `--shot` sale VOLTEADO verticalmente.**
   rlsw (GL por software) entrega el framebuffer con origen arriba-izquierda
   y raylib vuelve a hacer flip-Y: las capturas de ventana salen invertidas.
   Verificado con experimento aislado. Es ARTEFACTO DEL SANDBOX: en la GPU
   real del usuario la imagen es correcta. NO "arregles" el port por esto.
   Para analizar un --shot: `im.transpose(Image.FLIP_TOP_BOTTOM)` con PIL.
   Para logica del canvas usa `--png` (sin flip, pero sin texto overlay).
4. **Para bugs de render:** dump del canvas en modo ventana (temporal, con
   getenv, BORRARLO antes del commit), o comparar `--png` vs `--shot`
   des-flipeado: si el canvas esta bien y el shot no, el problema es de
   presentacion; si ambos mal, el problema esta en tu codigo de dibujo.
5. **Para bugs de logica:** repro minimo por CLI del subsistema
   (`port/build/hud|paperdoll|map|move|...`, ver port/Makefile) + tests.
6. **Regla anti-alucinacion visual:** el analizador de imagenes ALCUCINA con
   pixel art pequeno (ej. leyendo "cirilico" en la fuente de 12px). Cualquier
   afirmacion visual de su parte se confirma con crops ampliados + medicion
   numerica de pixeles.
7. **RE cuando el pdc no alcanza:** desensamblar con
   `python3 /tmp/re/dis2.py <addr_ghidra>` (espacio Ghidra, por funcion);
   scripts y notas en `/tmp/re/` (dis2.py, scan.py, slots.json, fnslots.json;
   regenerar con `ia-read/ENV.md` si /tmp se limpio). Leer tablas de datos con
   xxd sobre el ELF (espacio ELF = Ghidra - 0x10000 para codigo, vaddr para datos).

## 6. Metodologia de cada fix (ciclo completo)

1. Elegir UN fallo (seccion 7), leer su entrada en `docs/FALLOS.md`.
2. RE primero: localizar la(s) funcion(es) en `extracted/pdc/` e INDEX.txt;
   si el pdc es insuficiente, desensamblar (seccion 5.7). Entender 1:1 ANTES
   de escribir codigo.
3. Escribir el port citando direcciones en comentarios.
4. Compilar + suite 21/21 + UNA captura representativa verificada numericamente.
5. Actualizar `docs/FALLOS.md` (estado) y `docs/ROADMAP.md` (rebanada).
6. `git add -A && git commit -m "..." && git push origin main`.
7. Anotar en la seccion "LOG DEL TURNO" de este archivo (una linea por fix).
8. Siguiente fix. Si algo se complica >~30 min sin avance: revertir al estado
   verde (`git checkout -- .` o `git revert`), anotarlo en el LOG y pasar al
   siguiente fallo.

## 7. Orden de trabajo recomendado (esta noche)

Siguiendo ganancia/dificultad de `docs/FALLOS.md` y la ruta top-down aprobada
(menu -> seleccion -> opciones -> historia):

1. **FIX botones del menu** (seccion 1 de esta guia; consume la queja de esta
   noche; cierra R1 del todo).
2. **FALLO #2 — quitar overlays inventados** de rayapp.c (~lineas 1838-1854:
   DrawFPS, "Lv HP MP" duplicado, "mapa 0 cam=...", barra de vida de enemigo
   inventada, item_msg, combat_msg, "objdraw ops", linea de controles). Nada
   de eso existe en el original. Lo informativo de debug detras de F1.
   Ganancia alta, dificultad baja.
3. **FALLO #3 — nivel del personaje bajo las barras** (u+0x90; el texto se
   calcula y pasa a UiTextList pero solo se ve via fe_draw_uitext en ventana).
   Dificultad baja, ganancia alta.
4. **R2 / FALLO #10 — seleccion de personaje 1:1**: `drawSelectHero @0x50adc`
   + `selectHeroTouch @0x4a7b0` (`drawNewGame @0x4af70` es el estado 8). Hoy
   hay un `select_draw` provisional que NO respeta la original (queja del
   usuario: "escupitajo"). Consumirlo despues de #2/#3. El destino NEW GAME
   (dest=8) ya puentea a APP_SELECT_HERO en rayapp.c.
5. Si queda contexto: **FALLO #5 — BGM por area** (`runSound @0x68ad0` +
   `startSound @0x68a94`) o **#4 — validacion de seguidores** con
   `RAYAPP_TRACE=1`.

NO empieces R3 (opciones) ni el save/load (#11) esta noche: son grandes y
el usuario quiere opinar (tiene libertad concedida para anadir V-Sync,
opciones graficas y mapeo de controles ADEMAS del menu de opciones original
`drawMainMenuOption @0x3d8bc`).

## 8. Trampas y lecciones acumuladas (leer TODAS)

- **--shot volteado en sandbox** (seccion 5.3). No "arreglar".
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
  coords canvas x2, 12px). Headless NO rasteriza texto del UiTextList: no
  confundir "no aparece en --png" con "no existe".
- **res/font.dat NO es una fuente**: son glifos de cajas UI (5x304). No usar como TTF.
- **strtable = ingles** (`strtable_data.h`); el "ruso" fue alucinacion visual.
  Locale real via JNI `getLocalizedString @0x2cc74` (nota en FALLOS #9).
- **El Boot persiste** (g_boot no se libera en el handover): se reusa en
  `boot_reenter_title` al volver atras desde el menu. No liberarlo.
- **openimgs nunca se liberan** (globals del original).
- **raylib 6** en sandbox y en la maquina del usuario (RLFW+rlsw en sandbox;
  el usuario usa la suya con GPU real). Compatibilidad verificada.
- **stb_image doble**: raylib y el port incrustan ambos stb; el Makefile usa
  `-Wl,--allow-multiple-definition` (no quitarlo).
- El analizador de imagenes alucina con pixel art pequeno (seccion 5.6).

## 9. LOG DEL TURNO (actualizar con cada fix)

- [Sesion anterior] R0 boot 1:1 (b5f1b83), filtro POINT (ec73933), R1 menu
  1:1 (925cbbd). Suite 21/21.
- [Pendiente al iniciar este turno] FIX botones (seccion 1): ui_width_box
  usa srcy=0x20 y debe ser srcy=0 (caso 0xf). Evidencia del bug: huecos
  transparentes en base_0 franja inferior x30/x49 cruzados por tiles/caps.
- (agrega aqui una linea por fix completado esta noche)
