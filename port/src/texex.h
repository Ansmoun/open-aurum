/* texex.h — GL_DrawTextureEX @0x6d288 (0x6d288..0x6d930, 1760 B dynsym
 * verificado), port software 1:1 (carril M5 BRAVO, B-M5.10).
 *
 * Es el submit GPU del que depende la cadena de efectos:
 * GRP_DrawImageEX 0x69736 -> GL_DrawImageEX 0x6de50 ->
 * GL_DrawSubImageEX 0x6dd00 -> bl 0x6d288 @0x6ddd4 (único caller).
 * Trazado insn-a-insn: docs/fase0_efectos_particulas.md §33 y §36.8
 * (tablas re-verificadas en esta unidad: switch1 u16 x8 @0x6d36c,
 * flip u8 x8 @0x6d778, lits 90/180/270/-1.0 @0x6d93c..48, slots
 * m_f* GOT 0x79e68/6c/70/74 -> 0x1ec1b8/b4/b0/bc, lit GL_SRC_ALPHA
 * 0x302 @0x6d934).
 *
 * Firma ELF (§33.1): GL_DrawTextureEX(x,y,w,h,img,a,b,escala,argA) —
 * 9 args; el flip NO es argumento: va por el estado global
 * GL_GetFlipType 0x6ced8 (0x79e7e), y el color por m_fRed/Green/
 * Blue/Alpha (0x1ec1b8/b4/b0/bc, espejo del glColor4f del wrapper).
 * El port lo modela con TexExState (setters 1:1) + img/iw/ih como
 * parámetros software (el Canvas del port no lleva dims pow2 ni
 * handle: desviación ya documentada en grp_draw_subimage_ex).
 *
 * Semántica 1:1 portada aquí (B-M5.10):
 *   - Quad centrado en origen: (±dx,±dy) con dx=w·escala·0.5,
 *     dy=h·escala·0.5; UVs (u0,v0),(u1,v0),(u0,v1),(u1,v1) contra
 *     TL/TR/BL/BR (§36.8.6); u0=a/iw, u1=(a+w)/iw, v0=b/ih,
 *     v1=(b+h)/ih (software sin pow2).
 *   - Switch 2 por flip (tabla @0x6d778): 0=identidad tras
 *     translate(x+dx,y+dy); 1=rot180 Y; 2=rot180 X; 3=rot90 sobre
 *     -Z translate(x+dy,y+dy-dx); 4=rot180 Z; 5=rot270 sobre -Z;
 *     6=5+rot180 Y; 7=5+rot180 X (§36.8.5).
 *   - Switch 1 por argA (tabla @0x6d36c): 0 -> 0x6d758 blanco x
 *     m_fAlpha (SIN glBlendFunc: hereda); 1/4/5 -> 0x6d69e color
 *     GL vigente m_f*; 6/7 -> 0x6d750 glBlendFunc(GL_SRC_ALPHA
 *     0x302 @0x6d934, GL_ONE) aditivo transitorio + cae al caso 0;
 *     2 -> 0x6d37c y 3 -> 0x6d45a: pipelines COMBINE (B-M5.11: env
 *     A {1,1,1,0.5} pool 0x77a7c, B {1.2,1.0,0.8,1.0} pool 0x77a8c,
 *     C {0,0,0,1} inline, primario fijo lits @0x6d710/14/18, unit3
 *     no-op por peso 1-env(C).a=0); >7 -> 0x6d76a sin config. La
 *     cola 0x6d8ca.. no restaura blend (el reset lo hace el caller
 *     GL_DrawSubImageEX @0x6de20).
 */
#ifndef TEXEX_H
#define TEXEX_H

#include <stdint.h>
#include "raster.h"

typedef struct TexExState {
    float r, g, b, a;   /* m_fRed/Green/Blue/Alpha (0x1ec1b8/b4/b0/bc) */
    int flip;           /* GL_SetFlipType -> 0x79e7e (0..7) */
    int pending;        /* reservado; los modos 2/3 ya estan portados */
} TexExState;

void texex_init(TexExState *st);
void texex_set_color4f(TexExState *st, float r, float g, float b, float a);
void texex_set_flip(TexExState *st, int f);

/* GL_DrawTextureEX(x, y, w, h, img, a, b, escala, argA). */
void texex_draw_texture_ex(Canvas *vp, TexExState *st,
                           const uint8_t *img, int iw, int ih,
                           int x, int y, int w, int h,
                           int sa, int sb, float escala, int argA);

#endif
