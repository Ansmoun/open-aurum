/* strtable.h — resolución de claves KEY_STR_n de resources.arsc.
 *
 * getLocalizedString @0x2cc74 (Ghidra 0x3cc74) devuelve el texto del arsc
 * para una clave; GL_DrawString @0x7c414 la llama internamente, asi que las
 * tablas del motor (CHAR_NAME @0x102210, MAP_NAME @0xbad9f, prompts) pasan
 * la clave cruda y el render resuelve. Aqui: strtable_get(num) -> texto
 * (Ingles, el idioma por defecto del arsc; la traducción ES de dialogos vive
 * en dialog.c/SDIADATA). NULL si la clave no existe.
 */
#ifndef STRTABLE_H
#define STRTABLE_H

/* Clave numerica (CHAR_NAME guarda "261"; prompts guardan "KEY_STR_192"). */
const char *strtable_get(int num);

/* Acepta "261" o "KEY_STR_261"; -1 o NULL -> NULL. */
const char *strtable_get_key(const char *key);

/* HERO_FEATURE_STRING @ELF 0xf0241 (stride 0x9d, claves "HERO_0..2" que
 * getLocalizedString resuelve): descripcion de la pantalla de seleccion
 * drawSelectHero @0x40adc. sel 0..2; NULL si fuera de rango. */
const char *strtable_get_hero_feature(int sel);

/* MAP_NAME @0xbad9f, stride 0x31: resuelve la clave del record map_id y
 * copia el texto a buf (los records finales llevan texto crudo UTF-8, no
 * clave). Devuelve buf o NULL si map_id fuera de rango. */
const char *strtable_get_map_name(int map_id, char *buf, int cap);

#endif
