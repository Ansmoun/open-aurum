/* quest.h — capa de datos de quests (lane BRAVO, unidad 2 Agentics).
 *
 * Global central: questTypeTable @0x110dae (.bss, s16 por quest id,
 * 167 entradas = 0xa7; slot espejo 0x8949c -> 0x110dae). Estados reales
 * del binario: 0 = inicial/abandonada, 2 = aceptada/activa, 3 = completada
 * (escritores: runResult op0 @0x26462 "quest" del VM de eventos y
 * runCutScene case 2 @0x25530 "quest" de cutscenes; initGamePlaying
 * @0x5374a..0x5376e la inicializa a 0 junto con la lista de recibidas).
 *
 * Mapa de globals verificado (contenido de slot = direccion citada;
 * .bss = runtime, tablas estaticas = leidas del fichero ELF):
 *   0x110dae  questTypeTable (s16 x 167)          — GOT 0x7949c
 *   0x110b00  recv_count (s16): quests recibidas  — pool 0x46c9c
 *   0x110b02  recv_list (s16 x 167, ordenada por sortArray; tambien es la
 *             fuente de paginas del quest book, getQuestList) — pool 0x46ca0
 *   0x110af4  last_id (s16): ultima quest tocada (op0/cutscene) — pool 0x26608
 *   0x110af0  book_id (s16): id mostrable cuando kind[id]==2 — pool 0x26620
 *   0x110af2  toast_timer (u8): puesto a 0x14 con kind==2 — pool 0x26624
 *   0x1164fc  hard_flag (u8): elige columna {+8,+0xc} de la tabla de
 *             recompensas (modo dificil) — pool 0x26610
 *   0x110aec  oro (s32, capped 2000000000) — pool 0x26614
 *   0xd8220   reward_tbl: 167 records x 4 u32 {exp, oro, exp_hard, oro_hard}
 *             — pool 0x26604 (verificado: 107 records no nulos)
 *   0xd8c90   kind_tbl: s8 por id {0,1,2}; kind==2 -> main story
 *             (ids 0,7,28,44,56), kind==1 -> side (49, 60..73...) — pool 0x2660c
 *   0x11181c  unit_list (puntero pasado a getExp) — pool 0x265f4
 *
 * Funciones del binario cubiertas:
 *   initGamePlaying @0x536c8 (bloque quests @0x5374a..0x5376e)
 *   putQuestReceiveData    @0x46c58 (ELF)
 *   removeQuestReceiveData @0x46ca4 (ELF)
 *   runResult op0 "quest"  @0x26462..0x26566 (ramas F=0/2/3, guard D!=0 ya
 *   aplicado por event.c antes del hook on_quest)
 *   runCutScene case 2     @0x25530..0x255c2 (sub 0/1; para el dueno de
 *   cutscene.c — aditivo, no cablea nada por su cuenta)
 *   sortArray @0x7bcd6 (estatico, selection sort s16 ascendente/descendente)
 */
#ifndef QUEST_H
#define QUEST_H

#include <stdint.h>

#define QUEST_TABLE_LEN 167 /* 0xa7: bucle initGamePlaying @0x53764..0x5376e */

typedef struct QuestEnv {
    short *qtt;             /* 0x110dae questTypeTable (s16) */
    short *recv_list;       /* 0x110b02 ids recibidos (s16, ordenada asc) */
    short *recv_count;      /* 0x110b00 (s16) */
    short *last_id;         /* 0x110af4 (s16) */
    short *book_id;         /* 0x110af0 (s16) */
    uint8_t *toast_timer;   /* 0x110af2 (u8) */
    uint8_t *hard_flag;     /* 0x1164fc (u8) */
    int *gold;              /* 0x110aec (s32, capped 2000000000) */
    const uint32_t *reward_tbl; /* 0xd8220: rec[id] = {exp, oro, exp_h, oro_h} */
    const int8_t *kind_tbl;     /* 0xd8c90: s8 por id {0,1,2} */
    void *unit_list;        /* *(0x11181c): puntero para el hook get_exp */
    /* hooks */
    void (*sort_array)(short *a, int n, int mode); /* sortArray @0x7bcd6 */
    void (*put_new_alert)(void *ud, int param, int type); /* @0x5b350 */
    void (*get_exp)(void *ud, void *units, int exp);      /* @0x6fd74 */
    void (*quest_emoticon_check)(void *ud);               /* @0x24e74 */
    void *ud;
} QuestEnv;

const uint32_t *quest_reward_table(void); /* 0xd8220, QUEST_TABLE_LEN*4 u32 */
const int8_t *quest_kind_table(void);     /* 0xd8c90, QUEST_TABLE_LEN s8 */

/* sortArray @0x7bcd6 (ELF): asignar al hook sort_array del env. */
void quest_sort_array(short *a, int n, int mode);

/* initGamePlaying @0x5374a..0x5376e: *recv_count = 0; qtt[i] = 0;
 * recv_list[i] = -1 (0xffff) para i en 0..166. */
void quest_type_table_init(QuestEnv *q);

/* putQuestReceiveData @0x46c58: append sin duplicados + sortArray(asc). */
void quest_put_receive(QuestEnv *q, int id);

/* removeQuestReceiveData @0x46ca4: busca id, compacta, count-1. */
void quest_remove_receive(QuestEnv *q, int id);

/* runResult op0 "quest" @0x26462..0x26566 (camino D==0; el guard D!=0 lo
 * aplica event.c). state = (s8)F: 0 abandonar, 2 aceptar, 3 completar. */
void quest_event_quest(QuestEnv *q, int id, int state);

/* runCutScene case 2 @0x25530..0x255c2: sub 0 completar (3), sub 1 aceptar
 * (2); otros sub: solo questEmoticonCheck. Aditivo para cutscene.c. */
void quest_cutscene_quest(QuestEnv *q, int id, int sub);

#endif /* QUEST_H */
