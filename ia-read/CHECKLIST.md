# CHECKLIST de arranque de sesion (5 comandos, <2 min)

Ejecutar en orden; si un paso falla, mirar la seccion correspondiente de
`ENV.md` y re-ejecutar el script de setup indicado.

```bash
REPO=/workspace/github__Ansmoun__open-aurum

# 0b) Dependencias python de la suite dorada (sandbox limpio no las trae;
#     sin esto fallan golden_test/dlgkey/ingamemenu/frame/scaled/ui):
pip3 install --user pillow capstone pyelftools

# 0) ATAJ0 UNICO (recomendado): TODO el entorno en una orden, idempotente
#    (x11root + raylib rlsw + shim + Xvfb + make all + make rayapp + suite
#    + smoke). Si termina en "SANDBOX LISTO ... suite: verde", los pasos
#    1-5 ya estan hechos y puedes saltarlos.
bash $REPO/ia-read/setup_sandbox_all.sh

# 1) Repo sano y en la rama correcta (debe ser main, arbol limpio)
git -C $REPO status --short && git -C $REPO log --oneline -3

# 2) Stack X11/GL + Xvfb + gdb presentes (si falta: bash ia-read/setup_x11root.sh)
ls /workspace/x11root/usr/bin/Xvfb /workspace/x11root/usr/bin/xkbcomp \
   /workspace/x11root/usr/bin/gdb /workspace/x11root/usr/lib/x86_64-linux-gnu/libX11.so.6

# 3) raylib 6 software presente (si falta: bash ia-read/setup_raylib6_rlsw.sh)
ls /workspace/raylib-src-6/src/libraylib.a

# 4) Xvfb arriba (si no hay proceso vivo, arrancar con el shim; ver abajo)
pgrep -f "usr/bin/Xvfb" | grep -v defunct || {
  cc -shared -fPIC -O2 -o /tmp/xkbshim2.so $REPO/ia-read/src/xkbshim2.c -ldl
  # IMPORTANTE: compilar el shim ANTES de lanzar; env inline; sin nohup;
  # verificar despues con el xt de abajo (un Xvfb medio-muerto da segfault
  # en RGFW_initPlatform_X11 al conectar clientes).
  export LD_LIBRARY_PATH=/workspace/x11root/usr/lib/x86_64-linux-gnu
  LD_PRELOAD=/tmp/xkbshim2.so setsid /workspace/x11root/usr/bin/Xvfb :99 \
    -screen 0 1280x800x24 -xkbdir /workspace/x11root/usr/share/X11/xkb \
    > /tmp/xvfb.log 2>&1 &
  sleep 3
  grep -c "not found\|Fatal" /tmp/xvfb.log   # debe imprimir 0
}

# 5) Smoke test end-to-end (build rayapp + suite + captura)
cd $REPO/port && make rayapp RAYLIB_HOME=/workspace/raylib-src-6 \
  RAYLIB_LDFLAGS="-L/workspace/x11root/usr/lib/x86_64-linux-gnu -lX11 -lXrandr -lXext -lXrender -lGL -lGLX -lGLdispatch -lxcb -lXau -lXdmcp"
cd $REPO && for t in tests/*_test.py; do python3 $t >/dev/null || echo "FALLA: $t"; done
export LD_LIBRARY_PATH=/workspace/x11root/usr/lib/x86_64-linux-gnu DISPLAY=:99
$REPO/port/build/rayapp ../extracted/assets/res --shot /tmp/smoke.png 60 --screen title && ls -la /tmp/smoke.png
```

Resultado esperado del paso 5: suite sin lineas "FALLA:", y en el log del
rayapp: `Platform backend: DESKTOP (RGFW)` + `RLSW` + `Screenshot taken
successfully`. La captura /tmp/smoke.png debe mostrar el titulo (logo + 4
opciones con texto).

Luego (orden completo en `ia-read/README.md`):
1. `ia-read/ORDENES.md` — TODAS las reglas vigentes (obligatorio antes de
   tocar codigo).
2. `Agentics-Guide.md` (raiz del repo) — si la sesion es con 2 agentes
   agenticas (ALFA + BRAVO); revisar tambien `docs/canal_agenticas.md`.
3. `ENV.md` (detalle del sandbox), `docs/FALLOS.md` (fallos vivos),
   `docs/globals.md` y `git log` reciente.
