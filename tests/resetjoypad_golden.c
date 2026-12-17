/* Golden del layout de joypad iPad (contract_unidades §4, u535):
 * resetJoyPad4iPad @0x4fa8c + resetJoyPadTouchdata4iPad @0x4fb5c.
 *
 * CLI: resetjoy <scr_w> <scr_h>
 * Monta joypadData/JOYPAD_DATA (24 words) sucios, 4 imágenes fake
 * (width/height LCG en +0x14/+0x18) y llama a ambas funciones con el
 * hook load_joypad_from_file (L). Dump: L/JP/JD/TD1/TD2. Espejo
 * independiente: tests/resetjoypad_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ingamemenu.h"
#include "paperdoll.h"

static unsigned int lcg;

static unsigned int rnd(void)
{
    lcg = lcg * 1103515245u + 12345u;
    return lcg >> 16;
}

static unsigned int rjp_jp[24];
static unsigned int rjp_jd[24];
static unsigned int rjp_td[16];
static unsigned int rjp_imgs[4][8];
static unsigned int *rjp_gpi[0x48];

static void hk_load(void)
{
    printf("L\n");
}

int main(int argc, char **argv)
{
    int w = 480;
    int h = 320;
    int i;
    JoyPadEnv env;

    if (argc > 1)
        w = atoi(argv[1]);
    if (argc > 2)
        h = atoi(argv[2]);
    lcg = w * 0x10000u + (unsigned)h;

    for (i = 0; i < 24; i++) {
        rjp_jp[i] = rnd();
        rjp_jd[i] = rnd();
    }
    for (i = 0; i < 16; i++)
        rjp_td[i] = rnd();
    for (i = 0; i < 4; i++) {
        rjp_imgs[i][5] = rnd() % 0x100;
        rjp_imgs[i][6] = rnd() % 0x100;
    }
    memset(rjp_gpi, 0, sizeof rjp_gpi);
    rjp_gpi[0x47] = rjp_imgs[0];
    rjp_gpi[0x1e] = rjp_imgs[1];
    rjp_gpi[0x14] = rjp_imgs[2];
    rjp_gpi[0x20] = rjp_imgs[3];

    memset(&env, 0, sizeof env);
    env.joypad_data = rjp_jp;
    env.joypad_data2 = rjp_jd;
    env.joypad_touch_data = rjp_td;
    env.game_playing_img = rjp_gpi;
    env.scr_width = w;
    env.scr_height = h;
    env.load_joypad_from_file = hk_load;
    env.calc_scaled_size = paperdoll_calc_scaled_size;

    ingamemenu_reset_joypad_4_ipad(&env);
    printf("JP");
    for (i = 0; i < 24; i++)
        printf(" %x", rjp_jp[i]);
    printf("\nJD");
    for (i = 0; i < 24; i++)
        printf(" %x", rjp_jd[i]);
    printf("\n");

    ingamemenu_reset_joypad_touchdata_4_ipad(&env);
    printf("TD");
    for (i = 0; i < 16; i++)
        printf(" %x", rjp_td[i]);
    printf("\n");
    return 0;
}
