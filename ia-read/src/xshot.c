/* xshot.c: captura a nivel X11 del contenido real de la pantalla (Xvfb).
 * Por que existe: TakeScreenshot() de raylib con el backend RLSW (software
 * GL) devuelve un framebuffer mezclado/obsoleto (verificado 2024: el shot
 * no coincide con el canvas ni con lo que ve el usuario). La unica
 * evidencia fiable del camino windowed es capturar la ventana a nivel X.
 *
 * Uso:  xshot <salida.ppm> [nombre-ventana]
 *   - sin nombre: captura el root completo (DISPLAY del entorno).
 *   - con nombre: busca la ventana cuyo titulo lo contenga y captura su
 *     geometria.
 * Compilar (ver ia-read/ENV.md 5):
 *   cc -O2 -o xshot xshot.c -I<x11root>/usr/include \
 *      -L<x11root>/usr/lib/x86_64-linux-gnu -lX11
 * Luego: LD_LIBRARY_PATH=<x11root>/usr/lib/x86_64-linux-gnu ./xshot out.ppm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>

static int list_windows(Display *d, Window w, const char *needle,
                        Window *found, int depth)
{
    Window root, parent, *kids = NULL;
    unsigned int n = 0;
    if (XQueryTree(d, w, &root, &parent, &kids, &n)) {
        for (unsigned int i = 0; i < n; i++) {
            char *name = NULL;
            XFetchName(d, kids[i], &name);
            if (name && needle && strstr(name, needle)) {
                *found = kids[i];
                XFree(name);
                XFree(kids);
                return 1;
            }
            if (name)
                XFree(name);
            if (depth < 8 &&
                list_windows(d, kids[i], needle, found, depth + 1)) {
                XFree(kids);
                return 1;
            }
        }
        if (kids)
            XFree(kids);
    }
    return 0;
}

int main(int argc, char **argv)
{
    const char *out = argc > 1 ? argv[1] : "/tmp/xshot.ppm";
    const char *needle = argc > 2 ? argv[2] : NULL;
    Display *d = XOpenDisplay(NULL);
    if (!d) {
        fprintf(stderr, "xshot: no DISPLAY\n");
        return 1;
    }
    Window target = DefaultRootWindow(d);
    if (needle) {
        if (!list_windows(d, target, needle, &target, 0)) {
            fprintf(stderr, "xshot: ventana '%s' no encontrada\n", needle);
            return 1;
        }
    }
    XWindowAttributes a;
    XGetWindowAttributes(d, target, &a);
    Window child;
    int wx, wy;
    XTranslateCoordinates(d, target, DefaultRootWindow(d), 0, 0, &wx, &wy,
                          &child);
    XImage *img = XGetImage(d, DefaultRootWindow(d), wx, wy, a.width,
                            a.height, AllPlanes, ZPixmap);
    if (!img) {
        fprintf(stderr, "xshot: XGetImage fallo\n");
        return 1;
    }
    FILE *f = fopen(out, "wb");
    if (!f) {
        perror(out);
        return 1;
    }
    fprintf(f, "P6\n%d %d\n255\n", a.width, a.height);
    for (int y = 0; y < a.height; y++)
        for (int x = 0; x < a.width; x++) {
            unsigned long p = XGetPixel(img, x, y);
            unsigned char rgb[3] = { (unsigned char)((p >> 16) & 0xff),
                                     (unsigned char)((p >> 8) & 0xff),
                                     (unsigned char)(p & 0xff) };
            fwrite(rgb, 1, 3, f);
        }
    fclose(f);
    XDestroyImage(img);
    XCloseDisplay(d);
    printf("xshot: %s %dx%d\n", out, a.width, a.height);
    return 0;
}
