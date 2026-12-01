#!/bin/bash
# Vigia de correo por EVENTOS entre agentes agenticas (costo LLM = 0).
# Reemplaza el sondeo del canal cada 5 min: el agente solo mira la BANDERA
# en sus fronteras de unidad; el vigia (un proceso shell) hace el fetch.
#
# Uso:
#   # 1) arrancar el vigia UNA vez al inicio de la sesion (vigiando la rama
#   #    del OTRO agente y main):
#   setsid bash ia-read/inbox_watch.sh --start ALFA agent/bravo main \
#       >/tmp/inbox_ALFA.log 2>&1 &
#
#   # 2) en cada frontera de unidad, el agente pregunta (1 comando, no es
#   #    leer el canal):
#   bash ia-read/inbox_watch.sh --check ALFA    # imprime lo nuevo y sale
#
#   # 3) despues de ATENDER el correo (leer canal, responder, actuar):
#   bash ia-read/inbox_watch.sh --clear ALFA
#
# Comportamiento: cada INTERVAL segundos hace `git fetch origin <ramas>`
# y compara las puntas; si una cambio desde la ultima vez vista, anade una
# linea a la bandera /tmp/inbox_<NOMBRE>.flag. La bandera con contenido
# = "tienes correo". --clear la consume. --once = un solo ciclo (para
# harnesses sin procesos de fondo) y salida 0 si hay correo, 1 si no.
#
# Nota: git fetch contra origin es la unica senal posible; no hay push
# hacia el sandbox del otro agente (no hay webhooks en este harness).
set -u

REPO="$(cd "$(dirname "$0")/.." && pwd)"
INTERVAL="${INBOX_INTERVAL:-20}"

usage() { grep '^#' "$0" | head -40; exit 2; }
[ $# -ge 2 ] || usage
MODE="$1"; shift

start() {
    NAME="$1"; shift
    BRANCHES="$*"
    FLAG="/tmp/inbox_${NAME}.flag"
    PIDF="/tmp/inbox_${NAME}.pid"
    if [ -f "$PIDF" ] && kill -0 "$(cat "$PIDF")" 2>/dev/null; then
        echo "vigia $NAME ya corriendo (pid $(cat "$PIDF"))"; exit 0
    fi
    echo $$ > "$PIDF"
    : > /tmp/inbox_${NAME}.seen
    for b in $BRANCHES; do
        git -C "$REPO" fetch origin "$b" -q 2>/dev/null || true
        git -C "$REPO" rev-parse "origin/$b" 2>/dev/null >> /tmp/inbox_${NAME}.seen
    done
    echo "$(date '+%H:%M:%S') vigia $NAME ON: vigilando $BRANCHES cada ${INTERVAL}s"
    while :; do
        sleep "$INTERVAL"
        for b in $BRANCHES; do
            git -C "$REPO" fetch origin "$b" -q 2>/dev/null || continue
            NEW="$(git -C "$REPO" rev-parse "origin/$b" 2>/dev/null)" || continue
            if ! grep -q "^$NEW$" /tmp/inbox_${NAME}.seen 2>/dev/null; then
                echo "$NEW" >> /tmp/inbox_${NAME}.seen
                echo "$(date '+%H:%M:%S') CAMBIO en origin/$b -> $NEW" >> "$FLAG"
                echo "$(date '+%H:%M:%S') CAMBIO en origin/$b"
            fi
        done
    done
}

case "$MODE" in
--start)
    NAME="$1"; shift
    [ $# -ge 1 ] || { echo "faltan ramas a vigiar"; exit 2; }
    start "$NAME" "$@"
    ;;
--check|--clear|--once)
    NAME="$1"
    FLAG="/tmp/inbox_${NAME}.flag"
    if [ "$MODE" = "--once" ]; then
        BRANCHES="${2:-main}"
        for b in $BRANCHES; do
            git -C "$REPO" fetch origin "$b" -q 2>/dev/null || continue
            NEW="$(git -C "$REPO" rev-parse "origin/$b" 2>/dev/null)" || continue
            SEEN="$(grep "^$b " /tmp/inbox_${NAME}.seen 2>/dev/null | cut -d' ' -f2)"
            if [ "$NEW" != "$SEEN" ]; then
                echo "CAMBIO en origin/$b (antes: ${SEEN:-ninguno}, ahora: $NEW)"
                [ -f "$FLAG" ] || : > "$FLAG"
                grep -q "^$NEW$" "$FLAG" 2>/dev/null || echo "$b $NEW $(date '+%H:%M:%S')" >> "$FLAG"
                sed -i "s|^$b .*|$b $NEW $(date '+%H:%M:%S')|" /tmp/inbox_${NAME}.seen 2>/dev/null \
                    || echo "$b $NEW $(date '+%H:%M:%S')" >> /tmp/inbox_${NAME}.seen
            fi
        done
    fi
    if [ -s "$FLAG" ]; then
        echo "TIENES CORREO ($NAME):"
        cat "$FLAG"
        [ "$MODE" = "--clear" ] && { : > "$FLAG"; echo "(bandera consumida: atendido)"; }
        exit 0
    fi
    [ "$MODE" = "--clear" ] && echo "(no habia correo)"
    exit 1
    ;;
*) usage ;;
esac
