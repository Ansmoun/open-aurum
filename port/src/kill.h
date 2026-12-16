#ifndef KILL_H
#define KILL_H

#include "raster.h"

/* Subsistema de kills (addKill @ELF 0x5af28 y cluster 0x11c428..0x11c439)
 * + contadores de monstruos del cash dungeon (0x25ad0..0x25b66).
 *
 * Globals .bss del ELF (verificados con capstone, GOT base 0x79eb4 en
 * addKill/resetKill/updateKill):
 *   kind byte       0x110a20 (u8)  - GOT 0x7927c; el asm lo lee con ldrsb
 *                     (kind "actual" del ultimo objetivo matado; solo lo
 *                     escribe successSaveFileUpload @0x1dc74 con 0).
 *   kill counters   0x10ee48 (int[]) - GOT 0x79268; indexado kind*4 con
 *                     kind = (s8). El port aloja 128 ints previos para
 *                     que los indices negativos caigan en memoria vecina
 *                     igual que en el .bss original.
 *   frame counter   0x1ea100 (int) - GOT 0x79250; updateGame2 @0x22d40
 *                     lo incrementa cada frame y lo envuelve en 0xf4240
 *                     (kill_frame_tick).
 *   last frame      0x11c438 (int) - GOT 0x79c34; frame del ultimo kill
 *                     (la racha compara contra el frame ACTUAL).
 *   streak          0x11c432 (u16) - GOT 0x79c38; kills en el mismo frame.
 *   0x11c42a (u8)   - GOT 0x79c3c; copia (u8) de la racha (>1).
 *   0x11c428 (u8)   - GOT 0x79c44; flag 0xf de multi-kill (decae por frame).
 *   0x11c429 (u8)   - GOT 0x79c40; timer (decae por frame).
 *   0x11c42d (u8)   - GOT 0x79c4c; timer del contador de UI.
 *   0x11c42e (u16)  - GOT 0x79c50; contador de UI (drawImageNumber).
 *   0x11c430 (u16)  - GOT 0x79c48; contador N (transferido a 0x11c42e).
 *   0x11c42b (u8)   - GOT 0x79c58; updateKill lo pone a 0xff cuando el
 *                     contador de UI <= 0; luego decae por frame.
 *   0x11c42c (u8)   - GOT 0x79c54; solo lo toca el quirk de resetKill.
 *
 * addKill @0x5af28 (Thumb, capstone):
 *   1. bl updateCashDungeonMonsterTotalCount @0x25b30.
 *   2. kind = (s8)*(u8*)0x110a20 (ldrsb 0x5af38); (int*)(0x10ee48+kind*4)++
 *      (lsls #2 0x5af3c; el indice respeta el signo).
 *   3. cur = *(int*)0x1ea100 (0x5af4e); last = *(int*)0x11c438 (0x5af54).
 *      cur == last: streak = (u16)(streak+1) @0x11c432; si (s16)streak > 1:
 *      *(u8*)0x11c42a = (u8)streak y *(u8*)0x11c428 = 0xf.
 *      cur != last: *(int*)0x11c438 = cur; streak = 1.
 *
 * resetKill @0x5aeb4: pone a 0 last/streak/0x11c42a/0x11c429/0x11c428/
 *   0x11c430/0x11c42d/0x11c42e. QUIRK 1:1 (0x5aeee..f6): los dos ultimos
 *   bytes (0x11c42c y 0x11c42b) se escriben con `strb r1` donde r1 = el
 *   VALOR del puntero 0x11c438, es decir 0x38 (byte bajo del slot .bss),
 *   NO 0. El port replica la escritura de 0x38.
 *
 * updateKill @0x5b078 (por frame):
 *   N = (s16)0x11c430; si N > 0: t = (u8)(0x11c42d - 1); store; si
 *   (s8)t <= 0: 0x11c42d = 0; 0x11c42e = (u16)(N-1); 0x11c430 = 0.
 *   Despues: si (s16)0x11c42e <= 0 -> *(u8*)0x11c42b = 0xff.
 *   Al final decaen en 1 (si son >0 con signo) 0x11c429, 0x11c428,
 *   0x11c42c y 0x11c42b (en ese orden).
 *
 * drawKill @0x5b11c: x = *(int*)0x1ec188 (GOT 0x79210, .data); c = (s8)
 *   *(u8*)0x11c5ca (GOT 0x79658). Si 7 < c < 10 (0x5b136..3c): hook
 *   grp_set_scale(10) @0x69240 y y = -10+0xf; si no y = 0xf. Si c > 0
 *   (ldrsb 0x5b14a): drawImageNumber((s16)0x11c42e, x-0x28, y, 2,0,0,6,0)
 *   @0x6084c — PORTADO como kill_draw_image_number (u-BM5.67,
 *   1:1+golden killnum_test.py) — y hook draw handle
 *   *(u32*)(0x11c670+0xc) (GOT 0x792d4) en (x-0x1e, 10) via
 *   hooks kill_draw_env.
 *
 * Cash dungeon (tabla CASH_DUNGEON_TABLE @ELF 0xc357e, 22 x 0x18, GOT
 *   0x79500/0x79504; struct 0x10e958 = {u8 idx_mapa; u8 restantes[22]}
 *   sizeof 0x17):
 *   kill_cash_map_index(id) @0x25ad0: busca entry[+0] (s16) == id en la
 *     tabla (ldrsh); devuelve el indice 0..0x15 o -1 (0x25aee movs #0xff).
 *   kill_cash_init(void) @0x25afc: memset 0x17 bytes y copia entry[+2]
 *     (ldrh, trunca a u8) a restantes[i] para i = 0..0x15.
 *   kill_cash_update_total(void) @0x25b30: kind = (s8)restantes[0]; si
 *     (s8)restantes[kind+1] > 0: restantes[kind+1]--.
 *   kill_cash_total(id) @0x25b50: idx = kill_cash_map_index(id); store en
 *     restantes[0]; devuelve (s8)restantes[idx+1].
 *
 * NOTA: combat.c conserva un combat_add_kill provisional para el CLI de
 * combate (attack_test); kill_add es el port real de addKill.
 */

#define KILL_CASH_TABLE_ENTRIES 22
#define KILL_CASH_COUNTS_SIZE 0x17

/* Draw hooks de drawKill (NULL = no-op). */
typedef struct {
    void (*set_scale)(int n);                 /* GRP_SetScale @0x69240 */
    void (*draw_number)(int v, int x, int y, int a, int b, int c, int d,
                        int e);               /* drawImageNumber @0x6084c */
    void (*draw_img)(unsigned int handle, int x, int y, int a, int b);
                                              /* GRP_DrawImage */
} KillDrawEnv;

/* drawImageNumber @0x6084c (0x7084c, 320 B) — port insn a insn (u-BM5.67).
 * Dibuja num en decimal alineado a la derecha: contador de digitos
 * 0x6bc90 (do-while con r5 = (num<=0) via (num|(num-1))>>31); spc =
 * spacing + spacing*scale/10 y dwe = w + w*scale/10 (__divsi3 0x6e9b8,
 * truncado C); total = count*(dwe+spc) - spc; GRP_SetAlign(&x,&y,total,h,
 * a3) @0x6ccaa y x += total (0x6091a). Por digito i (de unidades hacia
 * arriba, digito = idivmod con signo 0x6ea94): GRP_SetAlpha(alpha)
 * @0x69230, GRP_SetScale(scale) @0x69240, y GRP_DrawSubImageEX @0x69668
 * (x - acc, y, w, h, img, digit*w, 0, 0, a4, a5) con acc += dwe +
 * (i==0 ? 0 : spc). El wrapper 0x69668 con handle 0 no dibuja: hace
 * GRP_SetScale(0) + GRP_SetAlpha(0xff) (0x69672..84); el port replica ese
 * cierre con img == NULL.
 * Estilo (jt uqi @0x60888, bytes 05 29 29 0b 29 11 17 1d 23; salto =
 * tabla + 2*byte):
 *   0 -> tbl_a[0x3c>>2], w 8,  h 9     (tabla *(GOT 0x792bc) = 0x11c7b4)
 *   3 -> tbl_b[4>>2],    w 14, h 17    (tabla *(GOT 0x792d4) = 0x11c670)
 *   5 -> tbl_b[0x30>>2], w 4,  h 7
 *   6 -> tbl_b[8>>2],    w 21, h 20
 *   7 -> tbl_b[0x2c>>2], w 5,  h 7
 *   8 -> tbl_b[0x28>>2], w 6,  h 7
 *   1/2/4 y >8 -> default @0x608da: w=h=0, handle 0 (sin dibujo).
 * En el binario tbl_a/tbl_b son tablas de handles de imagen; el port
 * recibe las imagenes ya resueltas (const unsigned char*). scale/alpha se
 * leen en el asm de los globals GRP_GetScale @0x6926c / GRP_GetAlpha
 * @0x69238; el port los recibe como parametros (adaptacion documentada:
 * grp.c no expone getters y es fichero compartido).
 * a4 (iw del sub-rect fuente) se lee completa y a5 (ih) con ldrb
 * @0x6085c -> ih efectiva = a5 & 0xff. */
void kill_draw_image_number(Canvas *vp, const unsigned char *const *tbl_a,
                            const unsigned char *const *tbl_b, int num,
                            int x, int y, int a3, int a4, int a5, int style,
                            int spacing, int scale, int alpha);

void kill_add(void);
void kill_reset(void);
void kill_update(void);
void kill_draw(const KillDrawEnv *env);
void kill_set_kind(int kind);
int kill_get_kind(void);

/* Contadores por kind (0x10ee48; admite kind negativo como el asm). */
int kill_get_counter(int kind);

/* Frame counter @0x1ea100 (updateGame2 @0x22d40: ++ y wrap en 0xf4240). */
void kill_frame_tick(void);
int kill_frame_count(void);

/* Cash dungeon. */
void kill_cash_init(void);
void kill_cash_update_total(void);
int kill_cash_map_index(int id);
int kill_cash_total(int id);

/* Solo tests/driver: expone el estado crudo del cluster 0x11c428 y el
 * estado de draw (x @0x1ec188, byte @0x11c5ca, handle @0x11c67c). */
unsigned char *kill_dbg_state(void);
unsigned char *kill_dbg_cash(void);
void kill_dbg_draw_state(int x, int c, unsigned int handle);
void kill_dbg_frame(int v);

#endif
