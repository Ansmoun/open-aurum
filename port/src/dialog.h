/* dialog.h — subsistema de dialogos.
 *
 * Evidencia binaria: loadDialogBuffer @0x5a77c (Ghidra) + readDataByte/
 * readDataShort/readDataString @0x59a2c/0x59a50/0x59c60.
 *
 * Formato REAL (discrepancia con docs/Aurum.md §7.2 "Esquema B": gana el binario):
 *
 *   struct DialogFile {
 *       uint8_t count;                    // readDataByte
 *       struct {
 *           uint16_t speaker;             // readDataShort, little-endian
 *           uint16_t len;                 // readDataShort, little-endian
 *           uint8_t  text[len];           // readDataString (len B + NUL)
 *       } entries[count];
 *   };
 *
 * Ruta por idioma (sprintf en 0x86f8b/0x86f94/0x76fb1, ELF):
 *   lang==0 -> "res/EDIADATA%d.dat" (ingles), lang==2 -> "res/JDIADATA%d.dat"
 *   (japones), resto -> "res/diaData/diaData_%d.dat" (coreano, EUC-KR).
 *   El port anade lang==1 -> "res/SDIADATA%d.dat" (espanol, UTF-8), generado
 *   por tools/pack_sdiadata.py desde EDIADATA + port/i18n/dialogs_es.jsonl:
 *   las entradas marcador de prueba ('이티', EUC-KR) se re-inyectan byte a
 *   byte y deben saltarse al renderizar, el resto es UTF-8.
 *
 * speaker especial de la entry 0 (loadDialogBuffer 0x5a838-0x5a856):
 *   0x6a/0x6b -> flag multi-pagina = 1; 0x6e -> otra bandera; y fija 0x28 (40).
 */
#ifndef DIALOG_H
#define DIALOG_H

#include <stdint.h>

typedef struct {
    int speaker;    /* u16 LE; 0x6a/0x6b/0x6e = comandos de escena, no hablante */
    int len;
    uint8_t *text;  /* payload + NUL (len+1 bytes); codificacion EUC-KR/Shift-JIS/ASCII */
} DialogEntry;

typedef struct {
    int count;
    DialogEntry *entries;
} Dialog;

/* Parse estricto: falla (NULL) si el archivo no se consume hasta EOF exacto
 * (excepto text==NULL permitido solo si len==0). EDIADATA93.dat es la anomalia
 * conocida (speaker de 1 B): queda documentada y devuelve NULL. */
Dialog *dialog_load(const char *path);
void dialog_free(Dialog *d);

/* Ruta del archivo de escena N para el idioma dado
 * (0=EN, 1=ES/port, 2=JP, resto=KO). */
void dialog_scene_path(char *buf, int bufsize, const char *assets_root,
                       int lang, int scene);

#endif
