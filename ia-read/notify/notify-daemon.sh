#!/bin/sh
# notify-daemon.sh: pita (beep3.wav, 3 pitidos en 1.5s) cuando la IA ACTUALIZA
# LA RAMA `notify`. Convencion de senal:
#   - push a `main`          = trabajo normal (NO pita)
#   - push a rama `notify`   = LOTE TERMINADO: revisar el avance (PITA)
#
# La rama notify se actualiza con un commit vacio etiquetando el lote:
#   git commit --allow-empty -m "LOTE: <resumen>" && git push origin notify
# (forzado sobre el hash anterior: git push -f origin HEAD:notify)
#
# Instalacion en Void (runit, sin systemd): ver README.md (autostart de
# sesion, cron @reboot, o notify-start.sh a mano).
#
# Env vars:
#   OPENAURUM_REPO   ruta del clone (default ~/proyectos/open-aurum)
#   OPENAURUM_POLL   intervalo de sondeo en segundos (default 30)
#   OPENAURUM_REF    ref vigilada (default refs/heads/notify)
#   NOTIFY_PLAY_CMD  comando alternativo de reproduccion (para probar:
#                    NOTIFY_PLAY_CMD='echo BEEP')

REPO="${OPENAURUM_REPO:-$HOME/proyectos/open-aurum}"
INTERVAL="${OPENAURUM_POLL:-30}"
REF="${OPENAURUM_REF:-refs/heads/notify}"
WAV="$(cd "$(dirname "$0")" && pwd)/beep3.wav"

play_beep() {
    if [ -n "$NOTIFY_PLAY_CMD" ]; then
        eval "$NOTIFY_PLAY_CMD"
        return
    fi
    for p in paplay pw-play aplay ffplay; do
        if command -v "$p" >/dev/null 2>&1; then
            case "$p" in
                aplay)  aplay -q "$WAV" >/dev/null 2>&1 ;;
                ffplay) ffplay -autoexit -nodisp -loglevel quiet "$WAV" \
                            >/dev/null 2>&1 ;;
                *)      "$p" "$WAV" >/dev/null 2>&1 ;;
            esac
            return
        fi
    done
    printf '\a'    # sin reproductor de audio: campana de consola
}

echo "notify-daemon: repo=$REPO ref=$REF poll=${INTERVAL}s"
last=""
while :; do
    cur=$(git -C "$REPO" ls-remote origin -h "$REF" 2>/dev/null |
          cut -f1)
    if [ -n "$cur" ] && [ -n "$last" ] && [ "$cur" != "$last" ]; then
        echo "notify-daemon: senal nueva en $REF ($cur) -> BEEP"
        play_beep
    fi
    [ -n "$cur" ] && last=$cur
    sleep "$INTERVAL"
done
