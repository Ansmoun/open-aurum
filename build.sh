#!/bin/sh
# build.sh — actualiza el repo, compila el port y lo ejecuta.
# Uso: ./build.sh [argumentos del juego...]
#   ./build.sh                      -> actualiza + compila + corre la ventana
#   ./build.sh --shot out.png 120   -> actualiza + compila + corre con args
# Opcional:
#   RAYLIB_HOME=/ruta/raylib        (default: /home/ansmoun/Descargas/raylib)
#   BUILD_ONLY=1                    -> actualiza y compila, NO ejecuta
#   FORCE_RESET=1                   -> si el pull falla, reset --hard a origin/main

set -e
export GIT_PAGER=cat

RAIZ="$(cd "$(dirname "$0")" && pwd)"
RAYLIB_HOME="${RAYLIB_HOME:-/home/ansmoun/Descargas/raylib}"

# ---- 1) actualizar codigo ----
echo "== actualizando codigo =="
HEAD_ANTES="$(git -C "$RAIZ" rev-parse HEAD)"
if git -C "$RAIZ" pull --rebase origin main; then
    :
else
    echo "!! el pull --rebase fallo (tu main local divergio de origin/main)."
    if [ "${FORCE_RESET:-0}" = "1" ]; then
        echo "   FORCE_RESET=1: reset --hard a origin/main (se descarta el local)."
        git -C "$RAIZ" fetch origin
        git -C "$RAIZ" reset --hard origin/main
    else
        echo "   si NADA local te importa, corre: FORCE_RESET=1 ./build.sh"
        echo "   o manualmente: git fetch origin && git reset --hard origin/main"
        exit 1
    fi
fi

git --no-pager -C "$RAIZ" log --oneline -3 | cut -c1-140

# ---- 2) compilar (solo si hubo cambios nuevos o fuentes sucias) ----
HEAD_DESPUES="$(git -C "$RAIZ" rev-parse HEAD)"
BINARIO="$RAIZ/port/build/rayapp"
SUCIO="$(git -C "$RAIZ" status --porcelain -- port | head -1)"
if [ "$HEAD_ANTES" = "$HEAD_DESPUES" ] && [ -z "$SUCIO" ] && [ -x "$BINARIO" ]; then
    echo "== sin cambios nuevos: salto la compilacion =="
else
    echo "== compilando =="
    cd "$RAIZ/port"
    if make rayapp RAYLIB_HOME="$RAYLIB_HOME"; then
        :
    else
        echo "!! fallo la compilacion (revisa el error de arriba)."
        exit 1
    fi
fi

# ---- 3) ejecutar ----
if [ "${BUILD_ONLY:-0}" = "1" ]; then
    echo "== BUILD_ONLY: no ejecuto =="
    exit 0
fi

echo "== ejecutando =="
cd "$RAIZ/port"
exec ./build/rayapp ../extracted/assets/res "$@"
