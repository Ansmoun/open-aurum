#define _GNU_SOURCE
#include <stdarg.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdio.h>

/* Xvfb lanza xkbcomp con execl("/bin/sh","sh","-c","/usr/bin/xkbcomp ...").
 * Redirigimos la ruta a la copia local (sandbox sin root). */
typedef int (*execl_fn)(const char *, const char *, ...);

int execl(const char *path, const char *arg0, ...)
{
    execl_fn real = (execl_fn)dlsym(RTLD_NEXT, "execl");
    if (strcmp(path, "/bin/sh") == 0 && arg0 && strcmp(arg0, "sh") == 0) {
        va_list ap;
        va_start(ap, arg0);
        const char *a1 = va_arg(ap, const char *);
        const char *a2 = a1 ? va_arg(ap, const char *) : NULL;
        va_end(ap);
        if (a1 && a2 && strcmp(a1, "-c") == 0) {
            const char *needle = "/usr/bin/xkbcomp";
            const char *p = strstr(a2, needle);
            if (p) {
                const char *repl = "/workspace/x11root/usr/bin/xkbcomp";
                char buf[8192];
                size_t pre = (size_t)(p - a2);
                if (pre < sizeof buf) {
                    memcpy(buf, a2, pre);
                    snprintf(buf + pre, sizeof buf - pre, "%s%s", repl,
                             p + strlen(needle));
                    return real(path, arg0, "-c", buf, (char *)NULL);
                }
            }
        }
    }
    /* forward variadico: reconstruir hasta NULL */
    va_list ap;
    va_start(ap, arg0);
    char *argv[128];
    int n = 0;
    argv[n++] = (char *)arg0;
    const char *a;
    while (n < 127 && (a = va_arg(ap, const char *)) != NULL)
        argv[n++] = (char *)a;
    va_end(ap);
    argv[n] = NULL;
    execv(path, argv);
    return -1;
}
