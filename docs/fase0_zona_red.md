# fase0_zona_red.md — U-F0.116: contrato de la zona red/protocolo (8 regiones)

Lane U-F0.116 — DECISIÓN ADMIN [C11] (2026-12-16, canal-2026-12-16.md):
**DOCUMENTAR SIN PORTEAR**. Las 8 regiones de la zona red/protocolo se
documentan insn-a-insn (ENTENDIDO + omitida-de-red) y NO se portean: el
juego solo se conectaba a Internet para microtransacciones (obsoletas) y
un futuro online sería netcode desde 0. PROHIBIDO portearlas.

Método: disasm capstone Thumb (skipdata) sobre `extracted/lib/armeabi/
libGameNDKLIB.so`, nombres por `.dynsym` (valores impares = bit Thumb),
stubs PLT resueltos por orden de `.rel.plt` (plt @0x1ac84, entrada n =
0x1ac84+20+12*(n-1)), cadenas leídas del .rodata. Todo verificado contra
el ELF; nada inferido.

## §0 Correcciones al censo §36.75 de BRAVO (el binario manda)

1. **Los "3 sub-helpers sin dynsym" SÍ están en dynsym**: 0x1f010 =
   `getSendGiftItem` (12 B), 0x1fa18 = `getCashItemListTempStruct`
   (16 B), 0x1fb64 = `getPackageItemTempStruct` (16 B). Eran getters
   triviales de globals (§7); el censo los dio por huérfanos por su
   tamaño mínimo. Huérfanas reales: **5**, no 8.
2. **Los helpers que el censo citaba por dirección tienen dynsym**:
   0x6bd74 = `UTIL_ByteToInt`, 0x6bd8c = `UTIL_IntToByte`,
   0x6bdaa = `UTIL_ShortToByte`, 0x6019c = `getPhoneModel`,
   0x601a8 = `getPhoneNumber`, 0x601c4 = `getGameServiceType`,
   0x691b4 = `isThisTouchPhone`, 0x28d80 = `getSelectIndex`,
   0x627ae = `searchEmptyIdx`, 0x65178 = `putItemToInven`,
   0x666bc = `checkPackageItem`, 0x666d0 = `getPackageItemIndex`,
   0x666ec = `setPackageItemInfo`, 0x65018 = `getItemTotalCount`,
   0x6e990 = `__gnu_thumb1_case_uqi` (helper de jump-table de libgcc,
   NO código del juego).
3. **Tamaños medidos insn-a-insn** (confinados por dynsym vecino):
   0x1d018 = 240 B (0x1d018..0x1d108, el censo le atribuía 432 B que
   incluían a 0x1d108); 0x1d108 = 192 B; 0x1b07c = 376 B; 0x1f01c =
   388 B; 0x1fb74 = 384 B. ✓ (los 3 últimos coinciden con el censo).
4. Errata lateral detectada al resolver PLT: `contract_events.md:1425`
   cita 0x1acbc como "memcpy PLT"; por .rel.plt 0x1acbc = **strncpy**
   (memcpy = 0x1ad04). Lo correcto era la cita de :685.
5. Call-sites exactos (bl directos, medidos con capstone sobre cada
   función dynsym, no por censo de rangos): 0x1b07c ← 0x1cdb0
   (getLanguageCode), 0x1ce28 (getCountryCode), 0x1ce32
   (getPhoneNumber2), 0x1ce3c (getPhoneModel2), 0x1ce46 (getDeviceID),
   0x1ce50 (getPlatformVersion); 0x1d018 ← 0x21854 y 0x218fe
   (handleReadData ×2); 0x1d108 ← 0x20bbe (makeDataPacket); 0x1f01c ←
   0x20bc6 (makeDataPacket); 0x1fb74 ← 0x21dce y 0x224e0
   (handleReadData ×2). Los 3 getters nombrados tienen además callers
   fuera de la zona red (ver §7).

## §1 0x1b07c (376 B, 0x1b07c..0x1b1f4) — dispatcher JNI de strings de sistema [ORFANA]

Firma: `char* sysStringJNI(int selector)` — selector r0 ∈ 0..5.

1. `push {r0-r2,r4-r7,lr}` @0x1b07c; r4 = *(GOT 0x1062d8) @0x1b07e-84
   (base de caches JNI: [base+0] = JavaVM*, [base+4] = jclass cache
   @0x1062dc); si *(base) == 0 → return NULL @0x1b086-8a.
2. AttachCurrentThread: r5 = *(GOT 0x791ec) = 0x202620 (dirección del
   global JNIEnv* cache) @0x1b08c-94; r3 = vm[0x10] = fn idx 4
   (AttachCurrentThread) @0x1b08e-96; `blx r3`(vm, &env, 0)
   @0x1b098-9a.
3. r7 = *(base+4) = jclass @0x1b09c; si 0 → return NULL @0x1b09e-a2.
4. r6 = *(GOT 0x791f0) = 0x202624 (global cache del jmethodID)
   @0x1b0a4-aa.
5. Switch por tabla de bytes (helper libgcc `__gnu_thumb1_case_uqi`
   0x6e990, `bl` @0x1b0b6, r1 = 0xe2<<1 = 0x1c4): tabla @0x1b0ba =
   `03 0a 11 18 1f 26` → casos 0-5 en 0x1b0c0/0x1b0ce/0x1b0dc/
   0x1b0ea/0x1b0f8/0x1b106. Cada caso carga (nombre, firma):
   | sel | método Java | name @ | sig |
   |---|---|---|---|
   | 0 | getLanguageCode | 0x742c0 | "()[B" @0x742d0 |
   | 1 | getCountryCode | 0x742d5 | idem |
   | 2 | getPhoneNumber | 0x742e4 | idem |
   | 3 | getPhoneModel | 0x742f3 | idem |
   | 4 | getDeviceID | 0x74301 | idem |
   | 5 | getPlatformVersion | 0x7430d | idem |
   (los 6 setters del switch convergen en 0x1b112).
6. Si selector > 5 (`bhi` @0x1b0ae) salta el GetMethodID y usa el mid
   cacheado. GetStaticMethodID: r4 = env->vtable[r1] con r1 = 0x1c4
   (byte offset → índice 113, consistente con requestPurchase u217 y
   callSystemPopup u230: GetStaticMethodID = 113 = 0x1c4/4)
   @0x1b112-16; resultado → *(0x202624) @0x1b118 (cache).
7. mid = *(0x202624) @0x1b11a-1e; si 0 → return NULL. CallStaticObjectMethod
   (vtable 0x1c8 → índice 114) @0x1b120-32: r3 = *(GOT 0x1062d8+... lit
   0x1b1f0 → eff 0x1062d8) → r1 = *(r3+4) = jclass; blx(jclass, mid)
   → r7 = jbyteArray @0x1b134.
8. Si r7 == NULL @0x1b138: ReleaseByteArrayElements(NULL, NULL, 2)
   (vtable 0x300 → idx 192) @0x1b13a-48, r6 = 0, DeleteLocalRef
   (vtable 0x5c → idx 23) @0x1b14a-54 → return NULL.
9. Si r7 != NULL @0x1b158: GetByteArrayElements (vtable 0x2e0 → idx
   184) @0x1b158-64 → ptr [sp+4]; GetArrayLength (vtable 0x2ac → idx
   171) @0x1b168-76 → r4 = len; si len > 0 @0x1b17a-c:
   malloc(len+1) @0x1b17e-80 (PLT 0x1acb0), strncpy(dst, elems, len)
   @0x1b184-8a (PLT 0x1acbc), dst[len] = 0 @0x1b18e-90; r6 = dst.
   ReleaseByteArrayElements(arr, ptr, JNI_ABORT=2) @0x1b192-a2;
   DeleteLocalRef(arr) @0x1b1a4-ac.
10. Return r6 @0x1b1ae-b0 (pila con canary implícito no: sin canary).

Wrappers (10 B c/u, citados en §0.5): `push {r3,lr}; movs r0,#sel;
bl 0x1b07c; pop {r3,pc}` — sel 0..5 en el orden de §1.5. Clasificación:
**ENTENDIDO — omitida-de-red** (métodos Java de dispositivo; el port
no los necesita).

## §2 0x1d018 (240 B, 0x1d018..0x1d108) — deserializador de paquete recibido [ORFANA]

Firma: `void pktReadList(void* this, void* rec, u32* cursorInOut)`.
Buffer de paquete: this+0x410. Cursor: offset en bytes, leído de
*cursorInOut @0x1d01c y escrito de vuelta al final @0x1d0f8-fe.
Helpers: `UTIL_ByteToInt(buf, off)` @0x6bd74 = u32 big-endian en
buf[off..off+3] (b0<<24|b1<<16|b2<<8|b3, verificado insn-a-insn
@0x6bd74-8a); `memcpy` PLT 0x1ad04.

1. r5 = *cursorInOut; r6 = this+0x410; r4 = rec @0x1d01c-28.
2. rec[0x08] = BE32@(buf, off) @0x1d02a-34; rec[0x0c] = BE32@(buf,
   off+4) = N (contador) @0x1d032-40; off += 8 @0x1d03c-3e.
3. Loop i = 0..N-1 (r7, `blt` @0x1d0f4-6; r5 walker = rec+4*i, +=4 por
   iteración @0x1d0f2):
   - rec[0x28+4i] = BE32 @(buf, off) @0x1d048-52 (id);
   - len = BE32 @(buf, off+4) @0x1d054-60 → [sp+4];
   - string A (slot de 0x14 B): memcpy(rec + 0x10 + 0x14*i, buf + off
     + 0x418 - 0x410 + 8, len)... literal medido: src = this + off +
     0x418 (0x410 base + 8 avanzados) — `movs r3,#0x83; lsls #3` =
     0x418 @0x1d06e-70, dst = rec + 5*i + 0x10 (5*i = (i<<2)+i
     @0x1d066-8) @0x1d074-7e; NUL en dst+len @0x1d082-8e (strb r2=0 en
     rec+5i+0x10+len);
   - rec[0x3c+4i] = BE32 @(buf, off2) @0x1d09a-a0;
   - rec[0x50+4i] = BE32 @(buf, off2+4) @0x1d0a2-ac;
   - string B (slot de 0x20 B): memcpy(rec + 0x20*i + 0x68, this + off
     + 0x41c, len2) — literal @0x1d0c6 = 0x41c (0x410 + 0xc), dst =
     rec + 32*i + 0x68 (i<<5 @0x1d0b8) @0x1d0c2-d6; NUL en dst+len2
     @0x1d0da-e6.
4. *cursorInOut = off final @0x1d0f8-fe; `pop {r4-r7,pc}` @0x1d100.

Callers: handleReadData @0x21854 y @0x218fe (dos ramas de dispatch de
paquete). Clasificación: **ENTENDIDO — omitida-de-red**.

## §3 0x1d108 (192 B, 0x1d108..0x1d1c8) — constructor de paquete de handshake [ORFANA]

Firma: `void pktBuildHandshake(void* this)`. Buffer: this+0x10; cursor
de escritura = offset r2 pasado a `UTIL_IntToByte(value, buf, off)`
@0x6bd8c (u32 big-endian: b3|b2<<8|b1<<16|b0>>24, verificado
@0x6bd8c-9c). Llamada única: makeDataPacket @0x20bbe.

1. r0 = this → [sp] @0x1d10a; len1 = strlen(getPhoneNumber())
   @0x1d10c-10 (PLT strlen 0x1acf8).
2. IntToByte(len1, this+0x10, 0x14) @0x1d114-1e — campo longitud del
   teléfono en this+0x24.
3. memcpy(this+0x28, phone, len1) @0x1d122-30 — teléfono en this+0x28.
4. len2 = strlen(getPhoneModel()) @0x1d134-8.
5. IntToByte(len2, this+0x10, len1+0x18) @0x1d13c-44 — longitud del
   modelo a continuación del teléfono.
6. memcpy(this+0x2c+len1, model, len2) @0x1d150-5e.
7. r5 = *(GOT 0x79228) = 0xc09ee = char* "ver 1.0.2" (literal
   @0x1d1c4, leído del .rodata) @0x1d15c-64; len3 = strlen @0x1d166-8.
8. IntToByte(len3, this+0x10, len1+len2+0x1c) @0x1d16c-72; memcpy(this
   + len1+len2+0x30, "ver 1.0.2", len3) @0x1d17a-84.
9. r0 = isThisTouchPhone() @0x691b4 @0x1d18c; IntToByte((r0 != 0) ? 0
   : -1, this+0x10, off+4) — patrón `subs r3,r0,#1; sbcs r0,r3`
   @0x1d194-6 (0 si touch, 0xffffffff si no).
10. r0 = getGameServiceType() @0x601c4 @0x1d19c; IntToByte(r0, this+
    0x10, off+4) @0x1d1a0-a4.
11. IntToByte(0, this+0x10, off+4) @0x1d1a8-b0 — campo reservado = 0.
12. IntToByte(total-8, this+0x10, 8) @0x1d1b4-bc — el tamaño de payload
    (longitud total - 8) se escribe SIEMPRE en this+0x18, al final.

Clasificación: **ENTENDIDO — omitida-de-red** (paquete de login a
servidor de microtransacciones/ranking).

## §4 0x1f01c (388 B, 0x1f01c..0x1f1a0) — constructor de paquete de envío de regalo [ORFANA]

Firma: `int pktBuildSendGift(void* this)` (return 1 ok / 0 sin item).
Llamada única: makeDataPacket @0x20bc6. Misma mecánica de escritura que
§3 (IntToByte/ShortToByte big-endian; ShortToByte @0x6bdaa = u16 BE:
b1|b0<<8, verificado @0x6bdaa-b2).

1. r4 = getSendGiftItem() @0x1f022-6 (global puntero @0x106408, §7);
   len1 = strlen(getPhoneNumber()) @0x1f028-30.
2. IntToByte(len1, this+0x10, 0x14) @0x1f034-3a; memcpy(this+0x28,
   phone, len1) @0x1f03e-4e.
3. r5 = *(GOT 0x79280) = 0x106474 → global char* runtime (contenido no
   estático: .bss; segunda cadena de dispositivo) @0x1f042-52;
   lenS = strlen @0x1f054-6 → [sp+4]; IntToByte(lenS, this+0x10,
   len1+0x18) @0x1f05a-62; memcpy(this+len1+0x2c, str2, lenS)
   @0x1f066-76.
4. Si r4 == 0 → return 0 @0x1f07a-e; si *(s16)r4 < 0 → return 0
   @0x1f080-8a.
5. Serialización del struct sendGiftItem (r4) al buffer (base = this +
   len1 + 0x2c + lenS = r5, avanza en r7):
   - ShortToByte(*(s16)(r4+0x00), base, 0) @0x1f08c-96;
   - *(s16)(r4+0x02) si 0 → 1 (`strh r3=1` @0x1f0a0-a6, QUIRK: el
     contador se auto-inicializa); ShortToByte @0x1f0a8-ae;
   - byte *(r4+0x04) → base+0x14 @0x1f0b2-ba;
   - loop 6× (0x1f0c4-0x1f0da, r7 paso 2 desde 0x1b): ShortToByte de
     *(s16)(r4+3+2i)... medido: src = r4 + (r7 - r5) + 3 con r7 ∈
     {0x1b..0x27} → campos s16 @0x1e..0x28 del struct; dst base+0x1b+2i;
   - byte *(r4+0x0c) → base+0x1b @0x1f0dc-e2 (tras el loop, r7 = 0x1b);
   - ShortToByte(*(s16)(r4+0x0e), base, 0x0c) @0x1f0e4-ee;
   - ShortToByte(*(s16)(r4+0x10), base, 0x0e) @0x1f0f2-fc;
   - byte *(r4+0x12) → base+0x20 @0x1f100-6;
   - ShortToByte(*(s16)(r4+0x14), base, 0x11) @0x1f108-12;
   - ShortToByte(*(s16)(r4+0x16), base, 0x13) @0x1f116-20;
   - loop 6× (0x1f124-0x1f134): byte *(r4+0x18+i) → base+0x25+i;
   - loop 6× (0x1f140-0x1f158): ShortToByte de *(s16)(r4+3+2i) → dst
     base+0x1b+2i (r7 ∈ {0x1b..0x27});
   - lenStr = strlen(r4+0x2a) @0x1f15a-60; IntToByte(lenStr, this+0x10,
     ...) @0x1f164-6c; memcpy(this + base_off + 0x3b, r4+0x2a, lenStr)
     @0x1f170-80 — el string del regalo al final.
6. IntToByte(total-0x14, this+0x10, ...) @0x1f184-90 — tamaño de
   payload (total - 0x14) al final.
7. return 1 @0x1f194-8a.

Clasificación: **ENTENDIDO — omitida-de-red**.

## §5 0x1fb74 (384 B, 0x1fb74..0x1fcf4) — handler de paquete de regalo → inventario [ORFANA]

Firma: `void pktReceiveGift(void)` (sin args: todo por globals).
Callers: handleReadData @0x21dce y @0x224e0. Con canary
(`__stack_chk_fail` PLT 0x1ad40 @0x1fce0; canary via GOT 0x792f4,
R_ARM_RELATIVE → .bss).

1. r6 = getSelectIndex() @0x28d80 @0x1fb82-6; r0 =
   getCashItemListTempStruct() @0x1fa18 @0x1fb88 (global @0x1062f4):
   r5 = lista[r6] (u32: r3 = r6<<2 @0x1fb8c) = id; r7 = (r6+0x1e)<<2
   @0x1fb94-8; count = lista[r6+0x1e] → [sp+8] @0x1fb9a-a0.
2. memset(sp+0x10, 0, 0x6a) @0x1fb9e-a4 (PLT 0x1ad10) — record local de
   0x6a = 106 B (el stride del inventario).
3. r0 = checkPackageItem(r5) @0x666bc @0x1fba8-e → [sp+4].
4. **Rama no-registrado** (check == 0) @0x1fbb6-c8:
   putItemToInven((s16)id, (s16)lista[r6+0x1e], 0) @0x65178 — r1 =
   ldrsh del mismo slot; y fin @0x1fcd6.
5. **Rama registrado** (check != 0) @0x1fbca-fcd4:
   - record[0] = (u16)id @0x1fbd0; record[2] = count @0x1fbd2-4;
   - r6 += 0xf; memcpy(sp+0x3a, cashList + 32*(r6), count) @0x1fbd6-e2
     (PLT strcpy 0x1ad28 — copia hasta NUL del bloque cashShopList +
     32*(sel+15)); [QUIRK medido: el destino sp+0x3a queda fuera del
     record de 0x6a que empieza en sp+0x10 — zona de scratch alineada
     a la pila]
   - r4 = getPackageItemIndex(r5) @0x666d0 @0x1fbe6-ec;
   - 5× setPackageItemInfo(record, k, temp[(r4+A_k)+4→valor], temp[...])
     @0x666ec — pares medidos (slot k → offsets en temp sobre la base
     del index): k=0: temp[r4+4] / temp[r4+0xa]; k=1: temp[r4+0xe] /
     temp[r4+0x14]; k=2: temp[r4+0x18] / temp[r4+0x1e]; k=3:
     temp[r4+0x22] / temp[r4+0x28]; k=4: temp[r4+0x2c] / temp[r4+0x32]
     @0x1fbee-fc9a (cada uno: getPackageItemTempStruct @0x1fb64 para
     base, ldr r5,[base+4*(idx+A)] valor, ldr r3,[base+4*(idx+B)]
     segundo campo, r1 = k).
   - r4 = searchEmptyIdx(inventario @*(GOT 0x792e8) = 0x123b4a,
     *(s8)*(GOT 0x792f8) = 0x123b48) @0x627ae @0x1fc9e-c4;
   - putItemToInven(record[0] id, record[2] count, 0) @0x1fcc4-c6
     (r0/r1 = ldrsh sp+0x10/sp+0x12, r2 = 0);
   - memcpy(inv + 0x6a*r4, record, 0x6a) @0x1fccc-d2 — el record va al
     slot vacío del inventario (array @0x123b4a, stride 0x6a, literal
     0x6a @0x1fcc8).
6. Canary check @0x1fcd6-e0; return.

Clasificación: **ENTENDIDO — omitida-de-red** (recepción de regalos de
la tienda por red).

## §6 Los 3 getters "sub-helper" (nombrados en dynsym — NO huérfanas)

- **getSendGiftItem @0x1f011 (12 B, 0x1f010..0x1f01c)**:
  `ldr r0,[pc,#4]`(lit@0x1f018 = 0x5a2ba) `add r0,pc`(base 0x1f016 →
  slot 0x792d0) `ldr r0,[r0]` — UNA indirección: devuelve el valor del
  puntero global @0x106408 (el slot GOT ES la variable). Callers:
  drawNetworkSendGift @0x1f31e, handleReadData @0x2168a, y §4 @0x1f022.
- **getCashItemListTempStruct @0x1fa19 (16 B, 0x1fa18..0x1fa28)**:
  `ldr r3,[pc,#8]`(lit@0x1fa24 = 0x59866) `add r3,pc`(base 0x1fa1e →
  slot 0x79284) `ldr r3,[r3]`(= 0x1062f4) `ldr r0,[r3]` — DOBLE
  indirección: devuelve *(u32*)0x1062f4. Callers: handlePutCouponItemToInven
  ×3 (0x1fa30/38/44), drawGameUICashItemBox ×7, drawCashItemPayQuestionPopup
  ×5, makeDataPacket @0x20dc2, handleReadData ×14, gameMenuPaint ×2
  (0x42abe/0x42acc), §5 ×3.
- **getPackageItemTempStruct @0x1fb65 (16 B, 0x1fb64..0x1fb74)**:
  ídem con slot 0x79288 = 0x1062f0. Callers: drawCashItemPayQuestionPopup
  ×10, handleReadData ×21, §5 ×10.

Clasificación: **ENTENDIDO — omitida-de-red** (ya estaban así en
ASM-VERIFICACION.md filas 956/978/985, RED/CASH-OMITIDA; la doc de la
zona completa su trazado, antes sin cuerpo).

## §7 Resumen de clasificación (cerrar U-F0.116)

| Addr | Tamaño | Nombre propuesto | Estado |
|---|---|---|---|
| 0x1b07c | 376 B | sysStringJNI (dispatcher de 6 getters de sistema) | ENTENDIDO — omitida-de-red |
| 0x1d018 | 240 B | pktReadList (deserializador de lista de paquete) | ENTENDIDO — omitida-de-red |
| 0x1d108 | 192 B | pktBuildHandshake (phone/model/"ver 1.0.2"/touch/serviceType) | ENTENDIDO — omitida-de-red |
| 0x1f01c | 388 B | pktBuildSendGift (serializa sendGiftItem @0x106408) | ENTENDIDO — omitida-de-red |
| 0x1fb74 | 384 B | pktReceiveGift (regalo → putItemToInven + record 0x6a a 0x123b4a) | ENTENDIDO — omitida-de-red |
| 0x1f010 | 12 B | getSendGiftItem (dynsym) | ENTENDIDO — omitida-de-red |
| 0x1fa18 | 16 B | getCashItemListTempStruct (dynsym) | ENTENDIDO — omitida-de-red |
| 0x1fb64 | 16 B | getPackageItemTempStruct (dynsym) | ENTENDIDO — omitida-de-red |

Justificación omitida-de-red ([C11]): los 5 paquetes/dispatchers solo
tienen sentido con servidor de microtransacciones/ranking (callers
exclusivos: makeDataPacket, handleReadData, UI de red drawNetwork*);
los 3 getters son almacenamiento temporal de esas estructuras de red.
Cero callers desde lógica de juego offline (verificado por escaneo bl
sobre todas las funciones dynsym, §0.5). Un futuro online = netcode
desde 0, no port de estos cuerpos.

**Nota de estado del port (hecho preexistente, no de esta lane)**: 4 de
las 8 regiones (0x1d108, 0x1f01c, 0x1d018, 0x1fb74) ya tenían cuerpo C
en `port/src/save.c` desde u123/u124 (jornada anterior, mergeada a
main): save_append_phone_data, save_append_send_gift, save_parse_gift_list,
save_package_popup (save.c:1335/1374/1873/1924), como parte del port de
makeDataPacket/handleReadData (save_make_data_packet/save_handle_read_data,
SUBSISTEMAS filas 0x20914/0x21360). Esta lane NO toca ese código (rompería
los goldens u123/u124: 106+1566 checks verdes); [C11] rige el trabajo NUEVO.
Las 4 restantes (0x1b07c + los 3 getters) no tienen cuerpo C y NO se portean.

## §99 Auto-auditoría (u374, 2026-12-16, ALFA): muestreo de citas de este doc — CONFORME

Re-verificación byte-level de una muestra de las citas de este
documento (el binario manda; re-medido en el turno):

1. dynsym sub-helpers: `290: 0001f011 12 FUNC getSendGiftItem`,
   `313: 0001fa19 16 FUNC getCashItemListTempStruct`,
   `323: 0001fb65 16 FUNC getPackageItemTempStruct` ✓ (§0.1 exacto).
2. PLT: 0x1acbc = **strncpy**, 0x1ad04 = **memcpy** (rel.plt, fórmula
   plt @0x1ac84 + 20 + 12*idx) ✓ (§0.3 exacto).
3. Jump table @0x1b0ba = bytes `03 0a 11 18 1f 26` crudos ✓ (§1 caso 4).
4. Cadenas .rodata: 0x742c0 = "getLanguageCode\0", 0x742d5 =
   "getCountryCode\0" ✓ (§1 tabla).
5. GOTs: init @file 0x781ec = 0x202620 y @file 0x781f0 = 0x202624 ✓
   (§1 pasos 2/4 — delta RW −0x1000).
6. Tamaños de las 5 huérfanas re-verificados por frontera de prólogo:
   0x1b1f4 / 0x1d108 / 0x1d1c8 / 0x1f1a0 / 0x1fcf4 comienzan con push →
   376 / 240 / 192 / 388 / 384 B ✓.

14/14 CONFORME, sin divergencias. Fricción de la unidad: ninguna.
