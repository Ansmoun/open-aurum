/* Golden de purchase.c (requestPurchase @0x1c8c4, ELF). Driver
 * stdin-driven: el test python compara el log de hooks contra un espejo
 * independiente (semantica del asm JNI).
 *
 * Comandos:
 *   vm <v>            g_vm (0 = NULL)
 *   clazz <v>         g_clazz (0 = NULL)
 *   envval <v>        valor que el mock AttachCurrentThread escribe en
 *                     *env_slot (JNIEnv* simulado)
 *   midret <v>        valor que devuelve el mock GetStaticMethodID
 *   mutmid <v>        el mock GetStaticMethodID reescribe la var env a
 *                     <v> tras devolver (prueba la releccion de *env_slot)
 *   req <producto> <payload>   purchase_request; imprime "R <ret>"
 *   dump              mid almacenado + contadores + log completo
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "purchase.h"

static Purchase env;
static Purchase *m = &env;

static long attach_env_val;  /* lo que el mock attach escribe en *slot */
static long env_var;         /* var JNIEnv* simulada (la que se relee) */
static long mid_ret_val;     /* retorno del mock get_static_method_id */
static long mid_slot_val;    /* var jmethodID simulada (la que se escribe) */
static long mut_env_val;     /* si mutmid dado: reescritura de la var env */
static int mut_env_on;
static long jstr_counter;    /* NewStringUTF devuelve handles unicos */

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static int h_attach(void *vm, void **slot, void *args)
{
    (void)vm;
    (void)args;
    *slot = (void *)attach_env_val;
    env_var = attach_env_val;
    printf("A\n");
    return 0;
}

static void *h_getmid(void *env, void *clazz, const char *name,
                      const char *sig)
{
    printf("M env=%d clazz=%d name=%s sig=%s ret=%d\n", (int)(long)env,
           (int)(long)clazz, name, sig, (int)mid_ret_val);
    if (mut_env_on) {
        *m->g_env_slot = (void *)mut_env_val;
        env_var = mut_env_val;
        printf("E %d\n", (int)mut_env_val);
    }
    return (void *)mid_ret_val;
}

static void *h_newstr(void *env, const char *s)
{
    ++jstr_counter;
    printf("N env=%d s=%s jstr=%d\n", (int)(long)env, s,
           (int)jstr_counter);
    return (void *)jstr_counter;
}

static void *h_callstatic(void *env, void *clazz, void *mid, void *obj,
                          int payload)
{
    printf("O env=%d clazz=%d mid=%d obj=%d payload=%d\n",
           (int)(long)env, (int)(long)clazz, (int)(long)mid,
           (int)(long)obj, payload);
    return (void *)0x77;
}

static void h_delref(void *env, void *obj)
{
    printf("D env=%d obj=%d\n", (int)(long)env, (int)(long)obj);
}

static void dump(void)
{
    printf("mid %d\n", (int)mid_slot_val);
    printf("counts %d %d %d %d %d\n", m->attach_count, m->getmid_count,
           m->newstr_count, m->call_count, m->delref_count);
}

int main(void)
{
    char line[512];

    memset(m, 0, sizeof *m);
    m->attach = h_attach;
    m->get_static_method_id = h_getmid;
    m->new_string_utf = h_newstr;
    m->call_static_object_method = h_callstatic;
    m->delete_local_ref = h_delref;
    m->g_env_slot = (void **)&env_var;        /* var env simulada */
    m->g_mid_slot = (void **)&mid_slot_val;   /* var jmethodID simulada */

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "vm")) {
            char *vs = tok();

            m->g_vm = (void *)strtol(vs, 0, 0);
        } else if (!strcmp(t, "clazz")) {
            char *vs = tok();

            m->g_clazz = (void *)strtol(vs, 0, 0);
        } else if (!strcmp(t, "envval")) {
            char *vs = tok();

            attach_env_val = strtol(vs, 0, 0);
        } else if (!strcmp(t, "midret")) {
            char *vs = tok();

            mid_ret_val = strtol(vs, 0, 0);
        } else if (!strcmp(t, "mutmid")) {
            char *vs = tok();

            mut_env_val = strtol(vs, 0, 0);
            mut_env_on = 1;
        } else if (!strcmp(t, "req")) {
            char *ps = tok();
            int py = atoi(tok());
            int ret;

            ret = purchase_request(m, ps, py);
            printf("R %d\n", ret);
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
