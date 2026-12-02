# ia-read — indice maestro para IAs (lee en ESTE orden)

Esta carpeta es la puerta de entrada de cualquier IA (sucesora o agente
agenticas) al proyecto. El orden de lectura es OBLIGATORIO: cada paso
depende del anterior.

## Orden de lectura

| # | Archivo | Proposito |
|---|---|---|
| 1 | `CHECKLIST.md` | Dejar el entorno operativo: 5 comandos, <2 min. EMPEZAR AQUI. |
| 2 | `ORDENES.md` | TODAS las reglas e instrucciones vigentes (fidelidad 1:1, escena-completa, golden tests, git, docs vivos). Fuente unica de reglas; sustituye al §0 de ENV.md como lista de reglas. |
| 3 | `../Agentics-Guide.md` (raiz del repo) | SOLO para sesiones con 2 agentes agenticas (ALFA + BRAVO): protocolo, asignaciones, canal, tope 3h50. En sesion normal, leer igual §0 y §2 para conocer el reparto de terreno. |
| 4 | `ENV.md` | Detalles del sandbox: limitaciones fisicas (sin root/sin GLX), receta raylib 6 + rlsw, build/ejecucion, metodo de verificacion, lecciones aprendidas. |
| 5 | `MAQUINA-ANSMOUN.md` | Rutas y comandos de la MAQUINA REAL del usuario (repo `/home/ansmoun/proyectos/open-aurum`, raylib `/home/ansmoun/Descargas/raylib`): pull + build + run. Ahi NO aplican los parches del sandbox. |
| 6 | `REFERENCIA-VISUAL.md` | Reglas del trabajo visual: ningun fix visual sin referencia del original; receta de grabacion del usuario (scrcpy, rama `refs`, `videoref/`). LEER antes de portear presentacion. |
| 7 | `NOTIFICACION.md` | Como avisar al usuario (rama `notify` via `git commit-tree`; solo lotes cerrados de revision visual). |

Despues del paso 7, seguir con `docs/` (contratos `contract_*.md`,
`FALLOS.md`, `globals.md`), `README_TAREAS.md` (M0-M9) y `git log` reciente.

## Scripts y parches (referencia del checklist)

| Archivo | Que es |
|---|---|
| `setup_x11root.sh` | Reconstruye `/workspace/x11root` (stack X11/GL + Xvfb + gdb sin root, via apt download + dpkg -x). |
| `setup_raylib6_rlsw.sh` | Clona raylib 6.2, aplica el parche y compila con backend RGFW + renderer software (rlsw). |
| `patches/raylib-6.2-rlsw-xvfb.patch` | Los 2 parches exactos a raylib 6.2 (timeout del show-event de RGFW; no pedir contexto GLX en modo software). Solo necesarios sin GPU/GLX. |
| `src/xkbshim2.c` | LD_PRELOAD que redirige el `xkbcomp` que Xvfb intenta ejecutar de `/usr/bin` a la copia local. |

## Por que existe esto (resumen en 6 lineas)

El sandbox NO tiene root NI GLX. Con raylib clasico (GLFW), `InitWindow`
segfaultea sin GLX. Solucion definitiva: raylib 6 con backend RGFW y renderer
software rlsw (`GRAPHICS=GRAPHICS_API_OPENGL_SOFTWARE`), que renderiza en CPU
y voltea el framebuffer a la ventana X11 sin GLX — el MISMO camino de render
que en el PC del usuario (que usa raylib 6). Dos parches minimos a raylib 6.2
son necesarios (Xvfb no entrega el VisibilityNotify que RGFW espera para
siempre; y el camino GLX de RGFW crashea si se pide contexto en modo
software). Con eso, `rayapp --shot` funciona completo bajo Xvfb, y existe
tambien `rayapp --png` (canvas CPU puro) para diffs pixel-exactos.

Mantener ESTA carpeta al dia: si descubres un nuevo gotcha del entorno o un
parche nuevo necesario, anadelo aqui en el mismo commit.
