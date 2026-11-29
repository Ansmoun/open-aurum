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

# ---- 1) actualizar codigo (paso a paso, con timeouts y ticker) ----
echo "== actualizando codigo =="
export GIT_TERMINAL_PROMPT=0
HEAD_ANTES="$(git -C "$RAIZ" rev-parse HEAD)"
echo "-- estado local:"
git --no-pager -C "$RAIZ" status -sb | head -3

SIN_RED=0
if command -v timeout >/dev/null 2>&1; then
    echo "-- conectando a github (probe, timeout 30s)..."
    if ! timeout 30 git -C "$RAIZ" ls-remote -h origin refs/heads/main >/dev/null 2>&1; then
        echo "!! github no respondio en 30s (internet lento o caido)."
        echo "   sigo con el codigo local, sin actualizar."
        SIN_RED=1
    fi
fi

if [ "$SIN_RED" = "0" ]; then
    LOGF="${TMPDIR:-/tmp}/open-aurum-fetch.log"
    echo "-- descargando (timeout 600s; el detalle de git aparece al terminar)..."
    rm -f "$LOGF"
    if command -v timeout >/dev/null 2>&1; then
        timeout 600 git -C "$RAIZ" fetch --progress origin main >"$LOGF" 2>&1 &
    else
        git -C "$RAIZ" fetch --progress origin main >"$LOGF" 2>&1 &
    fi
    GPID=$!
    i=0
    while kill -0 "$GPID" 2>/dev/null; do
        i=$((i+1))
        sleep 1
        printf "\r   descargando... %03ds (max 600s)" "$i"
        if [ "$i" -ge 600 ]; then kill -9 "$GPID" 2>/dev/null; fi
    done
    wait "$GPID"
    RC=$?
    printf "\n"
    sed 's/^/   /' "$LOGF"
    if [ "$RC" != "0" ]; then
        echo "!! git fetch fallo (codigo $RC: timeout o red). Sigo con el codigo local."
        SIN_RED=1
    fi
fi

if [ "$SIN_RED" = "0" ]; then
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
fi

git --no-pager -C "$RAIZ" log --oneline -3 | cut -c1-140

# ---- 2) compilar (solo si hubo cambios nuevos o fuentes sucias) ----
HEAD_DESPUES="$(git -C "$RAIZ" rev-parse HEAD)"
BINARIO="$RAIZ/port/build/rayapp"
SUCIO="$(git -C "$RAIZ" status --porcelain -- port | head -1)"
STAMP="$RAIZ/port/build/.built_at"
# compilar si el binario no corresponde al HEAD actual (no solo si el pull
# trajo algo): un binario viejo de un commit anterior DEBE recompilarse.
if [ "$HEAD_ANTES" = "$HEAD_DESPUES" ] && [ -z "$SUCIO" ] && [ -x "$BINARIO" ] \
   && [ -f "$STAMP" ] && [ "$(cat "$STAMP")" = "$HEAD_DESPUES" ]; then
    echo "== sin cambios nuevos: salto la compilacion =="
else
    echo "== compilando =="
    cd "$RAIZ/port"
    if make rayapp RAYLIB_HOME="$RAYLIB_HOME"; then
        mkdir -p "$RAIZ/port/build"
        git -C "$RAIZ" rev-parse HEAD > "$STAMP"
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
