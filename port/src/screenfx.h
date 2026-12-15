/* screenfx.h — fundidos de pantalla + shake (unidad u83, carril B2
 * BRAVO, matriz EFECTOS/PARTICULAS docs/fase0_efectos_particulas.md).
 *
 * Port 1:1 de 6 funciones FALTANTE (ASM Thumb verificado insn a insn
 * con capstone esta sesion; Ghidra = ELF + 0x10000):
 *
 *   setScreenEffect      @0x67904 (0x20 B, 10 insns)
 *   getScreenEffect      @0x67924 (0x0c B, 6 insns)
 *   updateScreenEffect   @0x67930 (0x7c B, 62 insns)
 *   drawBackScreenEffect @0x679ac (0x58 B, 39 insns)
 *   drawFrontScreenEffect @0x67a04 (0x58 B, 39 insns, gemela)
 *   updateShake          @0x48fa8 (0x50 B, 40 insns)
 *
 * Estado S (struct de 6 ints, ancla GOT 0x79db0 -> .bss; mismo struct
 * en set/get/update/draws):
 *   S[0] tipo (-1 = inactivo; 1 = fundido de entrada, 2 = de salida)
 *   S[1] modo (BYTE: 0 = capa BACK, != 0 = capa FRONT)
 *   S[2] color del fundido (GRP_SetColor)
 *   S[3] nivel (0..0xff; pasos de 0x32)
 *   S[4] contador de frames (set lo inicializa a -1; init .bss = 0)
 *   S[5] duracion en frames
 *
 * setScreenEffect(tipo, modo, color, nivel, duracion) ASM 0x67904:
 *   S[3]=duracion? NO — orden exacta: S[3]=r3, S[4]=-1, S[5]=[sp]
 *   (5o arg), S[0]=r0, S[1](byte)=r1, S[2]=r2. Args: (r0=tipo,
 *   r1=modo, r2=color, r3=nivel, [sp]=duracion).
 *
 * updateScreenEffect ASM 0x67930: resetea 2 globals a 0 (anclas GOT
 * 0x79468/0x7946c, modeladas como reset_a/reset_b); si S[0] < 0 no
 * toca nada; S[4]++; tipo 1: S[3] > 0xcd -> 0xff; si no, S[3]+0x32
 * (si S[3]+0x32 < 0 -> 0); tipo 2: S[3] > 0x131 -> 0xff; si no,
 * S[3] <= 0x31 -> 0, si no S[3]-0x32 (limite 0x131 = literal pool
 * @0x679a8, NO ancla); otros tipos: solo contador; al final, si
 * S[4] >= S[5] -> S[0] = -1.
 *
 * drawBackScreenEffect ASM 0x679ac (back: capa cuando modo == 0) /
 * drawFrontScreenEffect ASM 0x67a04 (front: cuando modo != 0):
 *   c16 = GRP_Get16bitColor @0x69218; gates S[0] < 0 y modo;
 *   GRP_SetColor(S[2]) @0x69228; GRP_SetAlpha(S[3]) @0x69230;
 *   GRP_FillBox @0x69370 con (0, 0, W, H, 0, 0) — W/H via doble
 *   deref **(GOT 0x791f8) / **(GOT 0x79200) (vars de pantalla,
 *   screenW/screenH 0x1ec190/0x1ec18c segun globals.md; en back
 *   x/y/align/mode salen del registro de modo, que es 0 en esa
 *   rama); GRP_Set16bitColor(c16) @0x69208 (restauracion).
 *   QUIRK de retorno: `pop {r0, r1, ...}` devuelve los r0/r1 de
 *   entrada (basura; los callers lo ignoran) — el port devuelve void.
 *
 * updateShake ASM 0x48fa8 (estado: u16 contador T via GOT 0x799c0,
 * byte flag F via GOT 0x7939c, byte trigger G via GOT 0x799bc):
 *   si (s16)contador > 0: contador-- y flag = 0; si flag == 0 return;
 *   trigger = (u8)(trigger - 1); si (s8)trigger >= 0 return (bpl tras
 *   lsls 24); en wrap (0x00 -> 0xff): flag = 0 y contador = 0x1e (30).
 *
 * Hooks inyectables GRP para el golden (mismo patron que uibox).
 */
#ifndef SCREENFX_H
#define SCREENFX_H

typedef struct ScreenFx ScreenFx;

struct ScreenFx {
    int st[6];              /* S: tipo, modo, color, nivel, contador, duracion */
    int reset_a;            /* global reseteada a 0 (GOT 0x79468) */
    int reset_b;            /* global reseteada a 0 (GOT 0x7946c) */
    unsigned short shake_cnt; /* T[0] u16 (GOT 0x799c0) */
    unsigned char shake_flag; /* F byte (GOT 0x7939c) */
    unsigned char shake_trig; /* G byte (GOT 0x799bc) */
    const int *g_screen_w;  /* **(GOT 0x791f8) */
    const int *g_screen_h;  /* **(GOT 0x79200) */

    int (*grp_get16bitcolor)(void);                    /* @0x69218 */
    void (*grp_set16bitcolor)(int c);                  /* @0x69208 */
    void (*grp_set_color)(unsigned c);                 /* @0x69228 */
    void (*grp_set_alpha)(int a);                      /* @0x69230 */
    void (*grp_fill_box)(int x, int y, int w, int h,
                         int align, int mode);         /* @0x69370 */

    int get16_count;
    int set16_count;
    int color_count;
    int alpha_count;
    int fill_count;
};

/* setScreenEffect @0x67904 */
void screenfx_set(ScreenFx *m, int tipo, int modo, int color, int nivel,
                  int duracion);
/* getScreenEffect @0x67924: devuelve el estado S */
int *screenfx_state(ScreenFx *m);
/* updateScreenEffect @0x67930 */
void screenfx_update(ScreenFx *m);
/* drawBackScreenEffect @0x679ac / drawFrontScreenEffect @0x67a04 */
void screenfx_draw_back(ScreenFx *m);
void screenfx_draw_front(ScreenFx *m);
/* updateShake @0x48fa8 */
void screenfx_update_shake(ScreenFx *m);

#endif
