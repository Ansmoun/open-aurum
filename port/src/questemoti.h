/* questemoti.h — questEmoticonCheck @ELF 0x24e74 (Ghidra 0x34e74, Thumb
 * 0x24e74..0x25054). Marca el emoticon (u8 unidad+0xc8) de los NPCs que
 * muestran el icono de quest disponible/completa cuando el dialogo de la
 * escena matchea.
 *
 * Flujo asm (capstone; el pdc tiene DOS errores de decompilacion, ver
 * NOTAS):
 *
 *   1. Reset 0x24e86..0x24eae: count = (s8)*(0x111818+2) (GOT 0x794c4 ->
 *      struct @0x111818; ldrsb [r6,#2] @0x24eaa). Para i < count:
 *      up = unit_ptrs[i] con unit_ptrs = *(GOT 0x79318) + 0x140 = array de
 *      unit* @0x11195c (ldr [r3] @0x24e92); si (u8)up[0xc8] <= 1
 *      (cmp #1, bhi @0x24e9a) -> setEmoticionType(up, -1) @0x5aeac
 *      (escribe (u8)up[0xc8] = 0xff).
 *
 *   2. Bucle de records 0x24eb8..0x25048: count = *(int*)(board+0x5368)
 *      (en el port: ev->set.count); record i = base 0x100*i en el buffer
 *      de records (GOT 0x79494 -> 0x106a36; en el port: ev->set.rec[i]).
 *      Gate: trig[0] == 2 (ldrsh @0x24ec2) y trig[1] en {1,2} o == 6
 *      ((u16)(trig[1]-1) < 2 @0x24ed0 o trig[1] == 6 @0x24eda).
 *
 *      ncond = trig[6] leido (u16) @0x24ee0 y NEGATIVO -> 0 (mvns +
 *      asrs #31 + ands @0x24ee6..f2); base = ncond*10.
 *      Gate checkEvent(board, i, 0) != 0 (bl 0x24890 @0x24efe).
 *
 *      Bucle de instrucciones j < limit (limit = short[7+ncond*10] = el
 *      campo limit del record; reread @0x25022..26), psVar9 = instr j:
 *        - Gate: instr.B == 3 (psVar9[-1] @0x24f2c) && instr.D == 0
 *          (psVar9[3] @0x24f34).
 *        - instr.F == 2 -> c = (c != 0) (lsls #24 / subs #1 / sbcs
 *          @0x24f48..4c).
 *        - instr.F == 3 -> qv = (s16)questTypeTable[(s16)(u16)instr.C_lo]
 *          (GOT 0x7949c -> 0x110dae, ldrsh [r1, r2] @0x24f5a); si qv == 2
 *          -> c = 3 (0x2504e: adds r4, r3, #0 con r3 = 3 del gate de B).
 *        - Si no matchea: SOLO se re-aplica el emoticon si c != -1
 *          (0x24f60..66). NOTA: c y el "uVar3" del pdc son EL MISMO
 *          registro r4; inicial c = 0xff (-1) @0x24f20.
 *        - Tras fijar c (F==2/F==3) o si c != -1: aplicar segun trig[1]
 *          (LAB_00034f68 @0x24f68):
 *            trig[1] == 1: occ = (s8)board[trig[3]*0x33 + trig[4]
 *              + 0x4728+4] (@0x24f8e, grid ocupantes 0x472c); occ != -1 ->
 *              u = units + occ*0x1e0 (GOT 0x7935c -> 0x1119fc DIRECTO);
 *              (s16)u[0xa6] == 2 (@0x25002) y (s8)u[0xc8] != 0 (@0x2500a)
 *              -> setEmoticionType(u, (s8)c) @0x25016.
 *            trig[1] == 2: occ = (s8)board[trig[3]*0x33 + trig[4]
 *              + 0x4727+4] (@0x24fc4, grid ALTERNATIVO 0x472b); igual pero
 *              SIN el check de u[0xa6] (b #0x25006 @0x24fda, verificado
 *              con bytes crudos 14 e0).
 *            trig[1] == 6: t = searchDialogCheck(board, trig[4], trig[5])
 *              (bl 0x24d40 @0x24fe6); t >= 0 -> u = units + t*0x1e0 (el
 *              retorno de searchDialogCheck es (s8)u[0] de la unidad
 *              hallada, NO un indice: ldrsb @0x24e30); (s16)u[0xa6] == 2 y
 *              (s8)u[0xc8] != 0 -> setEmoticionType(u, (s8)c).
 *
 * NOTAS (desviaciones del pdc):
 *   - pdc dice "uVar3 = 0; cVar10 = 0" en la rama F==3: FALSO. El asm
 *     (0x2504e, bytes 1c 1c = adds r4, r3, #0) copia r3 = 3. El emoticon
 *     que se escribe es 3, no 0.
 *   - pdc separa uVar3/cVar10: en el asm son el mismo registro r4.
 *   - El camino trig[1] == 6 llama al searchDialogCheck REAL, que escanea
 *     las instrucciones desde short base+15 (quirk documentado en
 *     event.h): con el layout real nunca matchea, asi que esta rama es
 *     codigo muerto en el binario. El port la replica tal cual.
 *
 * Globals (documentados en docs/globals.md):
 *   0x111818  struct party/pool: +1 = partyCount (reward), +2 = (s8) count
 *             de unit ptrs (este modulo) — GOT 0x794c4.
 *   0x11195c  array de unit* (= 0x11181c + 0x140; 0x11181c = hero ptr
 *             (reward), +0xa0 = party array (reward)) — GOT 0x79318.
 *   0x106a36  buffer de records de evento (0x100 B por record) — GOT
 *             0x79494; en el port vive en ev->set.
 *   0x1119fc  pool crudo de unidades, stride 0x1e0 (directPoint; el asm de
 *             este modulo y searchDialogCheck lo usan SIN doble
 *             indireccion) — GOT 0x7935c.
 *   0x110dae  questTypeTable (s16 por quest id) — GOT 0x7949c.
 *   0x5368    *(int*)(board+0x5368) = count de records (port: ev->set.count).
 *   0x472b / 0x472c  grids de ocupantes del board (sub 2 / sub 1).
 */
#ifndef QUESTEMOTI_H
#define QUESTEMOTI_H

struct EventEnv;

typedef struct {
    const unsigned char *poolmgr;     /* struct @0x111818: (s8)[2] = count */
    unsigned char *const *unit_ptrs;  /* array de unit* @0x11195c */
    unsigned char *board;             /* fieldMap crudo (grids +0x472b/c) */
    unsigned char *units;             /* pool crudo 0x1119fc, stride 0x1e0 */
    const unsigned char *quest_type;  /* questTypeTable @0x110dae (s16) */
} QuestEmoticonEnv;

/* questEmoticonCheck @0x24e74. */
void event_quest_emoticon(struct EventEnv *ev, const QuestEmoticonEnv *qe);

#endif
