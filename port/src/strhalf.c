/* strhalf.c — getStrHalfHeight @0x62622 (ver strhalf.h para el asm). */
#include "strhalf.h"

int str_half_height(const StrHalfEnv *env, const char *text, int max_w)
{
    int font_type = env->gl_get_font_type();     /* bl 0x6c288 @0x62628 */
    return env->gl_get_multiline_string_height(  /* bl 0x6c3de @0x62632 */
               text, max_w, font_type)
           >> 1;                                 /* asrs r0,#1 @0x62636 */
}
