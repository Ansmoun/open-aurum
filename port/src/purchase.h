/* purchase.h — requestPurchase (unidad u82, carril B2 BRAVO).
 *
 * Port 1:1 de la funcion OMITIDA de la matriz B2 (docs/
 * fase0_eventos_cutscene.md §2 "Compra (JNI)"):
 *
 *   requestPurchase @0x2c8c4 (Ghidra; ELF 0x1c8c4, 0x98 B, 76 insns)
 *
 * Verificacion 1:1 (metodologia del admin 2026-12-12): ASM Thumb
 * desensamblado (capstone) completo 0x1c8c4..0x1c946, 0 bl directos:
 * TODAS las llamadas son indirectas `blx rX` por vtable C++ (JNI).
 *
 * Firma ASM: (producto, payload) -> int. producto es un char* (se pasa a
 * NewStringUTF); payload es int (se pasa como vararg en pila, [sp]).
 *
 * Globals (GOT/anclas, leidas con elfread; .bss empieza en 0x1062d8):
 *   g_vm    = *(0x1062d8)  JavaVM* global del motor (.bss)
 *   g_clazz = *(0x1062dc)  clase del binder de compra (.bss, adyacente)
 *   env_slot  = *(GOT 0x791ec)  -> &variable que almacena JNIEnv* (la
 *             escribe AttachCurrentThread y se RELEE antes de cada call)
 *   mid_slot  = *(GOT 0x791f0)  -> &variable que almacena jmethodID
 *
 * Literales rodata (pool 0x1c948..0x1c958 + add rX,pc):
 *   "requestPurchaseItem"      @0x74b40 (nombre del metodo estatico)
 *   "(Ljava/lang/String;I)V"   @0x74b54 (firma: String + int, void)
 *
 * Vtables JNI usadas (offset = 4*indice en JNINativeInterface):
 *   JavaVM+0x10  AttachCurrentThread(vm, &env, NULL)   (retorno ignorado)
 *   env+0x1c4    GetStaticMethodID(env, clazz, name, sig)   (idx 113)
 *   env+0x29c    NewStringUTF(env, producto)                (idx 167)
 *   env+0x1c8    CallStaticObjectMethod(env, clazz, mid, jstr, payload)
 *                (idx 114; payload via pila, 5o arg)
 *   env+0x5c     DeleteLocalRef(env, jstr)                  (idx 23)
 *
 * Secuencia ASM 0x1c8c6..0x1c944:
 *   vm = *(0x1062d8); if (!vm) return 0 (r6=0);
 *   AttachCurrentThread(vm, env_slot, 0); retorno ignorado;
 *   clazz = *(0x1062dc); if (!clazz) return 0;
 *   mid = GetStaticMethodID(*env_slot, clazz, 0x74b40, 0x74b54);
 *   r6 = 1 (0x1c906, ANTES del store); *mid_slot = mid;
 *   if (!mid) return 1  — QUIRK: la funcion reporta exito (1) aunque el
 *   methodID sea NULL, mientras que vm/clazz nulos dan 0;
 *   jstr = NewStringUTF(*env_slot, producto);
 *   CallStaticObjectMethod(*env_slot, clazz, mid, jstr, payload) —
 *   payload se apila ([sp], 0x1c92c);
 *   DeleteLocalRef(*env_slot, jstr);
 *   return 1.
 *   OJO: *env_slot se relee antes de CADA llamada (0x1c8ee, 0x1c912,
 *   0x1c922, 0x1c938) — el port replica la releccion.
 *
 * Hooks inyectables (mock JNIEnv en el golden; mismo patron que uibox):
 *   attach / get_static_method_id / new_string_utf /
 *   call_static_object_method / delete_local_ref
 *
 * Decision CASH (matriz): el billing real queda en RED/CASH-OMITIDA;
 * aqui se porta el flujo JNI 1:1 con hooks para A/B y para que el
 * COORD cablee el cerrado de la matriz (17/17).
 */
#ifndef PURCHASE_H
#define PURCHASE_H

typedef struct Purchase Purchase;

struct Purchase {
    void *g_vm;        /* *(0x1062d8): JavaVM* (NULL => return 0) */
    void *g_clazz;     /* *(0x1062dc): clase (NULL => return 0) */
    void **g_env_slot; /* *(GOT 0x791ec): &JNIEnv* var (Attach escribe) */
    void **g_mid_slot; /* *(GOT 0x791f0): &jmethodID var (se escribe) */

    int (*attach)(void *vm, void **env, void *args); /* vtable+0x10 */
    void *(*get_static_method_id)(void *env, void *clazz,
                                  const char *name, const char *sig);
    void *(*new_string_utf)(void *env, const char *s);
    void *(*call_static_object_method)(void *env, void *clazz, void *mid,
                                       void *obj, int payload);
    void (*delete_local_ref)(void *env, void *obj);

    int attach_count;
    int getmid_count;
    int newstr_count;
    int call_count;
    int delref_count;
};

/* requestPurchase @0x1c8c4: 0 si g_vm o g_clazz son NULL; 1 en otro
 * caso (incluso con methodID NULL, quirk 0x1c90e). */
int purchase_request(Purchase *m, const char *producto, int payload);

#endif
