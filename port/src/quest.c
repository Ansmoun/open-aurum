/* quest.c — capa de datos de quests (lane BRAVO, unidad 2). Ver quest.h
 * para el mapa de globals y las direcciones de origen de cada bloque. */
#include "quest.h"

#include <stddef.h>

/* Tabla de recompensas @0xd8220 (Ghidra): rec[i] = {exp, oro, exp_hard,
 * oro_hard} u32, 167 records; extraida del ELF con tools/elfread.py. */
static const uint32_t quest_reward_data[QUEST_TABLE_LEN][4] = {
/* rec 0..166: {exp, oro, exp_hard, oro_hard} (u32). */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000005u, 0x00000064u, 0x00001770u, 0x000003e8u}, {0x0000000au, 0x00000078u, 0x00001964u, 0x000004b0u}, {0x0000000fu, 0x00000000u, 0x00001964u, 0x00000000u},
    {0x00000014u, 0x00000000u, 0x00001b58u, 0x00000000u}, {0x00000014u, 0x00000000u, 0x00001b58u, 0x00000000u}, {0x0000001eu, 0x00000000u, 0x00001b58u, 0x00000000u}, {0x00000078u, 0x000000c8u, 0x00001d4cu, 0x0000076cu},
    {0x00000064u, 0x000000c8u, 0x00001d4cu, 0x0000076cu}, {0x00000096u, 0x000000fau, 0x00001f40u, 0x000008fcu}, {0x00000064u, 0x0000012cu, 0x00002260u, 0x00000a8cu}, {0x000003e8u, 0x000007d0u, 0x00007530u, 0x0000445cu},
    {0x00000064u, 0x0000012cu, 0x00002710u, 0x00000a8cu}, {0x00000064u, 0x0000012cu, 0x00002710u, 0x00000a8cu}, {0x000000c8u, 0x0000015eu, 0x00002710u, 0x00000c1cu}, {0x000001f4u, 0x0000015eu, 0x00002710u, 0x00000c1cu},
    {0x00000258u, 0x00000190u, 0x00002af8u, 0x00000dacu}, {0x00000258u, 0x00000190u, 0x00002ee0u, 0x00000dacu}, {0x000000c8u, 0x00000190u, 0x00002ee0u, 0x00000dacu}, {0x00000320u, 0x000003e8u, 0x000032c8u, 0x00002134u},
    {0x00000bb8u, 0x00000fa0u, 0x0000c350u, 0x000080e8u}, {0x000001f4u, 0x00000258u, 0x00003a98u, 0x00001388u}, {0x00000708u, 0x00000320u, 0x00004268u, 0x00001900u}, {0x000009c4u, 0x000003e8u, 0x00004a38u, 0x00001e78u},
    {0x000009c4u, 0x000004b0u, 0x00004e20u, 0x00002328u}, {0x00000bb8u, 0x000004b0u, 0x00004e20u, 0x00002328u}, {0x000003e8u, 0x000005dcu, 0x000061a8u, 0x00002a30u}, {0x000003e8u, 0x000005dcu, 0x000061a8u, 0x00002a30u},
    {0x00001b58u, 0x00001388u, 0x00013880u, 0x00008ca0u}, {0x00000fa0u, 0x000003e8u, 0x00006978u, 0x00001bbcu}, {0x000003e8u, 0x000005dcu, 0x00006978u, 0x000029ccu}, {0x00001194u, 0x000007d0u, 0x00007530u, 0x000036b0u},
    {0x00001f40u, 0x00000bb8u, 0x00007d00u, 0x00005208u}, {0x00001194u, 0x000007d0u, 0x00007530u, 0x000036b0u}, {0x00001f40u, 0x00000bb8u, 0x00007d00u, 0x00005208u}, {0x000003e8u, 0x000003e8u, 0x000061a8u, 0x00001b58u},
    {0x00001388u, 0x000007d0u, 0x00007530u, 0x000036b0u}, {0x00001388u, 0x000009c4u, 0x00007918u, 0x00004330u}, {0x00001964u, 0x00000bb8u, 0x000084d0u, 0x00004e20u}, {0x00001964u, 0x00000bb8u, 0x000084d0u, 0x00004e20u},
    {0x00001b58u, 0x000003e8u, 0x000084d0u, 0x00001a2cu}, {0x00001b58u, 0x000007d0u, 0x000088b8u, 0x00003390u}, {0x00001d4cu, 0x00000bb8u, 0x00009088u, 0x00004c2cu}, {0x00002328u, 0x00000bb8u, 0x00009c40u, 0x000049d4u},
    {0x00004e20u, 0x00001b58u, 0x0001d4c0u, 0x0000ab18u}, {0x00001388u, 0x00000bb8u, 0x0000a028u, 0x00004970u}, {0x00002ee0u, 0x00001388u, 0x0000abe0u, 0x00007724u}, {0x00002710u, 0x00000bb8u, 0x0000abe0u, 0x0000477cu},
    {0x00002ee0u, 0x00001388u, 0x0000abe0u, 0x00007724u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00002ee0u, 0x00001388u, 0x0000afc8u, 0x00007724u}, {0x00001f40u, 0x00000fa0u, 0x00009c40u, 0x00005f50u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00002ee0u, 0x00000fa0u, 0x0000b3b0u, 0x00005dc0u}, {0x00003a98u, 0x00001388u, 0x0000c350u, 0x00007080u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00007530u, 0x00002710u, 0x000249f0u, 0x0000d6d8u}, {0x00000032u, 0x000000c8u, 0x00001b58u, 0x0000076cu}, {0x00000032u, 0x000000c8u, 0x00001b58u, 0x0000076cu}, {0x000000c8u, 0x0000012cu, 0x00001f40u, 0x00000af0u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000078u, 0x000000fau, 0x00001f40u, 0x000008fcu}, {0x00000190u, 0x00000190u, 0x00002710u, 0x00000dacu}, {0x000003e8u, 0x000001f4u, 0x000032c8u, 0x00001068u},
    {0x000009c4u, 0x000003e8u, 0x00004e20u, 0x00001e78u}, {0x00000dacu, 0x000005dcu, 0x000061a8u, 0x00002a94u}, {0x00002710u, 0x00001194u, 0x0000afc8u, 0x00006978u}, {0x00004e20u, 0x00002710u, 0x0000d6d8u, 0x0000d6d8u},
    {0x0000003cu, 0x00000000u, 0x00001c84u, 0x00000000u}, {0x00000096u, 0x000000c8u, 0x00002008u, 0x0000076cu}, {0x000000c8u, 0x0000012cu, 0x00002008u, 0x00000af0u}, {0x000000c8u, 0x0000012cu, 0x00002008u, 0x00000af0u},
    {0x000000fau, 0x0000012cu, 0x00002260u, 0x00000a8cu}, {0x00000140u, 0x000001f4u, 0x00002648u, 0x00001194u}, {0x000001f4u, 0x000001f4u, 0x00002710u, 0x00001130u}, {0x000003e8u, 0x00000320u, 0x000032c8u, 0x00001a90u},
    {0x00000898u, 0x000003e8u, 0x00004650u, 0x00001edcu}, {0x000005dcu, 0x000001f4u, 0x000036b0u, 0x00001068u}, {0x000007d0u, 0x000003e8u, 0x00004e20u, 0x00001e14u}, {0x0000157cu, 0x000009c4u, 0x00007530u, 0x00004330u},
    {0x000009c4u, 0x00000320u, 0x00004a38u, 0x0000189cu}, {0x000007d0u, 0x00000320u, 0x00004a38u, 0x0000189cu}, {0x00000bb8u, 0x000003e8u, 0x00004e20u, 0x00001e78u}, {0x000003e8u, 0x000003e8u, 0x000032c8u, 0x000020d0u},
    {0x00000bb8u, 0x000003e8u, 0x000061a8u, 0x00001c84u}, {0x00000fa0u, 0x000007d0u, 0x000061a8u, 0x000038a4u}, {0x000005dcu, 0x000003e8u, 0x00004268u, 0x00001f40u}, {0x000007d0u, 0x000005dcu, 0x00004e20u, 0x00002d50u},
    {0x00000bb8u, 0x000007d0u, 0x000061a8u, 0x00003908u}, {0x00001770u, 0x000009c4u, 0x000084d0u, 0x0000413cu}, {0x00002328u, 0x00000bb8u, 0x0000a028u, 0x00004970u}, {0x0000001eu, 0x00000064u, 0x00001b58u, 0x000003e8u},
    {0x00000096u, 0x00000064u, 0x00002008u, 0x000003e8u}, {0x000001f4u, 0x000000c8u, 0x00002710u, 0x00000708u}, {0x000003e8u, 0x000000fau, 0x000032c8u, 0x00000834u}, {0x000005dcu, 0x0000012cu, 0x000036b0u, 0x000009c4u},
    {0x000009c4u, 0x0000012cu, 0x00004a38u, 0x00000960u}, {0x00000af0u, 0x00000190u, 0x00004e20u, 0x00000c1cu}, {0x00000bb8u, 0x000001f4u, 0x000059d8u, 0x00000ed8u}, {0x00000dacu, 0x000001f4u, 0x000061a8u, 0x00000e74u},
    {0x0000157cu, 0x000003e8u, 0x00007d00u, 0x00001a90u}, {0x00001f40u, 0x000004b0u, 0x00009088u, 0x00001e78u}, {0x00002328u, 0x000005dcu, 0x0000a028u, 0x000024b8u}, {0x00002710u, 0x000007d0u, 0x0000b3b0u, 0x00002ee0u},
    {0x00000032u, 0x00000096u, 0x00001db0u, 0x00000578u}, {0x00000096u, 0x000000c8u, 0x00002008u, 0x0000076cu}, {0x0000015eu, 0x000000fau, 0x00002710u, 0x00000898u}, {0x00000258u, 0x000000fau, 0x00002af8u, 0x00000898u},
    {0x000005dcu, 0x0000012cu, 0x000036b0u, 0x000009c4u}, {0x000007d0u, 0x00000190u, 0x00003e80u, 0x00000ce4u}, {0x000009c4u, 0x000001f4u, 0x00005208u, 0x00000ed8u}, {0x00001388u, 0x00001388u, 0x00007530u, 0x000087f0u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}
};

/* Tabla de tipos @0xd8c90 (Ghidra): s8 por quest id, {0,1,2}; extraida del
 * ELF con tools/elfread.py. */
static const int8_t quest_kind_data[QUEST_TABLE_LEN] = {
/* ids 0..166; kind 2 = main story (0,7,28,44,56), 1 = side. */
    2, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1
};

const uint32_t *quest_reward_table(void)
{
    return &quest_reward_data[0][0];
}

const int8_t *quest_kind_table(void)
{
    return quest_kind_data;
}

/* sortArray @0x7bcd6 (ELF): selection sort s16; mode 0 ascendente,
 * 1 descendente (pdc sortArray.c). Publica para asignarla al hook
 * sort_array del QuestEnv. */
void quest_sort_array(short *a, int n, int mode)
{
    short *p = a;
    int i = 0;

    if (mode == 0) {
        while (i < n) {
            short *q = p + 1;
            for (int j = i + 1; j != n; j++) {
                if (*q < *p) {
                    short t = *q;
                    *q = *p;
                    *p = t;
                }
                q++;
            }
            p++;
            i++;
        }
    } else if (mode == 1) {
        while (i < n) {
            short *q = p + 1;
            for (int j = i + 1; j != n; j++) {
                if (*p < *q) {
                    short t = *q;
                    *q = *p;
                    *p = t;
                }
                q++;
            }
            p++;
            i++;
        }
    }
}

/* putQuestReceiveData @0x56c58 (ELF): busca id en recv_list[0..count);
 * si no esta: *recv_count = (u16)(count+1) @0x56c80..88, recv_list[count] =
 * (s16)id @0x56c8c, sortArray(list, (s16)(count+1), 0) @0x56c96. */
void quest_put_receive(QuestEnv *q, int id)
{
    short n = *q->recv_count;
    int i = 0;

    while (i < (int)n) {
        if (q->recv_list[i] == (short)id)
            return;
        i++;
    }
    *q->recv_count = (short)(uint16_t)(n + 1);
    q->recv_list[n] = (short)id;
    if (q->sort_array)
        q->sort_array(q->recv_list, (int)(short)(uint16_t)(n + 1), 0);
}

/* removeQuestReceiveData @0x56ca4 (ELF): busca id; compacta hacia abajo y
 * *recv_count = count-1 (pdc removeQuestReceiveData.c). */
void quest_remove_receive(QuestEnv *q, int id)
{
    short n = *q->recv_count;
    int i = 0;

    while (n > i) {
        if (q->recv_list[i] == (short)id)
            break;
        i++;
    }
    if (n <= i)
        return;
    for (; i < n - 1; i++)
        q->recv_list[i] = q->recv_list[i + 1];
    *q->recv_count = (short)(n - 1);
}

/* initGamePlaying @0x6374a..0x6376e: strh #0 a recv_count @0x6374e;
 * bucle r3 = 0..0x14c paso 2 (167 entradas): qtt[i] = 0 (strh r0 @0x6375e)
 * y recv_list[i] = -1 (strh r2=-1 @0x63760). */
void quest_type_table_init(QuestEnv *q)
{
    *q->recv_count = 0;
    for (int i = 0; i < QUEST_TABLE_LEN; i++) {
        q->qtt[i] = 0;
        q->recv_list[i] = -1;
    }
}

/* runResult op0 "quest" @0x36462..0x36566 (Ghidra), camino D==0 (el guard
 * D!=0 + continue lo aplica event.c antes del hook). Orden 1:1:
 *   strh (s8)F -> qtt[id] @0x36486; rama F==3 @0x3648c (recompensas de
 *   reward_tbl[id] con columna normal/hard segun *hard_flag, last_id=id,
 *   removeQuestReceiveData, alerta (id,1) si kind!=2, getExp+alerta(4),
 *   oro capped 1999999999->2000000000 + alerta(2)); F==2 @0x36516
 *   (last_id=id, putQuestReceiveData, kind==2 -> book_id + toast 0x14,
 *   si no alerta(id,0)); F==0 @0x36550 (last_id=id, removeQuestReceiveData);
 *   siempre questEmoticonCheck @0x36562. */
void quest_event_quest(QuestEnv *q, int id, int state)
{
    int exp;
    int gold;

    q->qtt[id] = (short)(int8_t)state;
    if (state == 3) {
        exp = (int)q->reward_tbl[id * 4 + 0];
        gold = (int)q->reward_tbl[id * 4 + 1];
        *q->last_id = (short)id;
        quest_remove_receive(q, id);
        if (q->kind_tbl[*q->last_id] != 2 && q->put_new_alert)
            q->put_new_alert(q->ud, *q->last_id, 1);
        if (q->hard_flag && *q->hard_flag != 0) {
            exp = (int)q->reward_tbl[id * 4 + 2];
            gold = (int)q->reward_tbl[id * 4 + 3];
        }
        if (exp > 0) {
            if (q->get_exp)
                q->get_exp(q->ud, q->unit_list, exp);
            if (q->put_new_alert)
                q->put_new_alert(q->ud, exp, 4);
        }
        if (gold > 0) {
            *q->gold += gold;
            if (*q->gold > 1999999999)
                *q->gold = 2000000000;
            if (q->put_new_alert)
                q->put_new_alert(q->ud, gold, 2);
        }
    } else if (state == 2) {
        *q->last_id = (short)id;
        quest_put_receive(q, id);
        if (q->kind_tbl[*q->last_id] == 2) {
            *q->book_id = (short)(uint16_t)id;
            *q->toast_timer = 0x14;
        } else if (q->put_new_alert) {
            q->put_new_alert(q->ud, id, 0);
        }
    } else if (state == 0) {
        *q->last_id = (short)id;
        quest_remove_receive(q, id);
    }
    if (q->quest_emoticon_check)
        q->quest_emoticon_check(q->ud);
}

/* runCutScene case 2 @0x35530..0x355c2 (Ghidra): sub 0 -> qtt=3 + last_id +
 * removeQuestReceiveData + alerta(id,1); sub 1 -> qtt=2 + last_id +
 * putQuestReceiveData + alerta(id,0); siempre questEmoticonCheck. */
void quest_cutscene_quest(QuestEnv *q, int id, int sub)
{
    if (sub == 0) {
        q->qtt[id] = 3;
        *q->last_id = (short)id;
        quest_remove_receive(q, id);
        if (q->put_new_alert)
            q->put_new_alert(q->ud, id, 1);
    } else if (sub == 1) {
        q->qtt[id] = 2;
        *q->last_id = (short)id;
        quest_put_receive(q, id);
        if (q->put_new_alert)
            q->put_new_alert(q->ud, id, 0);
    }
    if (q->quest_emoticon_check)
        q->quest_emoticon_check(q->ud);
}
