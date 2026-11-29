# Sistema de notificacion (beep en la maquina de Ansmoun)

Resumen rapido. Los detalles completos viven en:
- `ia-read/notify/README.md` — instalacion en Void Linux (xinitrc, runit, sin systemd)
- `ia-read/ENV.md` §9 — regla de uso para la IA (cuando senalar y cuando no)

## Como funciona

1. La IA, SOLO cuando cierra un lote completo para revision visual, manda una
   senal: un push a la rama dedicada `notify` via commit-tree (fast-forward,
   nunca fuerza, nunca toca main):

   ```sh
   cd <repo>
   NEW=$(git commit-tree 'HEAD^{tree}' -p HEAD -m "SENAL: <descripcion del lote>")
   git push origin $NEW:refs/heads/notify
   ```

2. El daemon en la maquina del usuario (`ia-read/notify/notify-daemon.sh`,
   arrancado con `notify-start.sh`) hace polling de
   `git ls-remote origin refs/heads/notify` cada 30s; cuando el hash cambia,
   reproduce `beep3.wav` (3 pitidos de 0.2s en 1.5s, 1000 Hz) con paplay.

## Reglas

- Pushes normales a `main` NO piten (el usuario los sigue con git pull).
- La senal es SOLO de "lote cerrado, tocame revisar".
- Log del daemon: `~/.cache/open-aurum-notify.log`.
- Probado y confirmado por el usuario: "Funciona perfectamente".
