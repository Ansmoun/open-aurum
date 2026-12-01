#!/bin/bash
# Arranque en caliente del sandbox COMPLETO, en una sola orden. Idempotente:
# cada paso se salta si su artefacto ya existe; con --rebuild se fuerza todo.
#
# Uso:  bash ia-read/setup_sandbox_all.sh [--rebuild]
#
# Reproduce (2-4 min en frio, <1 min en caliente):
#   1. stack X11/GL + Xvfb + gdb   -> /workspace/x11root      (setup_x11root.sh)
#   2. raylib 6.2 + rlsw parcheado -> /workspace/raylib-src-6 (setup_raylib6_rlsw.sh)
#   3. shim xkb                    -> /tmp/xkbshim2.so
#   4. Xvfb :99 arriba (con shim + LD_LIBRARY_PATH)
#   5. make all  (drivers CLI)
#   6. make rayapp (front-end raylib; los drivers CLI NO compilan rayapp.c)
#   7. suite dorada completa
#   8. smoke test con captura /tmp/smoke.png
#
# POR QUE un .sh y no commitear los binarios: x11root pesa ~232M y
# raylib-src-6 ~154M (limites de GitHub: 100M por archivo). El script
# reconstruye todo desde apt download + git clone, que en este sandbox
# SI funcionan (wget/curl estan bloqueados; apt download-only y git no).
set -u

REPO="$(cd "$(dirname "$0")/.." && pwd)"
X11ROOT="${X11ROOT:-/workspace/x11root}"
RAYLIB_HOME="${RAYLIB_HOME:-/workspace/raylib-src-6}"
REBUILD=0
[ "${1:-}" = "--rebuild" ] && REBUILD=1

RLLDF="-L$X11ROOT/usr/lib/x86_64-linux-gnu -lX11 -lXrandr -lXext -lXrender -lGL -lGLX -lGLdispatch -lxcb -lXau -lXdmcp"

step() { echo; echo "=== $* ==="; }

# ---------- 1. x11root ----------
if [ $REBUILD -eq 0 ] && [ -x "$X11ROOT/usr/bin/Xvfb" ] && [ -f "$X11ROOT/usr/lib/x86_64-linux-gnu/libX11.so.6" ]; then
    step "1/8 x11root: YA PRESENTE ($X11ROOT)"
else
    step "1/8 x11root: reconstruyendo (apt download-only + dpkg -x, ~2-4 min)"
    bash "$REPO/ia-read/setup_x11root.sh" "$X11ROOT"
fi

# ---------- 2. raylib + rlsw ----------
if [ $REBUILD -eq 0 ] && [ -f "$RAYLIB_HOME/src/libraylib.a" ]; then
    step "2/8 raylib rlsw: YA PRESENTE ($RAYLIB_HOME)"
else
    step "2/8 raylib rlsw: clonando 6.2 + parche + build (~2-4 min)"
    bash "$REPO/ia-read/setup_raylib6_rlsw.sh" "$RAYLIB_HOME" "$REPO"
fi

# ---------- 3. shim xkb ----------
SHIM=/tmp/xkbshim2.so
SRC_SHIM="$REPO/ia-read/src/xkbshim2.c"
if [ $REBUILD -eq 0 ] && [ -f "$SHIM" ] && [ "$SHIM" -nt "$SRC_SHIM" ]; then
    step "3/8 shim xkb: YA PRESENTE ($SHIM)"
else
    step "3/8 shim xkb: compilando"
    cc -shared -fPIC -O2 -o "$SHIM" "$SRC_SHIM" -ldl
fi

# ---------- 4. Xvfb :99 ----------
export LD_LIBRARY_PATH="$X11ROOT/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
if pgrep -f "usr/bin/Xvfb :99" >/dev/null 2>&1 && [ -S /tmp/.X11-unix/X99 ]; then
    step "4/8 Xvfb :99: YA ARRIBA (pid $(pgrep -f 'usr/bin/Xvfb :99' | head -1))"
else
    step "4/8 Xvfb :99: arrancando con shim (no usar nohup; verificar despues)"
    LD_PRELOAD="$SHIM" setsid "$X11ROOT/usr/bin/Xvfb" :99 \
        -screen 0 1280x800x24 -xkbdir "$X11ROOT/usr/share/X11/xkb" \
        > /tmp/xvfb.log 2>&1 &
    sleep 3
    if ! [ -S /tmp/.X11-unix/X99 ]; then
        echo "FALLO: Xvfb no dejo socket; log en /tmp/xvfb.log:"; tail -5 /tmp/xvfb.log; exit 1
    fi
    echo "OK: socket /tmp/.X11-unix/X99 presente"
fi
export DISPLAY="${DISPLAY:-:99}"

# ---------- 5. make all ----------
step "5/8 make all (drivers CLI)"
make -C "$REPO/port" all || { echo "FALLO: make all"; exit 1; }

# ---------- 6. make rayapp ----------
step "6/8 make rayapp (OBLIGATORIO: los drivers CLI NO compilan rayapp.c)"
make -C "$REPO/port" rayapp RAYLIB_HOME="$RAYLIB_HOME" RAYLIB_LDFLAGS="$RLLDF" \
    || { echo "FALLO: make rayapp"; exit 1; }

# ---------- 7. suite dorada ----------
step "7/8 suite dorada completa"
cd "$REPO"
FAILS=0
for t in tests/*_test.py; do
    python3 "$t" >/dev/null 2>&1 || { echo "FALLA: $t"; FAILS=$((FAILS+1)); }
done
echo "suite: $FAILS fallos"
[ $FAILS -eq 0 ] || exit 1

# ---------- 8. smoke ----------
step "8/8 smoke: captura del titulo"
"$REPO/port/build/rayapp" "$REPO/extracted/assets/res" --shot /tmp/smoke.png 60 --screen title \
    > /tmp/rayapp_smoke.log 2>&1 && ls -la /tmp/smoke.png \
    || { echo "FALLO: smoke; log:"; tail -10 /tmp/rayapp_smoke.log; exit 1; }
grep -m1 "Platform backend" /tmp/rayapp_smoke.log || true

cat <<LISTO

SANDBOX LISTO. Resumen:
  x11root : $X11ROOT      raylib : $RAYLIB_HOME
  Xvfb    : :99 (DISPLAY ya exportado)
  binarios: port/build/paperdoll + port/build/rayapp
  suite   : verde    smoke: /tmp/smoke.png

Para ejecutar rayapp en otra shell:
  export LD_LIBRARY_PATH=$X11ROOT/usr/lib/x86_64-linux-gnu DISPLAY=:99
LISTO
