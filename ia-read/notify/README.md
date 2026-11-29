# Notificacion por beep (maquina de Ansmoun)

La IA no puede contactar tu maquina directamente: la senal es **un push a
`origin/main`** (la IA pushea un commit por cada unidad verificada). Este
daemon hace polling de `git ls-remote` y, cuando cambia el hash de main,
reproduce `beep3.wav` = 3 pitidos de 0.2s en 1.5s.

## Instalacion (una sola vez)

```bash
cd ~/proyectos/open-aurum
mkdir -p ~/.config/systemd/user
cp ia-read/notify/open-aurum-notify.service ~/.config/systemd/user/
systemctl --user daemon-reload
systemctl --user enable --now open-aurum-notify
```

Comprobar que vive:

```bash
systemctl --user status open-aurum-notify
journalctl --user -u open-aurum-notify -f
```

Probar el sonido a mano (debe pitar 3 veces en 1.5s):

```bash
paplay ia-read/notify/beep3.wav    # o: aplay ia-read/notify/beep3.wav
```

Probar el ciclo completo (debe pitar ~30s despues de un push):

```bash
OPENAURUM_POLL=5 ia-read/notify/notify-daemon.sh
```

## Notas

- Requiere un reproductor: `paplay` (PulseAudio) / `pw-play` (PipeWire) /
  `aplay` (ALSA) / `ffplay`. Si no hay ninguno, usa la campana de consola.
- No hace falta `git fetch`: usa `git ls-remote` (una peticion ligera cada
  30s por defecto, `OPENAURUM_POLL` para cambiarlo).
- El primer sondeo tras arrancar solo establece el hash base (no pita).
- Si tu repo no esta en `~/proyectos/open-aurum`, editar
  `Environment=OPENAURUM_REPO=...` en el .service o exportar la variable.
- La latencia maxima de la notificacion = `OPENAURUM_POLL` (30s default).
