/* strtable_es_data.h - ESPANOL del port (NO generado del arsc: el original
 * solo trae locales EN/ja/ko, ver tools/extract_strings.py). Mismo criterio
 * que SDIADATA para los dialogos (docs/dialogos.md 9.2): traduccion propia
 * del port. Solo los strings de UI que el port resuelve; cualquier clave
 * ausente cae al pool EN (strtable.c). Sin acentos ni enie: la fuente
 * bitmap del front-end y la default de raylib no tienen esos glifos
 * (uitext_font.inc, 47 glifos ASCII). Ordenado por num (busqueda binaria). */
#ifndef STRTABLE_ES_DATA_H
#define STRTABLE_ES_DATA_H

#include "strtable_data.h"

#define STRTABLE_ES_N 16
static const StrEntry STRTABLE_ES[] = {
    {-3, "Una Arquimaga de magia poderosa. El poder de su destruccion es temido por sus enemigos"},
    {-2, "Conocido como Blood Striker. Su poderoso ataque con armas pesadas destruye todo lo que tiene delante."},
    {-1, "Caballero de las sombras con esgrima veloz y esplendida. Imparable en combate y temido por sus enemigos"},
    {0, "NUEVA PARTIDA"},
    {1, "CONTINUAR"},
    {2, "AJUSTES"},
    {3, "AYUDA"},
    {5, "PERSONAJE"},
    {6, "Elegir"},
    {14, "Ajustes"},
    {20, "Vibracion"},
    {21, "Mini mapa"},
    {22, "Efectos de sonido"},
    {261, "Allen"},
    {262, "Sigmund"},
    {263, "Enoshu"},
};

#endif
