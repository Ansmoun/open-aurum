#include "uitext.h"

#include <stdio.h>
#include <string.h>

void uitext_clear(UiTextList *l) { l->n = 0; }

void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 uint32_t color)
{
    if (l->n >= UITEXT_MAX)
        return;
    UiTextReq *r = &l->req[l->n++];
    snprintf(r->text, sizeof r->text, "%s", text);
    r->x = x;
    r->y = y;
    r->align = align;
    r->color = color;
}
