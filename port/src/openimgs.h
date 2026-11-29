/* openimgs — las 7 imagenes "res/img/open/open_%d.png" del original,
 * residentes en el global 0x11c798 (GOT 0x89664) durante toda la ejecucion
 * (loadOpenImgs @0x70354 solo carga si el slot esta vacio; NUNCA se liberan:
 * las consumen el titulo (drawGameTitle @0x38ee0), el fondo del menu
 * (drawMainMenuBG @0x392b4) y el boton de Facebook (drawMainMenu). */
#ifndef OPENIMGS_H
#define OPENIMGS_H

#include <stdint.h>

/* loadOpenImgs @0x70354: open_%d.png i=0..6, solo si el slot esta vacio. */
void openimgs_load(const char *assets_root);

/* Slot i (0..6); NULL si no cargado. */
const uint8_t *openimgs_get(int i, int *w, int *h);

#endif
