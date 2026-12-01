/* Golden de strhalf.c (getStrHalfHeight @0x62622). Driver
 * stdin-driven; el test python compara contra un espejo
 * independiente desde el asm (capstone).
 *
 * Comandos:
 *   font <v>        retorno scriptado de GL_GetFontType
 *   height <v>      retorno scriptado de GL_GetMultilineStringHeight
 *   calc <maxw>     str_half_height(text, maxw)
 *   dump            log de hooks (F = GetFontType, M = Multiline) + R
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "strhalf.h"

static int font_ret;
static int height_ret;
static char logbuf[32][48];
static int nlog;

static int h_font(void)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "F");
    return font_ret;
}
static int h_ml_height(const char *text, int max_w, int font_type)
{
    (void)text;
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "M %d %d",
             max_w, font_type);
    return height_ret;
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    char line[128];
    StrHalfEnv env;

    env.gl_get_font_type = h_font;
    env.gl_get_multiline_string_height = h_ml_height;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "font")) {
            font_ret = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "height")) {
            height_ret = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "calc")) {
            int max_w = (int)strtol(tok(), 0, 0);
            int r = str_half_height(&env, "T", max_w);
            snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "R %d", r);
        } else if (!strcmp(t, "dump")) {
            int i;
            for (i = 0; i < nlog && i < 32; i++)
                printf("%s\n", logbuf[i]);
            nlog = 0;
        }
    }
    return 0;
}
