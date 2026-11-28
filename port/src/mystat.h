/* setMyStat @ELF 0x5fda8 (pdc Ghidra 0x6fda8): inicializacion de stats de
 * una unidad. param_2 == 0 -> heroe/nueva partida (stats fijos 0x95/0x4f,
 * resetea los 10 globals de party exp); param_2 != 0 -> enemigo (stats
 * derivados del nivel del mapa en MAP_DATA).
 *
 * Slots GOT resueltos (base r6 = 0x79eb4):
 *   0x799b8 -> CHAR_DATA  @0x10049c (records 0x1a)
 *   0x79508 -> MAP_DATA   @0xbe2d6  (records 0x24, 278 mapas)
 *   0x794bc -> hardcoreMode      @0x1164fc (char)
 *   0x79324 -> currentFieldMap   @0x110efe (short, init -1 en initFunction)
 *   0x79328 -> nextFieldMap      @0x110efc (short, init -1)
 *   0x79520 -> tmpElement        @0x10fdcd (char)
 *   0x79a90/0x79a94      -> u16 @0x11c570 / @0x11c56c
 *   0x797a8/0x797ac      -> u16 @0x11c59a / @0x11c594
 *   0x797b0/0x797b4      -> u16 @0x11c58e / @0x11c588
 *   0x797b8/0x797c4/0x797bc/0x797c8
 *            -> u16 @0x11c57c / @0x11c57a / @0x11c578 / @0x11c576
 *   (los 10 u16 se ponen a 0 en la rama param_2 == 0)
 *
 * Campos de unidad escritos (todos verificados contra asm):
 *   +0x11  = (u8)*(u16*)&CHAR_DATA[rec+2]
 *   +0x14  = *(s16*)&CHAR_DATA[rec+4] * (mismo valor)   (i32)
 *   +0x18  = (i32)*(s16*)&CHAR_DATA[rec+4]
 *   +0x92/0x94 (u16) = 0 ; +0x96/0x97 = 0 ; +0x98 = 0xff
 *   +0xa0 (u16) = 0 ; +0xa2/0xa4 (u16) = 0xffff
 *   +0xac/0xae/0xb4 (u16) = 0 ; +0xc0/0xc4 (i32) = 0 ; +0xc8 = 0xff
 *   +0xdc: 11 structs de buff (0xc B: [0]=0, [4]=0xffffffff, [8]=0)
 *   +0x160: 6 structs ; +0x1a8: 4 structs   (initUnitAllBuffInfo @0x569a0)
 *   rama enemigo: +0x82 elemento del mapa (+0x16 normal, +0x18 hardcore,
 *   mapa = nextFieldMap si el dungeon-play struct[0] != 0, si no
 *   currentFieldMap; 5 -> tmpElement; kind 9/10 -> 0; type 0xa6 != 1 -> 0),
 *   +0x83 = (u8)*(u16*)&CHAR_DATA[rec+6], +0x84 = 1, +0x8c = 10,
 *   +0x90 = nivel del mapa: (s8)MAP_DATA[map+8] normal,
 *   (s16)MAP_DATA[map+0xa] + 0x46 hardcore
 *   +0x88 = exp por nivel (switch por kind; __divsi3 con signo)
 *
 * resetMyStat @0x5d174 queda como hook (9984 bytes de asm; subsistema de
 * stats derivados por clase, pendiente de port).
 */
#ifndef MYSTAT_H
#define MYSTAT_H

#define MYSTAT_N_PARTY_GLOBALS 10

typedef struct MystatEnv {
    void (*reset_my_stat)(unsigned char *u);
    unsigned short *party_globals[MYSTAT_N_PARTY_GLOBALS];
    const unsigned char *dungeon_play; /* getCashDungeonPlayStruct @0x50d90 */
    const unsigned char *hardcore_mode;
    const short *current_field_map;
    const short *next_field_map;
    const unsigned char *tmp_element;
} MystatEnv;

/* initUnitAllBuffInfo @0x569a0 (+ initBuffStruct @0x6ba6c). */
void mystat_init_unit_all_buff_info(unsigned char *u);

/* setMyStat @0x5fda8. u = unidad de 0x1e0 bytes. */
void mystat_set_my_stat(unsigned char *u, int is_hero_new_game,
                        const MystatEnv *env);

#endif
