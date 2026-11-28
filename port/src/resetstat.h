/* resetMyStat @ELF 0x5d174 (pdc Ghidra 0x6d174): recalculo de stats de la
 * unidad del heroe al cambiar de mapa / clase. FASE A portada
 * (0x5d174-0x5d91c): preambulo + nivel por maptype + exp por kind +
 * elemento + formulas de clase (switch *(byte*)(u+0x12), jumptable uhi
 * @0x5d424). El tail LAB_0006d91e (0x5d91e: check CHAR_DATA u16@rec+2,
 * hp*4/5 via div(v,-5), agregacion de equipo/inventario con
 * getItemWeaponStyle y ITEM_DATA) y FUN_0006d95e quedan como hooks.
 *
 * Slots GOT resueltos (base r6 = 0x79eb4, asm verificado):
 *   0x79508 -> MAP_DATA        @0xbe2d6 (records 0x24, 278 mapas)
 *   0x794bc -> hardcoreMode    @0x1164fc (char)
 *   0x79324 -> currentFieldMap @0x110efe (short)
 *   0x79328 -> nextFieldMap    @0x110efc (short)
 *   0x79564 -> byte @0x11bbf6 (grupo de clase, s8)
 *   0x79550 -> bytes @0x11bc09 (clase actual indexada por el grupo, s8)
 *   0x7956c -> BLADE_DUNGEON_DATA @0xc378e (records 0x10; u16@+4 = nivel
 *             extra al entrar a un mapa de maptype 1)
 *   0x79318 -> party struct ptr @0x11181c (.bss, doble indireccion:
 *             party_lvl = (u16)*(P+0x90); case 10 usa (s16)*(P+0x20))
 *   0x798dc -> waveLevel-add @0x110a14 (u16, sumado en maptype 5)
 *   0x79b98 -> waveLevel     @0x10fdbe (u16, nivel forzado maptype 6)
 *   0x793b8 -> ptr runtime @0x110864 (iVar26 del pdc; apunta a la copia
 *             viva de CHAR_DATA; solo lo usa el tail, no la fase A)
 * Literales: DAT_0006d8a8 = 0x5dc (1500), DAT_0006d8ac = 0x1d4c (7500).
 *
 * Semantica clave verificada en asm:
 *   - El switch de maptype lee (s16)*MAP_DATA[nextFieldMap*0x24+0], pero
 *     el nivel base y el check maptype==6 usan el mapa ACTUAL.
 *   - Nivel base: [0x90] = (s16)(s8)map[8]; si hardcore, (u16)map[8]+0x46.
 *     El registro r4 conserva SIEMPRE la version (u16) (sin el signo),
 *     y es la que usan las formulas de clase y el bloque de elemento,
 *     mientras que la exp usa (s16)[0x90] (leido de memoria, con cap 199
 *     solo en la rama comun; maptype 6 no tiene cap).
 *   - maptype 4 con (s8)u[0x12] == 0xa no toca nivel ni escribe u[0x12]=4.
 *   - exp: nivel 1 -> 0 si kind 9/10, si no 2; resto NO tiene la rama
 *     cubica de nivel>=30 que tiene setMyStat: kind 3/4/5/7 ->
 *     20*(lvl-1), 6 -> 50*(lvl-1), 8 -> 4*(lvl-1), 9/10 -> 0,
 *     default -> 5*(lvl-1).
 *   - elemento u[0x82] 1..4: b = div((s16)level_reg,10)*5+50 y w16 de 300
 *     en 0x68/0x6a/0x66/0x64 respectivamente (300 = 0x96*2).
 *   - formulas de clase: w16(0x70) = ((lvl+2)^2 + 50)/15 en kinds
 *     0-5,7,8,9; case 6 usa ((18*(lvl+2)^2)/10 + 100)/40; case 10 pone 0.
 *   - cuarteto de elementos (post-switch, divisor 100):
 *     0x48 = def*sVar37/100 (elem 3), 0x44 = def*sVar6/100 (elem 4),
 *     0x4c = def*sVar5/100 (elem 1), 0x50 = def*sVar25/100 (elem 2).
 *   - case 10: stats base = 1; def = div((s16)*(P+0x20), 5) con
 *     P = *(int*)0x11181c.
 *
 * Campos de unidad escritos en la fase A:
 *   +0xda/+0xdb = 0; +0x20/+0x28 = 10; +0x34..+0x40 = r2 (fun hook o 1);
 *   +0x44..+0x60 = 0 (8 ints); +0x70/0x78/0x7a/0x7c = (u16)r2;
 *   +0x64/0x66/0x68/0x6a/0x7e/0x80 = 0; +0x90 = nivel; +0x88 = exp;
 *   +0x83 = 2 solo en maptype 6; u[0x12] = 4 solo en maptype 4.
 *   Los cases 0-10 rellenan +0x1c/+0x20/+0x24/+0x28/+0x34/+0x38/+0x3c/
 *   +0x40/+0x44/+0x48/+0x4c/+0x50/+0x70/+0x78/+0x7c/+0x7e.
 *
 * Muls con wrap: el original multiplica en 32 bits con modulo 2^32; el
 * port usa mul32() para replicar el overflow con level_reg grande.
 */
#ifndef RESETSTAT_H
#define RESETSTAT_H

typedef struct ResetstatEnv {
    /* FUN_0006d95e: subrutina del preambulo; devuelve el valor que el
     * original retorna en r2 (extraout_r2). NULL -> 0. */
    int (*fun_5d95e)(unsigned char *u);
    /* LAB_0006d91e (0x5d91e): tail de equipo/inventario (fase B). */
    void (*tail_hook)(unsigned char *u);
    const unsigned char *map_data;      /* MAP_DATA @0xbe2d6 */
    short current_field_map;            /* *(short*)0x110efe */
    short next_field_map;               /* *(short*)0x110efc */
    unsigned char hardcore_mode;        /* *(char*)0x1164fc */
    unsigned char g_11bbf6;             /* grupo de clase */
    const unsigned char *g_11bc09;      /* clases por grupo @0x11bc09 */
    const unsigned char *blade_dungeon; /* BLADE_DUNGEON_DATA @0xc378e */
    const unsigned char *party_struct;  /* *(int*)0x11181c (runtime) */
    unsigned short wave_level_5;        /* *(u16*)0x110a14 */
    unsigned short wave_level_6;        /* *(u16*)0x10fdbe */
} ResetstatEnv;

/* resetMyStat @0x5d174, fase A. u = unidad de 0x1e0 bytes. */
void resetstat_reset_my_stat(unsigned char *u, const ResetstatEnv *env);

#endif
