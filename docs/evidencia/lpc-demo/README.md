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

## Alternativas chibi (comparativo)

- `antifarea_chibi.png` — Antifarea's RPG Sprite Set 1 (OpenGameArt, CC-BY 3.0,
  atribucion): 12 personajes 96x144 estilo chibi SNESS con walk/attack ya
  incluidos, mas bonito que LPC pero NO paperdoll (personajes prefabricados).
- Candidatos verificados en itch.io (descarga manual, el sitio bloquea bots):
  * CozyRic "Cozy Characters - Modular Pixel Art Character Kit (452 Layers,
    9 Animations, 4 Directions)" — CC0, el mas completo: 2 cuerpos, 8 pieles,
    160 pelos, 190 ropas. https://cozyric.itch.io/
  * CozyRic "Modular chibi character kit: base body + 119 items, 13 anims,
    8 direcciones" — CC0. https://cozyric.itch.io/
  * HEROES 99 (AU_pixel) — pack animado completo con herramientas de capas
    de la comunidad. https://au-pixel.itch.io/heroes99
  * Paper Doll Chibi Heroes ($3) — 4 pieles x 14 pelos x 14 cascos x 21
    ropas x 21 armas, capas alineadas.
  * Time Fantasy (finalbossblues) — packs gratuitos de tiles y sprites chibi
    JRPG estilo SNES (no paperdoll). https://finalbossblues.itch.io/
