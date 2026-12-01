/* Golden de question.c (questionPopupKey @0x2b1f8 / drawEventPopup
 * @0x4b388). Driver stdin-driven: el test python compara contra un
 * espejo independiente desde el asm (capstone).
 *
 * Comandos:
 *   flag <v>            draw_flag byte (0x1066f8)
 *   keyv <v>            key global (0x1066f4)
 *   conf <v>            confirm byte (0x10ede0)
 *   qkey                questionPopupKey (imprime "qk=<ret> conf=<byte>")
 *   ptype <v>           tipo actual (lo devuelve el hook get_popup_type)
 *   qdraw               drawEventPopup
 *   dump                conf + log de hooks (T<tipo>/S/M/I)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "question.h"

static unsigned char drawflag, conf;
static int keyg, ptype;
static int wid, gsort_ret;
static unsigned char sbyte;
static char logbuf[64][16];
static int nlog;

static void h_set_popup_type(int t)
{
    snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], "T%d", t);
}
static int h_get_popup_type(void) { return ptype; }
static void h_draw_simple(void) { snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], "S"); }
static void h_draw_mutibox(void) { snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], "M"); }
static void h_draw_image(void) { snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], "I"); }
static int h_gsort(int b)
{
    snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], "G %d", b);
    return gsort_ret;
}
static void h_wear(int id, int idx, int slot)
{
    snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], "W %d %d %d",
             id, idx, slot);
}
static void h_set_net(void)
{
    snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], "N");
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    char line[256];
    QuestionEnv env;

    env.draw_flag = &drawflag;
    env.key_global = &keyg;
    env.confirm_byte = &conf;
    env.set_popup_type = h_set_popup_type;
    env.get_popup_type = h_get_popup_type;
    env.draw_simple = h_draw_simple;
    env.draw_mutibox = h_draw_mutibox;
    env.draw_image = h_draw_image;
    env.set_net_no_touch_time = h_set_net;

    LeftRightEnv lenv;
    lenv.draw_flag = &drawflag;
    lenv.key_global = &keyg;
    lenv.confirm_byte = &conf;
    lenv.wear_item_id = &wid;
    lenv.sort_byte = &sbyte;
    lenv.get_sort_index = h_gsort;
    lenv.wear_item = h_wear;
    lenv.set_popup_type = h_set_popup_type;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "flag")) {
            drawflag = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "keyv")) {
            keyg = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "conf")) {
            conf = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "ptype")) {
            ptype = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "qkey")) {
            printf("qk=%d\n", question_popup_key(&env));
        } else if (!strcmp(t, "qdraw")) {
            question_draw_event(&env);
        } else if (!strcmp(t, "wid")) {
            wid = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "sb")) {
            sbyte = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "gsort")) {
            gsort_ret = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "lrkey")) {
            question_leftright_key(&lenv);
        } else if (!strcmp(t, "cashpay")) {
            printf("ck=%d\n", question_cash_pay_key(&env));
        } else if (!strcmp(t, "dump")) {
            int i;
            printf("C %d\n", conf);
            for (i = 0; i < nlog && i < 64; i++)
                printf("%s\n", logbuf[i]);
            nlog = 0;
        }
    }
    return 0;
}
