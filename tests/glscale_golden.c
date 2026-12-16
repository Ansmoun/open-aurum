/* Golden del par GL_SetScale/GL_GetScale @0x6ce88/0x6ce98 (u-BM5.70).
 * Espejo trivial: setter/getter de 1 palabra sobre g_gl_scale
 * (.bss inicia 0). Compila tests/glscale_golden.c + grp.c. */
#include <stdio.h>
#include <stdlib.h>

#include "grp.h"

int main(int argc, char **argv)
{
    int i;

    if (argc < 2)
        return 2;
    printf("init=%d|", gl_get_scale());
    for (i = 1; i < argc; i++) {
        gl_set_scale((int)strtol(argv[i], 0, 0));
        printf("%d,", gl_get_scale());
    }
    printf("done\n");
    return 0;
}
