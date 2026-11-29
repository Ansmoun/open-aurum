#include "openimgs.h"

#include <stdio.h>
#include <string.h>

#include "atlas.h"

static uint8_t *s_imgs[7];
static int s_w[7], s_h[7];

void openimgs_load(const char *assets_root)
{
    int i;
    for (i = 0; i < 7; i++) {
        char p[512];
        if (s_imgs[i])
            continue;
        snprintf(p, sizeof p, "%s/img/open/open_%d.png", assets_root, i);
        s_imgs[i] = image_load_png(p, &s_w[i], &s_h[i]);
    }
}

const uint8_t *openimgs_get(int i, int *w, int *h)
{
    if (i < 0 || i > 6 || !s_imgs[i])
        return NULL;
    if (w) *w = s_w[i];
    if (h) *h = s_h[i];
    return s_imgs[i];
}
