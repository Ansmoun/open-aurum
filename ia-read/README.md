# ia-read — memoria operativa del sandbox (para IAs sucesoras)

Esta carpeta es lo que una IA sucesora debe LEER PRIMERO para no perder el
tiempo resolviendo de nuevo los problemas del entorno del sandbox.

## Contenido

| Archivo | Que es |
|---|---|
| `CHECKLIST.md` | 5 comandos para dejar el entorno operativo (<2 min). EMPEZAR AQUI. |
| `MAQUINA-ANSMOUN.md` | Rutas y comandos de la MAQUINA REAL del usuario (repo en `/home/ansmoun/proyectos/open-aurum`, raylib en `/home/ansmoun/Descargas/raylib`): pull + build + run. Ahi NO aplican los parches del sandbox. |
| `ENV.md` | Todo lo que hay que saber: reglas del proyecto, limitaciones del sandbox, receta raylib 6+rlsw, build/ejecucion, metodo de verificacion, lecciones aprendidas. |
| `REFERENCIA-VISUAL.md` | Reglas del trabajo visual (acordadas con el usuario): ningun fix visual sin referencia del original; receta storyboards/thumbnails; bloqueo de descarga de YouTube documentado; alternativas (grabacion del usuario = la mejor). LEER antes de portear presentacion. |
| `setup_x11root.sh` | Reconstruye `/workspace/x11root` (stack X11/GL + Xvfb + gdb sin root, via apt download + dpkg -x). |
| `setup_raylib6_rlsw.sh` | Clona raylib 6.2, aplica el parche y compila con backend RGFW + renderer software (rlsw). |
| `patches/raylib-6.2-rlsw-xvfb.patch` | Los 2 parches exactos a raylib 6.2 (timeout del show-event de RGFW; no pedir contexto GLX en modo software). Solo necesarios sin GPU/GLX; en PC normal no aplican. |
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

## Reglas del flujo de trabajo (resumen; detalle en ENV.md 0)

- NADA inventado: port 1:1 con direccion de origen citada; el binario gana.
- 1 fix = 1 commit, se anuncia y se PRUEBA antes del siguiente; suite dorada
  (24 suites) verde en cada commit.
- Trabajo directo en `main`.
- Verificacion visual: 1 captura por fix; NUNCA analisis por-frame.
- Docs vivos: `docs/ROADMAP.md` (plan R1-R8), `docs/FALLOS.md` (fallos),
  `README_TAREAS.md` (milestones M0-M9).

Mantener ESTA carpeta al dia: si descubres un nuevo gotcha del entorno o un
parche nuevo necesario, anadelo aqui en el mismo commit.
