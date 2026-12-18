/* costume_golden.c — conductor dorado de los getters de costume
 * @0x5991c..0x599ba (u561, paperdoll.c). Espejo independiente:
 * tests/costume_test.py.
 *
 * Comandos:
 *   g <id>       paperdoll_get_costume_img_no(id, env)      -> G <val>
 *   b <a> <b>    paperdoll_get_body_costume_img_idx(a,b,env)-> B <val>
 *   r <id>       getRighthandCostumeImgNo                   -> R <val>
 *   l <id>       getLefthandCostumeImgNo                    -> L <val>
 *   o <id>       getBootsCostumeImgNo                       -> O <val>
 *   e <id>       getEtclayerCostumeImgNo                    -> E <val>
 *
 * Fixture: tabla costume de 64 entradas x 0x1a (byte +4 = (i*37+11)&0xff)
 * y 172 pares (s16,s16) con casos frontera (5,6)@0, (100,-32768)@85,
 * (32767,32767)@171.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "paperdoll.h"

#define COSTUME_N 64
#define PAIRS_N 172

static unsigned char costume_tab[COSTUME_N * 0x1a];
static unsigned char pairs_tab[PAIRS_N * 4];

static void put16(unsigned char *p, int v)
{
    p[0] = (unsigned char)(v & 0xff);
    p[1] = (unsigned char)((v >> 8) & 0xff);
}

int main(void)
{
    static PaperdollCostumeEnv env;
    char line[128];
    int i;

    for (i = 0; i < COSTUME_N; i++)
        costume_tab[i * 0x1a + 4] = (unsigned char)((i * 37 + 11) & 0xff);
    for (i = 0; i < PAIRS_N; i++) {
        put16(pairs_tab + i * 4, 0x4000 + i * 3);
        put16(pairs_tab + i * 4 + 2, 0x2000 + i * 7);
    }
    put16(pairs_tab + 0 * 4, 5);
    put16(pairs_tab + 0 * 4 + 2, 6);
    put16(pairs_tab + 85 * 4, 100);
    put16(pairs_tab + 85 * 4 + 2, -32768);
    put16(pairs_tab + 171 * 4, 32767);
    put16(pairs_tab + 171 * 4 + 2, 32767);

    env.costume_table = costume_tab;
    env.body_pairs = pairs_tab;

    while (fgets(line, sizeof line, stdin)) {
        char op;
        int x = 0, y = 0;

        if (sscanf(line, " %c %d %d", &op, &x, &y) < 2)
            continue;
        switch (op) {
        case 'g':
            printf("G %d\n", paperdoll_get_costume_img_no(x, &env));
            break;
        case 'b':
            printf("B %d\n", paperdoll_get_body_costume_img_idx(x, y, &env));
            break;
        case 'r':
            printf("R %d\n", paperdoll_get_righthand_costume_img_no(x));
            break;
        case 'l':
            printf("L %d\n", paperdoll_get_lefthand_costume_img_no(x));
            break;
        case 'o':
            printf("O %d\n", paperdoll_get_boots_costume_img_no(x));
            break;
        case 'e':
            printf("E %d\n", paperdoll_get_etclayer_costume_img_no(x));
            break;
        default:
            break;
        }
    }
    return 0;
}
