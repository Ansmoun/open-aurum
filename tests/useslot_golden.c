/* Golden de useSlot @0x4f450 (u520). El test python compara contra un
 * espejo desde el asm del ELF original (contract_events §24.3,
 * re-verificado insn-a-insn con capstone en u520; correcciones 1 y 2
 * documentadas en inventory.h).
 *
 * Uso:
 *   useslot_golden_bin <status> <slot> <type> <t> <count> <cool>
 *                      <cis> <map> <ccusm> <uskill> <uitem>
 *                      <kind> <inven_ids...>
 * inven_ids = ids (s16 @+0 de records 0x6a) separados por coma.
 * Imprime "log|rec6|rec8|spawn" con log = codigos de hook en orden:
 *   C<n> canISave · K<n> checkCanUseSkillMap · S<n>:<ret> useSkill
 *   F<n>:<idx> itemUseFirstIdx · U<n>:<ret>:<who> useItem (who:
 *   0=ctx, 1=*unitIndex) · Q<n>:<slot> cooltime · P<str> popup
 *   (1994/1996/FAIL) · R<n>:<slot> resetSlotSum
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"

static unsigned char quickslot[0xa * 12];
static unsigned char unit[0x100];
static unsigned char spawn;
static short field_map;
static const void *unit_index_cell;
static unsigned char inven[0x6a * 16];
static int inven_n;

static int g_cis, g_ccusm, g_uskill, g_uitem;

static InvenUseSlotEnv env;
static char logbuf[256];

static void log_add(const char *s)
{
    strncat(logbuf, s, sizeof logbuf - strlen(logbuf) - 1);
}

static int hk_cis(void)
{
    log_add("C");
    return g_cis;
}

static int hk_ccusm(void)
{
    log_add("K");
    return g_ccusm;
}

static int hook_use_skill(void *u, int skill)
{
    char tmp[32];

    (void)u;
    (void)skill;
    snprintf(tmp, sizeof tmp, "S%d", g_uskill);
    log_add(tmp);
    return g_uskill;
}

static int hook_ufi(const void *inven_p, int max, int id)
{
    char tmp[32];
    const unsigned char *inv = inven_p;
    int i;

    for (i = max - 1; i >= 0; i--) {
        short v = (short)(inv[0x6a * i] | (inv[0x6a * i + 1] << 8));
        if (v == (short)id) {
            snprintf(tmp, sizeof tmp, "F%d", i);
            log_add(tmp);
            return i;
        }
    }
    log_add("F-1");
    return -1;
}

static int hook_use_item(int id, const void *u, int n)
{
    char tmp[48];

    snprintf(tmp, sizeof tmp, "U%d:%ld", g_uitem,
             (long)(u == (void *)unit ? 0 : 1));
    log_add(tmp);
    (void)id;
    (void)n;
    return g_uitem;
}

static void hook_sqc(int slot)
{
    char tmp[32];

    snprintf(tmp, sizeof tmp, "Q%d", slot);
    log_add(tmp);
}

static void hook_ssi(const char *msg)
{
    if (strcmp(msg, INVEN_USESLOT_STR_1994) == 0)
        log_add("P1994");
    else if (strcmp(msg, INVEN_USESLOT_STR_1996) == 0)
        log_add("P1996");
    else
        log_add("PFAIL");
}

static void hook_rss(int slot)
{
    char tmp[32];

    snprintf(tmp, sizeof tmp, "R%d", slot);
    log_add(tmp);
}

int main(int argc, char **argv)
{
    int status, slot, type, t, count, cool, cis, map, ccusm, uskill,
        uitem, kind;

    if (argc < 13)
        return 2;
    status = atoi(argv[1]);
    slot = atoi(argv[2]);
    type = atoi(argv[3]);
    t = atoi(argv[4]);
    count = atoi(argv[5]);
    cool = atoi(argv[6]);
    cis = atoi(argv[7]);
    map = atoi(argv[8]);
    ccusm = atoi(argv[9]);
    uskill = atoi(argv[10]);
    uitem = atoi(argv[11]);
    kind = atoi(argv[12]);
    if (argc > 13 && *argv[13]) {
        char *spec = argv[13], *tok;
        for (tok = strtok(spec, ","); tok && inven_n < 16;
             tok = strtok(0, ",")) {
            short v = (short)strtol(tok, 0, 0);
            inven[0x6a * inven_n] = (unsigned char)(v & 0xff);
            inven[0x6a * inven_n + 1] = (unsigned char)((v >> 8) & 0xff);
            inven_n++;
        }
    }

    memset(quickslot, 0, sizeof quickslot);
    memset(unit, 0, sizeof unit);
    unit[0x96] = (unsigned char)status;
    spawn = 0;
    field_map = (short)map;
    unit_index_cell = (const void *)&spawn;  /* distinto de ctx para
                                              * distinguir rama scroll */
    {
        unsigned char *rec = quickslot + (slot == 9 ? 0 : slot) * 0xa;

        if (slot != 9) {
            rec[0] = (unsigned char)type;
            rec[2] = (unsigned char)(t & 0xff);
            rec[3] = (unsigned char)((t >> 8) & 0xff);
            rec[4] = (unsigned char)(count & 0xff);
            rec[5] = (unsigned char)((count >> 8) & 0xff);
            rec[6] = (unsigned char)(cool & 0xff);
            rec[7] = (unsigned char)((cool >> 8) & 0xff);
        }
    }

    memset(&env, 0, sizeof env);
    env.quickslot = quickslot;
    {
        static unsigned char item_data[0x10000 / 9 + 32];
        int base = 9 * (t > 0 ? t : 0);

        if (base + 16 < (int)sizeof item_data) {
            item_data[base] = (unsigned char)kind;
            env.item_data = item_data;
        }
    }
    {
        static unsigned char skill_data[0x8000];
        int base = 0x1a * (t > 0 ? t : 0);

        if (base + 16 < (int)sizeof skill_data) {
            skill_data[base + 6] = 0x07;
            skill_data[base + 7] = 0x00;
            env.skill_data = skill_data;
        }
    }
    env.g_b_spawn_unit = &spawn;
    env.current_field_map = &field_map;
    env.unit_index = &unit_index_cell;
    env.inven_base = inven;
    {
        static unsigned char size_byte;
        size_byte = (unsigned char)inven_n;
        env.inven_size = &size_byte;
    }
    (void)cis;
    (void)ccusm;
    g_cis = cis;
    g_ccusm = ccusm;
    g_uskill = uskill;
    g_uitem = uitem;
    env.can_i_save = hk_cis;
    env.check_can_use_skill_map = hk_ccusm;
    env.use_skill = hook_use_skill;
    env.item_use_first_idx = hook_ufi;
    env.use_item = hook_use_item;
    env.set_quickslot_cooltime = hook_sqc;
    env.set_simple_info = hook_ssi;
    env.reset_slot_sum = hook_rss;

    logbuf[0] = 0;
    inven_use_slot(unit, slot, &env);
    {
        unsigned char *rec = quickslot + (slot == 9 ? 0 : slot) * 0xa;

        printf("%s|%d|%d|%d\n", logbuf, rec[6] | (rec[7] << 8),
               rec[8] | (rec[9] << 8), spawn);
    }
    return 0;
}
