# Notificacion por beep (maquina de Ansmoun, Void Linux)

La IA no puede contactar tu maquina directamente. La senal es **una rama
dedicada `notify` en GitHub**:

- push a `main` = trabajo normal incremental (NO pita)
- push a la rama `notify` = **LOTE TERMINADO: revisar el avance** (PITA:
  3 pitidos en 1.5s con `beep3.wav`)

La IA solo actualiza `notify` al cerrar un lote de trabajo para revision.

## Instalacion en Void (runit, sin systemd)

Probar el sonido a mano primero (deben sonar 3 pitidos en 1.5s):

```bash
cd ~/proyectos/open-aurum && git pull
paplay ia-read/notify/beep3.wav    # o: aplay ia-read/notify/beep3.wav
```

Arrancar el daemon ahora mismo (vive hasta apagar):

```bash
~/proyectos/open-aurum/ia-read/notify/notify-start.sh
cat ~/.cache/open-aurum-notify.log   # confirmar: repo=... ref=refs/heads/notify
```

Que arranque solo al iniciar sesion (elegir UNA):

1. **Autostart de sesion X** (lo mas simple en Void): anadir al final de
   `~/.xinitrc` (o `~/.xprofile` si usas display manager), ANTES de ejecutar
   el WM:
   ```bash
   ~/proyectos/open-aurum/ia-read/notify/notify-start.sh &
   ```
2. **cron** (si tienes crond activo):
   ```bash
   crontab -e
   # anadir la linea:
   @reboot ~/proyectos/open-aurum/ia-read/notify/notify-start.sh
   ```
3. **runit de usuario** (si lo tienes montado): enlazar un dir de servicio
   que ejecute `notify-daemon.sh` con `chpst -u` de tu usuario.

El guard con pidfile hace que sea seguro llamarlo varias veces: si ya corre,
no duplica el proceso.

## Notas

- Reproductores soportados en orden: `paplay` (PulseAudio) / `pw-play`
  (PipeWire) / `aplay` (ALSA) / `ffplay`; sin ninguno, campana de consola.
- No hace falta `git fetch`: usa `git ls-remote` (1 peticion ligera cada
  30s; `OPENAURUM_POLL` para cambiar).
- El primer sondeo tras arrancar solo fija el hash base (no pita).
- Latencia maxima de la notificacion = intervalo de sondeo.
- Log: `~/.cache/open-aurum-notify.log`. Parar: `kill $(cat
  ~/.cache/open-aurum-notify.pid)`.
