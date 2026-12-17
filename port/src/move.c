/* move.c — movimiento del lider: unitWarMove @0x64808 + moveMap @0x69cc8
 * (pdc Ghidra; ELF = Ghidra - 0x10000). Contrato: docs/contract_move.md.
 *
 * Velocidad real u[0x83] px/frame. Escritores en el binario:
 *   newGameUnit   @0x68c80: 9 (solo unidades de nueva partida no-heroe)
 *   setMyStat     @0x5fda8: rama heroe (param_2==0) -> 8;
 *                           rama enemigo -> (u8)CHAR_DATA[charIdx*0x1a+6]
 *   resetMyStat   @0x5d174: tail -> (u8)CHAR_DATA[getCharSetType()*0x1a+6]
 * CHAR_DATA (gamedata.h, 290 records x 0x1a): heroes charIdx 0/6/12 ->
 * speed = 8; el resto 0..4 (y 5 records 0xffff).
 *
 * Omitido a proposito (ver contract_move.md):
 *   - ramas de combate tras el byte de ataque pendiente
 *     (getCurrentWeaponType/searchSwordUnitAttack/resetCombo): el byte se
 *     inyecta via MoveEnv.attack_pending (0 = sin combate portado).
 *   - caseD_4 (cola compartida del jumptable de unitWarMove; animacion:
 *     el caller gestiona estado/anim).
 *   - buffs de skill de moveMap (checkActivatedSkillBuff 0x31/0x32/0x2e):
 *     sin sistema de skills en el port, no-op (el original solo los aplica
 *     a unidades con isHeroUnit != 0).
 */
#include "move.h"

#include <string.h>

#include "event.h"
#include "unitpool.h"

#define MOVE_TILE 18

/* dirvec @ELF 0x7d8c0: (0,1),(-1,1),(-1,0),(-1,-1),(0,-1),(1,-1),(1,0),(1,1);
 * 0 = abajo, antihorario. */
static const signed char MOVE_DIRVEC[8][2] = {
    { 0, 1}, {-1, 1}, {-1, 0}, {-1,-1}, { 0,-1}, { 1,-1}, { 1, 0}, { 1, 1}
};

static int c_pto(int px)
{
    return unitpool_c_pto(px);
}

/* getRotateDirection @0x60dfe: (dir + step) con aritmetica de char
 * (wrap a 0..7). */
int move_rotate_direction(int dir, int step)
{
    dir += step;
    while (dir > 7)
        dir -= 8;
    while (dir < 0)
        dir += 8;
    return dir;
}

/* removeUnitPosition @0x23598: si la celda esta en el grid y su ocupante es
 * idx, la libera (0xff). El original solo comprueba la cota superior
 * (tx < w, ty < h con w/h bytes con signo); el port anade la cota inferior
 * para no escribir fuera del board. */
static void remove_unit_position(const UnitPoolEnv *pool, int tx, int ty,
                                 int idx)
{
    unsigned char *board = pool->field_map;
    int w = (signed char)board[0x5155];
    int h = (signed char)board[0x5156];
    if (tx < 0 || ty < 0 || tx >= w || ty >= h)
        return;
    if (board[tx * 0x33 + ty + 0x472c] == (unsigned char)idx)
        board[tx * 0x33 + ty + 0x472c] = 0xff;
}

/* clearUnitPosition @0x23624: libera todo el grid de ocupacion
 * (board[0x472c + 0x33*i + j] = 0xff). w = (s8)board[0x5155] se lee UNA
 * vez (ip) antes de las pasadas; h = (s8)board[0x5156] se relee en cada
 * iteracion exterior. QUIRK verificado con capstone (u537): el bucle
 * exterior corre DOS pasadas identicas (r2 = 2, subs/beq de salida), no
 * es artefacto de r2dec. */
void move_clear_unit_position(unsigned char *board)
{
    int w = (signed char)board[0x5155];
    for (int pass = 0; pass < 2; pass++) {
        int base = 0;
        for (int i = 0; i < w; i++, base += 0x33) {
            int h = (signed char)board[0x5156];
            for (int j = 0; j < h; j++)
                board[0x472c + base + j] = 0xff;
        }
    }
}

/* resetMapBoard @0x2366c: coord del board en bytes (+0x5155 x / +0x5156 y)
 * y copia pixel-sync en halfwords pre-multiplicadas por 18 (+0x5158 /
 * +0x515a). Termina llamando a clearUnitPosition. Literales directos
 * 0x5155/0x5156/0x5158/0x515a @0x2368c..0x23698 verificados (u537). */
void move_reset_map_board(unsigned char *board, int x, int y)
{
    board[0x5155] = (unsigned char)x;
    board[0x5156] = (unsigned char)y;
    *(short *)(board + 0x5158) = (short)(0x12 * x);
    *(short *)(board + 0x515a) = (short)(0x12 * y);
    move_clear_unit_position(board);
}

/* checkPositionMove @0x2369c (colision sin ocupantes-propio, para el probe
 * del siguiente tile). Devuelve 1 = transitable.
 *   ty<0 || tx<0 || tx>=w || ty>=h            -> 0
 *   margen NPC: ocupante != 0x7f con bit7 set (0xff vacio u objeto solido
 *   idx|0x80) y tipo de la unidad (u+0xa6) == 1 (enemigo) -> exige borde
 *   interior (1 <= tx <= w-2, 1 <= ty <= h-2).
 *   resultado = flags del tile (board +0xd) == 0. */
int move_check_position_move(const unsigned char *board,
                             const unsigned char *units, int tx, int ty,
                             int unit_idx)
{
    int w = (signed char)board[0x5155];
    int h = (signed char)board[0x5156];
    if (ty < 0 || tx < 0)
        return 0;
    if (tx >= w || ty >= h)
        return 0;
    unsigned char occ = board[tx * 0x33 + ty + 0x472c];
    if (occ != 0x7f && (occ & 0x80) &&
        *(const short *)(units + (size_t)unit_idx * 0x1e0 + 0xa6) == 1) {
        if (ty < 1 || tx < 1)
            return 0;
        if (tx >= w - 1 || ty >= h - 1)
            return 0;
    }
    return board[tx * 0x33 + ty + 0xd] == 0;
}

/* checkNextFieldMovePos @0x2452c: celda frontal a speed px en dir; el
 * param_7 del original no se usa (checkPositionMove recibe 4 args).
 * Devuelve speed si la celda es transitable, -100 si no. */
int move_check_next_field_move_pos(const unsigned char *board,
                                   const unsigned char *units, int px, int py,
                                   int unit_idx, int dir, int speed)
{
    int tx = c_pto(px + speed * MOVE_DIRVEC[dir][0]);
    int ty = c_pto(py + speed * MOVE_DIRVEC[dir][1]);
    if (!move_check_position_move(board, units, tx, ty, unit_idx))
        return -100;
    return speed;
}

/* moveMap @0x59cc8: mueve la unidad speed px en dir.
 *   dir impar  -> speed = speed*7/10 (trunc hacia 0, modifica param_3)
 *   gate de ocupacion: setUnitMapObjPosition(nx,ny) falla (celda ocupada)
 *     -> NO se mueve (return changed con posicion intacta); funciona
 *     -> removeUnitPosition del tile viejo + avance.
 *   centering vertical (dir 0/4): x cae en la banda [tile*18+6, tile*18+12].
 *   retflag != 0 -> return changed (sin tail).
 *   tail: si la celda actual queda intransitable (strict=1), micro-nudgeo
 *   lateral (d+2 / d-2 desde u[0x97]) de hasta 0x12 px con esquina hacia
 *   d+4; repos = removeUnitPosition + avance steps px + setUnitMapObjPosition. */
int move_map(MoveEnv *env, unsigned char *u, int dir, int speed, int force,
             int retflag)
{
    int otx = c_pto(*(short *)(u + 0x92));
    int oty = c_pto(*(short *)(u + 0x94));
    if (dir & 1)
        speed = speed * 7 / 10;
    int nx = c_pto(*(short *)(u + 0x92) + speed * MOVE_DIRVEC[dir][0]);
    int ny = c_pto(*(short *)(u + 0x94) + speed * MOVE_DIRVEC[dir][1]);
    int changed = (oty != ny || otx != nx);
    if (changed) {
        if (!unitpool_set_unit_map_obj_position(env->pool, nx, ny, u[0],
                                                (unsigned char)force))
            return changed;
        remove_unit_position(env->pool, otx, oty, u[0]);
    }
    /* LAB_00069de6: el avance corre tanto con tile nuevo (tras el set)
     * como dentro del mismo tile (changed == 0): sin esto el probe frontal
     * cae siempre en el tile propio (ocupante = uno mismo) y no avanza. */
    {
        if (dir == 0 || dir == 4) {
            short px = *(short *)(u + 0x92);
            int rem = px % MOVE_TILE;
            if (rem < 6)
                px = (short)(px + 6 - rem);
            else if (rem > 12)
                px = (short)(px + 12 - rem);
            *(short *)(u + 0x92) = px;
        }
        *(short *)(u + 0x92) =
            (short)(*(short *)(u + 0x92) + speed * MOVE_DIRVEC[dir][0]);
        *(short *)(u + 0x94) =
            (short)(*(short *)(u + 0x94) + speed * MOVE_DIRVEC[dir][1]);
    }
    if (retflag)
        return changed;

    int px = *(short *)(u + 0x92);
    int py = *(short *)(u + 0x94);
    if (unitpool_check_position_move_o(env->pool, c_pto(px), c_pto(py), u[0],
                                       1))
        return changed;

    int dplus = move_rotate_direction(u[0x97], 2);
    int dminus = move_rotate_direction(u[0x97], -2);
    int dback = move_rotate_direction(u[0x97], 4);
    int steps = 0;
    int final_dir = 0;
    int done = 0;
    int lx = px + MOVE_DIRVEC[dplus][0] * 0x12;
    int ly = py + MOVE_DIRVEC[dplus][1] * 0x12;
    if (unitpool_check_position_move_o(env->pool, c_pto(lx), c_pto(ly), u[0],
                                       1)) {
        int cx = lx + MOVE_DIRVEC[dback][0] * 0x12;
        int cy = ly + MOVE_DIRVEC[dback][1] * 0x12;
        if (unitpool_check_position_move_o(env->pool, c_pto(cx), c_pto(cy),
                                           u[0], 1)) {
            int i = 0;
            for (; i < 0x12; i++)
                if (unitpool_check_position_move_o(
                        env->pool, c_pto(px + i * MOVE_DIRVEC[dplus][0]),
                        c_pto(py + i * MOVE_DIRVEC[dplus][1]), u[0], 1))
                    break;
            steps = (i < 0x12) ? i : 0;
            final_dir = dplus;
            done = 1;
        }
    }
    if (!done) {
        int mx = px + MOVE_DIRVEC[dminus][0] * 0x12;
        int my = py + MOVE_DIRVEC[dminus][1] * 0x12;
        if (unitpool_check_position_move_o(env->pool, c_pto(mx), c_pto(my),
                                           u[0], 1)) {
            int cx = mx + MOVE_DIRVEC[dback][0] * 0x12;
            int cy = my + MOVE_DIRVEC[dback][1] * 0x12;
            if (unitpool_check_position_move_o(env->pool, c_pto(cx), c_pto(cy),
                                               u[0], 1)) {
                int i = 0;
                for (; i < 0x12; i++)
                    if (unitpool_check_position_move_o(
                            env->pool, c_pto(px + i * MOVE_DIRVEC[dminus][0]),
                            c_pto(py + i * MOVE_DIRVEC[dminus][1]), u[0], 1))
                        break;
                steps = (i < 0x12) ? i : 0;
                final_dir = dminus;
                done = 1;
            }
        }
    }
    if (!done) {
        steps = 0;
        final_dir = 0;
    }
    remove_unit_position(env->pool, c_pto(*(short *)(u + 0x92)),
                         c_pto(*(short *)(u + 0x94)), u[0]);
    *(short *)(u + 0x92) =
        (short)(*(short *)(u + 0x92) + steps * MOVE_DIRVEC[final_dir][0]);
    *(short *)(u + 0x94) =
        (short)(*(short *)(u + 0x94) + steps * MOVE_DIRVEC[final_dir][1]);
    unitpool_set_unit_map_obj_position(env->pool, c_pto(*(short *)(u + 0x92)),
                                       c_pto(*(short *)(u + 0x94)), u[0],
                                       (unsigned char)force);
    return changed;
}

/* unitWarMove @0x54808: tick de movimiento del lider. input_dir = dir leido
 * del input global (8 = ninguno; el byte bufferizado de respaldo se consume
 * y se resetea a 8). putEvent(2,0,tx,ty) se dispara CADA frame con movimiento
 * real, no solo al cambiar de tile. */
void move_unit_war_move(MoveEnv *env, unsigned char *u, int input_dir)
{
    unsigned char *board = env->pool->field_map;
    unsigned char *units = env->pool->units;
    int w = (signed char)board[0x5155];
    int h = (signed char)board[0x5156];
    int pw = *(const short *)(board + 0x5158);
    int ph = *(const short *)(board + 0x515a);

    /* unitWarMove @0x64808 (flujo real): case 2 -> ACTION_ATTACK_commonAct
     * + return; case 3 -> setUnitStatus(0) y cae al chequeo; case 4 ->
     * return sin chequear. Status 0/1/3 con pendiente a 1 ->
     * searchSwordUnitAttack, se consume el byte y return; si no,
     * resetCombo y movimiento. */
    if (u[0x96] == 2) {
        if (env->on_attack_action)
            env->on_attack_action(env->status_ud, u);
        return;
    }
    switch (u[0x96]) {
    case 3:
        env->set_status(env->status_ud, u, 0);
        break;
    case 4:
        return;
    default:
        break;
    }
    if (env->attack_pending && *env->attack_pending) {
        if (env->on_sword_attack)
            env->on_sword_attack(env->status_ud, u);
        *env->attack_pending = 0;
        return;
    }
    if (env->on_reset_combo)
        env->on_reset_combo(env->status_ud, u);

    int dir = input_dir;
    if (dir == 8 && env->input_buffer)
        dir = *env->input_buffer;
    if (env->input_buffer)
        *env->input_buffer = 8;
    if (dir == 8) {
        if (u[0x96] != 0xb)
            env->set_status(env->status_ud, u, 0);
        return;
    }
    u[0x97] = (unsigned char)dir;   /* setUnitDirection @0x58de8 */
    if (u[0x96] != 0xb)
        env->set_status(env->status_ud, u, 1);
    u[0xa0] = 0;
    u[0xa1] = 0;
    int px = *(short *)(u + 0x92);
    int py = *(short *)(u + 0x94);
    int speed = u[0x83];
    int mv = move_check_next_field_move_pos(board, units, px, py, u[0], dir,
                                            speed);

    if (mv == 0 || mv == -100) {
        /* rama bloqueada */
        int fx = px + speed * MOVE_DIRVEC[dir][0];
        int fy = py + speed * MOVE_DIRVEC[dir][1];
        if (fx >= 0 && fy >= 0 && fx < pw && fy < ph) {
            int occ =
                (signed char)board[c_pto(fx) * 0x33 + c_pto(fy) + 0x472c];
            if (occ != 0x7f && occ > 0) {
                unsigned char *ou = units + (size_t)occ * 0x1e0;
                if (*(short *)(ou + 0xa6) == 0) {
                    /* ocupante NUESTRO bloqueado delante -> intercambio:
                     * se libera su celda, se reintenta el paso (strict=0)
                     * y el desplazado se suelta DETRAS del lider. */
                    remove_unit_position(env->pool,
                                         c_pto(*(short *)(ou + 0x92)),
                                         c_pto(*(short *)(ou + 0x94)), ou[0]);
                    int mv2 = move_check_next_field_move_pos(board, units, px,
                                                             py, u[0], dir,
                                                             speed);
                    move_map(env, u, dir, mv2, 0, 1);
                    env->put_event(env->ud, c_pto(*(short *)(u + 0x92)),
                                   c_pto(*(short *)(u + 0x94)));
                    int back = move_rotate_direction(u[0x97], 4);
                    unitpool_drop_unit(env->pool,
                                       (unsigned)c_pto(px + MOVE_DIRVEC[back][0] *
                                                       0x12),
                                       (unsigned)c_pto(py + MOVE_DIRVEC[back][1] *
                                                       0x12),
                                       ou[0], 1);
                    return;
                }
            }
        }
        if (event_check_npc_box(board, units, px, py, dir,
                                (const int8_t *)MOVE_DIRVEC))
            return;

        /* rotacion-búsqueda: sondas laterales d+2 / d-2 a k*0x12 px
         * (k = 1..7) con esquina hacia dir; se recuerda el ultimo k con
         * ambos lados transitables (last_both). */
        int dplus = move_rotate_direction(dir, 2);
        int dminus = move_rotate_direction(dir, -2);
        int res_plus = 0, res_minus = 0;
        int alive_plus = 1, alive_minus = 1;
        int k = 1;
        int last_both = -1;
        for (; k != 8; k++) {
            if (alive_plus) {
                int lx = px + k * MOVE_DIRVEC[dplus][0] * 0x12;
                int ly = py + k * MOVE_DIRVEC[dplus][1] * 0x12;
                res_plus = unitpool_check_position_move_o(
                    env->pool, c_pto(lx), c_pto(ly), u[0], 1);
                if (!res_plus) {
                    alive_plus = 0;
                } else {
                    int cx = lx + MOVE_DIRVEC[dir][0] * 0x12;
                    int cy = ly + MOVE_DIRVEC[dir][1] * 0x12;
                    res_plus = unitpool_check_position_move_o(
                        env->pool, c_pto(cx), c_pto(cy), u[0], 1);
                }
            }
            if (alive_minus) {
                int mx = px + k * MOVE_DIRVEC[dminus][0] * 0x12;
                int my = py + k * MOVE_DIRVEC[dminus][1] * 0x12;
                res_minus = unitpool_check_position_move_o(
                    env->pool, c_pto(mx), c_pto(my), u[0], 1);
                if (!res_minus) {
                    alive_minus = 0;
                } else {
                    int cx = mx + MOVE_DIRVEC[dir][0] * 0x12;
                    int cy = my + MOVE_DIRVEC[dir][1] * 0x12;
                    res_minus = unitpool_check_position_move_o(
                        env->pool, c_pto(cx), c_pto(cy), u[0], 1);
                }
            }
            if (res_minus == 0) {
                if (res_plus != 0)
                    break;                       /* usar plus */
                if (alive_minus || alive_plus) {
                    res_plus = 0;
                    res_minus = 0;
                } else {
                    if (last_both == -1)
                        return;                  /* sin salida: STOP */
                    res_plus = 1;
                    res_minus = 0;
                    break;                       /* usar plus (k recordado) */
                }
            } else {
                if (res_plus == 0)
                    break;                       /* usar minus */
                last_both = k;
            }
        }

        /* pick del dir de slide: si la esquina lateral(1)+dir es transitable
         * (strict=0) se usa la diagonal d±1, si no el lateral d±2. */
        int side = res_plus ? dplus : dminus;
        int slide = res_plus ? move_rotate_direction(dir, 1)
                             : move_rotate_direction(dir, -1);
        int cx = px + MOVE_DIRVEC[side][0] * 0x12 + MOVE_DIRVEC[dir][0] * 0x12;
        int cy = py + MOVE_DIRVEC[side][1] * 0x12 + MOVE_DIRVEC[dir][1] * 0x12;
        if (cx >= 0 && cy >= 0 && cx < w && cy < h &&
            unitpool_check_position_move_o(env->pool, c_pto(cx), c_pto(cy),
                                           u[0], 0))
            side = slide;
        if (!move_map(env, u, side, u[0x83], 0, 0))
            return;
        env->put_event(env->ud, c_pto(*(short *)(u + 0x92)),
                       c_pto(*(short *)(u + 0x94)));
        return;
    }

    /* rama directa */
    int tx = c_pto(px + speed * MOVE_DIRVEC[dir][0]);
    int ty = c_pto(py + speed * MOVE_DIRVEC[dir][1]);
    int occ = (signed char)board[tx * 0x33 + ty + 0x472c];
    if (occ != 0x7f && occ > 0) {
        unsigned char *ou = units + (size_t)occ * 0x1e0;
        if (*(short *)(ou + 0xa6) != 0)
            return;   /* tipo 1 (enemigo) / 2 (NPC): STOP sin putEvent */
        /* intercambio con unidad nuestra en la celda frontal */
        remove_unit_position(env->pool, c_pto(*(short *)(ou + 0x92)),
                             c_pto(*(short *)(ou + 0x94)), ou[0]);
        int mv2 = move_check_next_field_move_pos(board, units, px, py, u[0],
                                                 dir, speed);
        move_map(env, u, dir, mv2, 0, 1);
        env->put_event(env->ud, c_pto(*(short *)(u + 0x92)),
                       c_pto(*(short *)(u + 0x94)));
        int back = move_rotate_direction(u[0x97], 4);
        unitpool_drop_unit(env->pool,
                           (unsigned)c_pto(px + MOVE_DIRVEC[back][0] * 0x12),
                           (unsigned)c_pto(py + MOVE_DIRVEC[back][1] * 0x12),
                           ou[0], 1);
        return;
    }
    move_map(env, u, dir, mv, 0, 1);
    env->put_event(env->ud, c_pto(*(short *)(u + 0x92)),
                   c_pto(*(short *)(u + 0x94)));
}
