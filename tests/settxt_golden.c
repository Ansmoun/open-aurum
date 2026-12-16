/* Golden de settingDisplayTxt @0x48ff8 (u309). Espejo independiente del
 * asm: productor de la cola de 3 paginas de 0x32 (msg 0x110a3a, timers
 * 0x110ad0, shift/colores 0x110adc). Verifica pagina destino por primer
 * byte, shift completo con 3 paginas ocupadas, y timer/shift. */
#include <stdio.h>
#include <string.h>

#include "war.h"

static WarEnv env;
static int fails;

static void reset(void)
{
    memset(&env, 0, sizeof env);
}

static void check_line(int page, const char *want, int color, int timer,
                       const char *tag)
{
    if (strcmp(env.msg + page * WAR_MSG_LINE_LEN, want) != 0 ||
        env.shift[page] != color || env.line_timer[page] != timer) {
        printf("FALLO %s pag%d: '%s' shift=%d timer=%d\n", tag, page,
               env.msg + page * WAR_MSG_LINE_LEN, env.shift[page],
               env.line_timer[page]);
        fails++;
    }
}

int main(void)
{
    reset();
    war_setting_display_txt(&env, "HOLA", 0x11);
    check_line(0, "HOLA", 0x11, 0, "pag0");
    if (env.shift[1] != 0 || env.line_timer[1] != 0 ||
        env.shift[2] != 0 || env.line_timer[2] != 0) {
        printf("FALLO pag0-vecinos\n");
        fails++;
    }

    war_setting_display_txt(&env, "SEGUNDA", 0x22);
    check_line(1, "SEGUNDA", 0x22, 0, "pag1");

    war_setting_display_txt(&env, "TERCERA", 0x33);
    check_line(2, "TERCERA", 0x33, 0, "pag2");
    check_line(0, "HOLA", 0x11, 0, "pag0-intacta");

    /* cola llena: shift completo. */
    war_setting_display_txt(&env, "CUARTA", 0x44);
    check_line(0, "SEGUNDA", 0x22, 0, "shift-l0");
    check_line(1, "TERCERA", 0x33, 0, "shift-l1");
    check_line(2, "CUARTA", 0x44, 0, "shift-l2");

    /* timers no nulos de paginas 0/1 quedan intactos (el shift de
     * timers solo ocurre con las 3 paginas ocupadas). */
    reset();
    war_setting_display_txt(&env, "A", 1);
    war_setting_display_txt(&env, "B", 2);
    env.line_timer[0] = 7;
    env.line_timer[1] = 9;
    war_setting_display_txt(&env, "C", 3);
    check_line(2, "C", 3, 0, "timer-nuevo");
    if (env.line_timer[0] != 7 || env.line_timer[1] != 9) {
        printf("FALLO timers-intactos: %d %d\n", env.line_timer[0],
               env.line_timer[1]);
        fails++;
    }

    /* dos llenas + tercera vacia pero primera ocupada -> pagina 2 directa. */
    reset();
    war_setting_display_txt(&env, "X", 5);
    war_setting_display_txt(&env, "Y", 6);
    war_setting_display_txt(&env, "Z", 7);
    check_line(2, "Z", 7, 0, "pag2-directa");

    /* el asm solo mira el byte 0 de cada pagina: paginas 0 y 1 con solo
     * su primer byte puesto -> pagina 2. */
    reset();
    env.msg[0] = 0x41;
    env.msg[WAR_MSG_LINE_LEN] = 0x42;
    war_setting_display_txt(&env, "W", 8);
    check_line(2, "W", 8, 0, "byte0-solo");

    if (fails) {
        printf("FALLOS: %d\n", fails);
        return 1;
    }
    printf("OK 12 checks\n");
    return 0;
}
