#!/bin/bash
# Clona raylib 6.2, aplica el parche rlsw (renderer OpenGL por software) y
# compila libraylib.a con backend RGFW + GRAPHICS_API_OPENGL_SOFTWARE.
#
# Uso:  bash setup_raylib6_rlsw.sh [DEST=/workspace/raylib-src-6] [REPO=/path/open-aurum]
#
# POR QUE ASI (ver ../ENV.md):
#   - Este sandbox NO tiene GLX (modulo de Xvfb no instalable sin root).
#   - El backend GLFW de raylib NO soporta el renderer software: su camino
#     GLX crashea o cuelga sin GLX.
#   - El backend RGFW SI tiene rama software (rlsw), pero raylib 6.2 le pasa
#     siempre RGFW_windowOpenGL y su createContext GLX de X11 crashea sin
#     GLX; ademas RGFW_waitForShowEvent_X11 espera VisibilityNotify para
#     siempre bajo Xvfb. El parche corrige ambas cosas (solo en modo
#     software; en un PC normal con GPU el comportamiento no cambia).
set -e

DEST="${1:-/workspace/raylib-src-6}"
REPO="${2:-$(cd "$(dirname "$0")/.." && pwd)}"
X11INC="${X11ROOT:-/workspace/x11root}/usr/include"

if [ ! -d "$DEST/.git" ]; then
    echo "== clone raylib 6.2 (depth 1) =="
    git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git "$DEST"
fi

echo "== aplicar parche =="
git -C "$DEST" apply --check "$REPO/ia-read/patches/raylib-6.2-rlsw-xvfb.patch" \
  || { echo "el parche ya esta aplicado o conflicto; estado:"; git -C "$DEST" status --short; }
git -C "$DEST" apply "$REPO/ia-read/patches/raylib-6.2-rlsw-xvfb.patch" || true

echo "== build (RGFW + software) =="
cd "$DEST/src"
rm -f rcore.o libraylib.a
make raylib PLATFORM=PLATFORM_DESKTOP_RGFW GRAPHICS=GRAPHICS_API_OPENGL_SOFTWARE \
     -j4 EXTRA_INCLUDE_PATHS="-I$X11INC"

ls -la "$DEST/src/libraylib.a"

cat <<'NOTA'

Raylib 6 software listo. Enlace del port (port/Makefile):

  make rayapp RAYLIB_HOME=/workspace/raylib-src-6 \
       RAYLIB_LDFLAGS="-L/workspace/x11root/usr/lib/x86_64-linux-gnu \
       -lX11 -lXrandr -lXext -lXrender -lGL -lGLX -lGLdispatch -lxcb -lXau -lXdmcp"

Ejecutar con ventana bajo Xvfb (sin GLX):

  export LD_LIBRARY_PATH=/workspace/x11root/usr/lib/x86_64-linux-gnu
  export DISPLAY=:99
  port/build/rayapp ../extracted/assets/res --shot out.png 240

Verificacion rapida: al arrancar debe imprimir
  INFO: Platform backend: DESKTOP (RGFW)
  INFO:     > Vendor:   RLSW
  INFO:     > Renderer: RLSW OpenGL Software Renderer

NOTA
