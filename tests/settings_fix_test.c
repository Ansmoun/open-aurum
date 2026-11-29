#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include "settings.h"

int main(void)
{
    /* caso 1: fichero del usuario (layout viejo, keys scrambleadas):
     * version leida = 1 (vibration) != 2 -> TODO a defaults */
    {
        FILE *f = fopen("/tmp/opt_v1.bin", "wb");
        int fields[20] = {1, 1, 1, 1, 0, 0, 2, 0, 10, 10, 0, 1,
                          /* keys scrambleadas: up=0, confirm=0, cancel=32 */
                          0, 264, 263, 262, 0, 32, 77, 69};
        fwrite("AUOPT", 1, 5, f);
        fwrite(fields, 4, 20, f);
        fclose(f);
        setenv("RAYAPP_OPTIONS", "/tmp/opt_v1.bin", 1);
        settings_load();
        const Settings *s = settings_get();
        assert(s->keys[SA_UP] == 265);
        assert(s->keys[SA_DOWN] == 264);
        assert(s->keys[SA_CONFIRM] == 257);   /* ENTER vivo */
        assert(s->keys[SA_CANCEL] == 256);    /* ESC, no SPACE */
        assert(s->lang == 1);
        printf("caso 1 OK: fichero v1 -> defaults (ENTER confirma, ESC back)\n");
    }
    /* caso 2: fichero v2 valido -> se respeta */
    {
        FILE *f = fopen("/tmp/opt_v2.bin", "wb");
        int fields[21] = {2, 1, 0, 1, 1, 0, 0, 3, 0, 7, 5, 0, 2,
                          265, 264, 263, 262, 257, 256, 32, 77};
        fwrite("AUOPT", 1, 5, f);
        fwrite(fields, 4, 21, f);
        fclose(f);
        setenv("RAYAPP_OPTIONS", "/tmp/opt_v2.bin", 1);
        settings_load();
        const Settings *s = settings_get();
        assert(s->version == 2 && s->win_scale == 3 && s->bgm_vol == 7);
        assert(s->keys[SA_UP] == 265 && s->keys[SA_CONFIRM] == 257);
        printf("caso 2 OK: fichero v2 valido se respeta\n");
    }
    /* caso 3: v2 con tecla corrupta (999) -> default de esa accion */
    {
        FILE *f = fopen("/tmp/opt_v3.bin", "wb");
        int fields[21]; int i;
        for (i = 0; i < 21; i++) fields[i] = 0;
        fields[0] = 2; fields[13] = 999; fields[14] = 264;
        fwrite("AUOPT", 1, 5, f);
        fwrite(fields, 4, 21, f);
        fclose(f);
        setenv("RAYAPP_OPTIONS", "/tmp/opt_v3.bin", 1);
        settings_load();
        const Settings *s = settings_get();
        assert(s->keys[SA_UP] == 265);   /* reseteado a default */
        assert(s->keys[SA_DOWN] == 264); /* valido se mantiene */
        printf("caso 3 OK: tecla fuera de rango -> default\n");
    }
    /* caso 4: round-trip save/load */
    {
        setenv("RAYAPP_OPTIONS", "/tmp/opt_rt.bin", 1);
        settings_mut()->keys[SA_CONFIRM] = 335; /* KP_ENTER remapeado */
        settings_save();
        settings_load();
        assert(settings_get()->keys[SA_CONFIRM] == 335);
        printf("caso 4 OK: round-trip respeta el remapeo\n");
    }
    printf("settings_fix_test: TODO OK\n");
    return 0;
}
