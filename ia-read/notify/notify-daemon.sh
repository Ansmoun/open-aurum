#!/bin/sh
# notify-daemon.sh: pita (beep3.wav, 3 pitidos en 1.5s) cada vez que aparece
# un commit nuevo en origin/main del repo. La IA del port hace push a main
# al terminar cada unidad de trabajo verificada: push = senal.
#
# Instalacion (servicio de usuario, sobrevive al reboot):
#   mkdir -p ~/.config/systemd/user
#   cp ia-read/notify/open-aurum-notify.service ~/.config/systemd/user/
#   systemctl --user daemon-reload
#   systemctl --user enable --now open-aurum-notify
#   journalctl --user -u open-aurum-notify -f     # ver actividad
#
# Probar a mano (sin servicio):
#   OPENAURUM_POLL=10 ia-read/notify/notify-daemon.sh
#
# Env vars:
#   OPENAURUM_REPO   ruta del clone (default ~/proyectos/open-aurum)
#   OPENAURUM_POLL   intervalo de sondeo en segundos (default 30)
#   NOTIFY_PLAY_CMD  comando alternativo de reproduccion (para probar:
#                    NOTIFY_PLAY_CMD='echo BEEP')

REPO="${OPENAURUM_REPO:-$HOME/proyectos/open-aurum}"
INTERVAL="${OPENAURUM_POLL:-30}"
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

echo "notify-daemon: repo=$REPO poll=${INTERVAL}s wav=$WAV"
last=""
while :; do
    cur=$(git -C "$REPO" ls-remote origin -h refs/heads/main 2>/dev/null |
          cut -f1)
    if [ -n "$cur" ] && [ -n "$last" ] && [ "$cur" != "$last" ]; then
        echo "notify-daemon: commit nuevo en origin/main ($cur) -> BEEP"
        play_beep
    fi
    [ -n "$cur" ] && last=$cur
    sleep "$INTERVAL"
done
