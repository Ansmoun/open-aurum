#ifndef UNITSTATUS_H
#define UNITSTATUS_H

/* setUnitStatus @ELF 0x58df0 (Ghidra 0x68df0, Thumb, verificado con
 * capstone 0x58df0..0x58ec0):
 *   1. prev = (s8)u[0x96]; si prev != status -> *(u16*)(u+0xac) = 0
 *      (0x58df8..0x58e06).
 *   2. u[0x96] = (u8)status (0x58e08).
 *   3. switch (status):
 *      - 5 (0x58e5a): si (s16)u[0xac] != 0 -> return; b = u[0xc9];
 *        b == 2 o 4 -> return; u[0xca] = b; *(int*)(u+0xd0) =
 *        *(int*)(u+0xcc) (0x58e7c..0x58e84); si (unsigned)b > 7 ->
 *        return (bhi 0x58e88); bit = 1 << b:
 *          bit & 0xb9 (lits 0x58e90=0xb9) -> u[0xc9] = 4 (0x58ea4..a6) y
 *            *(int*)(u+0xcc) = 0x00ffffff (DAT_00068ec8 = word crudo
 *            0x58ec8 = ff ff ff 00, leido con elfread);
 *          si no, bit & 6 == 0 -> return; u[0xc9] = 2 (0x58e9c..9e) y
 *            *(int*)(u+0xcc) = 10 (0x58ea0..aa).
 *      - 4 y 0xb (0x58e20): isHeroUnit(u) @0x58d48 (hook, combat.c ya lo
 *        tiene como combat_is_hero_unit); si heroe -> *(u8*)0x110a0d = 0
 *        (GOT 0x793a0, lit 0x2056e + PC 0x58e30/0x58e32 verificado);
 *        si (s8)u[0x96] == 4 && (s8)u[0x12] == 0xa (0x58e3e..48) &&
 *        decideRunByRandomRate(0x5a) @0x6bb80 (rng.c real) ->
 *        *(int*)(u+0x14) = 0 (0x58e54..56).
 *      - 0x2d (0x58eae): si *(int*)(u+0xcc) == 0x00ffffff -> u[0xc9] = 0;
 *        retorna en ambos casos.
 *      - resto -> return (0x58e12/0x58ec0).
 *
 * setSimpleInfo @ELF 0x4bf24 (Ghidra 0x5bf24): strcpy(buf, msg) con
 * buf = *(GOT 0x79a74) = 0x11019c (PLT strcpy @0x1ad28) y store de WORD
 * 0x23 en buf+0x40 (0x4bf34..36: buf[0x40]='#', [0x41..0x43]=0).
 *
 * endEvenPlayTime @ELF 0x261c8 (Ghidra 0x361c8): st = *(GOT 0x7952c) =
 * 0x10e940; st[0] = 0 (u8 flag); *(int*)(st+4) = 0 (0x261d0..d2).
 *
 * getCashDungeonPlayStruct @ELF 0x50d90 (Ghidra 0x60d90): devuelve
 * *(int*)GOT[0x79b20] = valor del puntero global @0x11018e (la struct
 * cash-dungeon en si vive en 0x10e958, ver kill.h).
 */

typedef struct {
    int (*is_hero)(unsigned char *u);   /* isHeroUnit @0x58d48 */
    unsigned char *hero_flag;           /* *(GOT 0x793a0) = byte 0x110a0d */
} UnitStatusEnv;

void unitstatus_set(unsigned char *u, int status, const UnitStatusEnv *env);

/* setBaseWeaponEffect @ELF 0x47712 (Ghidra 0x57712): u[0xd4] = effect;
 * si effect == 0x22: u[0xc9] = 0 + setUnitStatus(u, 0x2d) + u[0xd5] =
 * 0x1e. */
void unitstatus_set_base_weapon_effect(unsigned char *u, int effect,
                                       const UnitStatusEnv *env);

void info_set_simple_info(char *buf, const char *msg);
void info_end_even_play_time(unsigned char *st);
void *info_get_cash_play_struct(int *global);

#endif
