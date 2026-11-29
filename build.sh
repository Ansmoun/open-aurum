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

# ---- 1) actualizar codigo (paso a paso, para ver donde se detiene) ----
echo "== actualizando codigo =="
export GIT_TERMINAL_PROMPT=0
HEAD_ANTES="$(git -C "$RAIZ" rev-parse HEAD)"
echo "-- estado local:"
git --no-pager -C "$RAIZ" status -sb | head -3
echo "-- descargando (git fetch origin main)..."
if git -C "$RAIZ" fetch --progress origin main; then
    REMOTO="$(git -C "$RAIZ" rev-parse FETCH_HEAD)"
    if [ "$HEAD_ANTES" = "$REMOTO" ]; then
        echo "-- ya estas en la ultima version"
    elif git -C "$RAIZ" merge-base --is-ancestor "$HEAD_ANTES" "$REMOTO"; then
        echo "-- actualizando (fast-forward)..."
        git -C "$RAIZ" merge --ff-only "$REMOTO"
    else
        echo "-- tu main local tiene commits propios; aplicando rebase..."
        if ! git -C "$RAIZ" rebase "$REMOTO"; then
            echo "!! el rebase tuvo conflicto."
            if [ "${FORCE_RESET:-0}" = "1" ]; then
                echo "   FORCE_RESET=1: reset --hard a origin/main (se descarta el local)."
                git -C "$RAIZ" rebase --abort 2>/dev/null || true
                git -C "$RAIZ" reset --hard "$REMOTO"
            else
                echo "   si NADA local te importa, corre: FORCE_RESET=1 ./build.sh"
                exit 1
            fi
        fi
    fi
else
    echo "!! git fetch fallo (red o credenciales). Revisa conexion y corre de nuevo."
    exit 1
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
