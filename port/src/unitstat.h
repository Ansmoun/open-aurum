/* Estado de unidad generica: setUnitStatus @ELF 0x68df0,
 * updateUnitActionCount @ELF 0x68ecc y spawnBossMonster @ELF 0x6ccb4
 * (pdc Ghidra 0x78df0/0x78ecc/0x7ccb4).
 *
 * Campos del record de unidad usados (offsets ELF verificados contra
 * pdc/asm; el record completo esta en docs/contract_unit.md):
 *   +0x12 byte  (flag; setUnitStatus lo compara con 10 en status 4)
 *   +0x14 int   (escrito a 0 cuando muere con rng 0x5a)
 *   +0x96 byte  status actual (setUnitStatus lo escribe)
 *   +0xa6 s16   (si ==2, updateUnitActionCount no decrementa timers)
 *   +0xac u16   contador de accion (frame): ++ con cap 0x752f (29999),
 *               reset a 0 al cambiar de status
 *   +0xae s16   timer 1 (decrementa si >0)
 *   +0xb8 s16   timer 2 (decrementa si >0)
 *   +0xc9 byte  modo de tinte (mode_c9)
 *   +0xca byte  backup del modo al morir
 *   +0xcc int   tinte actual (0xFFFFFF = sin tinte)
 *   +0xd0 int   backup del tinte al morir
 *
 * Globals inyectados: el byte de pausa (doble deref via puntero global
 * en 0x893A0; setUnitStatus lo pone a 0 si la unidad es heroe con status
 * 4/0xb y updateUnitActionCount decrementa timers solo si es 0) y la
 * gate del boss 0x71 (byte via *(0x89C80); spawnBossMonster solo spawnea
 * si esta en {0,1,2}). El RNG es el mismo hook decideRunByRandomRate del
 * resto del port (hallazgos 20.3: getRandom es nondeterminista; goldens
 * con LCG identico en C y Python).
 */
#ifndef UNITSTAT_H
#define UNITSTAT_H

#define UNIT_TINT_NONE 0xFFFFFF /* DAT_00068ec8: tinte por defecto */

/* Los offsets son DISPERSOS en el record de 0x1e0 (flag_12 @0x12,
 * status_96 @0x96, tint_cc @0xcc...): el struct se superpone al record
 * crudo con padding explicito (todos los campos quedan alineados
 * naturalmente, sin padding implicito del compilador). */
typedef struct UnitStat {
    unsigned char pad00[0x12];
    signed char flag_12;             /* +0x12 */
    unsigned char pad13[0x14 - 0x13];
    int field_14;                    /* +0x14 */
    unsigned char pad18[0x96 - 0x18];
    signed char status_96;           /* +0x96 */
    unsigned char pad97[0xa6 - 0x97];
    short s16_a6;                    /* +0xa6 */
    unsigned char pad_a8[0xac - 0xa8];
    unsigned short frame_ac;         /* +0xac */
    short timer_ae;                  /* +0xae */
    unsigned char pad_b0[0xb8 - 0xb0];
    short timer_b8;                  /* +0xb8 */
    unsigned char pad_ba[0xc9 - 0xba];
    unsigned char mode_c9;           /* +0xc9 */
    unsigned char mode_ca_backup;    /* +0xca */
    unsigned char pad_cb[0xcc - 0xcb];
    int tint_cc;                     /* +0xcc */
    int tint_d0_backup;              /* +0xd0 */
} UnitStat;

typedef struct UnitStatHooks {
    int (*rng)(int n); /* decideRunByRandomRate(n) */
    int (*is_hero_unit)(UnitStat *u);
    void (*spawn_monster)(void *unit, int event, int count);
} UnitStatHooks;

/* setUnitStatus @0x68df0. pause_byte = **(char **)0x893A0 (se escribe 0). */
void unit_set_status(UnitStat *u, int status, UnitStatHooks *h,
                     unsigned char *pause_byte);

/* updateUnitActionCount @0x68ecc. pause_byte = **(char **)0x893A0. */
void unit_update_action_count(UnitStat *u, int pause_byte);

/* spawnBossMonster @0x6ccb4: elige (evento, cantidad) por id de boss
 * *(short *)(unit+2) y llama al hook spawn_monster. NOTA: el pdc sugiere
 * 5 args para spawnMonster pero el asm real pasa 3 (unit, evento, cant). */
void boss_spawn_monster(void *unit, int boss_id, int gate_byte_71,
                        UnitStatHooks *h);

#endif
