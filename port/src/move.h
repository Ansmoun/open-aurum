/* move.h — movimiento del lider: unitWarMove @0x64808 + moveMap @0x69cc8
 * (pdc Ghidra; ELF = Ghidra - 0x10000). Contrato: docs/contract_move.md.
 *
 * La velocidad vive en u[0x83] (px/frame; heroes = 8 via setMyStat,
 * enemigos = CHAR_DATA[charIdx*0x1a+6]): este modulo la LEE, nunca la
 * inventa. El board es el struct de mapa del motor (fieldMap del pool):
 *   +0x000d + x*0x33 + y   flags (0 = transitable)
 *   +0x472c + x*0x33 + y   ocupante (0xff vacio, 0x7f muro, idx unidad)
 *   +0x5155/0x5156         w/h (bytes)
 *   +0x5158/0x515a         pixelW/pixelH (shorts, w*0x12 / h*0x12;
 *                          resetMapBoard @0x2366c)
 */
#ifndef MOVE_H
#define MOVE_H

#include <stdint.h>

#include "unitpool.h"

typedef struct MoveEnv {
    const UnitPoolEnv *pool;   /* board = pool->field_map, units = pool->units */
    /* putEvent(2,0,tx,ty) por frame con movimiento real (tx,ty en tiles) */
    void (*put_event)(void *ud, int tx, int ty);
    /* setUnitStatus @0x68df0 (0 = idle, 1 = walk) */
    void (*set_status)(void *ud, unsigned char *u, int st);
    void *ud;
    void *status_ud;
    /* byte global de ataque pendiente (unitWarMove lo chequea en status
     * 0/1/3 y lo consume poniendolo a 0); NULL = 0. */
    unsigned char *attack_pending;
    /* dir bufferizado de respaldo: si el input global es 8 se consume el
     * buffer y se resetea a 8; NULL = no hay buffer. */
    unsigned char *input_buffer;
    /* ACTION_ATTACK_commonAct @0x64070: status 2 -> se llama y return
     * (rama lider = combo/arma M2b; no-lider = hitSwordAttack). */
    void (*on_attack_action)(void *ud, unsigned char *u);
    /* searchSwordUnitAttack @0x5bef0: pendiente a 1 -> se llama, se consume
     * el byte y return (sin movimiento). */
    void (*on_sword_attack)(void *ud, unsigned char *u);
    /* resetCombo: se llama con pendiente a 0 antes de mover (deuda M2b). */
    void (*on_reset_combo)(void *ud, unsigned char *u);
} MoveEnv;

/* getRotateDirection @0x60dfe: (dir + step) con aritmetica de char. */
int move_rotate_direction(int dir, int step);

/* clearUnitPosition @0x23624: libera el grid de ocupacion entero
 * (0xff), dos pasadas identicas (quirk verificado con capstone). */
void move_clear_unit_position(unsigned char *board);

/* resetMapBoard @0x2366c: w/h en bytes +0x5155/+0x5156 y copia
 * pre-multiplicada x18 en halfwords +0x5158/+0x515a; termina con
 * clearUnitPosition. Caller: loadMap @0x25c48. */
void move_reset_map_board(unsigned char *board, int x, int y);

/* checkPositionMove @0x2369c: 1 = transitable (flags del tile == 0, con
 * margen de borde interior para enemigos sobre ocupantes con bit7). */
int move_check_position_move(const unsigned char *board,
                             const unsigned char *units, int tx, int ty,
                             int unit_idx);

/* checkNextFieldMovePos @0x2452c: speed si la celda frontal es transitable,
 * -100 si no (el param_7 del original no se usa). */
int move_check_next_field_move_pos(const unsigned char *board,
                                   const unsigned char *units, int px, int py,
                                   int unit_idx, int dir, int speed);

/* moveMap @0x69cc8: speed px en dir (diagonal *7/10 trunc, gate de
 * ocupacion, centering vertical, tail de micro-nudgeo). Devuelve changed
 * (cambio de tile). retflag != 0: sin tail. */
int move_map(MoveEnv *env, unsigned char *u, int dir, int speed, int force,
             int retflag);

/* unitWarMove @0x64808: tick de movimiento del lider (status 0/1/2/3/4;
 * input_dir 0..7 u 8 = ninguno). Dispara putEvent(2,0) cada frame con
 * movimiento. */
void move_unit_war_move(MoveEnv *env, unsigned char *u, int input_dir);

#endif
