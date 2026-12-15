/* purchase.c — requestPurchase (ver purchase.h para el asm). */
#include "purchase.h"

int purchase_request(Purchase *m, const char *producto, int payload)
{
    void **env_slot; /* r5 = *(GOT 0x791ec) @0x1c8de */
    void **mid_slot; /* r4 = *(GOT 0x791f0) @0x1c90a */
    void *vm;        /* r6 */
    void *clazz;     /* r6 tras el segundo gate */
    void *mid;       /* r0 tras GetStaticMethodID */
    void *jstr;      /* [sp,#8] tras NewStringUTF */
    int ret;         /* r6 = 1 @0x1c906 */

    vm = m->g_vm;                        /* 0x1c8ce ldr r6,[r7] */
    if (!vm)
        return 0;                        /* 0x1c8d2 cmp/beq, r6=0 */

    env_slot = m->g_env_slot;            /* 0x1c8de ldr r5,[GOT 0x791ec] */
    m->attach(vm, env_slot, 0);          /* 0x1c8e6 blx vtable+0x10; r2=0 */
    ++m->attach_count;

    clazz = m->g_clazz;                  /* 0x1c8e8 ldr r6,[r7,#4] */
    if (!clazz)
        return 0;                        /* 0x1c8ea cmp/beq, r6=0 */

    mid = m->get_static_method_id(*env_slot, clazz,
                                  "requestPurchaseItem",   /* @0x74b40 */
                                  "(Ljava/lang/String;I)V"); /* @0x74b54 */
    ++m->getmid_count;                   /* 0x1c902 blx vtable+0x1c4 */

    mid_slot = m->g_mid_slot;            /* 0x1c90a ldr r4,[GOT 0x791f0] */
    ret = 1;                             /* 0x1c906 movs r6,#1 */
    *mid_slot = mid;                     /* 0x1c90c str r0,[r4] */
    if (!mid)
        return ret;                      /* 0x1c90e cmp/beq — quirk: 1 */

    jstr = m->new_string_utf(*env_slot, producto); /* 0x1c91e +0x29c */
    ++m->newstr_count;
    m->call_static_object_method(*env_slot, clazz, mid, jstr,
                                 payload); /* 0x1c936 +0x1c8; payload [sp] */
    ++m->call_count;
    m->delete_local_ref(*env_slot, jstr); /* 0x1c940 +0x5c */
    ++m->delref_count;

    return ret;                          /* 0x1c944 adds r0,r6 */
}
