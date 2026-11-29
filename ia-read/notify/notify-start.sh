#!/bin/sh
# notify-start.sh: arranca el daemon una sola vez (guard con pidfile).
# Uso en autostart de sesion (ver README.md) o a mano:
#   ~/proyectos/open-aurum/ia-read/notify/notify-start.sh
PIDFILE="$HOME/.cache/open-aurum-notify.pid"
DIR="$(cd "$(dirname "$0")" && pwd)"

if [ -f "$PIDFILE" ] && kill -0 "$(cat "$PIDFILE")" 2>/dev/null; then
    exit 0
fi
mkdir -p "$(dirname "$PIDFILE")"
nohup sh "$DIR/notify-daemon.sh" >> "$HOME/.cache/open-aurum-notify.log" \
    2>&1 &
echo $! > "$PIDFILE"
