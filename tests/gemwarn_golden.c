/* gemwarn_golden.c — conductor dorado de showGemDataChangeWarning
 * @0x6c0c4 (u554, save.c). Lee comandos por stdin e imprime traza
 * determinista; el espejo independiente es tests/gemwarn_test.py.
 *
 * Comandos:
 *   pret <v>      retorno que devuelve el hook callSystemPopup
 *   lstr <s...>   string que devuelve el hook getLocalizedString
 *                 ("-" = vacio; sin comando = SAVE_GEMWARN_KEY)
 *   call          save_show_gem_data_change_warning -> "R <ret>"
 *   two           dos llamadas seguidas (retornos 1 y 0)
 *
 * Tokens de traza (en orden de llamada):
 *   LOC <key>            getLocalizedString (hook)
 *   POP <msg>            callSystemPopup (hook)
 *   R <ret>              retorno de la funcion
 */
#include <stdio.h>
#include <string.h>

#include "save.h"

static SaveCtx C;
static int g_pret;
static const char *g_lstr;

static const char *hk_loc(const char *key)
{
    printf("LOC %s\n", key);
    return g_lstr;
}

static int hk_pop(const char *msg)
{
    printf("POP %s\n", msg ? msg : "(null)");
    return g_pret;
}

static void reset(void)
{
    memset(&C, 0, sizeof C);
    C.get_localized_string = hk_loc;
    C.call_system_popup = hk_pop;
    g_pret = 1;
    g_lstr = SAVE_GEMWARN_KEY;
}

int main(void)
{
    char line[512];
    int r;

    reset();
    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n')
            continue;
        if (sscanf(line, "pret %d", &r) == 1) {
            g_pret = r;
        } else if (strncmp(line, "lstr ", 5) == 0) {
            static char buf[512];
            char *s = line + 5;
            size_t n = strlen(s);
            while (n && (s[n - 1] == '\n' || s[n - 1] == '\r'))
                s[--n] = 0;
            if (strcmp(s, "-") == 0)
                s = "";
            snprintf(buf, sizeof buf, "%s", s);
            g_lstr = buf;
        } else if (strncmp(line, "call", 4) == 0) {
            r = save_show_gem_data_change_warning(&C);
            printf("R %d\n", r);
        } else if (strncmp(line, "two", 3) == 0) {
            g_pret = 1;
            r = save_show_gem_data_change_warning(&C);
            printf("R %d\n", r);
            g_pret = 0;
            r = save_show_gem_data_change_warning(&C);
            printf("R %d\n", r);
        }
    }
    return 0;
}
