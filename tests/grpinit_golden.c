/* Golden de GRP_Init @0x697b4 (u-BM5.73). Sin argv: grp_init x2 (estado +
 * hash FNV-1a32 y muestras de cada tabla), pruebas de setters, bloque
 * SetBufferEffect y restauracion con un 3er init. El espejo Python
 * (grpinit_test.py) replica los bucles del ASM y compara todo.
 */
#include <stdio.h>
#include <string.h>

#include "grpinit.h"

static unsigned int fnv(const unsigned int *w, size_t n)
{
    const unsigned char *p = (const unsigned char *)w;
    unsigned int h = 2166136261u;
    size_t i;

    for (i = 0; i < n * 4; i++) {
        h ^= p[i];
        h *= 16777619u;
    }
    return h;
}

static void dump(const char *tag)
{
    RayGrpInitState *s = ray_grp_state();

    printf("V %s touch_phone %d\n", tag, s->touch_phone);
    printf("V %s view_type %d\n", tag, s->view_type);
    printf("V %s zero %d\n", tag, s->zero_1d6424);
    printf("V %s be_a5 %d\n", tag, (int)s->be.a5);
    printf("V %s be_a6 %d\n", tag, s->be.a6);
    printf("V %s be_a7 %d\n", tag, s->be.a7);
    printf("V %s be_a8 %d\n", tag, s->be.a8);
    printf("V %s be_a9 %d\n", tag, s->be.a9);
    printf("V %s be_r0 %d\n", tag, s->be.r0);
    printf("V %s be_r1 %d\n", tag, s->be.r1);
    printf("V %s be_r2 %d\n", tag, s->be.r2);
    printf("V %s be_r3 %d\n", tag, s->be.r3);
    printf("V %s buf458_first %d\n", tag, (int)s->buf_1d6458[0]);
    printf("V %s buf458_last %d\n", tag, (int)s->buf_1d6458[0x43]);
    printf("H %s t1 %08x\n", tag, fnv(s->t1, GRPINIT_T1_WORDS));
    printf("H %s t2 %08x\n", tag, fnv(s->t2, GRPINIT_T2_WORDS));
    printf("H %s t3 %08x\n", tag, fnv(s->t3, GRPINIT_T3_WORDS));
    printf("H %s t4 %08x\n", tag, fnv(s->t4, GRPINIT_T4_WORDS));
    printf("H %s t5 %08x\n", tag, fnv(s->t5, GRPINIT_T5_WORDS));
    printf("H %s crc %08x\n", tag, fnv(s->crc_table, 256));
    printf("S t1 0 %u\n", s->t1[0]);
    printf("S t1 31 %u\n", s->t1[31]);
    printf("S t1 32 %u\n", s->t1[32]);
    printf("S t1 16384 %u\n", s->t1[16384]);
    printf("S t1 32767 %u\n", s->t1[32767]);
    printf("S t2 0 %u\n", s->t2[0]);
    printf("S t2 32 %u\n", s->t2[32]);
    printf("S t2 4096 %u\n", s->t2[4096]);
    printf("S t2 131071 %u\n", s->t2[131071]);
    printf("S t3 0 %u\n", s->t3[0]);
    printf("S t3 31 %u\n", s->t3[31]);
    printf("S t3 1023 %u\n", s->t3[1023]);
    printf("S t4 0 %u\n", s->t4[0]);
    printf("S t4 63 %u\n", s->t4[63]);
    printf("S t4 4095 %u\n", s->t4[4095]);
    printf("S t5 0 %u\n", s->t5[0]);
    printf("S t5 1 %u\n", s->t5[1]);
    printf("S t5 127 %u\n", s->t5[127]);
    printf("S t5 255 %u\n", s->t5[255]);
    printf("S crc 0 %u\n", s->crc_table[0]);
    printf("S crc 1 %u\n", s->crc_table[1]);
    printf("S crc 127 %u\n", s->crc_table[127]);
    printf("S crc 128 %u\n", s->crc_table[128]);
    printf("S crc 255 %u\n", s->crc_table[255]);
}

int main(void)
{
    RayGrpInitState *s = ray_grp_state();

    grp_init();
    dump("init1");
    grp_init();
    dump("init2");

    grp_set_touch_phone(0x1ff);
    printf("V set_tp_byte %d\n", grp_get_touch_phone());
    grp_set_touch_phone(-1);
    printf("V set_tp_neg %d\n", grp_get_touch_phone());
    grp_set_view_type(0x1234);
    printf("V set_vt %d\n", s->view_type);
    printf("V is_touch %d\n", grp_is_touch_screen_support());

    grp_set_buffer_effect(1, 2, 3, 4, 0x1ab, 5, -6, 7, 8);
    printf("V be_set_a5 %d\n", (int)s->be.a5);
    printf("V be_set_a6 %d\n", s->be.a6);
    printf("V be_set_a7 %d\n", s->be.a7);
    printf("V be_set_a8 %d\n", s->be.a8);
    printf("V be_set_a9 %d\n", s->be.a9);
    printf("V be_set_r0 %d\n", s->be.r0);
    printf("V be_set_r1 %d\n", s->be.r1);
    printf("V be_set_r2 %d\n", s->be.r2);
    printf("V be_set_r3 %d\n", s->be.r3);

    grp_init();
    dump("init3");
    return 0;
}
