/* Golden del helper packColorFields @ELF 0x6cb1c (u-D11; trazado en
 * docs/c05_fase2_retrazado.md §109), interno de GL_CreateTextTexture
 * @0x6cb58 y GL_CreateMultiTextTexture @0x6cb9c.
 *
 * CLI: texturecluster <caso>. Imprime el color empaquetado en hex.
 * El original lee los tres campos via JNI; aqui entran ya leidos.
 * Quirk 1:1: (f1<<16)|(f2<<8)|f3 SIN mascaras de 8 bits (OR, no suma).
 * Espejo independiente: tests/texturecluster_test.py.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "uitext.h"

int main(int argc, char **argv)
{
    uint32_t f1, f2, f3;
    const char *cs;

    if (argc != 2)
        return 2;
    cs = argv[1];
    if (!strcmp(cs, "negro")) { f1 = 0; f2 = 0; f3 = 0; }
    else if (!strcmp(cs, "blanco")) { f1 = 0xff; f2 = 0xff; f3 = 0xff; }
    else if (!strcmp(cs, "rojo")) { f1 = 0xff; f2 = 0; f3 = 0; }
    else if (!strcmp(cs, "verde")) { f1 = 0; f2 = 0xff; f3 = 0; }
    else if (!strcmp(cs, "azul")) { f1 = 0; f2 = 0; f3 = 0xff; }
    else if (!strcmp(cs, "arbitra")) { f1 = 0x12; f2 = 0x34; f3 = 0x56; }
    else if (!strcmp(cs, "desborde_g")) { f1 = 0; f2 = 0x1ff; f3 = 0; }
    else if (!strcmp(cs, "desborde_b")) { f1 = 0; f2 = 0; f3 = 0x123; }
    else if (!strcmp(cs, "desborde_r")) { f1 = 0x1ff; f2 = 0; f3 = 0; }
    else if (!strcmp(cs, "or_mezcla")) { f1 = 0x1; f2 = 0x100; f3 = 0x10000; }
    else {
        return 2;
    }
    printf("%08x\n", uitext_pack_color_fields(f1, f2, f3));
    return 0;
}
