# Demo de factibilidad: paperdoll LPC (personajes libres, NO del port de AurumbladeEX)

Generado en el sandbox con el sistema Universal LPC Spritesheet
(liberatedpixelcup, CC0/CC-BY-SA/OGA-BY — atribuir a los artistas si se usa):

- `heroe1_walk.png` — sheet completo compuesto: cuerpo + pantalones + pelo +
  espada larga (2 capas: detras z=9, delante z=140), 9 frames x 4 direcciones.
- `heroe1.png` — preview x3 del ciclo de caminar (hacia abajo).
- `heroe2_walk.png` / `heroe2.png` — segunda variante (cuerpo/pelo distintos,
  sin arma): el paperdoll es combinatorio, no arte unico.

Composicion: script de ~50 lineas de Python (PIL) apilando PNGs de capas por
zPos — el mismo concepto del sistema de paperdoll de AurumbladeEX.
NOTA: estos ficheros NO forman parte del port; son demo para decisiones de
proyectos futuros del usuario.
