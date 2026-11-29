#!/bin/bash
# Reconstruye el stack X11/GL + Xvfb + gdb SIN ROOT (sandbox Debian sin
# privilegios). Idempotente: puede correrse varias veces.
#
# Uso:  bash setup_x11root.sh [ROOT=/workspace/x11root]
#
# Metodo (wget/curl estan BLOQUEADOS en el sandbox; apt SI funciona):
#   1. apt-get update con dir de listas propio (no escribimos /var).
#   2. apt-get download de los .deb a /tmp/debs-$$.
#   3. dpkg -x de cada .deb al ROOT (sin instalar).
set -e

ROOT="${1:-/workspace/x11root}"
LISTS="$(mktemp -d /tmp/aptlists.XXXXXX)"
DEBS="$(mktemp -d /tmp/debs.XXXXXX)"

echo "== apt-get update (listas en $LISTS) =="
apt-get -o Dir::State::lists="$LISTS" -o APT::Get::Download-Only=true update

# Lista EXACTA que usa este sandbox (derivada de las descargas originales).
# OJO: algunos paquetes llevan sufijo t64 (naming de Debian trixie); si un
# nombre no se encuentra, buscar el equivalente con: apt-cache search <nombre>.
PKGS="gdb libbabeltrace1 libbz2-1.0 libcairo2 libdebuginfod1t64 libdrm2 libdw1t64 \
libegl-dev libelf1t64 libexpat1 libfontconfig1 libfontenc1 libfreetype6 libgbm1 \
libgl1 libgl1-mesa-dev libgl1-mesa-dri libgl-dev libglib2.0-0t64 libglu1-mesa-dev \
libglvnd0 libglvnd-core-dev libglvnd-dev libglx0 libglx-dev libglx-mesa0 libipt2 \
libjson-c5 libllvm19 liblzma5 libopengl-dev libpixman-1-0 libpng16-16t64 \
libsource-highlight4t64 libunwind8 libx11-6 libx11-dev libx11-xcb1 libxau6 \
libxau-dev libxaw7 libxcb1 libxcb1-dev libxcb-dri2-0 libxcb-dri3-0 libxcb-glx0 \
libxcb-present0 libxcb-render0 libxcb-shm0 libxcb-sync1 libxcb-xfixes0 \
libxcursor1 libxcursor-dev libxdmcp6 libxdmcp-dev libxext6 libxext-dev \
libxfixes3 libxfixes-dev libxfont2 libxi6 libxi-dev libxinerama1 libxinerama-dev \
libxkbcommon0 libxkbcommon-dev libxkbfile1 libxmu6 libxpm4 libxrandr2 \
libxrandr-dev libxrender1 libxrender-dev libxt6t64 libxxf86vm1 libxxhash0 \
libzstd1 mesa-libgallium x11-common x11proto-dev x11-xkb-utils xkb-data \
xserver-common xserver-xorg-core xvfb"

echo "== apt-get download (a $DEBS) =="
(cd "$DEBS" && apt-get -o Dir::State::lists="$LISTS" -o APT::Get::Download-Only=true download $PKGS)

echo "== dpkg -x -> $ROOT =="
for d in "$DEBS"/*.deb; do
    dpkg -x "$d" "$ROOT"
done

echo "== resumen =="
ls "$ROOT/usr/bin/Xvfb" "$ROOT/usr/bin/xkbcomp" "$ROOT/usr/bin/gdb" \
   "$ROOT/usr/lib/x86_64-linux-gnu/libX11.so.6" >/dev/null && \
   echo "OK: Xvfb + xkbcomp + gdb + libX11 presentes en $ROOT"

cat <<'NOTA'

Siguiente paso: compilar el shim xkb (ver ../src/xkbshim2.c) y arrancar Xvfb:

  cc -shared -fPIC -O2 -o /tmp/xkbshim2.so ia-read/src/xkbshim2.c -ldl
  export LD_LIBRARY_PATH=$ROOT/usr/lib/x86_64-linux-gnu
  export LD_PRELOAD=/tmp/xkbshim2.so
  setsid $ROOT/usr/bin/Xvfb :99 -screen 0 1280x800x24 \
      -xkbdir $ROOT/usr/share/X11/xkb > /tmp/xvfb.log 2>&1 &
  sleep 2; DISPLAY=:99 xdpyinfo | head -3   # o: ls /tmp/.X11-unix/

NOTA
