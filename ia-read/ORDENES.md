# ORDENES — Reglas vigentes del proyecto (fuente unica de verdad)

Consolidacion de TODAS las reglas e instrucciones vigentes dadas por el
usuario (Ansmoun) y derivadas del metodo. Si este documento y otro doc
discrepan, manda ORDENES.md; si ORDENES.md y el BINARIO discrepan, gana el
binario (regla 2). Este archivo reemplaza como lista de reglas al §0 de
`ia-read/ENV.md` (que queda como referencia historica/detalle de entorno).

Ultima actualizacion: emision del protocolo Agentics (ALFA + BRAVO).

## 1. Fidelidad (el nucleo de todo)

1. **NADA inventado.** Port 1:1 desde ensamblador real y pseudocodigo de
   Ghidra (`extracted/pdc/`, INDEX.txt = 1492 funciones). NUNCA
   pseudocodigo crudo de Ghidra: se lee, se entiende y se re-escribe en C
   legible con direccion de origen citada.
   - Convencion: addr citada = ELF + 0x10000 (forma Ghidra).
   - Si es imposible 1:1, se sustituye lo MINIMO y se DOCUMENTA junto al
     codigo y en `docs/FALLOS.md`. Sustitucion no documentada = violacion.
   - Ej. de sustitucion VALIDA: fuente del sistema (`GL_DrawString @0x7c414`
     -> textura de texto; el port usa la fuente default de raylib).
   - Ej. de VIOLACION: componer menus con botones genericos de raylib en vez
     de las imagenes/cajas del original.
2. **El binario gana** sobre los docs si hay discrepancia. `tools/elfread.py`
   para leer el ELF ante la duda.

## 2. Metodos de trabajo (que se hace y como)

3. **METODO ESCENA-COMPLETA (regla del usuario).** El trabajo se ordena por
   ESCENAS, en orden secuencial del juego (intro -> misiones de inicio a
   fin). Cada sesion porta UNA escena al 100% antes de tocar otra. "100%" =
   todos los subsistemas que esa escena pinta en pantalla funcionando de
   verdad (dialogo + retratos en su posicion, gestos, efectos animados del
   motor real `createEffectObject @0x76c64` + EDIADATA*.dat, HUD, cutscene,
   audio hooks, logica de eventos), sin aproximaciones con imagen estatica
   si el dato animado existe en assets. Lo que queda fuera de la escena en
   curso NO se toca. **Esta regla SUSTITUYE a las rebanas R1-R8 de
   `docs/ROADMAP.md`** para el trabajo visual (quedan como mapa historico).
4. **Trabajo sistematico [G] solo con golden.** Los subsistemas de logica
   puros se portean SOLO si son 100% verificables con golden tests contra el
   asm (espejo Python independiente). Si no se puede verificar, NO se portea
   en sesiones sin comprobacion visual: se deja anotado como pendiente.
5. **Verificacion**: suite dorada VERDE en cada commit
   (`for t in tests/*_test.py; do python3 $t >/dev/null || echo "FALLA: $t";
   done` desde la raiz — 0 lineas = verde). Cero warnings de compilacion
   (`cc -O2 -std=c99 -Wall -Wextra`). Walkthrough headless + PNG de
   evidencia para cierre de escena.
   - **Compilar TODOS los targets** (`make all` + `make rayapp`): los
     drivers CLI no compilan rayapp.c; en la sesion Agentics 2026-12-01
     un cableado roto en rayapp.c paso horas sin detectarse porque
     nadie compilo el binario completo (lección 2026-12-01).
6. **Referencia visual**: ningun fix visual sin referencia del original
   (`ia-read/REFERENCIA-VISUAL.md`). La grabacion del usuario (scrcpy, rama
   `refs`, `videoref/`) es la mejor fuente. 1 captura por fix; NUNCA
   analisis por-frame (quema contexto).

## 3. Git

7. **1 fix = 1 commit** (regla de `ia-read/ENV.md` §0, vigente): se anuncia
   y se PRUEBA antes de pasar al siguiente. Commits pequeños y frecuentes;
   push por unidad verde.
8. **Formato de commit**: `Fase A.N: <titulo>` con cuerpo de evidencia asm
   (direcciones, tests). Mensaje via HEREDOC citado a un archivo +
   `git commit -F <archivo>` (nunca titulos inline con backticks).
   Excepcion: agentes agenticas usan `agent-<nombre>: <qué>` en SU rama
   (ver `Agentics-Guide.md` §2.2).
9. **Ramas**: por defecto, trabajo directo en `main` (sesiones normales).
   Durante sesiones Agentics: cada agente SOLO en su rama `agent/alfa` /
   `agent/bravo`; a `main` se llega por merge corroborado maker-checker.
   PROHIBIDO force-push y borrar ramas ajenas.
10. **Notificacion al usuario**: solo para lotes cerrados de revision
    visual, via push a la rama `notify` con `git commit-tree`
    (`ia-read/NOTIFICACION.md`).

## 4. Documentos vivos (mantener SIEMPRE)

11. `docs/globals.md` — manuscrito incrementable: UNA fila por global
    descubierta (addr, tamano, significado, writer/reader). Actualizarlo en
    el MISMO commit donde se porta la funcion que la usa.
12. `docs/contract_*.md` — contrato por subsistema: se actualiza con cada
    port (1:1, quirks, deuda).
13. `docs/FALLOS.md` — todo fallo nuevo se anota ordenado por
    ganancia/dificultad; se cierra con evidencia.
14. `README_TAREAS.md` — milestones M0-M9; marcar avance real.
15. `ia-read/` — si descubres un gotcha nuevo del entorno o un parche
    necesario, anadelo en el MISMO commit.

## 5. Modos de sesion

16. **Sesion normal (1 IA)**: leer §0 de este archivo, CHECKLIST de
    arranque, seguir escena-completa o [G]-golden segun lo que toque;
    commits directos a `main`.
17. **Sesion Agentics (ALFA + BRAVO)**: regir por `Agentics-Guide.md` +
    `docs/canal_agenticas.md`. Reglas transversales de este archivo siguen
    aplicando (1, 2, 4, 5, 6, 11-15).
18. **Tope de tiempo por agente agenetica**: 3h50 (regla dura del usuario;
    cronograma en Guide §6). Al agotarse: push final obligatorio aunque sea
    WIP + REPORTE en canal + `docs/reporte_<nombre>.md`.

## 6. Fuera de alcance

19. Network / cash shop / todo lo que requiera servidor o cuenta: NO
    portear (el original depende de backend remoto). Documentado en
    `Agentics-Guide.md` §8.5.
