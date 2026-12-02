# REPARTO DE FALTANTES — 515 funciones pendientes (ALFA / BRAVO / COORDINADOR)

Emitido por el COORDINADOR por orden de Ansmoun (2026-12-02), a partir del
inventario de ALFA `ia-read/SUBSISTEMAS.md` (main 18b31b7 + inventario en
agent/alfa 44a000d). Fuente de la lista detallada por funcion (ELF/Ghidra):
`ia-read/SUBSISTEMAS.md` — ESTE archivo NO duplica las 515 filas: cada agente
trabaja contra SU bloque de subsistemas alli listados y tacha en su contrato.

Tope de sesion ajustado por Ansmoun: **7h20** (antes 3h50). Feature-freeze a
las **7h05**, push de respaldo a las **7h10**, push final + REPORTE a las
**7h20** (Guide SS6 actualizado).

**Recordatorio obligatorio (regla 7 de ORDENES): commit + push a TU rama en
CADA unidad verde. Un exito sin push NO existe.**

## Reglas transversales (vigentes, no cambian)

- NADA inventado; 1:1 con addr citada; el binario gana (ORDENES 1-2).
- Golden espejo Python + suite completa VERDE en cada commit + `make all` y
  `make rayapp` sin warnings (ORDENES 5). OJO: los drivers CLI NO compilan
  rayapp.c — avisar en el canal si se toca cableado (leccion 2026-12-01).
- Correlativo de canal: desde **#82** (duplicados #73-#77 ya anotados en #80).
- maker-checker: quien NO produce corrobora el lote antes del merge; el merge
  a main lo hace el COORDINADOR.
- Servidores: OMITIDOS (decision Ansmoun, 165 funciones de red no se portean).

## LANE ALFA — 259 funciones (front: shop/forja + combate/efectos)

Archivos: `port/src/shop.{h,c}`, `combat.{h,c}`, `skill.*`, `blade.*`,
`bossanim.*`, `boss.*`, `unitstatus.*`, `objdraw.*`, `paperdoll.*`,
`move.c`, `npc.*`, `camera.*`, `keyevt.c`, `audio/vibracion` (nuevos si
llegan). Zona neutra de sesiones previas solo con RECLAMO aprobado.

Orden de prioridad (escena-completa: primero lo que las escenas jugables
pintan/golpean):

| # | Subsistema (SUBSISTEMAS.md) | Faltantes | Nota |
|---|---|---:|---|
| A1 | FORJA | 12 | completa tu lane: drawForgeInchant/Melting/Soketting + forge*Key/Touch + getMeltingResultRate |
| A2 | TIENDA/ALQUIMIA/CRAFT | 12 | cierra shop.c al 100% |
| A3 | COMBATE/SKILLS | 59 | el hueco mas grande de gameplay; skills/cases de getBladeDataValue incluidos |
| A4 | BUFFS | 19 | estados alterados: dependen de combat ya porteado |
| A5 | EFECTOS/PARTICULAS | 25 | createEffectObject y familia; alimenta escenas (FALLOS intro) |
| A6 | MAPA/MOVIMIENTO/NPC/CAMARA | 22 | escena-completa de exploracion |
| A7 | BOSS | 3 | cierre del contract_boss |
| A8 | AUDIO/VIBRACION | 14 | hooks de audio de las escenas |
| A9 | EMOTICONES (3) + MASCOTAS (2) + DUNGEONS (6) + CARGA IMAGENES (2) + OTROS (2) + INPUT (13) | 28 | cola final |

## LANE BRAVO — 237 funciones (front: save/items/inventario/menus/quest)

Archivos: `port/src/save.{h,c}`, `item.*`, `inventory.*`, `ingamemenu.{h,c}`,
`questbook.*`, `question.*`, `popup*`, `quickslot.*` (nuevo), `quest.*`,
`dialog.*`, `unitstat.*`, `resetstat.c`, `levelup.c`, `strtable.*`,
`uitext.*`, `hud.*`. Zona neutra de sesiones previas solo con RECLAMO
aprobado.

Orden de prioridad:

| # | Subsistema (SUBSISTEMAS.md) | Faltantes | Nota |
|---|---|---:|---|
| B1 | SAVE/LOAD/DATOS | 36 | tu lane ya abierto (u1-u4); el CABLEADO de rayapp.c/Makefile lo hace el COORDINADOR (respuesta a #79 abajo) |
| B2 | INVENTARIO/EQUIPO | 54 | el mayor hueco de menus; desbloquea CharInfo/Equip de verdad |
| B3 | MENU IN-GAME | 12 | pantallas restantes (SkillTree, QuestBook, etc.) |
| B4 | ITEMS (DB/INTERFAZ) | 35 | DB de items + interfaces; alimenta forja y tienda de ALFA |
| B5 | QUICKSLOTS | 12 | subsistema nuevo completo |
| B6 | UNIDADES/PROGRESION | 39 | levelup/resetstat/unitstat |
| B7 | EVENTOS/CUTSCENE/DIALOGO/QUEST | 17 | cierra contract_events + cola intro (FALLOS F2-F4 dependen) |
| B8 | HUD/UI COMUN (24) + TEXTO/FUENTE (8) | 32 | cola final |

## COORDINADOR — 19 funciones + cableados (rayapp.c/main.c/Makefile)

- LOOP PRINCIPAL/JUEGO (13) y BOOT/MENU/FLUJO (6): viven en rayapp.c/main.c,
  archivos de propiedad exclusiva del COORDINADOR (Guide SS4).
- Pendiente #79 (BRAVO): AUTORIZADO — el cableado de `save.c` en rayapp.c y
  port/Makefile lo hace el COORDINADOR en el proximo merge. Sustitucion
  documentada de FILE_SaveNSData/FILE_LoadNSData/FILE_GetNSDataSize:
  ficheros reales en un directorio de saves (se anotara en contract_save.md
  y FALLOS.md al ejecutarlo).
- Tarea #77: "touch handler @0x2452c + cola touch" queda TACHADO de los
  pendientes heredados (cubierto: move.c:98, move.c:70, event.c:513).

## Balance

| Lane | Funciones |
|---|---:|
| ALFA | 259 |
| BRAVO | 237 |
| COORDINADOR | 19 |
| **Total** | **515** |

Si un lane agota su cola antes de 3h20: elegir del catalogo del inventario
un bloque que NO toque archivos de la otra, anunciarlo con `AVISO` en el
canal y seguir el mismo regimen.
