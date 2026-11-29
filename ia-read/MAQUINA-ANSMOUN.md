# Maquina del usuario (Ansmoun) — rutas y comandos reales

Info dada por el usuario (turno 7). A diferencia del sandbox, aqui hay GPU,
X11 de sistema y audio; NO hacen falta Xvfb, x11root, LD_LIBRARY_PATH ni
los parches rlsw (eso es solo del sandbox, ver ENV.md).

## Rutas fijas de la maquina

- Repo:            `/home/ansmoun/proyectos/open-aurum`
- raylib 6:        `/home/ansmoun/Descargas/raylib`  (el Makefile espera
  `$(RAYLIB_HOME)/src/libraylib.a`, es decir
  `/home/ansmoun/Descargas/raylib/src/libraylib.a` tras compilar raylib)
- Assets del juego: `<repo>/extracted/assets/res` (van commiteados)

## Bajar la ultima version, compilar y ejecutar

```bash
cd /home/ansmoun/proyectos/open-aurum
git pull

# (solo la primera vez, o si cambia raylib) compilar raylib:
cd /home/ansmoun/Descargas/raylib/src && make -j$(nproc) && cd /home/ansmoun/proyectos/open-aurum

# compilar el port:
cd port
make rayapp RAYLIB_HOME=/home/ansmoun/Descargas/raylib

# ejecutar el juego (ventana + audio, arranque 1:1 desde los logos):
./build/rayapp ../extracted/assets/res
```

En el PC con GPU los LDFLAGS default del Makefile (`-lX11 -lXrandr -lXi
-lXcursor -lXinerama -lGL`) son correctos; no pasar el RAYLIB_LDFLAGS largo
del sandbox.

## Otras ejecuciones utiles

```bash
./build/rayapp ../extracted/assets/res --shot captura.png 240   # captura con ventana
./build/rayapp ../extracted/assets/res --png captura.png 240    # captura headless (sin ventana)
./build/rayapp ../extracted/assets/res --png c.png 160 --screen boot  # solo arranque
```

Nota: si `make` no encuentra `libraylib.a`, falta compilar raylib (paso de
arriba). Si raylib estuviera en otra subruta (p.ej. `raylib/raylib/`),
ajustar RAYLIB_HOME apuntando a la carpeta que CONTIENE `src/`.
