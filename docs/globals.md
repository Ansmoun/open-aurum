# Manuscrito de variables (semilla automatica + evidencia citada)

Generado por cosecha automatica de `port/src/*.c`, `docs/*.md` y
`extracted/pdc/*.c`. REGLA: nunca se escribe significado sin direccion asm
como evidencia; las filas se completan cuando una escena toca la variable.
Convencion de direcciones: Ghidra addr = ELF + 0x10000 para .text; los
globals 0x89xxx viven en .data (ELF 0x7a000..0x1062d4) y .bss (0x1062d8+).
Ancla GOT principal de unidades: `0x89EB4` (ELF 0x79EB4); global = ancla +
word negativo del literal pool (ver docs/contract_unit.md §1).

## 1. Globals con evidencia citada (seccion .data/.bss y anclas)

| direccion | evidencia (linea(s) que la citan) |
|---|---|
| 0xe7bc2 | u25 A2: tabla (stride 0x1a, campo (s16)+6 = valor de ventana) usada por getItemIdInShop @ELF 0x65dd0 (ldsh [r1,r0] @0x65e5e/0x65eb0, GOT 0x795f0, W@0x65ef8 = 0xfffff73c; en .rodata). (+1) |
| 0x100241 | \| 10 \| Seleccion de personaje no respeta la original \| **RESUELTO (1:1, lote seleccion)**: `port/src/selecthero.{c,h}` = estado 0x17 de gameMenuStatus |
| 0x100460 | 0x79a9c -> CLASS_BASE_STAT_DATA @0x100460 (consumidor localizado). |
| 0x10049c | - Slots: 0x799b8 -> CHAR_DATA @0x10049c (stride 0x1a: +0 kind u8, +2 u16 |
| 0x100a0e | - Shake: 0x100a0e (flag), 0x100a0f (amplitud, cap 2), 0x1da100 (signo). (+2) |
| 0x100a0f | - Shake: 0x100a0e (flag), 0x100a0f (amplitud, cap 2), 0x1da100 (signo). (+2) |
| 0x10181c | 0x10181c raiz de juego (drawDropItem/particulas), 0x1dc178/0x1dc17c overlay. |
| 0x1019fc | - ELF 0x1019fc unit array (stride 0x1e0), 0x1dc1ac tabla de objetos (0x10/obj), (+2) |
| 0x102210 | * como CHAR_NAME @0x102210 con la clave de strtable en +8. */ (+1) |
| 0x1052d4 | 0x1062d8, off 0x1052d4) igual. Leer la vaddr como file offset da basura |
| 0x1062d8 | 0x1062d8, off 0x1052d4) igual. Leer la vaddr como file offset da basura |
| 0x106404 | M3 unidad 1: sendGiftInvenIndex (setSendGiftInvenIndex @0x2efc4 escribe 0x106404 via GOT 0x106404; port/src/ingamemenu.c). (+1) |
| 0x106408 | 0xD0/4=52 (no un struct @0x106408). (+2) |
| 0x106473 | M3 unidad 1: initSendGiftPhoneNumber @0x2ef0c pone 0x106473=0 y 0x106474[0]=0 (escritura pura sin red; port/src/ingamemenu.c). (+1) |
| 0x106474 | M3 unidad 1: buffer phone number, initSendGiftPhoneNumber @0x2ef0c (port/src/ingamemenu.c). (+1) |
| 0x1066b0 | ver hallazgos 20.7; los valores 0x1066b0/0x10fb34/0x106408/0x10673c/ (+1) u234: drawUnitEffect 0x5b464 lo lee para el offset vertical del emoticon (r2 = y_arg - 0x41 + *(0x1066b0)/2, div con signo fixup ARM @0x5b7d2..0x5b7e2, via pool 0xfffff39c desde ancla r6 0x79eb0 → slot 0x7924c). |
| 0x1066b8 | u235: color de fuente ACTIVO (u16, .bss, slot GOT 0x79d3c): drawChars 0x61eb8 — escape '`'+dígito lo SALVA en 0x11c8f0 y fija el nuevo con GRP_SetColor(FONT_COLOR[idx]) @0x61efc..0x61f0a; escape '$' lo RESTAURA desde 0x11c8f0 @0x61f1c. |
| 0x11c8f0 | u235: color de fuente temporal/salvado (u16, .bss, slot GOT 0x79d40): drawChars lo escribe al procesar '`' y lo lee al procesar '$' (swap de 2 bytes @0x61efc/@0x61f1c). |
| 0x11c8f4 | u235: contexto de la fuente bitmap (4 B, .bss, slot GOT 0x79d48 — ojo: el slot del FILE contiene 0x11c8f4 pero los accesos van con LDR de doble indirección *(GOT)+0x18/+0x1c y campos +0/+4/+8/+0xc/+0x10/+0x14 con imágenes por clase de jamo en el camino coreano de drawChars; rellenador pendiente — candidato drawCharString 0x624c4/calculTextImage 0x623c4). |
| 0x1e88f8 | u234: m_stMachineInfo (.dynsym #2176, 176 B = 0xb0, .bss, slot GOT 0x79e30): drawEmoticon 0x599bc consume m_stMachineInfo[0..8] como array de 9 punteros a imagen de emoticon (36 B, MISMO tamaño que emoticonImg 0x11c608 — relación pendiente de verificar). Puesto a 0 con memset(...,0xb0) @0x6b3d6 (init 0x6b3c0, junto a memset de otro struct de 0x8c); getter getMachineInfoP 0x6b3ac (2 callers bl @0x6b3c4/@0x6b514, zona serialización 0x6b3xx — su clasificación OMITIDA (red) en SUBSISTEMAS merece revisión del COORD: es un getter trivial). Escritor de [0..8] sin identificar. |
| 0x11c5c8 | u232: flag "vibración activa" (u8, .bss, slot GOT 0x79d2c): runVib 0x60cbc lo exige != 0 por frame (caller updateGame2 @0x22d16) y lo limpia tras el disparo; stopVib 0x60ca0 lo pone a 0. Escritor a 1 pendiente (startVib real, contract_audio §2). |
| 0x11c5c0 | u232: contador/duración de vibración (int, .bss, slot GOT 0x79d28): runVib lo lee por frame — == 0 -> stopVib(), != 0 -> bl 0x1c968 JNI_StartVibrator; stopVib lo pone a 0. Escritor pendiente (contract_audio §2). |
| 0x106749 | u232: nivel de vibración (u8 (s8), .bss, slot GOT 0x79330): runVib 0x60cbc lo lee como (s8) y con <= 0 sale sin limpiar flag ni parar el JNI (QUIRK). Consumidor/escritor pendiente (soundSetting 0x58948 FALTANTE es candidato). |
| 0x11c608 | u233: array de 9 punteros a imagen de los emoticons (4 B c/u, 0x11c608..0x11c62c, .bss, slot GOT 0x79c30): loadEmoticonImgs 0x60504 crea los vacíos con createImage("res/img/emot/emot_%d.png" @0x77379) y freeEmoticonImgs 0x60548 libera con GL_DestroyTexture + NULL; ambos llamados desde loadItemIconImgs/freeItemIconImgs (@0x606aa/@0x606c2). u234 CORRECCIÓN: drawEmoticon 0x599bc NO consume este array (lee m_stMachineInfo 0x1e88f8, ver abajo); emoticonImg queda SIN consumidor identificado (pendiente). |
| 0x10675c | u233: buffer scratch de rutas para sprintf (slot GOT 0x7922c): loadEmoticonImgs 0x60504 arma allí "res/img/emot/emot_%d.png" antes de createImage. |
| 0x1066d0 | M3 unidad 3: struct touch del motor (ptr, GOT 0x7932c): inGameMenuCharInfoTouch @0x30918 (ELF) la obtiene via bl 0x22e24 @0x3091a (x int @+0 ldr @0x3092a, y int @+4 ldr @0x3092c) y su byte de estado @+0x10 via bl 0x22d60 @0x30920 (ldrb @0x22d66; != 0 -> return @0x30926). Contenido/semantica del campo de estado sin verificar (AVISO en contract_ingamemenu.md §8). (+1) u229: campo +0x14 = contador de frames desde el press (int): pressGameTouchEvent lo pone a 0, updateTouchPressCounter 0x22e30 lo incrementa por frame en [0,9] y a 10 salta a -1 congelado; lectores ==1 (press fresco): buttonInfoWindowTouch @0x2d9a4 (snapshot scroll -> bss 0x10e978) y buttonInfoWindowTouch2 @0x35950 (-> bss 0x10e976). Contract_events §10.1. |
| 0x1066e8 | _INIT_0 @0x22fd4 (.init_array[0], u-D2): *(u8*)0x1066e8 (GOT 0x79404) = (u8)getRandom(0x42) bl 0x6baf4 — indice ALEATORIO en [0, 0x42) (NO "siempre 0", correccion u-D2); consumidor drawLoadStatus @0x32a00 (indice de strtable del tip); port: boot_init_tip_index en boot.c (llamada desde boot_init, init_array -> boot_init), golden tests/bootinit0_test.py; mapping TIP_TEXT_i -> num strtable (ae.<clinit> del dex, sin encoded_values salvo 4/2656) PENDIENTE |
| 0x106730 | - `shadow_type` byte = **0x106730** (no 0x10673C). (+1) |
| 0x10673c | ver hallazgos 20.7; los valores 0x1066b0/0x10fb34/0x106408/0x10673c/ Tienda u100: flag sortInventory del deleteMultiItemPopupKey @ELF 0x2c5e0 (ldrb @0x2c70e via GOT 0x7934c, slot pool 0x2c764): si != 0 llama sortInventory(0) @0x2c714 tras removeItemFromInvenUseIdx con ret != 0; campo nuevo g_10673c del ShopEnv (port/src/shop.h). |
| 0x10674a | b->total = 8;      /* 0x10674a = 8 */ (+1) |
| 0x10674c | b->paso = 0;           /* 0x10674c = 0 */ (+1) |
| 0x106750 | b->load_type = lt;     /* 0x106750 */ (+1) |
| 0x106758 | int game_play_status;        /* 0x106758 (GOT 0x893d0) */ |
| 0x10675c | @0x10675c, selector de dispositivo byte @0x106978. (+1) |
| 0x106978 | - Para i == 0x49 (73) y 0x46 (70) el sufijo depende de *(0x106978): (+2) |
| 0x106980 | - gate byte id 0x30 = **0x106980** (no 0x11BBEC). (+1) |
| 0x10e988 | M3 unidad 1: S2 struct (0x10e988, base usada por casos 0x21/0x22 de changeInGameMenu @0x3cbb0; S2[0]=0 si status==0x21). (+1) u28 A2: gemShopTouch lee (u8)*0x10e988 como gate del rect medio (GOT 0x79740, ldrb @0x3ffce; == 0 -> changeInGameMenu(0x21,1)). (+1) |
| 0x10e989 | M3 unidad 1: bytes 0x10e989/0x10e98a/0x10e98b del menu in-game (caso 6: 0x10e98a -> 0x10ea3e; caso 0: 0x10e98b=0; GOT 0x79eb4; port/src/ingamemenu.c). (+1) |
| 0x10e98a | M3 unidad 1: ver 0x10e989 (copiado a 0x10ea3e en casos 6/0x1c). (+1) |
| 0x10e98b | M3 unidad 1: ver 0x10e989 (puesto a 0 en caso 0). (+1) |
| 0x10e998 | /* heroSel @0x10e998 (GOT 0x796ac), dialogImgNumber, tmpHeroUnit y los |
| 0x10e999 | M3 unidad 1: byte del menu in-game (changeInGameMenu @0x3cbb0; port/src/ingamemenu.c). (+1) |
| 0x10e9a0 | M3 unidad 1: bytes 0x10e9a0..0x10e9a3 del menu in-game (changeInGameMenu @0x3cbb0; port/src/ingamemenu.c). (+1) |
| 0x10e9a1 | M3 unidad 1: ver 0x10e9a0. (+1) |
| 0x10e9a2 | M3 unidad 1: ver 0x10e9a0. (+1) |
| 0x10e9a3 | M3 unidad 1: ver 0x10e9a0. (+1) |
| 0x10e9a5 | forja u14: lista u8 de items del equip-craft (GOT 0x794c0), indexada por (s8)0x10ea3d; guard de forgeEquipCraftKey kc -5/0x35 @0x38f46-4a y del rect YES de forgeEquipCraftTouch @0x390c0-4 (itemlist[i]==0 -> EXIT). Forja u16: drawForgeEquipCraft @ELF 0x389c8 filas bloqueadas cuando itemlist[base+i]==0 (ldr @0x38ba6, DrawImage assets+0xcc @0x38bd4) y detalle bloqueado cuando itemlist[(s8)cursor]==0 (ldr @0x38c0e, KEY_STR_191 @0x38dc2). (+2) |
| 0x10e9cc | forja u21: s32 crystal/slot seleccionado del menu melting, leido via GOT 0x7985c (slot = 0x79eb4 + (-0x658), pool W@0x414c4; contenido del slot = 0x10e9cc). Lectores: drawForgeMelting @0x51290 (ldr r3,[pc,#0x230] @0x51290 + ldr r2,[r4,r3] @0x51294 + ldr r3,[r2] @0x51296; usado como sel >= 0 gate @0x5129a, indice db[sel*9] y namebase+0x2d*sel, y como arg de getMeltingResultRate @0x513e4/getMeltingResutItemId @0x51424); drawProcessItem @0x4a1ce (ldrh r6,[r5,r3] @0x4a1d0 + ldrsh r0,[r6] @0x4a1d4); useItem @0x73396 (ldr r2,[r5,r3] @0x73398 + ldr r2,[r2] @0x7339c + ldrsh @0x733a0). Valores observados 0x30a..0x30f (slots crystal). Writer no localizado (scan de GOT-refs 0x3a4d8/0x414c4/0x634d8; port/src/shop.c campo sel_crystal_7985c). (+3) |
| 0x10e9d0 | M3 unidad 1: bytes 0x10e9d0..0x10e9d3 del menu in-game (changeInGameMenu @0x3cbb0; port/src/ingamemenu.c). Forja u24: handleForge bloque 0x13 escribe tab[(s8)0x10ea4f] en 0x10e9d0 (strb @0x41efe, slot 0x79760) — escritor resuelto. (+2) |
| 0x10e9d1 | M3 unidad 1: ver 0x10e9d0. Forja u24: tab de forja; dispatcher handleForge @0x41d4a: 2 = crystal-craft, 3 = equip-craft (guard unsigned cmp #5; bls @0x41d40-2). (+2) |
| 0x10e9d2 | M3 unidad 1: ver 0x10e9d0. (+1) |
| 0x10e9d3 | M3 unidad 1: ver 0x10e9d0. (+1) |
| 0x10ea3a | M3 unidad 1: bytes de estado del menu in-game 0x10ea3a..0x10ea3e (0x10ea3d/0x10ea3c init flags, 0x10ea3e selector; jumptable @0x2cbd0 de changeInGameMenu @0x3cbb0; port/src/ingamemenu.c). (+1) |
| 0x10ea3b | M3 unidad 1: ver 0x10ea3a. (+1) |
| 0x10ea3c | M3 unidad 1: ver 0x10ea3a (init flag). (+1) |
| 0x10ea3d | M3 unidad 1: ver 0x10ea3a (init flag). Forja u24: handleForge bloque 0x13 lo pone a 1 tras el item-select (movs #1/strb @0x41f02-6, slot 0x796fc). (+2) |
| 0x10ea3e | M3 unidad 1: ver 0x10ea3a (selector de pestana/submenu; caso 1=3, caso 0=0). M3 unidad 2: inGameMenuCharInfoKey @0x30738 (ELF) lo tabula con wraps (0->3 / 3->0, ldrb+strb @0x3079a..dc) y lo usa como indice de stat en el gasto (ldrsb+cmp #3 bhi @0x307fe..02; case_uqi tabla 0x3080a..0d). (+1) |
| 0x10ea3f | M3 unidad 2: inGameMenuTabStatus (byte): case E de inGameMenuCharInfoKey @0x30738 (ELF): ldrb @0x30840; 0 -> compara 4 pares de stats (ldrsh @0x30850..9e) y llama changeInGameMenu(0x1c) @0x308ba o setPopupInfo @0x308b2; 2 -> 0 (strb @0x308c2); tras toda rama play(0x1c,0) @0x308c8. (+1) |
| 0x10ea4a | M3 unidad 1: bytes 0x10ea4a..0x10ea51 del menu in-game (changeInGameMenu @0x3cbb0; port/src/ingamemenu.c). (+1) |
| 0x10ea4b | M3 unidad 1: ver 0x10ea4a. (+1) |
| 0x10ea4d | M3 unidad 1: ver 0x10ea4a. Tienda unidad 2: shopTouch @ELF 0x37510 rect2 (compra) lo CERO @0x3765a; port/src/shop.c. (+1) |
| 0x10ea4e | M3 unidad 1: ver 0x10ea4a (caso 2: indice 0). Tienda unidad 2: shopTouch grid tab1 escribe idx=(u8)(i+floor16((s8)a51)*16) @0x3779c; port/src/shop.c. (+1) |
| 0x10ea4f | M3 unidad 1: ver 0x10ea4a. (+1) |
| 0x10ea50 | M3 unidad 1: ver 0x10ea4a. Tienda unidad 2: shopTouch grid tab1 escribe idx @0x377a2 (junto a 0x10ea4e); port/src/shop.c. Tienda u100: deleteMultiItemPopupKey @ELF 0x2c5e0 lo usa como sort ((s8) ldrb @0x2c6f6-8 + lsls/asrs @0x2c6fa-fc via GOT 0x796ec, slot pool 0x2c760) cuando getItemInvenType(id) != 0; la Touch @0x2c770 NO lo usa (sort directo 0x10ea51). |
| 0x10ea51 | M3 unidad 1: ver 0x10ea4a (caso 2: indice de records 0x123b4a). (+1) |
| 0x10ea54 | M3 unidad 1: u16 de trabajo del menu in-game (caso 1: *(int*)0x10ea58 = 0x11e872 + 0x6a*(s8)0x10ea3e; 0x10ea54 u16 en jumptable @0x2cbd0; port/src/ingamemenu.c). Forja u24: handleForge escribe 0x8b (crystal) / 0x8c (equip) al confirmar el popup de craft (strh @0x41e9a via b 0x41dfe, slot 0x79734). (+2) |
| 0x10ea58 | M3 unidad 1: ptr de trabajo int (caso 1/2/0x15/0x1b: base de records/item actual; port/src/ingamemenu.c). Tienda unidad 1: shopKey @ELF 0x36f00 ACCION escribe base+idx*0x6a (tab1, str r5 @0x372bc) o idx*0x6a+ptr (tab2 sel 3/4, @0x3733e/@0x37312; port/src/shop.c). (+1) u26: crystalExtractSelect @0x2b754 lee el (s16) BAJO de la VARIABLE via ldrsh [r3] @0x2b79a (r3 = *(GOT 0x79624 = 0x10ea58)) — es el id a removeItemFromInven; OJO: el (s16) bajo del PUNTERO, no *(item_ptr[0]). u100: deleteMultiItemPopupKey/Touch leen *(item_ptr[0]) = rec (rec[2] u16 = max). u101: drawDeleteMultiItemPopup @0x28ad8 lee rec = *(item_ptr[0]) (ldr r3,[r0] @0x28b28): id = (s16)rec[0] (ldrsh @0x28b2c) para el strcpy del nombre (namebase 0x792fc + 0x2d*id) y el sprite (itemdb 0x792e0 +0x8/+0x3). (+1) u224: drawMakingItemPopup @0x2ba70 lo usa de GATE (ldr/cmp/bne @0x2bb5c-62: ==0 → return) y de fuente del material (useItem((s16)[*0x10ea58], *(0x11181c), −1) @0x2bb80). |
| 0x10eaf0 | Tienda unidad 1: int start-Y de item-info (shopKey @ELF 0x36f00 ACCION tab2: setDrawItemInfoStartY2 @0x2cba0 escribe 0x3e; slots GOT 0x793d8; port/src/shop.c). (+1) |
| 0x10eaf8 | Tienda unidad 1: int start-Y de item-info (shopKey @ELF 0x36f00 ACCION tab1: setDrawItemInfoStartY @0x29e04 escribe 0x3e; slot GOT 0x793d4; port/src/shop.c). (+1) |
| 0x10eafe | Forja u24: (s16) indice de item-select; getItemSelectIndex @ELF 0x28324 lo lee (ldrsh via GOT 0x79604; < 0 -> EXIT del bloque 0x13 de handleForge @0x41ee2-4). Escritor no localizado (popup de seleccion de items). (+1) |
| 0x10eb04 | Tienda unidad 1: int indice de button-info (shopKey @ELF 0x36f00 ACCION: setButtonInfoIndex @0x29b5c escribe 0; slot GOT 0x793d0; port/src/shop.c). (+1) |
| 0x10ede0 | - u8 (s8) selector de lado del popup izq/der (GOT 0x79238): drawLeftRightQuestionPopup 0x27f50 lo lee @0x28030-34 (0 = cursor en boton izq) y lo pinta @0x2805a; escritor: leftRightQuestionPopupKey 0x2b050 (toggle, question.h) y reset a 0 por setPopupInfo (contract_map); el touch 0x2af78 NO lo escribe (u216). |
| 0x10eddc | M3 unidad 1: int de resultado del menu in-game (caso 1/2/0x15: =1 si hay item/record; 0x10eddc via GOT 0x79eb4; port/src/ingamemenu.c). Tienda unidad 1: shopKey lo CERO antes del dispatcher (strb @0x36f92) y lo pone a 1 en ACCION exitosa (str r3 @0x372a2 y tab2); el gate st==1 lo lee como estado de popup (port/src/shop.c). (+1) |
| 0x10ede8 | *                                 counter 0x10ede8 += 1 en TODOS los estados (+3) |
| 0x10edec | int game_menu_status;        /* 0x10edec (GOT 0x8969c) */ |
| 0x10edf0 | unsigned char cursor;        /* 0x10edf0 (GOT 0x8925c) */ |
| 0x10ee80 | - ptrArray por slot → .bss (0x10f82c helmet ... 0x10ee80 etc), stride 4 por id de traje. (+3) |
| 0x10ee48 | Contadores de kills por kind (int[], indexado `(s8)*(u8*)0x110a20 * 4`): addKill @0x5af28 hace `(int*)(0x10ee48+kind*4)++` (GOT 0x79268, ldr/str 0x5af40..44). Solo addKill los referencia. |
| 0x10e958 | Struct cash dungeon 0x17 B = {u8 idx_mapa; u8 restantes[22]} (GOT 0x79504/0x79500): initCashDungeonMonsterCount @0x25afc memset 0x17 + copia entry[+2] de CASH_DUNGEON_TABLE @0xc357e (22 x 0x18, ids 199..220) a restantes[i]; updateCashDungeonMonsterTotalCount @0x25b30 decrementa restantes[(s8)restantes[0]+1] si (s8)>0 (lo llama addKill por cada kill); getCashDungeonMonsterTotalCount @0x25b50 = strb idx en restantes[0] y devuelve (s8)restantes[idx+1]; getCashDungeonMapIndex @0x25ad0 busca entry[+0] (s16) y devuelve idx o -1. |
| 0x10fdd9 | M3 unidad 1: byte de estado shop/gift (caso 0x25 lo pone a 0; 0x10fdd9 via GOT; port/src/ingamemenu.c). (+1) |
| 0x110a20 | Byte kind del ultimo objetivo muerto (GOT 0x7927c): addKill @0x5af28 lo lee con ldrsb (0x5af38) para indexar contadores y racha; successSaveFileUpload @0x1dc74 lo pone a 0. Reutilizado como slot de load-game (u129: loadGameKey/loadGameTouch escriben el slot elegido). (+1) u224: drawMakingItemPopup @0x2bccc lo pasa a saveData((s8)*0x110a20) al completar la fabricación — confirma su uso como slot de guardado. |
| 0x110c50 | u25 A2: tabla de 0x1e bytes u8 de flags recipe-all; isRecipeAll @ELF 0x64fc0 devuelve 1 sii los 0x1e bytes son != 0 (ldrb [r3,r2] @0x64fc8, cmp #0x1e @0x64fd0; GOT 0x794b8, W@0x64fd8 = 0x144f0). (+1) |
| 0x11c428 | Cluster kill-streak 0x11c428..0x11c439 (GOT 0x79c24..0x79c58): 0x11c428 u8 flag 0xf multi-kill (addKill @0x5af78; decae por frame en updateKill @0x5b078), 0x11c429 u8 timer, 0x11c42a u8 copia racha, 0x11c42b u8 (0xff cuando contador UI <= 0, updateKill @0x5b0b8), 0x11c42c u8 (solo quirk de resetKill), 0x11c42d u8 timer de UI, 0x11c42e u16 contador de UI (drawImageNumber en drawKill @0x5b11c), 0x11c430 u16 N (updateKill transfiere N-1 a 0x11c42e cuando el timer expira), 0x11c432 u16 racha (addKill @0x5af5a..62: kills en el mismo frame del contador 0x1ea100), 0x11c438 int frame del ultimo kill (comparado en addKill @0x5af56). resetKill @0x5aeb4 los pone a 0 salvo QUIRK: 0x11c42b/0x11c42c reciben 0x38 (byte bajo del puntero 0x11c438, strb r1 @0x5aeee/0x5aef6). |
| 0x11c580 | M3 unidad 1: espejos u16 del menu in-game: caso 0 copia 0x11c580=0x11c58a, 0x11c582=0x11c590, 0x11c584=0x11c596, 0x11c586=0x11c59c (changeInGameMenu @0x3cbb0; port/src/ingamemenu.c). (+1) |
| 0x11c582 | M3 unidad 1: ver 0x11c580. (+1) |
| 0x11c584 | M3 unidad 1: ver 0x11c580. (+1) |
| 0x11c586 | M3 unidad 1: ver 0x11c580. (+1) |
| 0x11c58a | M3 unidad 1: ver 0x11c580 (fuente del espejo). (+1) |
| 0x11c590 | M3 unidad 1: ver 0x11c580 (fuente del espejo). (+1) |
| 0x11c596 | M3 unidad 1: ver 0x11c580 (fuente del espejo). (+1) |
| 0x11c59c | M3 unidad 1: ver 0x11c580 (fuente del espejo). (+1) |
| 0x11c914 | u25 A2: struct 2 x s16 del slot de cristal en uso; initUsingCrystalSlotInfo @ELF 0x65004 escribe -1 en ambos (strh @0x650e/@0x6510; GOT 0x79d84, W@0x65014 = 0x14d76). (+1) |
| 0x11c918 | M3 unidad 1: byte dispatch del caso 0x15: switch((s8)0x11c918) 3/4/default (changeInGameMenu @0x3cbb0; port/src/ingamemenu.c). (+1) |
| 0x11c940 | u27 A2: byte size del buffer del question popup crystal-equip; crystalEqupInvenQuestionPopup REBUILD @0x2ad58-5e escribe 0x70 (movs r3,#0x70; strb; GOT 0x79420... buffers via 0x796e0/0x79420) y se usa como longitud del memset 0xff (u8)0x70 = 112 (bl 0x1ace0 @0x2ad9e). (+1) |
| 0x11c948 | Forja u24: puntero (int*) a tabla u8 de tabs de forja, indexada por (s8)0x10ea4f; handleForge bloque 0x13 hace *(u8*)0x10e9d0 = tab[(s8)0x10ea4f] (ldr r2,[slot 0x796e0] + ldr r2,[r2] @0x41ef2 + ldrb [r2,r3] @0x41ef8; en BSS, sin contenido en file). (+1) u27 A2: mismo almacen reutilizado como buffer-B del question popup crystal-equip: REBUILD @0x2ad6c-74 escribe 0x11c93c = 0x11c948 = buf alloc(0x70) (str, GOT 0x79420/0x796e0). (+1) |
| 0x11c93c | u27 A2: puntero buffer-A del question popup crystal-equip (int*, BSS); REBUILD @0x2ad6c-74 lo iguala a 0x11c948 = buf alloc 0x70; lo llena de 0xff y le escribe indices i de records usables (buf[cnt++] = i @0x2ada8-c2). (+1) |
| 0x11c938 | M3 unidad 1: word (caso 0x15 default: 0x11c944 = 0x11c938; port/src/ingamemenu.c). (+1) |
| 0x11c941 | M3 unidad 1: byte check caso 0x15 default: (s8)0x11c941 > 0 (port/src/ingamemenu.c). (+1) u27 A2: contador (s8) de records usables del question popup crystal-equip: REBUILD lo pone a 0 (strb @0x2ad56) y lo incrementa por cada record usable (ldrsb + strb cnt+1 @0x2ada8-c2). (+1) u219: tercer uso — contador (s8) de records del popup de seleccion de item: itemSelectPopupKey 0x2db30 lo lee como cnt para el ciclo del cursor 0x10ea4f (@0x2dbbe, gate <= 0 out; -3 wrap a cnt-1, -4 wrap a 0). (+1) |
| 0x11c938 | M3 unidad 1: word (caso 0x15 default: 0x11c944 = 0x11c938; port/src/ingamemenu.c). (+1) |
| 0x11c941 | M3 unidad 1: byte check caso 0x15 default: (s8)0x11c941 > 0 (port/src/ingamemenu.c). (+1) |
| 0x11c944 | M3 unidad 1: word, ver 0x11c938. (+1) |
| 0x11ccac | u25 A2: (s8) contador de records 0x6a de shopItemReset (bucle i < n sobre recs_b 0x11ccae, (s16)-1 por record; GOT 0x79b90, ldrb @0x65f42). (+1) |
| 0x11ccad | M3 unidad 1: byte check caso 0x15 rama 4: (s8)0x11ccad > 0 (port/src/ingamemenu.c). u25 A2: shopItemReset @0x65f00 lo CERO (strb @0x65f16, GOT 0x79758). (+2) |
| 0x11ccae | M3 unidad 1: ptr caso 0x15 rama 4: item actual = 0x11ccae (u16 following 0x11ccad; port/src/ingamemenu.c). (+1) |
| 0x11d9ee | u25 A2: (s8) contador de records 0x6a de shopItemReset (bucle i < n sobre recs_a 0x11d9f0, (s16)-1 por record; GOT 0x79b8c, ldrb @0x65f1c). (+1) |
| 0x11d9ef | M3 unidad 1: byte check caso 0x15 rama 3: (s8)0x11d9ef > 0 (port/src/ingamemenu.c). u25 A2: shopItemReset @0x65f00 lo CERO (strb @0x65f10, GOT 0x79750). (+2) |
| 0x11d9f0 | M3 unidad 1: ptr caso 0x15 rama 3: item actual = 0x11d9f0 (port/src/ingamemenu.c). (+1) |
| 0x11ebc4 | M3 unidad 1: i16 check caso 0x1b: si (s16)0x11ebc4 >= 0, ptr = 0x11ebc4 direccion (port/src/ingamemenu.c). (+1) |
| 0x120644 | Tienda unidad 1: count (byte, s8) de la base de items 0x120646 (pagina 2 de tienda); shopKey @ELF 0x36f00: cnt = (u8)(((s8)c + ((s8)c>>31 & 3)) >> 2); pool 0x371cc..0x3750c; port/src/shop.c. (+1) |
| 0x120646 | Tienda unidad 1: base de items de 0x6a bytes, i16[0]=id (pagina 2 de tienda); shopKey ACCION tab1 lee (s16)[idx*0x6a] y sale si <0; port/src/shop.c. (+1) |
| 0x122e06 | Tienda unidad 1: count (byte, s8) de la base de items 0x122e08 (pagina 1 de tienda); ver 0x120644 (port/src/shop.c). (+1) |
| 0x122e08 | Tienda unidad 1: base de items de 0x6a bytes, i16[0]=id (pagina 1 de tienda); ver 0x120646 (port/src/shop.c). (+1) |
| 0x123b48 | Tienda unidad 1: count (byte, s8) de la base de records 0x123b4a (pagina 0 de tienda); ver 0x120644 (port/src/shop.c). (+1) |
| 0x123b4a | M3 unidad 1: base de records de 0x6a bytes (caso 2: *(int*)0x10ea58 = 0x123b4a + 0x6a*(s8)0x10ea51; port/src/ingamemenu.c). Tienda unidad 1: pagina 0 de shopKey @ELF 0x36f00 (ldr r5 @0x36f4a via GOT; port/src/shop.c). (+1) |
| 0x1ea100 | Contador de frames global (int): updateGame2 @0x22d40 lo incrementa y envuelve en 0xf4240 (kill_frame_tick en kill.c); addKill lo compara contra 0x11c438 para la racha de kills por frame.; tambien counter_b +1 por drawMapObject en el tick (0x1ea100/0x10fdb0). u228: drawInGameBagButton 0x3ba68 lo divide por 12 (idivmod @0x3bb56) para el parpadeo diente de sierra del aviso de mochila (alpha 0x14*q, q<=5 subir / bajar; contract_hud §4). |
| 0x10ef30 | \| boots  \| 0x10ef30        \| 0x7c516       \| 0x7c504        \| (+1) |
| 0x10efe8 | \| lh     \| 0x10efe8        \| 0x7c586       \| 0x7c572        \| (+1) |
| 0x10f0a8 | \| rh     \| 0x10f0a8        \| 0x7c5ff       \| 0x7c5e6        \| (+1) |
| 0x10f1a4 | \| armor  \| 0x10f1a4        \| 0x7c6b4       \| 0x7c67d        \| (+1) |
| 0x10f2f0 | \| shield +0xb\| 0x89900 → 0x10f2f0 \| 0x89954 → 0x7c75a (47 B) \| 0x7c789 (u8×2) \| 47 \| (+1) |
| 0x10f3ac | \| sword  \| 0x10f3ac        \| 0x7c824       \| 0x7c7e7        \| (+1) |
| 0x10f4a0 | \| body +8    \| 0x898f0 → 0x10f4a0 \| 0x89934 → 0x7c89e (116 B) \| 0x7c912 (u16×2, stride 4) \| 172 \| |
| 0x10f750 | \| head   \| 0x10f750        \| 0x7cbf9       \| 0x7cbc2        \| (+1) |
| 0x10f82c | - ptrArray por slot → .bss (0x10f82c helmet ... 0x10ee80 etc), stride 4 por id de traje. (+2) |
| 0x10f8cc | DAT_0005571c = 0x349e6): ptrArrays (.bss 0x10ee80..0x10f8cc), pairs y realcounts |
| 0x10fb20 | 0x11bbec/0x10fb20 de la primera resolucion eran ERRONEOS por alinear pc): |
| 0x10fb34 | ver hallazgos 20.7; los valores 0x1066b0/0x10fb34/0x106408/0x10673c/ |
| 0x10fdb0 | (0x10fdb0) fuera de drawMapObject (tick de escena). (+3) |
| 0x10fdbe | (u16)*0x10fdbe y u[0x83] = 2 (sin cap). (+2) |
| 0x10fdcd | @0x10fdcd; 10 u16 de party exp @0x11c570/0x11c56c/0x11c59a/0x11c594/ |
| 0x10ff9a | `spawnMonsterCount **(0x10ff9a)`. |
| 0x110020 | - `maxEnemySpawn **(0x7d03a)`; `spawnUnit **(0x110020)`; (+2) |
| 0x110864 | maptype 6); 0x793b8 -> ptr runtime @0x110864 (copia viva de CHAR_DATA, |
| 0x110952 | - u8 gate de dialogo (GOT 0x79528): dialogTouch 0x4aae8 exige ==0 para procesar el rect de pantalla (ldrb/cmp @0x4ab50..54); drawDialog 0x4ac54 lo lee para elegir rama de pintado (@0x4ac84..8a). Escritor PENDIENTE (u213). |
| 0x110953 | - u8 gate de dialogo (GOT 0x79524): igual que 0x110952, se lee antes (dialogTouch @0x4ab46..4a, drawDialog @0x4ac76..82). Escritor PENDIENTE (u213). |
| 0x1109bc | - s8 count de lineas de dialogo (GOT 0x793a8): cota de los loops de dialogFastForward 0x4a68c, dialogScrollStep 0x4a6b8 y closeDialog 0x4a71c; closeDialog lo pone a 0 al cerrar (strb @0x4a754) (u213). |
| 0x110870 | - u32 idx de linea de dialogo (GOT 0x793ac): avanza dialogScrollStep (+1 @0x4a6dc), lo lee dialogFastForward como inicio del loop (@0x4a69a) (u213). |
| 0x11086c | - s32 scroll acumulado A del dialogo (GOT 0x793b0): dialogScrollStep hace *A += *0x110864 con clamp vs *0x110868 (@0x4a6ca..f8) (u213). |
| 0x110868 | - s32 clamp C del scroll de dialogo (GOT 0x793b4): cota de A+B en dialogScrollStep (@0x4a6d2) (u213). |
| 0x1109c0 | - int fuente del 5o arg de putEvent en dialogTouch (GOT 0x793a4): putEvent(EventEnv 0x116508, 2, 6, 9, *(int*)0x1109c0) @0x4ab74. DAT, hipotesis: parametro del dialogo activo (id NPC/evento) - verificar al portear (u213). |
| 0x799e8 | - slot GOT -> 0x110938 dialogueCounter (CORRECCION u213: la tabla u166 de contract_combate lo daba como myMoney 0x110aec; word(0x799e8) = 0x110938, corroborado por contract_paperdoll 9 y el gate de dialogTouch/drawDialog). |
| 0x1109cc | - Se guarda en el global **byte @0x1109cc** (slot GOT 0x79c80) por el setter (+1) |
| 0x110a14 | @0x110a14 (u16, maptype 5); 0x79b98 -> waveLevel @0x10fdbe (u16, (+1) |
| 0x110a16 | - u16 que updateEventPlayTime @0x2771c borra al terminar el timer (GOT 0x7953c, strh r4 @0x27778) |
| 0x110efc | @0x110efe; 0x79328 -> nextFieldMap @0x110efc; 0x79520 -> tmpElement |
| 0x110efe | @0x110efe; 0x79328 -> nextFieldMap @0x110efc; 0x79520 -> tmpElement |
| 0x10670c | u233: freeEmoticonImgs 0x60548 también lo resetea a 0 al liberar los 9 emoticons (mismo quirk g_nFreeMemory de freeItemIconImgs u195; contract_save §9). - tick de campo s32 (GOT 0x79458); la maquina de recarga lo resetea a 0 en los pasos 1..6 (str r3 @0x557aa..0x55808) (+1) |
| 0x106731 | - u8 que el paso 7 del loader pone a 0xff (strb @0x558da; GOT 0x799dc) (+1) |
| 0x106734 | - s32 lado B del bloque final del paso 8 (GOT 0x79bc0): if (B - A > 0xc8) fn_4cfb8.. y copia final B = A (str @0x55b36) (+1) |
| 0x106738 | - u8 gate 2 del bloque final del paso 8 (GOT 0x793e4): arg de fn_58a20(0x1b,.) y SIEMPRE 0 al final del paso (strb @0x55b3e) (+1) |
| 0x106739 | - u8 gate 1 del bloque final del paso 8 (GOT 0x79358; ldrb/cmp #0 @0x55aec) (+1) |
| 0x10674c | - paso del loader u8 (GOT 0x793d8): la maquina @0x55718 lee (s8)paso-1 y la cola @0x55b40 hace paso++ u8; setGameStatusGamePlaying case 0 lo pone a 0 (+1) |
| 0x106744 | u252 CORRECCIÓN: es `gameSleepTime` (dynsym #405, s16, GOT 0x7933c) — su escritor verificado es setGameSpeed 0x4f0a0 (strh {70,55,40,25,10} @0x4f0ca). La fila anterior ("paso 8 hace 1→2 @0x55a4a") era OTRA global: ese código usa GOT 0x7953c → 0x110a16 (pigMapStatus, verificado pool 0x55c98 = 0xfffff688); la identificación previa arrastró un wiring erróneo a port zone.c/rayapp.c (PREGUNTA al COORD, contract_loop §1). |
| 0x10674a | - u8 (GOT 0x793e0); setGameStatusGamePlaying case 1 escribe 0 (movs r3,#0 @0x4a91c) (+1) |
| 0x10674b | - u8 (GOT 0x793dc); setGameStatusGamePlaying case 0 escribe 8 (movs r2,#8 @0x4a93c) (+1) |
| 0x1062e8 | - u8 alt del presupuesto de frames (GOT 0x79308): != 0 -> 0x7d01c = 0x4650 en el paso 8 (@0x55a24) (+1) |
| 0x106980 | - gate byte id 0x30 = **0x106980** (no 0x11BBEC). (+1) |
| 0x106982 | - warp py s16 (GOT 0x79588): case 7 C==0x11 copia DIRECTA a lider.py (strh @0x26b16, sin cOtP) (+1) |
| 0x106984 | - warp px s16 (GOT 0x79584): case 7 C==0x11 copia DIRECTA a lider.px (strh @0x26b08) (+1) |
| 0x106986 | - warp map s16 (GOT 0x79580): case 7 C==0x11 hace nextFieldMap = *0x106986 (strh @0x26af4) (+1) |
| 0x10698c | - s16 (GOT 0x79488); el paso 7 escribe -1 (strh @0x558c8) (+1) |
| 0x10edf1 | - arg s8 de loadData en el paso 1 del loader (GOT 0x7925c; ldrsb @0x5578a) (+1) |
| 0x10fdc8 | - s32 (GOT 0x79a0c): setGameStatusGamePlaying case 0xa con *0x10fdc8 == 3 cae al case 1 (cmp #3 @0x4a96c) (+1) |
| 0x10fdcc | - u8 (GOT 0x79b0c): setGameStatusGamePlaying case 0xc escribe 0 (@0x4a9c8); DISTINTO de 0x10fddc (GOT 0x796d0, case 1 y paso 7) (+1) |
| 0x10fddc | - u8 (GOT 0x796d0); setGameStatusGamePlaying case 1 y paso 7 escriben 0 (@0x4a92a/0x558e8) (+1) |
| 0x10fee0 | - u8 (GOT 0x7931c); el paso 7 escribe 0xff (strb r3(-1) @0x558ce) (+1) u228: handleGameOverUseItem 0x4aa30 lo escribe 0x12 (strb @0x4aab2, slot 0x7931c) en el revive con item 0x310 — estado/flag del flujo post-revive (contrato contract_save §8). |
| 0x110a12 | - u8 (GOT 0x798d8): bloque de spawn del paso 8 exige == 0 (cmp #0 @0x55a94) (+1) |
| 0x110a18 | - s16 ty del drop del bloque de spawn del paso 8 (GOT 0x798d4) (+1) |
| 0x110a1a | - s16 tx del drop del bloque de spawn del paso 8 (GOT 0x798d0) (+1) |
| 0x110a1c | - s16 (GOT 0x798cc): bloque de spawn del paso 8 exige == currentFieldMap (cmp @0x55a8c) (+1) |
| 0x110a34 | - s32 (GOT 0x79394); setGameStatusGamePlaying case 5 escribe 0x1e (@0x4a982) (+1) |
| 0x110f00 | - status aux u8 (GOT 0x79378): r3 de setGameStatusGamePlaying = (modo!=0 && modo!=2) ? modo : *0x110f00; todos los casos escriben r3 (@0x4a906..0x4a9d4) (+1) |
| 0x110f01 | - modo de updateGamePlaying u8 (GOT 0x79374): 0 = loader, 1 = playing, 2 = dialogo; escrito por setGameStatusGamePlaying @0x4a8c4 (+1) |
| 0x110f03 | - s32 lado A del bloque final del paso 8 (GOT 0x79b1c; ldr @0x55b08) (+1) |
| 0x110f05 | - u8 (GOT 0x79368); setGameStatusGamePlaying case 1 escribe 8 (movs r2,#8 @0x4a914) (+1); u45 useSkill @0x67674 lo lee (ldrb @0x576e6 ELF) y en el camino del heroe, si `(s8)*b_a != 8` escribe 8 en 0x110f05 y 0x110f04 (strb @0x576f2/0x576f8 ELF) |
| 0x11c3fc | - s32; setGameStatusGamePlaying case 0 escribe -1 (rsbs/str @0x4a94e..58) (+1) |
| 0x11c41c | - s32; setGameStatusGamePlaying case 1 y paso 7 escriben 1 (str @0x4a924/0x558e2) (+1) |
| 0x7d01c | - presupuesto de frames u32 (GOT 0x798c8): el paso 8 escribe 0xe1<<6 = 0x3840, o 0x4650 si *0x1062e8 != 0 (@0x55a16..2c) (+1) |
| 0xbaa1a | M3 unidad 1: S1 plantilla de 0xb0 bytes con checks i16 pares (comparada por la cola 0x2cf5a..0x2d3f0 de changeInGameMenu @0x3cbb0, 88 checks; port/src/ingamemenu.c tabla estatica). (+1) |
| 0x10fe24 | M3 unidad 1: contenido de *(u32*)(0x10fe1c+8) (caso 0x25: 0x10ea3c = (u8)(g_10fe24 + 2); port/src/ingamemenu.c). (+1) |
| 0xc42a9 | - *(0x79a4c): setGameStatusGamePlaying case 0xc escribe 0 (strb @0x4a9ce) (+1) |
| 0xc4d9e | - *(0x79a50): setGameStatusGamePlaying cases 0xb/0xc escriben 0 (str @0x4a996/0x4a9d4) (+1) |
| 0x111818 | - Globals de spawnMonster: party-count = *(0x111818)+1 (char), cap de (+4). questEmoticonCheck @0x24e74: (s8)[+2] (GOT 0x794c4) = count del array de unit ptrs (+2) |
| 0x11181c | - `unitIndex *(0x11181c)`: lista de enemigos en +0xa0. questEmoticonCheck: 0x11181c+0x140 = 0x11195c = array de unit* (GOT 0x79318, ldr [r3] @0x24e92) (+3) |
| 0x1119fc | - `getUnitFromPool @0x46dc0`: pool `directPoint **(0x1119fc)`, 40 (+1). questEmoticonCheck y searchDialogCheck lo usan SIN doble indireccion (GOT 0x7935c: unit = 0x1119fc + idx*0x1e0, asm 0x24ff8/0x24e30) |
| 0x106a36 | - Buffer de records de evento (0x100 B por record); questEmoticonCheck lo lee via GOT 0x79494; en el port vive en ev->set (EventEnv) |
| 0x472b | - Grid de ocupantes ALTERNATIVO del board (questEmoticonCheck trig[1]==2 @0x24fc4 y searchDialogCheck sub==2: base 0x4727+4; sin check de u[0xa6] en questEmoticonCheck) |
| 0x1164fc | 0x794bc -> hardcoreMode @0x1164fc; 0x79324 -> currentFieldMap |
| 0x116508 | - EventEnv global usado por putEvent desde updateEventPlayTime @0x2771c (GOT 0x79420). ### 9.2 Layout del board (base `fieldMap **(0x116508)`) (+1) |
| 0x11bbec | 0x11bbec/0x10fb20 de la primera resolucion eran ERRONEOS por alinear pc): |
| 0x11bbf6 | - Slots: 0x79564 -> byte @0x11bbf6 (grupo de clase, s8); 0x79550 -> (+1) |
| 0x11bc09 | (s8)*0x11bc09[g]; si cls > 0x13 se usa la ultima entrada del grupo: (+1) |
| 0x11c440 | 5. Contador de repeticiones **@0x11c440** (slot 0x79d08) = `data[idx2]` (+2) |
| 0x11c444 | * en los globals 0x11c44c/0x11c444; aqui van en el state del llamador). (+3) |
| 0x11c44c | * en los globals 0x11c44c/0x11c444; aqui van en el state del llamador). (+2) |
| 0x11c470 | **@0x11c470** (slot 0x79ca0) = **timer universal** de la AI de boss (+6) |
| 0x11c56c | @0x10fdcd; 10 u16 de party exp @0x11c570/0x11c56c/0x11c59a/0x11c594/ |
| 0x11c570 | (10 u16 @0x11c570...) a 0, u[0x83] = 8, u[0x90] = 1. (+1) |
| 0x11c576 | 0x11c58e/0x11c588/0x11c57c/0x11c57a/0x11c578/0x11c576 (init -1 en |
| 0x11c578 | 0x11c58e/0x11c588/0x11c57c/0x11c57a/0x11c578/0x11c576 (init -1 en |
| 0x11c57a | 0x11c58e/0x11c588/0x11c57c/0x11c57a/0x11c578/0x11c576 (init -1 en |
| 0x11c57c | 0x11c58e/0x11c588/0x11c57c/0x11c57a/0x11c578/0x11c576 (init -1 en |
| 0x11c588 | 0x11c58e/0x11c588/0x11c57c/0x11c57a/0x11c578/0x11c576 (init -1 en |
| 0x11c58e | 0x11c58e/0x11c588/0x11c57c/0x11c57a/0x11c578/0x11c576 (init -1 en |
| 0x11c594 | @0x10fdcd; 10 u16 de party exp @0x11c570/0x11c56c/0x11c59a/0x11c594/ |
| 0x11c59a | @0x10fdcd; 10 u16 de party exp @0x11c570/0x11c56c/0x11c59a/0x11c594/ |
| 0x11c5ca | short logo_alpha;            /* 0x11c5ca (GOT 0x89658) */ |
| 0x11c5cc | uint8_t *tmp_img;            /* 0x11c5cc (GOT 0x8965c) */ |
| 0x11c62c | (17 imagenes), tabla = `*(ELF 0x11c62c)`, formato (0x7735a): (+4) |
| 0x11c670 | (`res/img/playing/playing_%d.png`, global 0x11c670) y tabla de efectos (+5) |
| 0x11c798 | openimgs_load(assets_root);          /* BG y Facebook (globals 0x11c798) */ (+1) |
| 0x79d30 | - slot GOT -> 0x11c8b4 struct cfg del 9-slice (drawGameUIBaseDialogueBox 0x6131c u214 / wrapper drawGameUIDialogueBox 0x618ac): campos +0/+4 src xy, +8/+0xc region src, +0x10/+0x14 tile, +0x18/+0x1c pasos de tiling, +0x20 u8 gate del FillBox central y 9o arg de DrawSubImage, +0x24 alpha (0xff/0xcc), +0x28 color (0/0x2d2e59) (contract_events 14.1). |
| 0x11c7b4 | - base_imgs[0] (u214): la skin de las cajas es *(0x11c7b4 + 8), pasada como img a drawGameUIBaseDialogueBox por el wrapper @0x6193c (ldr r2,[r2,#8]); fila existente documentaba el puntero base. (+1) |
| 0x11c7b4 | uint8_t *base0;              /* base_imgs[0] @0x11c7b4: skin de las cajas */ (+2) |
| 0x11c8b4 | * original es el global 0x11c8b4; aqui es local (un solo caso). */ u231: struct cfg del 9-slice UI base box (44 B, via slot 0x79d30): initUIBaseBox 0x60e90 la pone a 0 con memset(0x2c) en la cadena de init (initFunction 0x225b0 bl @0x22742); los draw la rellenan por copia antes de cada uso (contract_hud §5). (+1) u231 (global nueva): 0x10eb08 = valor del botón numérico presionado (int, .bss, slot 0x795e8): escritor setPressNumberButton 0x27d00; callers resetean a -1 (networkSendGiftKey @0x1f4fc OMITIDA, netInputPhoneNumberPopupTouch @0x27d82 OMITIDA, handleItemInvenPopup @0x3ea2a FALTANTE); lector sin identificar (pendiente). |
| 0x11e872 | getItemWeaponStyle, struct heroe 0x11e872 weapon@0x9f/shield@0xd4, (+1) |
| 0x12c320 | * play(0x19) con el mismo esquema sobre el latch 0x12c320 (el tipo |
| 0x12c420 | * 0x12c420, reset en frame_ac == 3. Resto de enemigos (a6 == 1): |
| 0x1c64c8 | (global ELF 0x1c64c8, via GOT slot 0x89E1C). drawMap la blitea con UN |
| 0x1da100 | - Shake: 0x100a0e (flag), 0x100a0f (amplitud, cap 2), 0x1da100 (signo). (+2) |
| 0x1dc178 | (color/alpha globales ELF 0x1dc178/0x1dc17c si el screen effect lo pide). (+1) |
| 0x1dc17c | (color/alpha globales ELF 0x1dc178/0x1dc17c si el screen effect lo pide). (+1) |
| 0x1dc180 | - si (w,h) fisico != view -> flag ELF 0x1dc180 = 1 (letterbox) y (+3) |
| 0x1dc184 | - ELF 0x1dc188 / 0x1dc184: **screen_offX/offY = render_w >> 1 / render_h >> 1**. (+4) |
| 0x1dc188 | - ELF 0x1dc188 / 0x1dc184: **screen_offX/offY = render_w >> 1 / render_h >> 1**. (+4) |
| 0x1dc18c | - ELF 0x1dc190 / 0x1dc18c: **W/H de render** (los que updateCamera usa como (+3) |
| 0x1dc190 | - ELF 0x1dc190 / 0x1dc18c: **W/H de render** (los que updateCamera usa como (+3) |
| 0x1dc194 | 0x1dc190 render_w, 0x1dc18c render_h, 0x1dc198/0x1dc194 viewport ideal, |
| 0x1dc198 | 0x1dc190 render_w, 0x1dc18c render_h, 0x1dc198/0x1dc194 viewport ideal, |
| 0x1dc19c | - ELF 0x1dc1a0 / 0x1dc19c: W/H fisicos (param_1/param_2, sin tocar). (+2) |
| 0x1dc1a0 | - ELF 0x1dc1a0 / 0x1dc19c: W/H fisicos (param_1/param_2, sin tocar). (+3) |
| 0x1dc1ac | - ELF 0x1019fc unit array (stride 0x1e0), 0x1dc1ac tabla de objetos (0x10/obj), (+1) |
| 0x1dc1b4 | - ELF 0x1dc1b8/0x1dc1b4 camara publicada para el resto del motor. (+1) |
| 0x1dc1b8 | - Antes de blitear, escribe camX_draw/camY_draw en globals ELF 0x1dc1b8 / (+1) |
| 0x1ec180 | (= Ghidra 0x1ec180-0x1ec1a0; misma zona que usa updateCamera): |
| 0x1ec184 | * contadores de pantalla (SCRWIDTH 0x1ec190, CX 0x1ec188, CY 0x1ec184) |
| 0x1ec188 | * contadores de pantalla (SCRWIDTH 0x1ec190, CX 0x1ec188, CY 0x1ec184) |
| 0x1ec18c | /* screenW/screenH 0x1ec190/0x1ec18c: ahora vienen del canvas dinamico |
| 0x1ec190 | * contadores de pantalla (SCRWIDTH 0x1ec190, CX 0x1ec188, CY 0x1ec184) (+1) |
| 0x1ec1a0 | (= Ghidra 0x1ec180-0x1ec1a0; misma zona que usa updateCamera): |
| 0x771ac | String rodata "New Boar King Spawned!": el bloque boss de getRewardFromTarget @0x50d9c lo pasa a setSimpleInfo @0x4bf24 (ldr r0, =0x771ac @0x51080). |
| 0x7788e | REWARD_B4_ITEMS @0x7788e (u16[8] = {0x284,0x28b,0x292,0x299,0x2a0,0x2a7,0x2ae,0x2b5}): rama B==4 del tail de getRewardFromTarget @0x51194 (GOT 0x798c8 via lit 0xfffff928). |
| 0x7789e | REWARD_B2_ITEMS @0x7789e (u16[10] = {0x310,0x310,0x31f,0x31f,0x314,0x314,0x311,0x311,0x311,0x31c}): rama *pTime<0 && B==2 @0x51200 (getRandom(10), >9 -> 0x311). |
| 0x7d01c | pTime (int, .data init 0x101d0, GOT 0x798c8): tail de getRewardFromTarget @0x511e0; si *pTime < 0 dropea item especial (B2_ITEMS/0x311) y lo resetea a 0x3840 (B==2) o 0x101d0 (resto), con 0x7530 si b2AltFlag != 0. |
| 0x7ed6e | REWARD_OPT_KIND @0x7ed6e (u8[2] = {0,1}): elige path A/B del kind 2 en el tail de getRewardFromTarget @0x513e4 (GOT 0xfffffc90 -> 0x79b24). |
| 0x7ed70 | REWARD_OPT_BASE @0x7ed70 (u16[8], filas (p1,p2) por type: {90,100},{70,30},{50,50},{50,100}): decide doble del kind 2 @0x51352/0x51374; segunda tasa = 100*p2/(100-p1) (__divsi3 @0x51370). |
| 0x7ed80 | REWARD_KIND_TAB @0x7ed80 (u8[6] = {0,1,2,3,4,5}): mapea el indice de la seleccion ponderada a kind @0x51318 (GOT 0x79b3c, lit 0xfffffc88). |
| 0x7ed86 | REWARD_WEIGHTS @0x7ed86 (0xc0 = 4 ventanas x 4 filas x 6 u16, fila suma 100): seleccion ponderada del tail @0x512e8; la ventana la da slot20 (B'0 -> +0x90, B'1 -> +0x30, B'2 -> +0x60, B'3 -> +0, GOT 0x79b30/0x79b2c/0x79b34/0x79b38) y la fila (s8)type*12. |
| 0x1062e8 | b2AltFlag (u8, GOT 0x7930c): si != 0, el reset de pTime en la rama B==2 del tail escribe 0x7530 en vez de 0x3840 (getRewardFromTarget @0x5123c). |
| 0x110006 | lastType (u8, GOT 0x79b28): el tail de getRewardFromTarget guarda (u8)type tras el switch de limites @0x512a6 (type 1/4 se reescriben a 1 antes). |
| 0x110a11 | bossFlagA (u8 = 0, GOT 0x79ad4): el bloque boss de getRewardFromTarget lo pone a 0 @0x50ff6. |
| 0x110a12 | bossFlagD (u8, GOT 0x798d8): el bloque boss lo pone a 0 @0x5106a (tras el jumptable o via bhi). |
| 0x110a18 | bossB (u16, write, GOT 0x798d4): jumptable del boss @0x51038 escribe {0x18,0x1a,0x16,0x1a,0x20,0x19} segun idx (wrap mod 6 de bossSeed). |
| 0x110a1a | bossA (u16, write, GOT 0x798d0): jumptable del boss escribe {0x16,0x19,0x1b,0x14,0x1b,0x26}. |
| 0x110a1c | bossSeed (u16, read/write, GOT 0x798cc): el bloque boss hace r4 = (u16)(bossSeed - 0xee + getRandom(4)) @0x50ffe, wrap -6 si (s16)>5, luego store (u16)(r4 + 0xef) y loop de spawns mientras (s8)(getRandom(4)+5) > (s16)r4. |
| 0x110a1e | b4State (u8, read, GOT 0x79598): rama B==4 del tail @0x51188; si (s8)==8 usa getRandom(8) como indice y suma 1 extra al item. |
| 0x110a0d | Byte de "accion/flag del heroe" (GOT 0x793a0): setUnitStatus @0x58df0 lo pone a 0 cuando el status es 4 u 0xb y isHeroUnit(u) @0x58d48 dice que es la unidad lider (0x58e2a..32). |
| 0x11019c | Buffer de setSimpleInfo (GOT 0x79a74, char[0x44+]): setSimpleInfo @0x4bf24 hace strcpy(buf, msg) (PLT 0x1ad28) y store de WORD 0x23 en buf+0x40 (buf[0x40]='#', [0x41..0x43]=0, 0x4bf34..36). |
| 0x11018e | Puntero global (int) que getCashDungeonPlayStruct @0x50d90 devuelve tal cual (ldr r0, [GOT 0x79b20]); la struct cash-dungeon real vive en 0x10e958 (ver kill.h). |
| 0x10e940 | Struct even-play-time 0x10e940 = {u8 flag; int ticks; u64 ms; int total} (GOT 0x7952c): endEvenPlayTime @0x261c8 hace st[0]=0 y *(int*)(st+4)=0 (0x261d0..d2); startEventPlayTime @0x261a8: st[0]=1, st[+4]=param, st[+0x10]=param, (u64)(st+8)=getCurrentMilliseconds @0x7c050; updateEventPlayTime @0x2771c: tick si elapsed>999 (lit 0x3e7), count--, al llegar a <=0: putEvent(*(GOT 0x79420)=0x116508, 2,0x10,0x12,0), end, *(u8*)getCashDungeonPlayStruct=0, *(u16*)*(GOT 0x7953c)=0. |
| 0x10eb14 | AREA struct del popup (u8[0x38], GOT 0x795d0): setPopupPos @0x277fc escribe 14 ints — [0x00]=H, [0x04]=V, [0x08]=H-0x78, [0x0c]=V-(param>>1), [0x10]=0xf0, [0x14]=param, [0x18]=H-0x28, [0x1c]=[0x24]=V-(param>>1)+param-0x21, [0x20]=H-0x50, [0x28]=H+0xf, [0x30]=0x50, [0x34]=0x16 (H/**(0x1ec188)**, V/**(0x1ec184)**; eventPopupTouch usa [0]..[0xc] como rect x0,y0,x1,y1). |
| 0x10eb4c | INFO struct del popup (GOT 0x795dc): [0x00] int p2 (str @0x2b348, antes de las validaciones); +0x04 char text[0x80] (len>0x80 -> early return de setPopupInfo @0x2b394); +0x84 int p4; +0x88 char text2[0x200] (len>0x200 -> early return); +0x288 s16 p5; setPopupType(param_6) al final (bl 0x29e14 @0x2b390). |
| 0x10eb0c | next-step byte (s8, GOT 0x795d8 = 0x10eb4c-0x40): setPopupNextStepType @0x277d8 (strb) / getPopupNextStepType @0x277e8 (ldrb+sxth). |
| 0x10edd8 | TYPE global del popup (int, GOT 0x795d4): setPopupType @0x29e14 lo escribe primero (str @0x29e22) y getPopupType @0x277c8 lo lee. u228: drawInGameBagButton 0x3ba68 lo compara == 0 (ldr @0x3bbe4 via slot 0x795d4) como gate del touch del aviso de mochila (solo cuando no hay popup activo; contract_hud §4). |
| 0x11c3fa | Byte borrado por setPopupType(0) (GOT 0x79698, strb r4 @0x29e94). |
| 0x1066f8 | draw_flag del popup (u8, GOT 0x79254): eventPopupKey @0x4b440 exige != 0 para procesar la tecla (ldrb @0x4b448). M3 unidad 2: inGameMenuCharInfoKey @0x30738 (ELF) lo usa como gate bKey (**slot, ldrb+cmp @0x30742..46; 0 -> epilogo). u219: itemSelectPopupKey 0x2db30 mismo gate @0x2db44..48. (+2) |
| 0x1066f4 | key global (int, GOT 0x79258): eventPopupKey acepta solo -5 (adds r1,r3,#5/beq @0x4b456) o 0x35. M3 unidad 2: inGameMenuCharInfoKey @0x30738 (ELF) lee keyCode (**slot, ldr @0x3074e): -1/0x32, -2/0x38, -3/0x34, -4/0x36, -5/0x35, -0x10/0x30. u219: itemSelectPopupKey 0x2db30 mismo switch @0x2db52..92. (+2) |
| 0x110afe | toast timer de quest (s16, GOT 0x79a34): eventPopupKey lo restaura a 0x14 si (s16)<0 (strh @0x4b482); ya conocido del cluster reward (arranque 0x110af8=1, 0x110afe=0x14). |
| 0x7775c | Puntero runtime a tabla de alturas de popup (GOT 0x7775c, NULL en reposo): setPopupType usa *(0x7775c)+0x28 como base de 4 bytes para tipos 0x17..0x1a (ldrb [r3,r2] @0x29e30); default 0xb4. |
| 0x1107fc | Anillo de params de alertas (u32[17], GOT 0x79a30 -> 0x1107fc; 0x1107fc+0x44 = 0x110840): putNewAlert @0x4b350 escribe params[idx] = p1 (str @0x4b362); isAlert @0x4b30c / nextAlert @0x4b3f0 lo pasan como arg2+p4 a setEventPopup @0x4af8c (bl @0x4b336/@0x4b428). |
| 0x110840 | Anillo de types de alertas (u8[17], GOT 0x79a2c -> 0x110840): putNewAlert escribe types[idx] = (u8)p2 (strb @0x4b36a); setEventPopup recibe (s8)types[idx] (ldrsb @0x4b32a/@0x4b41c). |
| 0x110854 | writeIdx del anillo de alertas (int, GOT 0x793c4 -> 0x110854): avanza putNewAlert con wrap >0x10 -> 0 (cmp #0x10/ble @0x4b370, str @0x4b376); 17 entradas (0..0x10). |
| 0x110858 | readIdx del anillo de alertas (int, GOT 0x793c0 -> 0x110858): nextAlert AVANZA siempre (aunque la cola este vacia) con wrap >0x10 -> 0 (0x4b3fa..04); isAlert compara readIdx != writeIdx SIN avanzar (cmp @0x4b320). |
| 0x110af8 | show_flag del quest book (s16, GOT 0x79808 -> 0x110af8): checkShowQuest @0x33dbc lo pone a 0 al entrar (strh @0x33dbe), 1 si el id esta en la tabla main (0x33dd4), 2 si esta en la side (0x33e0a). |
| 0x110afc | show_index del quest book (s16, GOT 0x79810): indice del record hallado ((u16)i, strh @0x33ddc/@0x33e12). |
| 0x110afa | show_value del quest book (s16, GOT 0x79814): main = *(u16*)(value_table + (s16)rec[4]*2) (0x33dec); side = *(u16*)(searchItemFromInven((s16)rec[2]) + 2) o 0 si NULL (0x33e2a/e). |
| 0xcb904 | Tabla main de quests (statica en ELF, *(GOT 0x7980c) = 0xcb904): 0x49 = 73 records de 8 bytes {s16 id; s16 x; s16 value_idx; s16 y}; primeros: {60,0xb4,0x24,0xf}, {61,0xb6,0x24,0xf}, {62,0xb7,0x24,0xf}, {63,0xb8,0x24,0xf}. |
| 0xcb820 | Tabla side de quests (statica, *(GOT 0x79818) = 0xcb820): 0x26 = 38 records de 6 bytes {s16 id; s16 item_id; s16 x}; primeros: {9,0x2d8,1}, {16,0x2d9,1}, {35,0x2de,1}, {46,0x2df,1}, {48,0x2e0,1}, {50,0x2e1,1}. |
| 0x110c6e | Tabla de valores u16 del quest book (.bss runtime, *(GOT 0x79498) = 0x110c6e): indexada por (s16)rec[4]*2 bytes en checkShowQuest. |
| 0x110b00 | Total de quests para getQuestList (s16, GOT 0x79424 -> 0x110b00; ldrsh @0x29938): limite del bucle (page*6 + k < total). |
| 0x110b02 | Tabla fuente u16 plana de getQuestList (.bss, *(GOT 0x79670) = 0x110b02): 6 u16 por pagina, out[k] = src[page*6+k]; out s16[6] @0x10edf4 (GOT 0x7966c) se rellena con 0xffff primero (0x2991e..28). |
| 0x10ede0 | Byte de confirmacion del questionPopup (u8, *(GOT 0x79238) = 0x10ede0): questionPopupKey @0x2b1f8 hace confirm ^= 1 con teclas 0x34/0x36/-3/-4 (eors/strb @0x2b23c..40) y confirm = 1 con 0x30/-0x10 tras setPopupType(0) (strb @0x2b25c). leftRightQuestionPopupKey @0x2b050 lo usa igual (toggle @0x2b094..98) y como selector de slot de wearItem (0 -> slot 3 @0x2b0be, 1 -> slot 4 @0x2b0de). Tienda unidad 3: handleShopPopup @ELF 0x37b5c lo lee como gate de salida del param 4 ((s8)*ptr != 0 -> return @0x37bb8; port/src/shop.c). u228: drawInGameBagButton 0x3ba68 lo escribe 0 tras el touch del aviso (strb r0(0) @0x3bc06 via slot 0x79238; contract_hud §4). |
| 0x10ea51 | Byte de sort para leftRightQuestionPopup (u8, *(GOT 0x796cc) = 0x10ea51): getSortIndex((s8)*ptr) (ldrsb @0x2b0b2, bl 0x630d4) alimenta el idx de wearItem @0x5fa70. Tienda unidad 3: handleShopPopup @ELF 0x37b5c lo usa como indice (s8) del item vendido (removeItemFromInvenUseIdx @0x37ce6) y del seleccionado en compra por inventario (id = (s16)((u16*)src)[(s8)*ptr] @0x37c2e; port/src/shop.c). |
| 0x11181c | Id del item a equipar del leftRightQuestionPopup (int, *(GOT 0x79318) = 0x11181c): ldr r4,[r2] @0x2b0ac -> wearItem(*(int*)0x11181c, sortIdx, 3/4). M3 unidad 2: inGameMenuCharInfoKey @0x30738 (ELF): base = *(0x11181c) (ldr @0x307ec), lider = *(int*)base (ldr r2,[r3] @0x307ec); pts = *(int*)(lider+0xc0) @0x307f0..f2. (+1) u222/u224: raíz con COUNT compartido de fabricación en *(u16)(base+0x90) (ldrh @0x2bc16); drawMakingItemPopup lo pasa a useItem como 2º arg y lee base+0x90 para el nivel del item nuevo. |
| 0x1d64c8 | Struct de tiempo "no touch" de red (puntero en *(GOT 0x79e1c) = 0x1d64c8): setNetNoTouchTime @0x6b0e4 hace now = getCurrentMilliseconds @0x6c050 y str r0,[r3]; str r1,[r3,#4] (dword de 8 bytes, secs+nanos). cashItemPayquestionPopupKey @0x2042c lo llama como side-effect tras el gate (bl 0x6b0e4 @0x2043c). |
| 0x11c670 | Struct runtime de popups de imagen (puntero en *(GOT 0x792d4) = 0x11c670): drawImagePopup @0x2797c lee *(int*)(main+0x8c) y *(int*)(main+0xac) (ldr [r3,#0x8c] @0x279fe, adds r4,#0xac @0x27a16) como handles de imagen para GRP_DrawImage; +0xac solo se usa cuando p5 == 2000. Forja u16: drawForgeEquipCraft @ELF 0x389c8 usa +0x8c (imagen del detalle @0x38c3c), +0xc0 (imagen inferior @0x38d0c) y +0xcc (candado de filas bloqueadas @0x38bd4). (+2) |
| 0x11c5ec | Array de punteros a imagen del drawImagePopup (puntero en *(GOT 0x792dc) = 0x11c5ec): img = arr[(s8)entry[8]] con ldr [r1,r3] y r1 = idx<<2 @0x27a40..42; alimenta GRP_DrawSubImage (sp[0] y r2... r3 del call @0x27a5e). |
| 0xeeaf0 | Tabla de animaciones del drawImagePopup (puntero en *(GOT 0x792e0) = 0xeeaf0): entry = table + p5*9 (lsls/adds @0x27a2a..32); entry[3] (s8) * 0x12 = offset de subimagen (muls @0x27a52), entry[8] (s8) = indice en el array 0x11c5ec (ldrsb @0x27a3a). (+1) u224: es la MISMA tabla ITEM_DATA de items (stride 9): drawMakingItemPopup indexa por ID de item (icono aleatorio @0x2bb14-3a con entry[3] (s8) ×0x12 como offset vertical, y (s8)entry[1] como tipo para putItemToInven/getItemStrColor). |
| 0x10eb0d | Byte de processing type (u8, *(GOT 0x795e4) = 0x10eb0d, vecino del next-step 0x10eb0c): setProcessingType @0x27c10 hace strb r0,[r3]; initPopupInfo @0x2cb30 lo pone a 0 (bl 0x27c10 @0x2cb74). (+1) u224: drawMakingItemPopup lo lee DOS veces como selector de fabricación (ldrsb @0x2babe y @0x2bb88): 0=cristal (ids 0x284..0x2bb), 1=arma (0..0x13d), 2=defensa (0x13e..0x1d5), 3=accesorio (0x1d6..0x23a); sel==1 salta el bloque de nivel; sel==−1/otros → r6=0. |
| 0x10eac0 | Buffer borrado por initPopupInfo (0x18 bytes, *(GOT 0x79648) = 0x10eac0): memset(...,0,0x18) @0x2cb5a. Solo escritura conocida: el memset. |
| 0x10ea9c | Buffer borrado por initPopupInfo (0x24 bytes, *(GOT 0x7964c) = 0x10ea9c): memset(...,0,0x24) @0x2cb68. Solo escritura conocida: el memset. |
| 0x106700 | Flag de tecla presionada (s8, *(GOT 0x7940c) = 0x106700): keyPressed2 @0x22b20 lo lee con extension de signo (lsls/asrs 0x18 @0x22b2a..2c) y si != 0 y el game status (**(GOT 0x793d0) = 0x106758) == 2 llama gamePlayingKeyPressed(*(int*)*(GOT 0x79410) = 0x1066fc) (bl 0x4f75c). |
| 0x1066eb | Flag de tecla soltada (u8, *(GOT 0x79414) = 0x1066eb): keyReleased2 @0x22b58 lo usa de gate, llama gamePlayingKeyReleased(*(int*)*(GOT 0x79418) = 0x10674c) (bl 0x47274) si status == 2, y SIEMPRE lo borra a 0 despues del gate (strb @0x22b80). u28 A2: mismo almacen reutilizado como array de precios int del gemShop (gemShopTouch @0x3fe44: ldr [r0,r3] @0x3fee8 con r0 = sel*4, base = *(GOT 0x79414); en BSS, sin contenido en file). (+1) |
| 0x110ae8 | u28 A2: gemas/money del jugador (*(GOT 0x79400) -> 0x110ae8; gemShopTouch @0x3fe44 ldr r4,[r3] @0x3fedc; save.h ya lo tenia como **gem_ref de saveGemData). (+1) u228: drawInGameBagButton 0x3ba68 lo compara > 8 (cmp @0x3bbdc via slot 0x79400) para elegir el texto del popup de aviso (KEY_STR_2033 @0x7652f si > 8, si no KEY_STR_2034 @0x7653c; contract_hud §4). |
| 0x7cda0 | u28 A2: tabla .rodata de 6 punteros a class names Java (0x7593a/0x75958/0x75976/0x75994/0x759b2/0x759d1, "com.oddyarts.aur*"); gemShopTouch la copia a stack (ldm/stm @0x3fe66-70) y pasa strs[sel] al helper JNI 0x1c8c4. (+1) |
| 0x7cdb8 | u28 A2: byte B de request de compra del gemShop (.data, 0xff en file; GOT 0x79884): gemShopTouch @0x3fe44 lo lee como (s8) (@0x3ff54), decide (2 -> setGamePlayStatus(2)+setGameStatusGamePlaying(A); 4 -> setGamePlayStatus(4)+changeInGameMenu(A,1)) y lo resetea a 0xff con A (@0x3ffa6-aa). (+1) |
| 0x7cdb9 | u28 A2: byte A de request de compra del gemShop (.data, 0xff en file; GOT 0x79888): leido como (s8) @0x3ff4c; ambos -1 -> setGamePlayStatus(2)+setGameStatusGamePlaying(1); A == 5 (con B == 2) -> setUnitStatus(*(GOT 0x79318), 4) @0x3ff8e. (+1) |
| 0x106758 | Game status (int, **(GOT 0x793d0) = 0x106758): keyPressed2/keyReleased2 solo actuan si == 2 (juego en curso); setGameStatusGamePlaying es hook en popup.c (bl 0x4a8c4 @0x4b46e). |
| 0x1ec184 | screen_b (int, doble indireccion *(0x79214) @0x2781e..20): V para setPopupPos. Tienda unidad 2: shopTouch @ELF 0x37510 la lee como V del rect salir (0x3793a, via 0x79214) y del yv de scrolls con isPad (@0x37966..6c); port/src/shop.c. Forja u16: drawForgeEquipCraft dibuja el detalle bloqueado (KEY_STR_191) en y = *(0x79214) via W@0x38dba-be (ldrsh doble indireccion), igual que ccp_ybase del port. (+2) |
| 0x1ec188 | screen_a (int, doble indireccion *(0x79210) @0x2780e..10): H para setPopupPos. Tienda unidad 2: shopTouch @ELF 0x37510 la lee como H @0x37558 (rects 1/2 @0x37570/0x3763c y r0 de buttonInfoWindowTouch2 @0x37aa8); port/src/shop.c. |
| 0x00ffffff | Sentinel DAT_00068ec8 (word crudo @0x58ec8 = ff ff ff 00): setUnitStatus lo escribe en u[0xcc] cuando el status 5 apaga un bit & 0xb9, y status 0x2d compara u[0xcc] contra el para restaurar u[0xc9]=0. |
| 0x781ec | - `.got` (sh_addr=0x791ec, sh_offset=0x781ec) y `.data` (sh_addr=0x7a000, |
| 0x78df0 | * Fuente: extracted/pdc/setUnitStatus.c (Ghidra 0x78df0 -> ELF 0x68df0), |
| 0x78ecc | * updateUnitActionCount.c (0x78ecc -> 0x68ecc), spawnBossMonster.c |
| 0x79000 | sh_offset=0x79000) tienen `file_off = vaddr - 0x1000`; `.bss` (addr |
| 0x791ec | - `.got` (sh_addr=0x791ec, sh_offset=0x781ec) y `.data` (sh_addr=0x7a000, |
| 0x79240 | *   GRP_SetScale(n) @0x79240: factor = n*0.1 + 1.0 (DAT_00079268 = 0.1f). (+4) |
| 0x79268 | (constante del pool 0x79268 = 0x3dcccccd = 0.1f). |
| 0x792bc | forja u15: struct GRP de la forja (GOT 0x792bc); drawForgeCrystalCraft lee +0x10 (tira de puntos, DrawSubImage @0x38622/e6), +0x98 (flecha scroll- @0x386f8/704) y +0x9c (flecha scroll+ @0x3870a/714) como ids de imagen. Forja u16: drawForgeEquipCraft lee los mismos +0x10/+0x98/+0x9c (puntos @0x38de0-38e12 con 6 iteraciones cmp #6 @0x38e18, flechas @0x38e30/40). (+2) |
| 0x7928c | /* GRP_SetScaleType(0): no-op efectivo (GRP_getScaleType @0x7928c sin |
| 0x792e0 | *   type = (u8)ITEM_DATA[id*9 + 0]        (slot GOT 0x792e0) |
| 0x79300 | forja u15: textos de descripcion del crystal-craft (GOT 0x79300), stride 0x99, index = id2 > 0x283 ? id2-0x284 : 0 (cmp/ble @0x385ae-b2, adds -0x284 @0x385b4-6); drawSimpleText(txt, split+0x1e,0x6e,0xb4,5,0,0xbdb6ce) bl 0x622ac @0x385d6. (+1) |
| 0x79318 | @0xc378e (120 x 0x10, u16@+4 = nivel extra en maptype 1); 0x79318 -> (+1) |
| 0x79324 | 0x794bc -> hardcoreMode @0x1164fc; 0x79324 -> currentFieldMap |
| 0x79328 | @0x110efe; 0x79328 -> nextFieldMap @0x110efc; 0x79520 -> tmpElement |
| 0x79370 | *   GRP_FillBox @0x79370: mode 0 = rect entero, mode 1 = 3 rects con bordes (+4) |
| 0x793b8 | maptype 6); 0x793b8 -> ptr runtime @0x110864 (copia viva de CHAR_DATA, |
| 0x79468 | /* GRP_DrawBox @0x79468 (case 1 del jumptable). */ |
| 0x794bc | 0x794bc -> hardcoreMode @0x1164fc; 0x79324 -> currentFieldMap |
| 0x79508 | 0x79508 -> MAP_DATA @0xbe2d6 (278 x 0x24: +0 maptype s16, +8 nivel, |
| 0x79510 | - Puntero estático @ELF `0x79510` (Ghidra `0x89510`) → tabla @ELF |
| 0x79514 | 0x79514/0x79518 apuntan a .bss, arrays runtime). (+1) |
| 0x79518 | 0x79514/0x79518 apuntan a .bss, arrays runtime). (+1) |
| 0x7951c | * (0x101 records @ELF 0xc2f5c via slot GOT 0x7951c); (+3) |
| 0x79520 | @0x110efe; 0x79328 -> nextFieldMap @0x110efc; 0x79520 -> tmpElement |
| 0x79550 | - Slots: 0x79564 -> byte @0x11bbf6 (grupo de clase, s8); 0x79550 -> |
| 0x79564 | - Slots: 0x79564 -> byte @0x11bbf6 (grupo de clase, s8); 0x79550 -> |
| 0x7956c | bytes @0x11bc09 (clase por grupo, s8); 0x7956c -> BLADE_DUNGEON_DATA |
| 0x79614 | Forja u6/u16: resultados u8[0x22] de checkCraftAlchemy (GOT 0x79614): getCheckCraftAlchemy @ELF 0x284bc lee r3 = W@0x284c8 + 0x284c2 = 0x79614, retorno *(u8*)0x79614[idx] (ldr @0x284d2); drawForgeEquipCraft lo consulta por fila abierta @0x38bae (==0 -> SetColor 0xaaaaaa); port shop_get_check_craft_alchemy (s->al_check). (+1) |
| 0x79618 | Forja u6/u16: tabla de recetas alchemy/equip (GOT 0x79618), 0x22 recetas x stride 0xe (7 u16); checkCraftAlchemy @0x284bc la indexa (slot via W@0x28490 = 0xfffff764 -> 0x79618); drawForgeEquipCraft lee receta con ldrh/ldrsh [cr + (base+i)*0xe] @0x38adc-f0 y [cr + (s8)cursor*0xe] @0x38c14-1e; port s->al_recipes (u16[0x22*7]). OJO: NO es 0x79610. (+1) |
| 0x79644 | Tienda u101: slot GOT con el puntero al string rodata "KEY_STR_1910" @0xb8b5c (leyenda fija del popup de borrado multiple); GL_DrawString(*(0x79644), split, ybase-0x19, 1) en drawDeleteMultiItemPopup @0x28ad8 (ldr r0,[r6,r3] @0x28bb0-2 con pool 0x28cc4 = -0x870; bl 0x6c414 @0x28bb6). El port lo pasa como literal "KEY_STR_1910" via ds_str. |
| 0x79640 | *   price = *(u32*)&ITEM_PRICE_DATA[id*4]  (slot GOT 0x79640) (+2) |
| 0x796ac | /* heroSel @0x10e998 (GOT 0x796ac), dialogImgNumber, tmpHeroUnit y los |
| 0x798dc | (u16)*(P+0x90), case 10 usa (s16)*(P+0x20)); 0x798dc -> waveLevel-add |
| 0x799b8 | - Slots: 0x799b8 -> CHAR_DATA @0x10049c (stride 0x1a: +0 kind u8, +2 u16 |
| 0x79784 | forja u15: strings de tipo del item (GOT 0x79784), stride 0x1d, index = (s8)ITEM_DATA[id2*9+0] (ldrsb @0x38598, muls 0x1d @0x3859e); GL_DrawString(tstr, split+0xd2,0x5a,2) @0x385aa. (+1) |
| 0x79a9c | 0x79a9c -> CLASS_BASE_STAT_DATA @0x100460 (consumidor localizado). |
| 0x79b98 | @0x110a14 (u16, maptype 5); 0x79b98 -> waveLevel @0x10fdbe (u16, |
| 0x79bb8 | - GOT slot 0x79bb8 -> 0xd91c8 = GRP_TABLE (258 filas x 0x1a, indexada por (s16)u[+2]): el tail de getRewardFromTarget lee +0 (V ajuste kind 2), +0xc (item kind 5) y +0xe (item kind 3) via GOT 0x799b8 (lit 0xfffffb04 @0x51482); otra referencia via 0x79bb8 (hero_skill_motion en pdc, revisar consumidor). (+1) |
| 0x79bf8 | - `skillDescTable` @ELF **0xd9a66** (slot 0x79bf8): entradas de 0x12=18 B; **u46** makeSkillEffect lee el p6 de createSkillObject como (s16)tbl[skill*0x12+0] (ldrsh @0x56d38) |
| 0x79c80 | - Se guarda en el global **byte @0x1109cc** (slot GOT 0x79c80) por el setter |
| 0x79ca0 | **@0x11c470** (slot 0x79ca0) = **timer universal** de la AI de boss |
| 0x79d08 | 5. Contador de repeticiones **@0x11c440** (slot 0x79d08) = `data[idx2]` |
| 0x79eb4 | Globales (slots GOT del binario; base r5 = 0x79eb4, pc SIN alinear — |
| 0x7a000 | - `.got` (sh_addr=0x791ec, sh_offset=0x781ec) y `.data` (sh_addr=0x7a000, |
| 0x7a00c | - `charImageDefine` @ELF 0x7a00c: array stride 0x16 (11 u16). (+1) |
| 0x7b8f8 | - `setPartyDefine` @ELF 0x7b8f8: array stride 0x14 (10 u16) indexado por (+1) |
| 0x7baf4 | * (ldrsh r0,[r6] + bl 0x7baf4), tanto en C==10 (0x36a68, (+2) |
| 0x7bb80 | /* decideRunByRandomRate @0x7bb80 (consume rand_less(10000) siempre). */ (+1) |
| 0x7bd74 | - UTIL_ByteToInt @0x7bd74 = BIG-endian 4 B; UTIL_ByteToShort @0x7bd9e = BIG-endian 2 B. |
| 0x7bd9e | - UTIL_ByteToInt @0x7bd74 = BIG-endian 4 B; UTIL_ByteToShort @0x7bd9e = BIG-endian 2 B. |
| 0x7bfc4 | beq -> liberar los 12 steps (free(cutSceneData[i]), 0x7bfc4 = free) y fin |
| 0x89250 | dependiente del tick global `*(ELF 0x89250)` y de la unidad jugador (+2) |
| 0x8925c | unsigned char cursor;        /* 0x10edf0 (GOT 0x8925c) */ |
| 0x89268 | \| 0x89268 \| kill_count_tbl[4] \| 0 \| addKill \| |
| 0x8926c | \| 0x8926c \| combo_max_tbl[4] \| 0 \| addHit \| |
| 0x892bc | uint8_t *load_img;           /* base_24, elem 24 de 0x11c7b4 (GOT 0x892bc) */ |
| 0x892e0 | \| 0x892e0 \| tbl9 (9 B por kind) \| 0 \| runtime \| |
| 0x89318 | - `isHeroUnit @0x68d48` = `u[0] == *(byte*)0x89318` — "es la unidad líder", (+3) |
| 0x89320 | \| 0x89320 \| leader-count \| 0 \| runtime \| |
| 0x89324 | * *(short*)(*(0x89324)) * 0x24 + MAP_DATA (*(0x89508)), short@+0 == 6 (+4) |
| 0x89328 | 2. paso 1: `loadMap(map, mapId, 1)` — llamada en 0x657c2 (map en global 0x89420, mapId short en 0x89328) |
| 0x89368 | **M2b unidad 1 (RESUELTO)**: combo_state_byte (8 = golpe en curso); gate principal de updateCombo @0x5be14 (`state == 8 \|\| *(0x89a6c) == 0`). |
| 0x8936c | **M2b unidad 1 (RESUELTO)**: combo_state2_byte; checkSpecialComboKey @0x5b87c lo pone a 8 cuando sword_queue (0x89370) != 0. |
| 0x89350 | (`drawObjectShadow(img, x, y-6)` si el byte global `*(ELF 0x89350) < 2`) |
| 0x89354 | \| 0x89354 \| gate dir \| 0 \| no encontrado \| |
| 0x89370 | (x e y, u16 c/u, máx 20 entradas, contador en `*(ELF 0x89370)`). (+1) |
| 0x89378 | \| 8 \| 0x3580e \| 0 \| dialogStore @0x893A4 = s3; completa + setGameStatusGamePlaying(2) @0x5a8c4 (el sistema de dialogo toma el control; al cerrar, el c |
| 0x893cc | int load_type;               /* 0x106750 (GOT 0x893cc) */ |
| 0x893d0 | int game_play_status;        /* 0x106758 (GOT 0x893d0) */ |
| 0x893d8 | unsigned char paso;          /* 0x10674c (GOT 0x893d8) */ |
| 0x893dc | unsigned char total;         /* 0x10674a (GOT 0x893dc) */ |
| 0x8941c | (Ghidra 0x8941c), que `drawMap` pinta 1:1 con la cámara. |
| 0x8940c | **M2b unidad 1 (RESUELTO)**: combo_key_gate (s8); checkSpecialComboKey: si sword_queue == 0 y keygate > 0 -> flag 0x89a64 = 1. |
| 0x89420 | (`base + v*0x10`, base = `*(ELF 0x89420)`): un struct compartido por (+1) |
| 0x89440 | **M2b unidad 1 (RESUELTO)**: combo_special_gate; updateCombo rama hero==2 (bit 2 fuera de 0x1b) y checkSpecialComboKey caso idx==2. |
| 0x8945c | (2 B **LE**); cursor y buffer en globals (buffer ptr = Ghidra 0x8945c). |
| 0x89460 | Globals (ancla Ghidra 0x89EB4): buffer del lector 0x8945C, cursor 0x89460, |
| 0x89480 | * flag @0x89480 este activo; el op6 @0x356cc lo anima. */ (+6) |
| 0x89484 | * @0x89484 = 0 negro via 0x7ce00, setAlpha nivel/255 via 0x7cda0, rect (+4) |
| 0x89488 | * 0x79370): alfa = nivel @0x89488 (0=visible, 0xff=negro). sub0 (dir 0) (+7) |
| 0x89490 | la tabla de direccion @0x89490 + updateCamera 0x34098) acaba en (+3) |
| 0x89494 | `eventos_base + i*0x100` (globals: base = `*(ELF 0x89494)`). (+1) |
| 0x894a4 | **M2b unidad 1 (RESUELTO)**: combo_idx (count de setCombo @0x5b76c column-major sobre tblA[hero + k*5]; fila tblB (cidx*5+hero)*10; entry de commonAct (cidx*5+hero)*0x58 + wcs). |
| 0x894a8 | **M2b unidad 1 (RESUELTO)**: combo_hero2 (s8); getNextComboType @0x5b6f0: fila tblD = hero2*5 + wcs. |
| 0x894c8 | **M2b unidad 1 (RESUELTO)**: combo_action_byte; rama líder de commonAct @0x64090 escribe la accion leida de tbl[(cidx*5+hero)*0x58 + wcs] (tabla @0x89b9c). |
| 0x894c4 | \| 0x894c4 \| counts[4] \| 0 \| addNewUnit \| |
| 0x89500 | \| `+0x519E` \| cámara X (short) — publicada al global 0x89500 \| |
| 0x89504 | \| `+0x51A0` \| cámara Y (short) — publicada al global 0x89504 \| |
| 0x89508 | * *(short*)(*(0x89324)) * 0x24 + MAP_DATA (*(0x89508)), short@+0 == 6 (+4) |
| 0x89510 | - Puntero estático @ELF `0x79510` (Ghidra `0x89510`) → tabla @ELF (+1) |
| 0x89514 | La celda 0xB7 usa los arrays en `*(ELF 0x89514)` / `*(ELF 0x89518)` (+1) |
| 0x89518 | La celda 0xB7 usa los arrays en `*(ELF 0x89514)` / `*(ELF 0x89518)` (+1) |
| 0x8951c | `base + 0xfffff660/64/68` (= 0x89514/0x89518/0x8951c Ghidra). **Los valores |
| 0x895c0 | /* esquiva derivada de buffs (unidad global 0x895c0 + tbl9); (+1) |
| 0x895cc | \| 0x895cc \| skill_use_tbl (0x62×0x1a, short@+4 = kind) \| 0 \| runtime \| |
| 0x89658 | short logo_alpha;            /* 0x11c5ca (GOT 0x89658) */ |
| 0x8965c | uint8_t *tmp_img;            /* 0x11c5cc (GOT 0x8965c) */ |
| 0x89660 | int counter;                 /* 0x10ede8 (GOT 0x89660) */ |
| 0x89698 | * pendiente 0x89698 no existe aqui: audio_play_bgm es sincrono. */ |
| 0x8969c | int game_menu_status;        /* 0x10edec (GOT 0x8969c) */ |
| 0x8980c | **tabla de quests bss** (puntero @0x8980c, la lee el op 2 y drawWarStat). |
| 0x89840 | * flags de buffer de dialogo 0x89844/0x89840 (loadDialogBuffer (+1) |
| 0x89844 | * flags de buffer de dialogo 0x89844/0x89840 (loadDialogBuffer (+1) |
| 0x898e0 | \| helmet +6  \| Ghidra 0x898e0 → .bss 0x10f82c \| 0x8993c → ELF 0x7cc67 (14 B) \| 0x7cc75 (u8×2) \| 40 \| |
| 0x898e8 | \| head +7    \| 0x898e8 → 0x10f750 \| 0x89938 → 0x7cbc2 (55 B) \| 0x7cbf9 (u8×2) \| 55 \| |
| 0x898f0 | \| body +8    \| 0x898f0 → 0x10f4a0 \| 0x89934 → 0x7c89e (116 B) \| 0x7c912 (u16×2, stride 4) \| 172 \| |
| 0x898f8 | \| sword +0xa \| 0x898f8 → 0x10f3ac \| 0x8994c → 0x7c7e7 (61 B) \| 0x7c824 (u8×2) \| 61 \| |
| 0x89900 | \| shield +0xb\| 0x89900 → 0x10f2f0 \| 0x89954 → 0x7c75a (47 B) \| 0x7c789 (u8×2) \| 47 \| |
| 0x89908 | \| armor +0xc \| 0x89908 → 0x10f1a4 \| 0x89940 → 0x7c67d (55 B) \| 0x7c6b4 (u8×2) \| 83 \| |
| 0x89910 | \| rh +0xd    \| 0x89910 → 0x10f0a8 \| 0x89950 → 0x7c5e6 (25 B) \| 0x7c5ff (u8×2) \| 63 \| |
| 0x89918 | \| lh +0xe    \| 0x89918 → 0x10efe8 \| 0x89958 → 0x7c572 (20 B) \| 0x7c586 (u8×2) \| 48 \| |
| 0x89920 | \| boots +0xf \| 0x89920 → 0x10ef30 \| 0x89944 → 0x7c504 (18 B) \| 0x7c516 (u8×2) \| 46 \| |
| 0x89928 | \| etc +0x10  \| 0x89928 → 0x10ee80 \| 0x89948 → 0x7c49c (16 B) \| 0x7c4ac (u8×2) \| 44 \| |
| 0x89934 | \| body +8    \| 0x898f0 → 0x10f4a0 \| 0x89934 → 0x7c89e (116 B) \| 0x7c912 (u16×2, stride 4) \| 172 \| |
| 0x89938 | \| head +7    \| 0x898e8 → 0x10f750 \| 0x89938 → 0x7cbc2 (55 B) \| 0x7cbf9 (u8×2) \| 55 \| |
| 0x8993c | \| helmet +6  \| Ghidra 0x898e0 → .bss 0x10f82c \| 0x8993c → ELF 0x7cc67 (14 B) \| 0x7cc75 (u8×2) \| 40 \| |
| 0x89940 | \| armor +0xc \| 0x89908 → 0x10f1a4 \| 0x89940 → 0x7c67d (55 B) \| 0x7c6b4 (u8×2) \| 83 \| |
| 0x89944 | \| boots +0xf \| 0x89920 → 0x10ef30 \| 0x89944 → 0x7c504 (18 B) \| 0x7c516 (u8×2) \| 46 \| |
| 0x89948 | \| etc +0x10  \| 0x89928 → 0x10ee80 \| 0x89948 → 0x7c49c (16 B) \| 0x7c4ac (u8×2) \| 44 \| |
| 0x8994c | \| sword +0xa \| 0x898f8 → 0x10f3ac \| 0x8994c → 0x7c7e7 (61 B) \| 0x7c824 (u8×2) \| 61 \| |
| 0x89950 | \| rh +0xd    \| 0x89910 → 0x10f0a8 \| 0x89950 → 0x7c5e6 (25 B) \| 0x7c5ff (u8×2) \| 63 \| |
| 0x89954 | \| shield +0xb\| 0x89900 → 0x10f2f0 \| 0x89954 → 0x7c75a (47 B) \| 0x7c789 (u8×2) \| 47 \| |
| 0x89958 | \| lh +0xe    \| 0x89918 → 0x10efe8 \| 0x89958 → 0x7c572 (20 B) \| 0x7c586 (u8×2) \| 48 \| |
| 0x8995c | - zorder_table confirmada: GOT 0x8995c → ELF 0x7cfac. (+1) |
| 0x8996c | - **Presentación (hooks)**: setDamagePrint pool 0x8996c (hook → HUD/CLI), (+2) |
| 0x899a0 | \| 0x899a0 \| boss_damage_status (4) \| 0 \| runtime \| |
| 0x899a4 | **M2b unidad 1 (RESUELTO)**: combo_hero_idx (s8); < 0 = setCombo/resetCombo no-op; bit 2 (fuera de mask 0x1b) = rama especial de updateCombo. |
| 0x899a8 | **M2b unidad 1 (RESUELTO)**: weapon_combo_short (s16); -1 = sin arma (rama líder no-op); setCombo escribe (s8)sum_b1; updateCombo lo incrementa por tick con gate. |
| 0x899b8 | \| 0x899b8 \| char_data ptr \| CHAR_DATA \| init \| |
| 0x89a40 | **M2b unidad 1 (RESUELTO)**: combo_hero_tbl; por hero idx, >= 0x80 = tecla especial disponible (checkSpecialComboKey/resetCombo escriben 0xff). |
| 0x89a44 | **M2b unidad 1 (RESUELTO)**: combo_tbl_c; estado por wcs, bit7 = cadena activa; getNextComboType escribe 0xff al consumir. |
| 0x89a48 | **M2b unidad 1 (RESUELTO)**: combo_cursor; cursor de tblD (stride 0x14), wrap contra limite (s8)tblA[fila]. |
| 0x89a4c | **M2b unidad 1 (RESUELTO)**: combo_tbl_d; fila (hero2*5+wcs)*0x14 en getNextComboType. |
| 0x89a50 | **M2b unidad 1 (RESUELTO)**: combo_tbl_a; costes/limites: setCombo columna hero stride 5, getNext fila hero*5+j. |
| 0x89a54 | **M2b unidad 1 (RESUELTO)**: combo_next_type_byte; setCombo escribe (u8)next; checkSpecialComboKey lo exige >= 0x80. |
| 0x89a58 | **M2b unidad 1 (RESUELTO)**: combo_tbl_b; fila (cidx*5+hero)*10, sumas excluyendo bit7 (sum_b1 exclusive / sum_b2 inclusive). |
| 0x89a5c | **M2b unidad 1 (RESUELTO)**: combo_delay_byte; cadencia escrita por setCombo (suma inclusiva), gate de updateCombo (s16@0xac < delay -> return). |
| 0x89a60 | **M2b unidad 1 (RESUELTO)**: combo_flag_89a60; updateCombo rama hero==2 la pone a 1; checkSpecialComboKey idx==2 la usa como valor de herotbl y resetCombo la borra. |
| 0x89a64 | **M2b unidad 1 (RESUELTO)**: combo_flag_89a64; keygate>0 la activa; updateCombo la consume antes de setCombo (mask & 0x1b). |
| 0x89a68 | **M2b unidad 1 (RESUELTO)**: combo_want_dir (s8); checkSpecialComboKey compara con dir del líder (u8@0x97 con signo). |
| 0x89a6c | **M2b unidad 1 (RESUELTO)**: combo_gate_89a6c; updateCombo entra con state==8 O gate==0 y la fuerza a 0. |
| 0x89a70 | sword_active (ptr a byte). **M2b unidad 2 (RESUELTO)**: hitWeaponAttack lee el arg de shootGrenade como (s8)**ptr; el port lo expone como env->sword_active. |
| 0x89a38 | **M2b unidad 3 (RESUELTO)**: ptr al array de misiles (15 slots x 10 shorts, 300 B); putMissile @0x5b4f8 escribe SIEMPRE el slot 0 (indice de searchMissileSlot ignorado). |
| 0x89b48 | **M2b unidad 2 (RESUELTO)**: ptr al mode-byte del CombatEnv (stat_pair_mode); hitWeaponAttack escribe `*ptr = (action == 1)`. |
| 0x89b9c | **M2b unidad 1 (RESUELTO)**: combo_action_tbl (ptr runtime); rama líder de commonAct: accion = tbl[(cidx*5+hero)*0x58 + wcs]; bit7 = rotar dir 4, valor = step px de moveMapSword. |
| 0x89ba0 | **M2b unidad 1 (RESUELTO)**: sword_trace_flag; traza de la espada activa (commonAct solo registra punto si == 0). |
| 0x89ba4 | **M2b unidad 1 (RESUELTO)**: sword_trace_dir (s8); dir registrada en la traza. |
| 0x89ba8 | **M2b unidad 1 (RESUELTO)**: sword_trace_x[10] (u16 px por punto, cap 10, guard cnt<9). |
| 0x89bac | **M2b unidad 1 (RESUELTO)**: sword_trace_cnt; action==0 la resetea a 0. |
| 0x89bb0 | **M2b unidad 1 (RESUELTO)**: sword_trace_y[10] (u16 py por punto). |
| 0x89b4c | **M2b unidad 2 (RESUELTO)**: tabla de área hero 0 (s8[7] por record: shape/mode2/mult/w/h/-/fly; índice (s8)next*7). |
| 0x89b50 | **M2b unidad 2 (RESUELTO)**: tabla de área hero 1 (s8[7], mismo layout). |
| 0x89b54 | **M2b unidad 2 (RESUELTO)**: tabla de área hero 3 (s8[7], mismo layout). |
| 0x89b58 | **M2b unidad 2 (RESUELTO)**: tabla de área hero 4 (s8[7], mismo layout). |
| 0x89b70 | **M2b unidad 2 (RESUELTO)**: tabla de acciones de hitWeaponAttack: action = (s8)tbl[(cidx*5+hero)*0x58 + wcs]; 0/1 = golpe (setea mode-byte), 2 = setShake (jt @0x6366e: hero0→(2,2), 1/3/4→(4,4), hero2→nada), <0 o >2 → return. |
| 0x89b74 | **M2b unidad 2 (RESUELTO)**: tabla de área hero 2 (s16, stride 0xe: shape/mode2/mult/w/h/-/fly en 0,2,4,6,8,0xc). |
| 0x89b78 | **M2b unidad 2 (RESUELTO)**: int escrito a 0x1081 cuando el hero 2 usa su tabla s16 @0x89b74. |
| 0x89c34 | \| 0x89c34/0x89c3c/0x89c44 \| kill_prev/flag_f/flag_10 \| 0 \| addKill \| |
| 0x89c38 | g_cenv.kill_streak = 1;   /* init del fichero (0x89c38) */ (+1) |
| 0x89c3c | \| 0x89c34/0x89c3c/0x89c44 \| kill_prev/flag_f/flag_10 \| 0 \| addKill \| |
| 0x89c44 | \| 0x89c34/0x89c3c/0x89c44 \| kill_prev/flag_f/flag_10 \| 0 \| addKill \| |
| 0x89c48 | \| 0x89c48/0x89c4c/0x89c50 \| combo counter/byte/max \| 0 \| addHit \| |
| 0x89c4c | \| 0x89c48/0x89c4c/0x89c50 \| combo counter/byte/max \| 0 \| addHit \| |
| 0x89c50 | \| 0x89c48/0x89c4c/0x89c50 \| combo counter/byte/max \| 0 \| addHit \| |
| 0x89c54 | \| 0x89c54/0x89c58 \| combo flag_f/flag_10 \| 0 \| addHit \| |
| 0x89c58 | \| 0x89c54/0x89c58 \| combo flag_f/flag_10 \| 0 \| addHit \| |
| 0x89c5c | \| 0x89250 / 0x89c5c \| hit_cur / hit_last \| 0 \| runtime \| |
| 0x895bc | **M2b u32 (RESUELTO)**: ptr a la tabla de blade (6 filas x 10 B: id s16 @2, tipo u16 @8); valor de fichero 0x100418 = BLADE_SUMMON_DATA (estatica, extraida en gamedata.h). |
| 0x895cc | **M2b u32 (RESUELTO)**: ptr a la tabla de skill types (filas de 0x1a B: tipo s8 @0, activo s16 @2, pasivo s16 @4, base s16 @6, s16 @8); valor de fichero 0xe339e = SKILL_DATA (98 filas x 0x1a, estatica, extraida en gamedata.h). |
| 0x897f0 | **M2b u32 (RESUELTO)**: ptr a la tabla activa de detail data (63 filas x 0xe B, getSkillDetailDataValue tipo 0: base*s16@6 + s16@8); valor de fichero 0xdd19e = ACTIVE_SKILL_DETAIL_DATA (estatica, extraida en gamedata.h). |
| 0x897f8 | **M2b u32 (RESUELTO)**: ptr a la tabla pasiva de detail data (35 filas x 5 B, tipo 1: base*s8@1 + s8@2); valor de fichero 0xdd0ee = PASSIVE_SKILL_DETAIL_DATA (estatica, extraida en gamedata.h). |
| 0x89550 | **M2b u32 (RESUELTO)**: ptr al array de niveles de blade (s8 por idx; lvl <= 0 -> getBladeDataValue devuelve -1); valor de fichero 0x11bc09 = bladeLevel, en .bss (runtime; NULL en rayapp = niveles al estado inicial). |
| 0x89c04 | **M2b u32 (RESUELTO)**: ptr al array de slots de blade (u8 idx*3+k; slot == 2 suma el bonus k); valor de fichero 0x7d434 = BLADE_DATA (18 B, estatica, extraida en gamedata.h). |
| 0x89590 | **M2b u32 (RESUELTO)**: ptr al array de bonuses de blade (s8 idx*3+k, se acumulan con &= 0xff por paso); valor de fichero 0x11bbf7 = bladePoints (18 B), en .bss (runtime; NULL en rayapp = bonus a 0). |
| 0x8956c | **M2b u30/u32 (RESUELTO)**: ptr a registros de blade por (skill,nivel): fila (0x14*idx + lvl - 1) x 0x10 B; tipo u16 @0xe usado por los casos 0-9 del dispatcher getBladeDataValue @0x6809c; valor de fichero 0xc378e = BLADE_DUNGEON_DATA (estatica, extraida en gamedata.h). |
| 0x8958c | **M2b u30/u32 (RESUELTO)**: ptr; byte 0 = (s8) id de skill para la recursion del caso 4 de getBladeDataValue ((s8)ptr[0] = 0xff -> -1); valor de fichero 0x7d808 = selectBlade (1 byte, estatica, extraida en gamedata.h). |
| 0x899b8 | **M2b u30/u32 (RESUELTO)**: ptr a sub-registros de blade (stride 0x1a, indexados por el id s16 de blade_tbl[idx*10+2]): +4 s16 (caso 6, clamp 0xc8) y +6 s16 (caso 7, clamp 0xf); valor de fichero 0x10049c = CHAR_DATA (estatica, extraida en gamedata.h). |
| 0x895ec | **A3 u33**: ptr a mySkillLevel @0x11c37f (98 B, .bss: nivel del jugador por skill id); usado por getActiveSkillRequireMp @0x675f0 (+0x4c) y getActiveSkillDetailDataTotalCounter @0x6772c (+0x4e). |
| 0x897ec | **A3 u33**: ptr a addSkillLevel @0x11c31d (98 B, .bss: nivel anadido por skill id); mismos usos que 0x895ec (la suma my+add alimenta getSkillDetailDataValue). |
| 0x89bcc | **A3 u33**: ptr a MOVING_SKILL_DATA @0xdd00c (130 B = 26 filas x 5, id s8 @0; estatica, extraida en gamedata.h); getMovingSkillIndex @0x66a04 busca el id y devuelve el indice o -1. **u46**: makeSkillEffect usa el byte @+3 de la fila del midx como flag de boomerang (== 2 -> setBoomerangInitPos; solo el skill 2 en la tabla real). |
| 0x894c4 | **A3 u34**: ptr a unitIndexCount @0x111818 (3 B, .bss: numero de unidades; byte 0 con signo); getBladeSkill @0x68608 exige (s8)*ptr > 1. |
| 0x89318 | **A3 u34**: ptr a unitIndex @0x11181c (480 B, .bss: array de punteros a unidad); getBladeSkill lee unitIndex[1] y de esa unidad el charIdx s16 @2. |
| 0x89eb4 | ## 5. Globals runtime (base GOT 0x89eb4, valores de fichero) (+2) |

## 2. Offsets de unidad (stride 0x1e0) citados en el port

Tabla completa con tipos: `docs/contract_unit.md` §2-4. Offsets citados en
codigo/docs con al menos una linea de evidencia:

| offset | evidencia |
|---|---|
| 0x00 | \| +0x00  \| u16    \| typeId / clase de dibujo                  \| |
| 0x02 | \| +0x02  \| u16    \| charIdx (índice en charImageDefine, stride 0x16) \| |
| 0x2 | \| 0 \| 0x35304 \| - \| seleccion de unidad: s3==0 -> primer isHeroUnit @0x68d48 en 0x28 unidades (stride 0x1e0); s3>0 -> (short)unit+0x2 == s3; no encont |
| 0x04 | \| +0x04  \| u16    \| setname (= charImageDefine[charIdx].u16[0]) \| |
| 0x06 | \| +0x06  \| u8     \| helmet image id (índice de traje)         \| |
| 0x07 | \| +0x07  \| u8     \| head image id                             \| |
| 0x08 | `status_96` en +0x08 (slot body del paperdoll) en vez de +0x96. Ahora |
| 0xa | (s8)MAP_DATA[map+8] normal / (s16)MAP_DATA[map+0xa]+0x46 hardcore, exp |
| 0x0a | \| +0x0a  \| u8     \| sword image id                            \| |
| 0xb | (signed char)u[0xb], (signed char)u[0xc], |
| 0x0b | \| +0x0b  \| u8     \| shield image id                           \| |
| 0xc | &instr[0].F (la tabla de records del mapa, 256 B/record, ncond en +0xc); |
| 0x0c | \| +0x0c  \| u8     \| armor image id                            \| |
| 0xd | (`1 <= tx <= w-2`, `1 <= ty <= h-2`). Resultado = `board[tx*0x33+ty+0xd] == 0` |
| 0x0d | \| +0x0d  \| u8     \| righthand image id                        \| |
| 0xe | (signed char)u[0xd], (signed char)u[0xe], |
| 0x0e | \| +0x0e  \| u8     \| lefthand image id                         \| |
| 0xf | (signed char)u[0xf], (signed char)u[0x10], |
| 0x0f | \| +0x0f  \| u8     \| boots image id                            \| |
| 0x10 | (signed char)u[0xf], (signed char)u[0x10], |
| 0x11 | -> u[0x11], +4 s16 -> u[0x18] y u[0x14]=cuadrado, +6 u16 -> u[0x83]); |
| 0x12 | #define MM_TILE 2          /* createDetailMiniMap(0): 9*0x12/-10 + 0x12 */ |
| 0x14 | * de CHAR_DATA (rec+0x14/0x16/0x18, byte bajo con signo, sin lookup de |
| 0x16 | +0xa s16, +0x16 u16 elemento normal, +0x18 u16 elemento hardcore); |
| 0x18 | *(int *)(u + 0x18) = v4; |
| 0x1a | case 2: draw_line(vp, mid_x, by + 0x1a, mid_x, by + 0x24); break; |
| 0x1b | \| 11 \| Opciones, guardar y cargar partida ausentes \| **GEOMETRIA 1:1 REAL (lote 2025-11-29, quejas: caja pequena/toggles enormes/superpuesto/KEYS inus |
| 0x1c | *(int *)(leader + 0x1c) = atoi(argv[3]); |
| 0x1d | * el id de particula iria a u[0x1dc]; el pool de particulas es deuda |
| 0x1e | *(unsigned short *)(target + 0x1e) = 0; |
| 0x1f | u[0x1f] = 0; |
| 0x20 | (u16)*(P+0x90), case 10 usa (s16)*(P+0x20)); 0x798dc -> waveLevel-add |
| 0x24 | *(int *)(leader + 0x24) = atoi(argv[5]); |
| 0x25 | op_imgex(emit, env->img_e0, x + 4, y + 0x25, 4, 7, 1); |
| 0x26 | case 10: draw_line(vp, bx + 0x18, by + 0x26, bx + 0x26, by + 0x18); break; |
| 0x28 | *(int *)(leader + 0x28) = atoi(argv[6]); |
| 0x2c | u[0x2c] = 0; |
| 0x2d | u[0x2d] = 0; |
| 0x2e | *(int *)(u + 0x1c) -= (int)u[0x2e]; |
| 0x30 | uitext_push(text, title, 0x1a + 0x30, 0x16 + 0xb, 4, OPT_COL_TITLE); |
| 0x31 | grp_draw_image_ex(vp, o1, w1, h1, vp->w / 2 + 0x31, vp->h / 2 - 2, 4); |
| 0x32 | /* flecha der (SCRWIDTH-0x4b, CY+0x32, 0x28, 0x28) */ |
| 0x33 | memset(grid, 0xff, (size_t)n_tiles * 0x33 + 0x33); |
| 0x34 | "resetMyStat fase A: u[0x34]=%d", lv); |
| 0x38 | *(int *)(u + 0x38) = 1; |
| 0x3c | *(int *)(u + 0x3c) = 1; |
| 0x40 | *(int *)(u + 0x40) = 1; |
| 0x44 | *(int *)(u + 0x44) = 0; |
| 0x46 | (s8)MAP_DATA[map+8] normal / (s16)MAP_DATA[map+0xa]+0x46 hardcore, exp |
| 0x48 | *(int *)(u + 0x48) = 0; |
| 0x4c | *(int *)(u + 0x4c) = 0; |
| 0x50 | * la lista de NPCs (unitIndex + 0x50, count = unit_counts[2]). */ |
| 0x54 | *(int *)(u + 0x54) = 0; |
| 0x58 | *(int *)(u + 0x58) = 0; |
| 0x5c | *(int *)(u + 0x5c) = 0; |
| 0x60 | *(int *)(u + 0x60) = 0; |
| 0x64 | *(unsigned short *)(u + 0x64) = 0; |
| 0x66 | * con putNewAlert((s8)(C+0x66), 0x11). */ |
| 0x68 | *(unsigned short *)(u + 0x68) = 0; |
| 0x6a | *(unsigned short *)(u + 0x6a) = 0; |
| 0x6c | (*(const unsigned char *)(leader + 0x6c) != 0) ? 0xc083ffu |
| 0x6e | /* confirm (SCRWIDTH-0xf0, CY+0x6e, 200, 0x20): dialogImgNumber=0 + |
| 0x70 | * confirma; u+0x70 era un campo distinto). El texto sale por |
| 0x73 | fill_box_alpha(vp, cx - 0x1e, cy + 0x73, 0x96, 0x14, 0x000000, 0x7d); |
| 0x74d76 | Tienda u102: string rodata "OK" dibujado por drawOkPopupBox @0x28580 via drawImageAlphabet bl 0x60998 @0x285ca (W 0x4c7b4 @0x285d8 + add r0,pc @0x285be, pc 0x285c2; args split, y+0x97, 1, 0, 1, 0, 0). El port lo pasa como literal "OK" via ds_image_alphabet. |
| 0x75 | uitext_push(text, "Switch to Detail Map", cx + 0x2d, cy + 0x75, 4, |
| 0x75dc4 | Tienda u100: string rodata ("KEY_STR_1911", borrado OK) pasada a setPopupInfo @0x2b334 por deleteMultiItemPopupKey @0x2c5e0 (add r2,pc @0x2c722 con 0x4969e del pool 0x2c768 + pc 0x2c726) y deleteMultiItemPopupTouch @0x2c770 (0x494f6 + pc 0x2c8ce @0x2c8ca-2); c = 0xfff9d7 (pools 0x2c76c/0x2c928), r0 = 0 (key) / res R4 (touch), r1 = -1 (rsbs), sp[0] = -1, sp[4] = 1. msg_1911 nuevo del port (port/src/shop.c). |
| 0x75ed2 | M3 unidad 2: string rodata ("KEY_STR_1955") pasada a setPopupInfo @0x3b334: add r2,pc @0x308aa con pool 0x30910 (0x45624 + 0x308ae = 0x75ed2); c = 0xfff9d7 (pool 0x30914), sp[0] = -1 (rsbs), sp[4] = 4. (+1) |

| 0x78 | *(unsigned short *)(u + 0x78) = 1; |
| 0x7a | *(unsigned short *)(u + 0x7a) = 1; |
| 0x7c | *(unsigned short *)(u + 0x7c) = 0; |
| 0x7e | *(unsigned short *)(u + 0x7e) = 0; |
| 0x80 | *(unsigned short *)(u + 0x80) = 0; |
| 0x82 | * 0x118); labels alineados a la izquierda, toggle centrado en +0x82/+0xf0, |
| 0x83 | ## 2. Velocidad real: `u[0x83]` px/frame |
| 0x84 | u[0x84] = 1; |
| 0x88 | *(int *)(leader + 0x88) = atoi(argv[7]); |
| 0x8c | *(int *)(leader + 0x8c) = atoi(argv[8]); |
| 0x90 | (10 u16 @0x11c570...) a 0, u[0x83] = 8, u[0x90] = 1. |
| 0x92 | &cenv, att, *(const short *)(att + 0x92), |
| 0x94 | (int)*(short *)(u + 0x94) / 0x12, u[0]); |
| 0x96 | ## 7. Bucle de AI — `updateBossUnit` @0x5cd68 (estados `unit[0x96]`) |
| 0x97 | (`back = getRotateDirection(u[0x97], 4)`, `dropUnit(board, px+dv[back]*18, |
| 0x98 | - `unit[0x98]` = **anim-set / skill-set actual** (lo escribe `useBossSkill` |
| 0x9a | \| 11 \| Opciones, guardar y cargar partida ausentes \| **GEOMETRIA 1:1 REAL (lote 2025-11-29, quejas: caja pequena/toggles enormes/superpuesto/KEYS inus |
| 0xa0 | * (+0xa0, counts[1]). Entradas de 4 B con el pool-idx (divergencia |
| 0xa1 | `u[0xa0] = u[0xa1] = 0`. |
| 0xa2 | *(short *)(u + 0xa2) = |
| 0xa4 | *(short *)(u + 0xa4) = (short)y; |
| 0xa6 | "d9 %d\n", i, u[0xd8], *(short *)(u + 0xa6), |
| 0xa7 | int status = (int16_t)(u[0xa6] \| (u[0xa7] << 8)); |
| 0xac | * frame = unit[0xac] (contador de frames del skill). */ |
| 0xae | *(unsigned short *)(u + 0xae) = (unsigned short)w10; |
| 0xb4 | *(short *)(u + 0xb4) = 0; |
| 0xb5 | *(short *)(u + 0xb5) = 0; |
| 0xb6 | (signed char)u[0xb6])); |
| 0xb7 | u[0xb7] = -1; |
| 0xb8 | *(unsigned short *)(target + 0xb8) = 6; |
| 0xbe | *(unsigned short *)(target + 0xbe) = |
| 0xc0 | *(int *)(u + 0xc0) = 0; |
| 0xc4 | *(int *)(u + 0xc4) = 0; |
| 0xc8 | u[0xc8] = 0xff; |
| 0xc9 | (signed char)u[0x12], u[0xc9], *(int *)(u + 0xcc), |
| 0xca | - `setUnitStatus @0x68df0` (estado 5, golpe): guarda modo/escala en +0xca/+0xd0 y |
| 0xcc | (signed char)u[0x12], u[0xc9], *(int *)(u + 0xcc), |
| 0xd0 | *(int *)(u + 0xcc) = *(int *)(u + 0xd0); |
| 0xd2 | p[2] = (uint8_t)((p[2] + 0xd2) / 2); p[3] = 0xff; |
| 0xd4 | * setEnemyUnitType, que pone u[0xd4] = 0xff). */ |
| 0xd5 | if (u[0xd5] < 0x80) { |
| 0xd6 | *(short *)(u + 0xd6) = -1; |
| 0xd7 | * box_x+0xd7, valor centrado en el mismo punto. Paginas PORT/KEYS |
| 0xd8 | "d9 %d\n", i, u[0xd8], *(short *)(u + 0xa6), |
| 0xd9 | *(short *)(u + 0x92), *(short *)(u + 0x94), u[0xd9]); |
| 0xda | u[0xda] = 0; |
| 0xdb | u[0xdb] = 0; |
| 0xdc | /* initUnitAllBuffInfo @0x569a0: 11 buffs usados (+0xdc), 6 summon (+0x160), |

## 3. Indice GOT por funcion (pdc -> slot DAT_)

Cada entrada `DAT_000xxx` de un pseudocodigo es un slot de GOT; el valor
cargado es el ancla/ptr de la seccion de globals de ese subsistema. Para
resolver una direccion real: leer la entrada .got del slot en el ELF y
sumar los offsets negativos del literal pool de la funcion.

| funcion (pdc) | slots usados |
|---|---|
| ACTION_ATTACK_commonAct | 0x000642 |
| BGM_GetSoundNumber | 0x0007c1 |
| BGM_SetSoundNumber | 0x0007c1 |
| GL_CopyScreen | 0x0007df, 0x0007e0 |
| GL_CreateDataMultiTextTexture | 0x0007cc |
| GL_CreateDataTextTexture | 0x0007cc |
| GL_CreateMultiTextTexture | 0x0007cb |
| GL_CreateSubTextureByImage | 0x0007ca, 0x0007cb |
| GL_CreateTextTexture | 0x0007cb |
| GL_DrawDataMultiString | 0x0007c7 |
| GL_DrawDataString | 0x0007c6 |
| GL_DrawLine | 0x0007cf |
| GL_DrawMultiString | 0x0007c5 |
| GL_DrawRect | 0x0007d0 |
| GL_DrawShadowImage | 0x0007e1 |
| GL_DrawShadowTexture | 0x0007da |
| GL_DrawString | 0x0007c4 |
| GL_DrawSubImage | 0x0007db |
| GL_DrawSubImageEX | 0x0007de |
| GL_DrawSubImageFull | 0x0007dc |
| GL_DrawTexture | 0x0007d2 |
| GL_DrawTextureEX | 0x0007d6, 0x0007d7, 0x0007d9 |
| GL_FillRect | 0x0007d1 |
| GL_FontInit | 0x0007c3 |
| GL_GetAlpha | 0x0007cd |
| GL_GetAlphaFloat | 0x0007cd |
| GL_GetColor | 0x0007ce |
| GL_GetFlipType | 0x0007ce |
| GL_GetFontName | 0x0007c3 |
| GL_GetFontSize | 0x0007c3 |
| GL_GetFontType | 0x0007c2 |
| GL_GetRotate | 0x0007ce |
| GL_GetScale | 0x0007ce |
| GL_GetSubStringWidth | 0x0007c3 |
| GL_GraphicInit | 0x0007c8 |
| GL_Init | 0x0007c8 |
| GL_MakeTexture | 0x0007ca |
| GL_ReleaseFont | 0x0007c2 |
| GL_SetAlpha | 0x0007cd |
| GL_SetClip | 0x0007cd |
| GL_SetColor | 0x0007ce |
| GL_SetCurrentBuffer | 0x0007e2 |
| GL_SetFlipType | 0x0007ce |
| GL_SetFontInfo | 0x0007c2 |
| GL_SetFontType | 0x0007c2 |
| GL_SetRotate | 0x0007ce |
| GL_SetScale | 0x0007ce |
| GRP_BufferEffect | 0x000799 |
| GRP_BufferEffectExceptImage | 0x0007a7 |
| GRP_BufferEffectUsingImage | 0x00079c, 0x0007a0 |
| GRP_DrawBufferAlpha | 0x0007a9 |
| GRP_Get16bitColor | 0x000792 |
| GRP_GetBufOPLevel | 0x000792 |
| GRP_GetBufferEffect | 0x000799 |
| GRP_GetScale | 0x000792 |
| GRP_GetTransparentColor | 0x000792 |
| GRP_Init | 0x000799 |
| GRP_ResetDrawPos | 0x000793 |
| GRP_Set16bitColor | 0x000792 |
| GRP_SetBufOPLevel | 0x000792 |
| GRP_SetBufferEffect | 0x000797 |
| GRP_SetScale | 0x000792 |
| GRP_SetScaleType | 0x000792 |
| GRP_SetTransparentColor | 0x000791 |
| GRP_getScaleType | 0x000792 |
| GameMainInit | 0x000330 |
| JNI_CreateANSIMultiTextImage | 0x0002bc |
| JNI_CreateANSITextImage | 0x0002bb |
| JNI_CreateBitmapImage | 0x0002cc |
| JNI_CreateDataImage | 0x0002b7 |
| JNI_CreateImage | 0x0002b5 |
| JNI_CreateSubImage | 0x0002b5 |
| JNI_CreateSubImageByImage | 0x0002b6 |
| JNI_CreateUTFMultiTextImage | 0x0002b8 |
| JNI_CreateUTFTextImage | 0x0002b7, 0x0002b8 |
| JNI_GetANSIMultiTextHeight | 0x0002bd |
| JNI_GetANSITextWidth | 0x0002bc |
| JNI_GetDataSize | 0x0002c3 |
| JNI_GetPhoneModel | 0x0002cb |
| JNI_GetPhoneNumber | 0x0002ca, 0x0002cb |
| JNI_GetResourceData | 0x0002bf, 0x0002c0 |
| JNI_GetResourceSize | 0x0002c0 |
| JNI_GetUTFMultiTextHeight | 0x0002ba |
| JNI_GetUTFTextWidth | 0x0002b9 |
| JNI_IsPlayingBGMSound | 0x0002c5 |
| JNI_LoadBGMResource | 0x0002c3, 0x0002c4 |
| JNI_LoadData | 0x0002c2 |
| JNI_PlayEffectSound | 0x0002c6 |
| JNI_ReleaseBGMResource | 0x0002c4 |
| JNI_RemoveData | 0x0002c2, 0x0002c3 |
| JNI_SaveData | 0x0002c1 |
| JNI_StartBGMSound | 0x0002c4 |
| JNI_StartVibrator | 0x0002c9 |
| JNI_StopAllEffectSound | 0x0002c6, 0x0002c7 |
| JNI_StopBGMSound | 0x0002c5 |
| JNI_StopVibrator | 0x0002ca |
| JNI_loadEffectSound | 0x0002c6 |
| Java_com_oddyarts_AurumBladeEXNative_Natives_nativeStart | 0x0002c8 |
| Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLInit | 0x0002b3 |
| Java_com_oddyarts_AurumBladeEXNative_Natives_ndkSurfaceChanged | 0x0002b3 |
| KStoJohabBytes | 0x00071e |
| KStoJohabUint16 | 0x00071e |
| LzmaDecode | 0x0007ac, 0x0007b0 |
| NET_CloseSocket | 0x0007e5 |
| NET_CloseSocket1 | 0x0007b2 |
| NET_InitNetwork | 0x0007e4 |
| NET_InitNetwork1 | 0x0007b0 |
| NET_ReadByteInfo | 0x0007e6 |
| NET_ReadData2 | 0x0007e9 |
| NET_ReadDataInfo | 0x0007e7 |
| NET_ReadIntInfo | 0x0007e6 |
| NET_ReadShortInfo | 0x0007e6 |
| NET_ReadStirngInfo | 0x0007e7 |
| NET_RunNetwork | 0x0007b3 |
| NET_TCPConnect | 0x0007e6 |
| NET_WriteByteInfo | 0x0007e6 |
| NET_WriteData2 | 0x0007e8 |
| NET_WriteDataInfo | 0x0007e7 |
| NET_WriteIntInfo | 0x0007e6 |
| NET_WriteShortInfo | 0x0007e6 |
| NET_WriteStringInfo | 0x0007e7 |
| PNG_Calculate_CRC | 0x0007bf |
| PNG_Make_CRC_Table | 0x0007be |
| _FINI_0 | 0x0002b0 |
| _INIT_0 | 0x00032f |
| addGem | 0x00059c |
| addHit | 0x0006b0 |
| addKill | 0x0006af |
| addNewUnit | 0x00056e |
| attackEnemyInCircle | 0x000632 |
| attackEnemyInRect | 0x000633, 0x000634 |
| attackEnemyUsingSkill | 0x000675 |
| bladeSimpleInfoKey | 0x00042d |
| bladeSimpleInfoTouch | 0x00042d |
| buttonInfoWindowKey | 0x000451 |
| buttonInfoWindowTouch | 0x0003db |
| buttonInfoWindowTouch2 | 0x00045a |
| buyMultiItemPopupKey | 0x0003c2 |
| buyMultiItemPopupTouch | 0x0003c5 |
| calcScaledSize | 0x0005fa |
| calculTextImage | 0x000724 |
| callBossReadyAttackEffect | 0x0006cb |
| callSystemPopup | 0x0002d0 |
| callWebBrowser | 0x0002cf |
| callWebView | 0x0002ce |
| canBossDamage | 0x000577 |
| canISave | 0x000446 |
| cashItemPayquestionPopupIphoneTouch | 0x0004fa, 0x0004fb |
| cashItemPayquestionPopupKey | 0x000304 |
| cashItemPayquestionPopupTouch | 0x000304 |
| cashShopTouch | 0x0004f3 |
| changeInGameMenu | 0x0003ce |
| changeWeaponPopupSelect | 0x0003cb |
| checkActivatedSkillBuff | 0x000678 |
| checkAndCreateArmor | 0x000541 |
| checkAndCreateBody | 0x00053b |
| checkAndCreateBoots | 0x000548 |
| checkAndCreateEtclayer | 0x00054a |
| checkAndCreateHead | 0x000539 |
| checkAndCreateHelmet | 0x000537 |
| checkAndCreateLefthand | 0x000545, 0x000546 |
| checkAndCreateRighthand | 0x000543 |
| checkAndCreateSetAndAnim | 0x00054d |
| checkAndCreateShield | 0x00053f |
| checkAndCreateSword | 0x00053d |
| checkAndDo | 0x0005eb |
| checkAndFreeArmor | 0x000541 |
| checkAndFreeBody | 0x00053b |
| checkAndFreeBoots | 0x000548 |
| checkAndFreeEtclayer | 0x00054a |
| checkAndFreeHead | 0x000539 |
| checkAndFreeHelmet | 0x000537 |
| checkAndFreeLefthand | 0x000546 |
| checkAndFreeRighthand | 0x000544 |
| checkAndFreeSetAndAnim | 0x00054d |
| checkAndFreeShield | 0x00053f |
| checkAndFreeSword | 0x00053d |
| checkAndRemoveWarUnitToTarget | 0x000570 |
| checkAutoLootItem | 0x0005f0 |
| checkBlockSocketItem | 0x000743 |
| checkCanUseSkillMap | 0x0005f4 |
| checkCashDugeonMap | 0x00035a |
| checkCraftAlchemy | 0x000384 |
| checkCraftCrystal | 0x000383 |
| checkDialogHeadAndEmoticon | 0x0005a4, 0x0005a6 |
| checkDropObjOk | 0x0005e0 |
| checkEmptySocketItem | 0x000743 |
| checkEquipGroupTypeItem | 0x0006d1 |
| checkEvent | 0x00034b, 0x00034d |
| checkFreePowerDungeon | 0x00059f |
| checkFullInven | 0x000751 |
| checkFullStashInven | 0x000756, 0x000757 |
| checkGatePos | 0x000574 |
| checkHaveEvent | 0x000346 |
| checkInvenItemUse | 0x0005f2 |
| checkLefthandEquipGroupTypeItem | 0x0006d1 |
| checkMonsterCostumeStatus | 0x00068d |
| checkMoreFieldSpawn | 0x000654, 0x000655, 0x000656, 0x000657 |
| checkNetworkStatus | 0x0002c7 |
| checkNewFreePowerDungeon | 0x00059f |
| checkNextFieldMovePos | 0x000345 |
| checkNpcBox | 0x000345 |
| checkOpenPackageItem | 0x000769 |
| checkPackageItem | 0x000766 |
| checkPositionMove | 0x000337 |
| checkPositionMoveBoss | 0x000338 |
| checkPositionMoveO | 0x000338 |
| checkQuestItemNum | 0x000736, 0x000737 |
| checkQuickSlotItem | 0x000399 |
| checkRegistQuickSlotSkill | 0x000399 |
| checkReturnKey | 0x00070b |
| checkRighthandEquipGroupTypeItem | 0x0006d1 |
| checkRunCutScene | 0x000352 |
| checkSaveFile | 0x000707 |
| checkShowQuest | 0x00043e |
| checkSpecialComboKey | 0x0005b9 |
| checkUseStatInit | 0x000736 |
| checkWearItem | 0x0003ba |
| checkWearItemInven | 0x000382 |
| clearAllDialogEmoticon | 0x0005a6 |
| clearDialogBuffer | 0x0005a7 |
| clearDialogVariable | 0x0005a0 |
| clearDropItem | 0x0005e0 |
| clearFieldAllUnit | 0x00057a |
| clearLocalBitmap | 0x0002b4 |
| clearMapTile | 0x000333 |
| clearMissile | 0x0005b4 |
| clearUnitPosition | 0x000336 |
| communityListKey | 0x0002d9 |
| communityListTouch | 0x0002d8 |
| controlCustomTouch | 0x000605 |
| copyReadBuffer | 0x0007b1 |
| craftItemPopupKey | 0x0003b2 |
| createAttackEffect | 0x000330 |
| createBackBuffer | 0x0007e3 |
| createCashDungeonStruct | 0x000309 |
| createCashItemListStruct | 0x0002fa |
| createDetailMiniMap | 0x000498, 0x00049a |
| createEffectObject | 0x00076c |
| createEventBoss | 0x0006c0 |
| createFullMap | 0x00049b |
| createPackageItemStruct | 0x0002fb |
| createParticleObject | 0x00077c |
| createSkillEffect | 0x00066c |
| createSkillObject | 0x0007b9 |
| createSkillScreenEffect | 0x00066b |
| createTempBuffer | 0x0007e3 |
| crystalEquipPopupSelect | 0x0003b8 |
| crystalEqupInvenQuestionPopupKey | 0x0003af |
| crystalEqupInvenQuestionPopupTouch | 0x0003ae |
| crystalExtractSelect | 0x0003b7 |
| cutSceneKey | 0x000572 |
| cutSceneTouch | 0x000572 |
| decideRunByRandomRate | 0x0007bb |
| deleteBackBuffer | 0x0007e1 |
| deleteGroupUnit | 0x000591 |
| deleteMovingEffectObject | 0x000670 |
| deleteMultiItemPopupKey | 0x0003c7 |
| deleteMultiItemPopupTouch | 0x0003c9 |
| deletePet | 0x0006bd |
| deleteTempBuffer | 0x0007e1 |
| deleteUnit | 0x000591 |
| destroyMonster | 0x000593 |
| dialogKeyPressed | 0x0005ac |
| dialogTouch | 0x0005ab |
| downloadSaveDataKey | 0x0002ec |
| downloadSaveDataTouch | 0x0002ec |
| dragGameTouchEvent | 0x00032d |
| dragTouchEvent | 0x000332 |
| drawAlphaUnit | 0x0006ca |
| drawBackAllEffect | 0x00078f |
| drawBackScreenEffect | 0x000779, 0x00077a |
| drawBasePopup | 0x0003b3 |
| drawBladeSimpleInfo | 0x00042b, 0x00042c |
| drawBossCanonBeam | 0x000776 |
| drawBossMardukBeam | 0x000777 |
| drawBossSkillLaser | 0x000776 |
| drawButtonInfoWindow | 0x00039c |
| drawButtonInfoWindow2 | 0x00039d, 0x00039e |
| drawBuyMultiItemPopup | 0x00038a |
| drawCancelButton | 0x00070c |
| drawCashItemPayQuestionPopup | 0x000302, 0x000303 |
| drawCashItemPayQuestionPopupIphone | 0x0004f7 |
| drawCashShop | 0x0004f2 |
| drawCharEquip | 0x000411 |
| drawCharInfoBox | 0x0003fb, 0x0003fc |
| drawCharString | 0x000725, 0x000726 |
| drawChars | 0x000721, 0x000722 |
| drawCommunityList | 0x0002d8 |
| drawControlCustom | 0x000602 |
| drawCraftCrystalPopup | 0x0003f8 |
| drawCraftItemPopup | 0x0003fa |
| drawCriticalPrint | 0x00058d |
| drawCrystalEqupInvenQuestionPopup | 0x000381 |
| drawCutScene | 0x000584 |
| drawDamagePrint | 0x00056a, 0x00056b |
| drawDarkBackground | 0x000502 |
| drawDeleteMultiItemPopup | 0x00038c |
| drawDetailMiniMap | 0x0004d4 |
| drawDetailMiniMap2 | 0x0004d7, 0x0004d8 |
| drawDialog | 0x0005af |
| drawDownArrow | 0x00070b |
| drawDownloadSaveData | 0x0002eb |
| drawDropItem | 0x0005ed |
| drawEmoticon | 0x00069a |
| drawEquipDetail | 0x000414, 0x000415 |
| drawForgeCrystalCraft | 0x000486, 0x000487 |
| drawForgeEquipCraft | 0x00048d, 0x00048e |
| drawForgeInchant | 0x000517, 0x000519, 0x00051a |
| drawForgeMelting | 0x000514, 0x000515 |
| drawForgeSoketting | 0x00051c, 0x00051d |
| drawFrontAllEffect | 0x00078e |
| drawFrontScreenEffect | 0x00077a |
| drawGage | 0x00049e |
| drawGameInfo | 0x0004eb |
| drawGameTitle | 0x000392 |
| drawGameUIActiveBox | 0x000718 |
| drawGameUIBaseDialogueBox | 0x000716 |
| drawGameUIBoardBox | 0x000718 |
| drawGameUIBox | 0x000717 |
| drawGameUICashItemBox | 0x0002ff |
| drawGameUICashItemBoxIphone | 0x0004f0 |
| drawGameUIDialogueBox | 0x000719 |
| drawGameUIGemItemBoxIphone | 0x0004fc |
| drawGameUIMapBox | 0x00071a |
| drawGameUISubjectBox | 0x00071c |
| drawGameUIWidthBox | 0x00071a |
| drawGemShop | 0x0004fe |
| drawGetGiftBox | 0x00071c |
| drawGold | 0x00040f |
| drawGrenade | 0x0005b6 |
| drawHPMPGage | 0x00057e |
| drawHeroBuffIcon | 0x00067f |
| drawHeroInfo | 0x0004b3, 0x0004b4, 0x0004b5 |
| drawImageAlphabet | 0x00070a |
| drawImageNumber | 0x000709 |
| drawImagePopup | 0x00037a |
| drawInGameBagButton | 0x0004bb, 0x0004bc |
| drawInGameMenuCharInfo | 0x0003ff, 0x000400, 0x000401, 0x000404, 0x000407 |
| drawInGameMenuEquipItem | 0x000417 |
| drawInGameMenuHelp | 0x0004ec |
| drawInGameMenuInventory | 0x00041e, 0x00041f |
| drawInGameMenuLostMemory | 0x0004d0 |
| drawInGameMenuQuestBook | 0x000444, 0x000445 |
| drawInGameMenuSelect | 0x000507 |
| drawInGameMenuSetSystem | 0x000520 |
| drawInGameMenuSkillTree | 0x000437, 0x00043b, 0x00043c |
| drawInGameMenuStash | 0x0004c3 |
| drawItemSelectPopup | 0x000422 |
| drawItemSelectPopup2 | 0x000426 |
| drawItemSimpleInfo | 0x0003e3, 0x0003e4, 0x0003e7, 0x0003e9 |
| drawItemSimpleInfo2 | 0x0003ec, 0x0003ed, 0x0003f0, 0x0003f2, 0x0003f3 |
| drawItemSimpleInfoUsingItemId | 0x0003f5 |
| drawItemSimpleInfoUsingItemIdForCraft | 0x0003f6 |
| drawItemTmpInven | 0x000421, 0x000422 |
| drawItemTmpInven2 | 0x000425 |
| drawKeyInfo | 0x0004d3 |
| drawKill | 0x0006b1 |
| drawLaserEffect | 0x000775 |
| drawLeftArrow | 0x00070a |
| drawLeftRightQuestionPopup | 0x000380 |
| drawLoadGame | 0x0004af |
| drawLoadStatus | 0x00032a, 0x00032b |
| drawMainMenu | 0x000394 |
| drawMainMenuBG | 0x000393 |
| drawMainMenuHelp | 0x0004ee |
| drawMainMenuOption | 0x0003d9 |
| drawMakingItemPopup | 0x0003bc, 0x0003bd |
| drawMap | 0x00033e |
| drawMapBoard | 0x000494 |
| drawMapBox | 0x000493 |
| drawMapObject | 0x000563, 0x000566 |
| drawMiniMap | 0x000511 |
| drawMissile | 0x0005b6 |
| drawMonsterBuffIcon | 0x000680 |
| drawMutiBoxPopup | 0x000379 |
| drawMyInventory | 0x000419, 0x00041c |
| drawMyInventoryOnMenu | 0x00041d |
| drawMyRankingInfo | 0x0002e1, 0x0002e2 |
| drawMyStashInven | 0x0004be, 0x0004c0 |
| drawNPCName | 0x000580, 0x000581 |
| drawNetInputPhoneNumberPopup | 0x0004ea |
| drawNetNoticePopup | 0x0002d5, 0x0002d6 |
| drawNetProcessPopup | 0x0002d2 |
| drawNetSendGiftSelectInvenPopup | 0x00037e |
| drawNetworkCashShop | 0x000306 |
| drawNetworkGetGift | 0x0002f8, 0x0002f9 |
| drawNetworkGiftMenu | 0x0002ed |
| drawNetworkMenu | 0x0002da |
| drawNetworkSendGift | 0x0002f3 |
| drawNewGame | 0x0004b0 |
| drawNormalSizeUnit | 0x000550, 0x000554 |
| drawObjectAnimation | 0x00055f |
| drawOddyArtsLogo | 0x00038e |
| drawOkPopupBox | 0x000385 |
| drawOptionData | 0x000396 |
| drawParticleObject | 0x00078e |
| drawPowerDungeonMenu | 0x000504, 0x000505 |
| drawProcessItem | 0x0004a1, 0x0004a4, 0x0004a5, 0x0004a7 |
| drawProcessingAni | 0x00071d |
| drawProcessingPopup | 0x00037c |
| drawPublishLogo | 0x0003a7 |
| drawQuestionPopup | 0x00037b |
| drawQuickSlot | 0x0004e1, 0x0004e3 |
| drawQuickSlot4iPad | 0x0004db, 0x0004dd |
| drawQuickSlotPopup | 0x0004e4 |
| drawRankingInfo | 0x000398, 0x000399 |
| drawRedRushBeam | 0x000771 |
| drawRightArrow | 0x00070b |
| drawSaveSlot | 0x0004ae |
| drawScalingUnit | 0x000557, 0x00055b |
| drawSelectHero | 0x00050c |
| drawSellMultiItemPopup | 0x000388 |
| drawServerRankingInfo | 0x0002e6 |
| drawSetDungeonMenu | 0x000503 |
| drawShadow | 0x000570 |
| drawShop | 0x00046c, 0x00046e |
| drawShopInventory | 0x000466, 0x000468, 0x000469 |
| drawSimpleInfoAni | 0x0005bf |
| drawSimplePopup | 0x000379 |
| drawSkillSimpleInfo | 0x000430, 0x000433 |
| drawSmokeAnimation | 0x000560 |
| drawStatUpgrade | 0x00040c |
| drawTextImage | 0x000723 |
| drawTouchEffect | 0x00032e |
| drawUDCursor | 0x00070c |
| drawUnit | 0x0006ca |
| drawUnitEffect | 0x0006b7, 0x0006b8 |
| drawUnitHalo | 0x00056f |
| drawUnitImg | 0x000708 |
| drawUpArrow | 0x00070b |
| drawUploadSaveData | 0x0002e8, 0x0002e9 |
| drawViolence | 0x0003a8 |
| drawVirtualPad | 0x0005f8 |
| drawVirtualPad4iPad | 0x0005fd, 0x0005fe |
| drawWarStat | 0x0005c2, 0x0005c5, 0x0005c8, 0x0005cb, 0x0005cd |
| drawWarpGate | 0x00050a |
| drawYellowFocusBeam | 0x000772 |
| dropUnit | 0x00033b |
| dropValidCheck | 0x0005e2 |
| elementDamage | 0x000576 |
| encapData | 0x0005cd |
| endEvenPlayTime | 0x000361 |
| equipSetItemTypeCount | 0x00075d |
| equiplimitvalue | 0x00076b |
| eventGateCheck | 0x000347 |
| eventPopupKey | 0x0005b4 |
| fakeSaveGemData | 0x00059d |
| fieldKeyPressed | 0x0005f7 |
| flyMeToTheMoon | 0x000579 |
| forgeCrystalCraftKey | 0x000488 |
| forgeCrystalCraftTouch | 0x000489 |
| forgeEnchantKey | 0x00047e, 0x00047f |
| forgeEnchantTouch | 0x000480, 0x000481 |
| forgeEquipCraftKey | 0x00048f |
| forgeEquipCraftTouch | 0x000491 |
| forgeMeltingKey | 0x000491 |
| forgeMeltingTouch | 0x000492 |
| forgeSokettingKey | 0x000481 |
| forgeSokettingTouch | 0x000482 |
| freeAllEffectImages | 0x00076e |
| freeAllParticleImages | 0x00077d |
| freeAttackEffectImages | 0x000770 |
| freeCashDungeonInfo | 0x000362 |
| freeCashDungeonStruct | 0x000308 |
| freeCashItemListStruct | 0x0002f9 |
| freeCombatEffectImgs | 0x000704, 0x000705 |
| freeCutSceneImage | 0x000572 |
| freeDialogHeadImg | 0x0005a0 |
| freeEffectImage | 0x00076e |
| freeEffectImagesByEffectType | 0x000770 |
| freeEffectObjectUsingIndex | 0x00076b |
| freeEmoticonImgs | 0x000705 |
| freeItemIconImgs | 0x000705 |
| freeMyAnim | 0x000691 |
| freeMyArmor | 0x000691 |
| freeMyBody | 0x000690 |
| freeMyBoots | 0x000692 |
| freeMyEtclayer | 0x000697 |
| freeMyHead | 0x00068f |
| freeMyHelmet | 0x00068f |
| freeMyLefthand | 0x000692 |
| freeMyRighthand | 0x000691 |
| freeMyShield | 0x000690 |
| freeMySword | 0x000690 |
| freeObject | 0x000573 |
| freeOpenImgs | 0x000703 |
| freePackageItemStruct | 0x0002fb |
| freeParticleObjectUsingIndex | 0x00077c |
| freePigDungeonInfo | 0x000362 |
| freePlayingImgs | 0x000704 |
| freeSkillIconImgs | 0x000706 |
| freeTmpImgs | 0x000706 |
| freeTmpItemInven | 0x000739 |
| gameMenuPaint | 0x000523 |
| gamePlayingKeyReleased | 0x000572 |
| gamePlayingPaint | 0x000662 |
| gamePlayingPressTouch | 0x000608 |
| gamePlayingPressTouch4iPad | 0x00060c |
| gamePlayingReleaseTouch | 0x000608, 0x000609 |
| gamePlayingReleaseTouch4iPad | 0x00060d |
| gameTitleKey | 0x0003a4 |
| gatherOverlapItem | 0x00075a |
| gemShopTouch | 0x0004ff, 0x000500 |
| getActionPopupType | 0x00039b |
| getActiveSkillDetailDataIndex | 0x000669 |
| getActiveSkillDetailDataTotalCounter | 0x000677 |
| getActiveSkillRequireMp | 0x000676 |
| getAutoLootState | 0x0005ee |
| getBladeDataValue | 0x000683, 0x000684 |
| getBladeSkill | 0x000686 |
| getBladeSkillValue | 0x000685 |
| getBodyCostumeImgIdx | 0x000699 |
| getBossDataValue | 0x0006bf |
| getBossSkillMotionAnimNumber | 0x0006c2 |
| getBossSkillReadyMotionAnimNumber | 0x0006c1 |
| getBossStatusGuardOff | 0x0006c0 |
| getBoxUIInfo | 0x00038c |
| getButtonInfoIndex | 0x00039b |
| getButtonUIInfo | 0x00038d |
| getCashDungeonMapIndex | 0x00035a |
| getCashDungeonMonsterTotalCount | 0x00035b |
| getCashDungeonPlayStruct | 0x00060d |
| getCashDungeonTempStruct | 0x000309 |
| getCashItemID | 0x0002fb |
| getCashItemListTempStruct | 0x0002fa |
| getCharSetType | 0x0006b3 |
| getCheckCraftAlchemy | 0x000384 |
| getCheckCraftCrystal | 0x000383 |
| getColotInt | 0x0007cb |
| getCostumeImgNo | 0x000699 |
| getCrystalSocketCount | 0x000743 |
| getCurrentMilliseconds | 0x0007c0 |
| getCurrentSkillCount | 0x0007b9 |
| getCurrentTime | 0x00057d |
| getCurrentWeaponType | 0x0006b4 |
| getDeadServerTime | 0x0007b1 |
| getDeviceType | 0x0007c0 |
| getDrawEventTime | 0x000377 |
| getDrawItemInfoStartY | 0x0003cb |
| getDrawItemInfoStartY2 | 0x0003d9 |
| getDropItem | 0x0005e9 |
| getEffectObjectUsingIndex | 0x00076b |
| getEffectTotalFrame | 0x00076b |
| getEnemyType | 0x0006b4 |
| getEquipGroupItemId | 0x00074d |
| getEquipItemPosFromInvenItem | 0x000739 |
| getEquipItemWithEnemyLevel | 0x00074c |
| getEventPlayTime | 0x000377 |
| getEventTotalPlayTime | 0x000377 |
| getExp | 0x0006fd |
| getFPSEnvP | 0x0002c9 |
| getFoodGroupItemId | 0x00073b |
| getGameReadyStatus | 0x00057a |
| getGameServiceType | 0x000701 |
| getGetGiftListStruct | 0x0002f6 |
| getHeroSkillMotionAnimNumber | 0x00068d |
| getInvenCooltimeCounter | 0x0005f2 |
| getItemIdInShop | 0x00075e |
| getItemInfoTotalLine | 0x0003d9 |
| getItemInvenType | 0x000729 |
| getItemList | 0x000746, 0x000749, 0x00074a |
| getItemListFromData | 0x000739 |
| getItemSelectIndex | 0x000383 |
| getItemSellPrice | 0x00073b |
| getItemStrColor | 0x00039b |
| getItemUseDataIdx | 0x000731 |
| getItemUseDataType | 0x000731 |
| getItemWeaponStyle | 0x000738 |
| getLoadType | 0x000328 |
| getLocaleType | 0x0002cc |
| getLocalizedString | 0x0002cd |
| getLogoStatus | 0x00038d |
| getMachineInfoP | 0x0007b3 |
| getMainInvenItemIndex | 0x000383 |
| getMapParticleIndex | 0x00033b |
| getMeltingResultRate | 0x00075c, 0x00075d |
| getMeltingResutItemId | 0x00075d |
| getMiniDirectionOld | 0x00070d |
| getMovingSkillIndex | 0x00066a |
| getMultiObjectCount | 0x00066a |
| getNetConnectPointType | 0x0007b0 |
| getNetDelayTime | 0x0007b0 |
| getNetEmptyPacketSendTime | 0x0007b1 |
| getNetHandleResult | 0x0007b1 |
| getNetNoTouchTime | 0x0007b1 |
| getNetRankingStruct | 0x0002d3 |
| getNetworkP | 0x0007e3 |
| getNetworkStruct | 0x0007b0 |
| getNewAccessoryOpenCashBox | 0x00074f |
| getNewCrystalOpenCashBox | 0x00074d |
| getNewDefenseItemOpenCashBox | 0x00074f |
| getNewItem | 0x00074e |
| getNewWeaponOpenCashBox | 0x00074f |
| getNextComboType | 0x0005b7 |
| getNothingServerSaveData | 0x0002d3 |
| getNoticeIndex | 0x0002d4 |
| getNoticeTotalLineCount | 0x0002d5 |
| getPackageItemExplanation | 0x000768 |
| getPackageItemIndex | 0x000766 |
| getPackageItemTempStruct | 0x0002fb |
| getPassiveSkillDetailDataIndex | 0x00066a |
| getPhoneModel | 0x000701 |
| getPhoneNumber | 0x000701 |
| getPlusAbilityByBuf | 0x000680 |
| getPopupArea | 0x000377 |
| getPopupInfo | 0x000378 |
| getPopupNextStepType | 0x000377 |
| getPopupType | 0x000377 |
| getProcessTime | 0x00071d |
| getProcessingType | 0x00037c |
| getPstSkillObject | 0x0007b9 |
| getQuestList | 0x000399 |
| getRandom | 0x0007bb |
| getRegistExperience | 0x0002d3 |
| getResFileExt | 0x0007c2 |
| getResFileName | 0x0007c1 |
| getRewardFromTarget | 0x000610, 0x000613, 0x000614, 0x000615, 0x000616 |
| getScreenEffect | 0x000779 |
| getSelectIndex | 0x00038d |
| getSelectedButtonType | 0x00039b |
| getSendGiftInvenIndex | 0x0002ef |
| getSendGiftInvenType | 0x0002ef |
| getSendGiftItem | 0x0002f0 |
| getSendGiftPhoneNumber | 0x0002ef |
| getSendGiftPhoneNumberIndex | 0x0002ef |
| getSetBonusIdx | 0x00075d |
| getSetBonusValue | 0x000726 |
| getSetItemTypeId | 0x00073a |
| getSetNameDefineIdx | 0x0006c5, 0x0006c8 |
| getSimpleInfo | 0x0005bf |
| getSkillDetailDataValue | 0x000675 |
| getSkillObject | 0x0007b8 |
| getSortIndex | 0x000730 |
| getStartDataP | 0x0007b3 |
| getStatusValue | 0x000348 |
| getTouchEvent | 0x00032e |
| getUTFSTR | 0x0002be, 0x0002bf |
| getUnitAffectedBuffIndex | 0x00066a |
| getUnitFromPool | 0x00056d |
| getUnitUseBuffIndex | 0x00066a |
| getViewType | 0x000791 |
| getWallDirection | 0x00069c |
| getWeaponEffectDataIndex | 0x00076d |
| getWeaponItemType | 0x000738 |
| getWeaponStylePointIdx | 0x0006b8 |
| goBackTownHero | 0x00065f |
| gotoFaceBook | 0x0002cf |
| handleCashDungeonQuestion | 0x000313 |
| handleForge | 0x00051f |
| handleGameOverUseItem | 0x0005aa |
| handleItemInvenPopup | 0x0004e7, 0x0004e8 |
| handleLogo | 0x00038e |
| handleLootDropItem | 0x0005ea |
| handlePurchaseResultOK | 0x000332 |
| handlePutCouponItemToInven | 0x0002fa |
| handleReadData | 0x000316 |
| handleReadData1 | 0x0007b7 |
| handleRemoveDropItem | 0x0005ee |
| handleShopPopup | 0x00047d |
| hitSwordAttack | 0x000640 |
| hitTargetByLauncher | 0x000625 |
| hitWeaponAttack | 0x000636 |
| inGameMenuCharInfoKey | 0x000408, 0x000409 |
| inGameMenuCharInfoTouch | 0x000409 |
| inGameMenuEquipItemKey | 0x000459 |
| inGameMenuEquipItemTouch | 0x000461 |
| inGameMenuHelpKey | 0x000462 |
| inGameMenuHelpTouch | 0x000462, 0x000463 |
| inGameMenuItemInvenKey | 0x000456, 0x000457 |
| inGameMenuItemInvenTouch | 0x00045f, 0x000460 |
| inGameMenuLostMemoryKey | 0x0004d1 |
| inGameMenuLostMemoryTouch | 0x0004d2 |
| inGameMenuQuestBookKey | 0x000440, 0x000441 |
| inGameMenuQuestBookTouch | 0x00043d |
| inGameMenuSelectKey | 0x0004b7 |
| inGameMenuSelectTouch | 0x0004ba |
| inGameMenuSetSystemKey | 0x000447 |
| inGameMenuSetSystemTouch | 0x000446 |
| inGameMenuSkillTreeKey | 0x000454 |
| inGameMenuSkillTreeTouch | 0x00045c, 0x00045d |
| inGameMenuStashKey | 0x0004c6, 0x0004c7, 0x0004c8 |
| inGameMenuStashTouch | 0x0004cb, 0x0004cd |
| initAllPet | 0x0006b8 |
| initAllRankingScore | 0x0002dc |
| initCashDungeonMonsterCount | 0x00035b |
| initCashDungeonPlayStruct | 0x00060d |
| initCriticalPrint | 0x00056b |
| initDamagePrint | 0x00056b |
| initDefenseMode | 0x00063b |
| initDropItem | 0x0005ee |
| initEffectObject | 0x00077b |
| initEventBoss | 0x0006be |
| initFunction | 0x000327, 0x000328 |
| initGamePlaying | 0x000639, 0x00063a |
| initItemFunction | 0x000726 |
| initNetData | 0x0007b4 |
| initParticleEffectObject | 0x00077a |
| initPopupInfo | 0x0003cb |
| initRankingScore | 0x0002dd |
| initScreenSize | 0x0002b2 |
| initSendGiftPhoneNumber | 0x0002ef |
| initSkillObject | 0x0007b8 |
| initSound | 0x000689 |
| initTouchEvent | 0x00032e |
| initUIBaseBox | 0x00070e |
| initUsingCrystalSlotInfo | 0x000750 |
| initUtil_LIB | 0x0007be |
| isAlert | 0x0005b3 |
| isCardAll | 0x000750 |
| isHeroUnit | 0x00068d |
| isPad | 0x0007c0 |
| isRecipeAll | 0x00074f |
| isThisPortalUnit | 0x0006b8 |
| isThisTouchPhone | 0x000791 |
| itemSelectPopupKey | 0x0003dc |
| itemSelectPopupTouch | 0x0003de |
| itemSelectPopupTouch2 | 0x0003e0 |
| keyPressed2 | 0x00032b |
| keyReleased2 | 0x00032b |
| leftRightQuestionPopupKey | 0x0003b0, 0x0003b1 |
| leftRightQuestionPopupTouch | 0x0003b0 |
| levelUp | 0x0006fd |
| loadAllEffectImages | 0x00076d |
| loadAllParticleImages | 0x00077c |
| loadAttackEffectImages | 0x00076f |
| loadBaseImg | 0x000703 |
| loadCombatEffectImgs | 0x000704 |
| loadCutSceneImage | 0x000571 |
| loadData | 0x0005dc, 0x0005dd, 0x0005df, 0x0005e0 |
| loadDialogBuffer | 0x0005a8 |
| loadDialogHeadImg | 0x0005a0 |
| loadEffectImage | 0x00076c |
| loadEmoticonImgs | 0x000705 |
| loadEvent | 0x000345 |
| loadFieldEnemy | 0x00057a |
| loadGameKey | 0x0003b6 |
| loadGameTouch | 0x0003b4 |
| loadGemDataFromFile | 0x0005d5 |
| loadImageGameObject | 0x00055e |
| loadItemIconImgs | 0x000705 |
| loadJoypadFromFile | 0x00059f |
| loadList | 0x00059b, 0x00059c |
| loadMap | 0x00035e, 0x000361 |
| loadObject | 0x000573 |
| loadOpenImgs | 0x000703 |
| loadOption | 0x0005f1, 0x0005f2 |
| loadPlayingImgs | 0x000704 |
| loadSkillIconImgs | 0x000706 |
| loadTempGemFile | 0x0005d6 |
| loadTile | 0x000334, 0x000335 |
| mainMenuHelpKey | 0x0003a2 |
| mainMenuHelpTouch | 0x0003a3 |
| mainMenuKey | 0x0003a3 |
| mainMenuTouch | 0x0003a4 |
| makeDataPacket | 0x00030c, 0x00030f |
| makeDataPacket1 | 0x0007b6 |
| makeRecoverySaveData | 0x0002d4 |
| makeSkillEffect | 0x00066d |
| makeTempDataBuffer | 0x0007b2 |
| makeWriteDataBuffer | 0x0007b2 |
| mathCos | 0x0007bc |
| mathSin | 0x0007bc |
| miniMapKey | 0x00049d |
| miniMapTouch | 0x00049c |
| moveBoss2Target | 0x0006cc |
| moveFieldUnitToTarget | 0x0006a5 |
| moveItemInvenToStash | 0x000759 |
| moveItemShopToInven | 0x000756 |
| moveItemStashToInven | 0x000754 |
| moveMap | 0x00069f |
| moveMapP | 0x0006a1 |
| moveMapSword | 0x0006a2 |
| myRankingInfoKey | 0x000311 |
| myRankingInfoTouch | 0x0002e2 |
| netInputPhoneNumberPopupKey | 0x0003b1 |
| netInputPhoneNumberPopupTouch | 0x00037d |
| netNoticePopupKey | 0x0002d7 |
| netSendGiftSelectInvenPopupKey | 0x0003b1 |
| netSendGiftSelectInvenPopupTouch | 0x00037f |
| networkCashShopKey | 0x000308 |
| networkCashShopTouch | 0x000307 |
| networkGetGiftKey | 0x000310 |
| networkGetGiftTouch | 0x0002f9 |
| networkGiftMenuKey | 0x0002ee, 0x0002ef |
| networkGiftMenuTouch | 0x0002ee |
| networkMenuKey | 0x0002db |
| networkMenuTouch | 0x0002db |
| networkSendGiftKey | 0x0002f5, 0x0002f6 |
| networkSendGiftTouch | 0x0002f4 |
| newGameKey | 0x0003b7 |
| newGameMap | 0x000335 |
| newGameTouch | 0x0003b5 |
| newGameUnit | 0x00068c |
| nextAlert | 0x0005b4 |
| nextDialogSetting | 0x0005a7 |
| normalHitUnit | 0x00061b, 0x00061e, 0x000622, 0x000625 |
| openPaint | 0x00050f, 0x000510 |
| optionDataKey | 0x0003d7 |
| optionDataTouch | 0x0003d8 |
| paintGame | 0x000331 |
| paintGame2 | 0x00032f |
| play | 0x00068a |
| play2 | 0x00068c |
| portalVisitCheck | 0x00057a |
| powerDungeonMenuTouch | 0x000500 |
| pressGameTouchEvent | 0x00032d |
| pressTouchEvent | 0x000331 |
| pressTouchKeyEvent | 0x00032f |
| pushFootStep | 0x000351 |
| putEvent | 0x000346 |
| putItemToInven | 0x000753 |
| putMissile | 0x0005b5 |
| putNewAlert | 0x0005b3 |
| putPackageItemToInven | 0x00076a |
| putQuestReceiveData | 0x00056c |
| questEmoticonCheck | 0x000350 |
| questionPopupKey | 0x0003b2 |
| questionPopupTouch | 0x00037b |
| quickSlotPopupKey | 0x0003aa |
| quickSlotPopupTouch | 0x0003ac, 0x0003ad |
| rankingInfoTouch | 0x0003a1 |
| readDataBoolean | 0x00059c |
| readDataByte | 0x00059a |
| readDataInt | 0x00059a |
| readDataShort | 0x00059a |
| readDataString | 0x00059c |
| readyTouchPress | 0x00032d |
| releaseAllEffectObjects | 0x00076b |
| releaseAllParticleObjects | 0x00077c |
| releaseAllSkillObjects | 0x0007b9 |
| releaseGameTouchEvent | 0x00032e |
| releaseTouchEvent | 0x000331, 0x000332 |
| removeCopyItem | 0x00072f |
| removeItemFromInven | 0x000730 |
| removeItemFromInvenUseIdx | 0x000730 |
| removeQuestReceiveData | 0x00056c |
| removeShopItem | 0x000729 |
| removeStashItem | 0x000728 |
| removeUnitFromGroup | 0x00057d |
| removeUnitPosition | 0x000335 |
| requestPurchase | 0x0002c9 |
| resetCombo | 0x0005b9 |
| resetCutSceneAlphaEffect | 0x000566 |
| resetGrenade | 0x0005ba |
| resetJoyPad4iPad | 0x0005fb |
| resetJoyPadTouchdata4iPad | 0x0005fc |
| resetKill | 0x0006ae, 0x0006af |
| resetMapBoard | 0x000336 |
| resetMyMoney | 0x00070e |
| resetMyStat | 0x0006d4, 0x0006d8, 0x0006db, 0x0006dc, 0x0006e1, 0x0006e4, 0x0006e7, 0x0006e8, 0x0006e9, 0x0006ec, 0x0006f0, 0x0006f4, 0x0006f6, 0x0006f8 |
| resetSlotSum | 0x000385 |
| resetSlotSumItemId | 0x000385 |
| returnUnitToPool | 0x00056d |
| runCutScene | 0x000355, 0x000359, 0x00035a |
| runEvent | 0x000377 |
| runEventOneLine | 0x000376 |
| runNetwork | 0x0007b8 |
| runResult | 0x000365 |
| runSound | 0x00068b |
| runVib | 0x00070c, 0x00070d |
| saveData | 0x0005d2, 0x0005d4 |
| saveGemData2File | 0x0005ce |
| saveJoypad2File | 0x00059e |
| saveList | 0x000595, 0x000596 |
| saveOption | 0x000599, 0x00059a |
| saveTempGemFile | 0x0005ce, 0x0005cf |
| saveUseFreePowerDungeon | 0x0005a0 |
| searchAndSetEnemyTarget | 0x00057c |
| searchCloseTarget | 0x0005bb |
| searchCloseTargetInsideRange | 0x0005bd |
| searchDialogCheck | 0x00034e |
| searchItemFromInven | 0x000729 |
| searchItemFromStash | 0x000757 |
| searchMissileSlot | 0x0005b4 |
| searchSwordUnitAttack | 0x0005bf |
| searchUnit | 0x000592 |
| searchUnitByPos | 0x000592 |
| selectHeroTouch | 0x0004a9 |
| selectWeaponKey | 0x0004aa |
| sellMultiItemPopupKey | 0x0003be |
| sellMultiItemPopupTouch | 0x0003c0 |
| serverRankingInfoKey | 0x0002e7 |
| serverRankingInfoTouch | 0x0002e6 |
| setAllUnitPosition | 0x000575 |
| setAutoLootState | 0x0005ed |
| setBladeSkillEffect | 0x000685, 0x000686 |
| setBoomerangInitPos | 0x00066c |
| setBossDifficultiy | 0x0006c0 |
| setBossGuardOff | 0x0006bf |
| setBossNextPattern | 0x0006cc |
| setBossTargetArea | 0x0006cb |
| setBoxUIInfo | 0x00038c |
| setButtonInfoIndex | 0x00039b |
| setButtonUIBaseInfo | 0x00038d |
| setButtonUIInfoByBoxInfo | 0x00038d |
| setCamera | 0x000340 |
| setCanUseSkillMap | 0x0005f4 |
| setCombo | 0x0005b8 |
| setCriticalPrint | 0x00056b |
| setCutScene | 0x000352 |
| setDamagePrint | 0x000567 |
| setDeadServerTime | 0x0007b1 |
| setDeviceType | 0x0007c0 |
| setDrawItemInfoStartY | 0x00039e |
| setDrawItemInfoStartY2 | 0x0003cb |
| setDrawLimit | 0x00033f |
| setDropItem | 0x0005e7 |
| setDropItemForEquip | 0x0005e5, 0x0005e6 |
| setDungeonMenuTouch | 0x000501 |
| setEnemyUnitType | 0x000697 |
| setEventPopup | 0x0005b2, 0x0005b3 |
| setGamePlayStatus | 0x000328 |
| setGameReadyStatus | 0x000579 |
| setGameServiceType | 0x000701 |
| setGameSpeed | 0x0005f0 |
| setGameStatusGameMenu | 0x0003a0, 0x0003a1 |
| setGameStatusGamePlaying | 0x0005a9, 0x0005aa |
| setHeroCharSetNumber | 0x00056d |
| setHeroStartPos | 0x00068d |
| setInvenCooltimeCounter | 0x0005f2 |
| setInvenSameGroupTypeCooltime | 0x0005f3 |
| setItem | 0x000742 |
| setItemInfoTotalLine | 0x0003d9 |
| setItemLevel | 0x00073e, 0x000742 |
| setItemSelectIndex | 0x000383 |
| setLoadType | 0x000329 |
| setLocaleType | 0x0002ce |
| setLogoStatus | 0x00038d |
| setMapParticleIndex | 0x00033b |
| setMyRankingInfo | 0x0002df |
| setMyStat | 0x000700, 0x000701 |
| setNetConnectPointType | 0x0007b0 |
| setNetDelayTime | 0x0007b0 |
| setNetEmptyPacketSendTime | 0x0007b1 |
| setNetHandleResult | 0x0007b1 |
| setNetNoTouchTime | 0x0007b0 |
| setNetPopupDisConnect | 0x0002d3 |
| setNetPopupFailConnect | 0x0002d2 |
| setNewFreeMove | 0x000593, 0x000594 |
| setNewUnitAndItem | 0x0005d9 |
| setNothingServerSaveData | 0x0002d3 |
| setNoticeIndex | 0x0002d4 |
| setNoticeTotalLineCount | 0x0002d5 |
| setNpcUnitType | 0x000697 |
| setPackageItemInfoIphone | 0x000767 |
| setPopupInfo | 0x0003b3 |
| setPopupNextStepType | 0x000377 |
| setPopupPos | 0x000378 |
| setPopupType | 0x00039e |
| setPressNumberButton | 0x00037d |
| setProcessTime | 0x00071d |
| setProcessingCounter | 0x00037c |
| setProcessingType | 0x00037c |
| setQuickSlotSameGroupTypeCooltime | 0x0005f3 |
| setRegistExperience | 0x0002d3 |
| setRegistQuickSlotCooltime | 0x0005f3 |
| setScreenEffect | 0x000779 |
| setSecurityKey | 0x0002c7, 0x0002c8 |
| setSelectIndex | 0x00038d |
| setSelectedButtonType | 0x00039b |
| setSendGiftInvenIndex | 0x0002ef |
| setSendGiftInvenType | 0x0002ef |
| setSendGiftItem | 0x0002f0 |
| setSendGiftPhoneNumber | 0x0002ef |
| setSendSaveData | 0x0002d4 |
| setShake | 0x000581 |
| setSimpleInfo | 0x0005bf |
| setSkillAffectedBuff | 0x000679 |
| setSkillAllAffectedBuff | 0x00067b |
| setSkillBuff | 0x00067b |
| setSummonBuff | 0x000688 |
| setTouchPhone | 0x000791 |
| setUnitAttackDirection | 0x0005be |
| setUnitImageNumber | 0x000695, 0x000696 |
| setUnitMapObjPosition | 0x000336 |
| setUnitStatus | 0x00068e |
| setViewType | 0x000791 |
| setWeaponDamageEffect | 0x00058f |
| setWeaponEffectDataIndex | 0x00076d |
| settingDisplayTxt | 0x000590 |
| shareLoadData | 0x0005d7 |
| shareSaveData | 0x0005cf |
| shootGrenade | 0x0005bb |
| shopItemReset | 0x00075f |
| shopItemSet | 0x000763, 0x000765 |
| shopKey | 0x000471, 0x000472, 0x000474, 0x000475 |
| shopTouch | 0x000477, 0x000478, 0x00047b |
| showGemDataChangeWarning | 0x0007c0 |
| showHideObject | 0x00055e, 0x00055f |
| skillHitUnit | 0x000629, 0x00062d, 0x000630, 0x000631 |
| skipMakeEffect | 0x00066a |
| sortAllItemInven | 0x00075b |
| sortInventory | 0x00072c, 0x00072d |
| sortItemInven | 0x00075b |
| soundSetting | 0x000689 |
| spawnBossMonster | 0x0006cc |
| spawnMonster | 0x000593 |
| spawnMyUnit | 0x0006ba |
| specialFont | 0x00071e |
| startEventPlayTime | 0x000361 |
| startGameInit | 0x000329 |
| statUpgradeTouch | 0x00040e |
| stop | 0x00068b |
| stopVib | 0x00070c |
| stripItem | 0x0006fa |
| stripItemInven | 0x0006f9 |
| stuffPocketKey | 0x000427, 0x000428 |
| successSaveFileUpload | 0x0002dc |
| totalPopupKey | 0x0003b2 |
| unitWarMove | 0x00064a, 0x00064d, 0x00064f |
| updateAllEffectObject | 0x000771 |
| updateAllParticleObject | 0x000780 |
| updateAllPet | 0x0006ba |
| updateAllSkillObject | 0x0007ba |
| updateBaseMovingPos | 0x00066d |
| updateBossUnit | 0x0006d0 |
| updateCamera | 0x000343, 0x000344 |
| updateCashDungeonMonsterTotalCount | 0x00035b |
| updateChaseEnemyPos | 0x000671 |
| updateCombo | 0x0005be |
| updateCriticalPrint | 0x00056c |
| updateDamagePrint | 0x000567 |
| updateDrawWar | 0x0005f0 |
| updateEnemyParty | 0x000647, 0x000648 |
| updateEnemyUnitCommon | 0x000645, 0x000646, 0x000647 |
| updateEventPlayTime | 0x000377 |
| updateGame2 | 0x00032d |
| updateGamePlaying | 0x000659 |
| updateGolemCanonPos | 0x000673 |
| updateGrenade | 0x000627, 0x000628 |
| updateKill | 0x0006b0, 0x0006b1 |
| updateLoad | 0x00032c |
| updateMeteorPos | 0x000671 |
| updateMissile | 0x00063e, 0x00063f |
| updateMovingToEnemyPos | 0x00066f |
| updateOurLeader | 0x000651, 0x000652 |
| updateOurUnit | 0x0006bc, 0x0006bd |
| updateRandomRotationMovingPos | 0x000672 |
| updateRighthandRotationMovingPos | 0x00066e |
| updateScreenEffect | 0x000779 |
| updateShake | 0x00058f |
| updateShurikenAttakPos | 0x000673 |
| updateSkill | 0x00067d |
| updateStraightPauseMovingPos | 0x00066e |
| updateTimeCount | 0x00032d |
| updateTouchPressCounter | 0x00032e |
| updateUnitActionCount | 0x00068f |
| updateUnitMovingForward | 0x000670 |
| uploadSaveDataKey | 0x0002e9, 0x0002ea |
| uploadSaveDataTouch | 0x0002e9 |
| useBossSkill | 0x0006cd |
| useItem | 0x000734, 0x000735 |
| useSkill | 0x000677 |
| useSlot | 0x0005f5 |
| vib | 0x00070c |
| virtualPad4iPadTouch | 0x0005ff |
| virtualPadTouch | 0x0005fa |
| volumeDown | 0x000689 |
| volumeUp | 0x00068a |
| warKeyFire | 0x000579 |
| warpGateKey | 0x0004ab |
| warpGateTouch | 0x0004ad |
| wearItem | 0x0006fc |
| wearItemWithData | 0x000766 |
| writeDataBoolean | 0x000599 |
| writeDataByte | 0x000594 |
| writeDataInt | 0x000594 |
| writeDataLong | 0x000598 |
| writeDataNumberToString | 0x000596 |
| writeDataShort | 0x000594 |
| writeDataString | 0x00059c |

## Save/Load M8 (unidad 1, sesion BRAVO 2026-12-01/03)

| Dir | Significado |
|---|---|
| 0x7945c (Ghidra 0x8945c) | `int*` base del buffer de SERIALIZACION (saveData fija con malloc @0x5cfd8); writeData* escriben `*(buf + pos)`. Ver docs/contract_save.md §1. (+1) |
| 0x79460 (Ghidra 0x89460) | `int*` cursor de escritura de saveData (writeData* hacen `(*pos)++`; saveData lo inicia a 8 @0x5cfda). (+1) |
| 0x79824 (Ghidra 0x89824) | `int*` a tabla de 0x81 s16: ids donde NO se puede guardar; canISave @0x34614 la recorre (0x102 bytes) contra `*(s16*)*(0x79324)`. (+1) |
| 0x10e9d0 | (+2) u17 FORJA: slot de melting; getMeltingResultRate @0x65bf8 lee (s16)items_123b4a[(s8)*0x10e9d0*0x6a] (ldrsh @0x65c12, slot via GOT 0x79760). Escritor aun no resuelto (pantalla de melting). |
| 0x10ea40 | (+2) u18 FORJA: inGamePreStatus — estado de confirmacion del enchant en forgeEnchantKey @0x47d68/forgeEnchantTouch @0x47f40: (s8) 1 -> devolver item 0x11cc42 al equip 0x11e872[slot 0x10ea92] + changeInGameMenu(1,1); 2 -> moverlo a pagina 0 (0x123b4a, searchEmptyIdx) + changeInGameMenu(2,1); otro -> solo play(0x1c,0). Slots 0x796f8 (key pool 0x37f24, touch pool 0x3811c). |
| 0x10ea92 | (+2) u18 FORJA: slot de equip seleccionado (s8); forgeEnchantKey @0x47d68: dest = 0x11e872 + (s8)*0x10ea92*0x6a (ldrsb @0x37e5c, muls @0x37e60, slot 0x796e4) y 0x10ea3e = *0x10ea92 @0x37e9a-c. |
| 0x10ea54 | (+3) u18 FORJA: u16 escrito 0x84 al abrir el popup de enchant (strh @0x37e18 key / @0x37ff2 touch; slot 0x79734). Ya tenia fila del menu in-game (M3 unidad 1). |
| 0x106754 | (+2) u18 FORJA: u8 escrito 0 al abrir el popup de enchant (strb @0x37dca via slot 0x79838, tras 0x37e1a key / directo @0x37ff8 touch). |
| 0x11cc42 | (+2) u18 FORJA: item colocado en la forja (struct 0x6a): forgeEnchantKey/Touch leen id (s16)[0] (ldrsh @0x37e6e/0x37ec8/0x38064/0x380bc) y color (s8)[0x12] (ldrsb @0x37e72) y guard de nivel (s8)[0xc] > 0xe (ldrb @0x37df2/0x37fca -> setPopupInfo 0x76355/0x76387); memcpy(dest, 0x11cc42, 0x6a) blx 0x1ad04. Slot 0x79834. (+3) u23: drawForgeInchant @0x51504 la lee via el mismo slot 0x79834 @0x515e6-ec: id (s16)[0] para sel, (s8)[0xc], (s8)[0x12], (s16)[0x14]/[0x16] y nombre (+0x2a). |
| 0x11e872 | (+3) u18 FORJA: inventario de equip (records 0x6a) — destino del estado 1 del confirm (0x11e872 + (s8)*0x10ea92*0x6a, slot 0x795c0). Ya tenia fila (struct heroe). |
| 0x123b49 | (+2) u18 FORJA: count pagina 0 del inventario — incrementado en el estado 2 del confirm (ldrb/adds #1/strb @0x37ee2-6/0x380d6-a, slot 0x792e4 = ds_cnt_p0). (+1) u224: drawMakingItemPopup lo usa para localizar el record recién insertado: rec = 0x123b4a + 0x6a*((s8)*0x123b49 − 1) @0x2bbda-f4 (último de cat 0). |
| 0x10feec | u227/u228: estado de disparo de granada (struct, *(GOT 0x799ac) = 0x10feec): shootGrenade 0x4ba0c @0x4ba0c escribe [0]=gate one-shot, [2]=3, [3]=(s8)dir unidad, [4]/[5]=0xa, [6]=(u16)(x−0x14), [8]=(u16)(y−0x14), [0xa]/[0xc]=paso 0x90*dx/dy (tabla 0x7d8c0) + getfluctuantNumber(0x12), [0x16]=1, [0x18]=arg2, records B 0x24 en +0x0/+0x24 (+0x10/+0x12/+0x14 pos, +0x1c unidad, +0x20 raiz) y array A 0x24 en +0xe. Caller hitWeaponAttack @0x535de (PORTADA combat.h: shoot_grenade + setShake(4,4)). Updater de vuelo no localizado (HIPÓTESIS). |
| 0x10eb10 | u224/u228: contador de frames del popup de fabricación (int, *(GOT 0x795e0) = 0x10eb10): drawMakingItemPopup @0x2bb4c-50 lo incrementa cada frame y retorna mientras <= 0x1d; la completación del craft corre desde el frame 30. Escritor RESUELTO u228: setProcessingCounter 0x27c00 (8 hw: r3 = *(0x795e0); *r3 = r0) lo resetea a 0; callers drawMakingItemPopup @0x2bb66 (tras frame 29 → ciclo CADA 30 frames, quirk u224 corregido) y handleItemInvenPopup @0x3e722. |
| 0x10eafc | (+1) u26 A2: (s16) indice del item seleccionado del inventario principal — getMainInvenItemIndex @0x28334 devuelve (s16)*0x10eafc (ldrsh @0x2833c); lo leen crystalExtractSelect @0x2b758 y crystalEquipPopupSelect @0x2b7da via bl 0x28334. Global de BRAVO (B2): puntero 0x10eafc = inven_main_sel_ptr, portado en inventory.c; en shop.c hay definicion WEAK (fallback idx 0) para enlazar en solitario. |
| 0x1e8b04 | **u36 A3**: pool de objetos de skill (initSkillObject @0x7b838): *(GOT 0x89e38) -> 0x1e8b04, 50 records de 0x5c = 0x11f8 B (.bss); dword 0 del record = indice asignado o -1 libre; init hace memset 0 + dword0 = -1. getSkillObject @0x6b88c devuelve el primer record con dword0 < 0 y lo marca con su indice (caller: spawnMyUnit @0x6b8b8 via bl 0x6b8c2). |
| 0x1e8a3c | **u36 A3**: counts de objetos de skill: *(GOT 0x89e3c) -> 0x1e8a3c, u32 por record (200 B justo antes del pool); init/release los ponen a 0. getPstSkillObject @0x6b984 devuelve este puntero (ldr [r0] @0x6b988). **u46**: createSkillObject @0x7b8b8 anade aqui el puntero del record (str @0x6b8e2); con indice >= 50 (0xc8 B) desborda sobre el dword 0 de pool[0] (0x1e8b04), dejando alli el valor del puntero. |
| 0x1e8a38 | **u36 A3**: contador de skills activas (int): *(GOT 0x89e40) -> 0x1e8a38; init/release lo ponen a 0. getCurrentSkillCount @0x6b974 lo devuelve (ldr [r3] @0x6b97a). **u46**: createSkillObject @0x7b8b8 lo incrementa tras anadir el record al array (str @0x6b8e0); gates < 0 (@0x6b8d2) y nuevo > 0x32 (@0x6b8e4) -> NULL. |
| 0x1e8a37 | **u36 A3**: byte de estado de objetos de skill: *(GOT 0x89e44) -> 0x1e8a37; init/release lo ponen a 0 (strb @0x6b874/0x6b95a). |
| 0x11018c | **u36 A3**: byte "skill usable en este mapa": checkCanUseSkillMap @0x5f440 devuelve *(u8*)*(GOT 0x89afc) (ldrb @0x4f446 ELF). Callers: UI skills 0x5dad4/0x5e058 y useSlot @0x5f548 (Ghidra). |
| 0x11009c | **u37 A3**: pool de prints de dano: *(GOT 0x8996c) -> 0x11009c, 20 records de 0xc = 0xf0 B (.bss); record: [0]=tipo (0xff libre), [2]=x s16, [4]=y s16, [6]=ttl u8, [8]=valor u32. Escritores: setDamagePrint @0x566c0, updateDamagePrint @0x56734 (y-=6 salvo mascara 0x301 = tipos 0/8/9), initDamagePrint @0x56b80. |
| 0x110024 | **u37 A3**: pool de prints de critico: *(GOT 0x89970) -> 0x110024, 10 records de 0xc = 0x78 B (.bss); mismo layout, ttl 10 (setCriticalPrint @0x56ba0), update sin mascara (updateCriticalPrint @0x56bd4), init via initDamagePrint/initCriticalPrint @0x56b68. |
| 0x11c43f | **u38 A3**: byte de guardia rota del boss (setBossGuardOff): getBossStatusGuardOff @0x6c068 devuelve *(u8*)*(GOT 0x89c9c) (ldr r3,[pc,#8]; add r3,pc; ldr r3,[r3]; ldrb r0,[r3] @0x5c068-70 ELF). Writer: setBossGuardOff @0x6bf3c (strb r0,[r3] @0x5bf3c-42 ELF); callers createEventBoss @0x6d0f0 y updateBossUnit @0x6cd68 (reset a 0). |
| 0x7f694 | **u42 A3**: int indice de efecto de arma (.data, valor inicial 0): setWeaponEffectDataIndex @0x76d50 (str @0x66d56 ELF) y getWeaponEffectDataIndex @0x76d60 (ldr @0x66d66 ELF), ambos via *(GOT 0x79da4). |
| 0x795c0 | **u43 A3**: slot GOT de la tabla weapon-type -> id de efecto leida por setWeaponDamageEffect @0x58d38 (ldr r1,[pc,#0x254]; add r1,pc; ldr r1,[r1] @0x48d46-4c ELF; valor estatico del GOT = 0x11e872): lectura (s16)tbl[idx*2] con idx 0x9f (kind != 0, offset 0x13e = record 3 campo 0 del inventario de equip stride 0x6a) o 0xd4 (kind == 0, offset 0x1a8 = record 4 campo 0); eff < 0 -> sin particula. |
| 0xeeaf0 | **u43 A3 (evidencia extra)**: byte 0 del record de 9 (tabla *(GOT 0x792e0)) es el BIT DE GRUPO del efecto de arma en setWeaponDamageEffect: ldrb [r7, r3] @0x48e34 ELF con r7 = eff*9; bit > 8 -> return; 1<<bit decide grupo (0x180 = y exacto, 0x70 = setShake+y-0xf, 0xf = y-0xf). Valores reales eff 0..12: 0,1,1,3,4,1,1,3,4,0,1,1,3 (datos ELF 0xeeaf0). |
| 0x11c57e | **u44 A3**: stat de party del heroe (s16, .bss) leido por skillHitUnit @0x62818 como base del bloque 0x53 (ldrsh @0x53170 ELF via *(GOT 0x797c0); r4 = valor, luego local_40 += local_40*r4/500 @0x53186). |
| 0x11bba8 | **u44 A3**: gate global de fallo fijo (int): skillHitUnit @0x62818 lo lee `*(int*)*(GOT 0x79320) > 0` @0x52892-9a -> print 7 (miss) sin RNG para atacante no-heroe. u228: handleGameOverUseItem 0x4aa30 lo escribe 0x1e (str @0x4aab6, slot 0x79320) en el revive — timer 30 frames del estado 0x10fee0=0x12 (contract_save §8). |
| 0x110efe | **u44 A3**: curFieldMap (s16, id del mapa actual): leido via *(GOT 0x79324) @0x52828 como gate `mapid != 1` de setGameStatusGamePlaying en las muertes/absorb de skillHitUnit (tambien lo consulta canISave @0x34614, fila existente). |
| 0x10ee20 | **u44 A3**: max dano por kind (int[], indexado `(s8)*(u8*)0x110a20 * 4`): skillHitUnit @0x52fac-c2 ELF actualiza `[kind*4] = max(viejo, sp10)` cuando el atacante es el heroe (via *(GOT 0x79270); vecinos 0x10ee48 = contadores de kill, misma familia de indexado). |
| 0x110a39 | **u44 A3**: pick byte del heroe (u8, .bss): tail de skillHitUnit @0x5312e-84 ELF (GOT 0x7938c): si `(s8)*pb < 0` y el objetivo esta muerto -> skip; si `>= 0` y la unidad de roster `0x1119fc + (s8)*pb*0x1e0` esta viva con et 1 -> skip; resto `*pb = u2[0]`. |
| 0x110a38 | **u44 A3**: byte de gate escrito 0x14 por el tail del heroe de skillHitUnit cuando `*pb < 0x80` (strb @0x5317e ELF via *(GOT 0x79390)). |
| 0x7cd78 | **u44 A3**: rango^2 de searchAndSetEnemyTarget (int, .data valor estatico 0x3e04 = 15876): skillHitUnit @0x530fa aprox lo pasa como 4o arg (ldr r3,[r7,r3] via *(GOT 0x79b64)); enemyai.c ya lo modelaba (fila de M2c). |
| 0x795cc | **u44 A3**: slot GOT de SKILL_DATA (estatico 0xe339e): skillHitUnit lee el sfx `(s16)tbl[skill*0x1a+0xa]` @0x53104-14 ELF (>= 0 -> play); checkActivatedSkillBuff @0x677ec usa el kind s8 @+4 de la misma tabla (stride 0x1a). |
| 0x110a0c | **u45 A3**: pick byte de useSkill (u8, .bss, GOT 0x79a78): useSkill @0x67674 escribe `*pb = u[0]` (strb @0x576da ELF) justo despues de `u[0x98] = (u8)skill` (strb @0x576cc) y antes del ramal del heroe. NOTA: es un byte DISTINTO del 0x110a39 de skillHitUnit (GOT 0x7938c). |
| 0x110f04 | **u45 A3**: gate byte_b (u8, .bss, GOT 0x7936c): useSkill @0x67674 en el camino del heroe, si `(s8)*(GOT 0x79368 -> 0x110f05) != 8` escribe 8 en ambos bytes, orden 0x110f05 primero (strb @0x576f2) y 0x110f04 despues (strb @0x576f8 ELF). |
| 0x79e48 | **u47 A3**: slot GOT de la tabla cos (estatica 0xb7a8c, 360 s16 escala 1024): mathCos @0x6bc40 hace wrap de una vuelta (a<0 -> +359 @0x6bc44; a>359 -> -360, subs #0x69+#0xff @0x6bc50) y `ldrsh r0,[r0*2,r3]` @0x6bc5c. updateBoomerangPos la usa con a=-10 (indice 349). |
| 0x79e4c | **u47 A3**: slot GOT de la tabla sin (estatica 0xb77bc, 360 s16): mathSin @0x6bc68, mismo wrap que mathCos. cos[0]=1024, cos[90]=0, sin[90]=1024, sin[180]=0. |
| 0x778bb | **u47 A3**: tabla de delays righthand (23 s8, estatica): updateRighthandRotationMovingPos @0x66e34 lee d=(s8)tbl[skill-0x14] (lit 0x56eb0 + add pc 0x56e50 + #7 @0x56e4a..50) solo si (unsigned)(skill-0x14)<=0x16; el residuo del gate es (rec[0x28]-delay) % d (idivmod con DIVISOR d, no % 3). Reales: [2,0x00 x21,3] (skill 0x14 -> 2, 0x2a -> 3). |
| 0x778d2 | **u47 A3**: tabla de delays de delete (21 s8): deleteMovingEffectObject @0x67074 lee d=(s8)tbl[skill-0x15] (lit 0x570ac + add pc 0x57086 + #0x1e @0x57080..6); gates d==0, rec[0x28]!=d, rec[0x34]<0 y effect object con dword 8 < 0. Reales: indices 0/16/17/20 = 12/15/18/12 (skills 0x15/0x25/0x26/0x29), resto 0. |
| 0x79d8c | **u47 A3**: slot GOT del array de effect objects (estatica 0x130a84, records de 0x2c): getEffectObjectUsingIndex @0x66bcc devuelve base+idx*0x2c (muls #0x2c @0x66bce) y freeEffectObjectUsingIndex @0x66b68 escribe [0x24] = [0x28] - 1 (@0x66b74..8, sin marcar el indice). |
| 0x7935c | **u48 A3**: slot GOT del pool de unidades de los movers de skill: los 6 movers (0x56f28/0x56f88/0x570b0/0x571d0/0x57268/0x57354) resuelven `unidad = *(GOT 0x7935c) + (u32)rec[8]*0x1e0` (ldr + add pc + muls idx*15*32 @0x56f30..3e); contenido 0x1119fc = directPoint (fila existente). |
| 0x79420 | **u48 A3**: slot GOT del board (estatica 0x116508 = fieldMap, fila existente): updateUnitMovingForward @0x56f88 pasa el board a checkPositionMoveO @0x23728 (bl @0x56ff4), removeUnitPosition @0x33598 (bl @0x5701a) y setUnitMapObjPosition @0x235d0 (bl @0x57050). |
| 0x791f8 | **u48 A3**: slot GOT del radio de busqueda (DOBLE deref, en BSS sin contenido en file): updateMovingToEnemyPos @0x56f28, updateChaseEnemyPos @0x570b0 y updateGolemCanonPos @0x57268 usan R = 100 si isHeroUnit @0x58d48 sino `**(GOT 0x791f8)` (ldr [slot] + ldr [r] @0x56f48..52). La primera estimacion 0x78ff8 era erronea (add pc desalineado); 0x78ff8 esta fuera de PT_LOAD (es un slot GOT). |
| 0x79200 | **u48 A3**: slot GOT del rango canon de golem (offset negativo desde la base 0x79eb4): updateGolemCanonPos @0x57268 hace rec[0x24] = rec[0x1c] - `**(GOT 0x79200)` en r7 == 0xa (@0x5730a..22) y rec[0x24] += `**(GOT 0x79200)`/6 (idiv trunc @0x5732a..3a) en 0xb <= r7 <= 0x10. |
| 0x79490 | **u48 A3**: misma tabla de dir de boomerang (estatica 0x7d8c0) reutilizada por TODOS los 6 movers: pares s8 dx/dy en tbl[(s8)dir*2]/+1 (uforward/chase/randrot/shuriken) y bytes 8/9 para el offset init de golem canon (ldrsb/ldrb [r2,#8/#9] @0x572a0..c0). |
| 0x7d114 | **u48 A3**: tabla de randrot (8 dwords {0..7}, contenido inicial del fichero): updateRandomRotationMovingPos @0x571d0 la baraja con shuffle @0x6bd4a cuando rec[0x28] == 0 y lee dir = (u8)tabla[contador*4] (lsls #2 + ldrb @0x57214..16). En 0x7d134 empieza el string KEY_STR_178: leer pasada la entrada 7 caeria al string, pero counter <= 7 por los gates. |
| 0x11bbe8 | **u48 A3**: contador static de randrot (int): updateRandomRotationMovingPos @0x571d0 lo pone a 0 junto con el shuffle (@0x571e6, dos caminos de literal que convergen: 0x571e8+0xc4a00 y 0x57212+0xc49d6) y lo incrementa por lectura de dir (@0x57218..1a). |
| 0xb777c | **u48 A3**: estado del xorshift de getRandom @0x6baf4 (16 dwords + contador @0x1e8cfc, state = (state+15) & 0xf): para n > 0 retorna |urand() % n| (blx 0x6ea94 @0x6bb68 + abs (r1+r3)^r3 @0x6bb6c..70) y para n <= 0 retorna 0 (movs r0,#0 @0x6bb50 + ble @0x6bb54). Ya portado 1:1 en rng.c (rng_state_tab/rng_state_idx/rng_get); los movers lo consumen via el hook SkillFxEnv.get_random (LCG en el driver CLI para determinismo). |
| 0x79bd0 | **u46 A3**: slot GOT de la tabla multiobj (estatica 0xd91a8): getMultiObjectCount @0x66a28 la recorre como 4 pares {s16 skill, s16 count} stride 8 (ldrsh @0x56a38; fallback count 1 @0x56a4a); makeSkillEffect la usa para el numero de objetos por skill (reales: 5/37/40/43 -> 8). |
| 0x79490 | **u46 A3**: slot GOT de la tabla de dir de boomerang (estatica 0x7d8c0): setBoomerangInitPos @0x66c94 lee pares s8 dx/dy en tbl[d*2]/tbl[d*2+1] (ldrsb @0x56cb2, ldrb+sx @0x56cbc) para +0x18/+0x1c con paso 0x96 o 0x69 (d < 0). |
| 0x57c70 | **u49 A3**: jump table de updateSkill @0x57bc4: 11 bytes (06 0b 10 14 19 1e 23 28 2d 32 37) via __gnu_thumb1_case_uqi @0x6e990 (preserva r0-r3; bl @0x57c6c); target = 0x57c70 + 2*b[i] -> casos op 0..0xa: base(r1=speed)/sp(r1=mdelay,r2=speed)/boom/rh(r1=mdelay)/met(r1=mdelay)/mvenemy(r1=mdelay)/uforward(r2=speed, r1 ignorado)/chase(r2=speed)/randrot(r1=mdelay)/golem(r1=mdelay)/shuriken(r1=mdelay); op > 0xa salta directo al bucle de effect objects (bhi @0x57c6a). Ghidra pierde el arg r2 (speed) en los calls. |
| 0xd8c90 | **u212**: byte por questId del quest book (.data): 0 -> color ambar 0xf5b802, !=0 -> azul 0x68a5f1 (ldrsb @0x342a4/@0x34076; contenido casi todo 0, bytes 0 y 7 = 2). HIPOTESIS: categoria/quest destacada. (+1) |
| 0xd6227 | **u212**: nombres de quest (claves KEY_STR_n), stride 0x31 (49 B) por questId; entrada 0 = "KEY_STR_1621". GL_DrawString localiza la clave (llama getLocalizedString 0x1cc74 @0x6c428). (+1) |
| 0xcbbce | **u212**: texto de quest (claves "QUEST_EXP_<id>"), stride 0xFF (255 B) por questId; usada por inGameMenuQuestBookKey/Draw via getLocalizedString (0x34010..16/0x343ac..de). (+1) |
| 0xf69ad | **u212**: objetivos de side quests (claves KEY_STR_n), stride 0x2d (45 B) indexado por recB[idx][1]; entrada 0 = "KEY_STR_753" (@0x3404a..56/@0x3441a..26). (+1) |
| 0x10ee04 | **u212**: struct de draw del quest book (.bss, GOT 0x792b8): +0x10 = dato del icono de pagina (GRP_DrawSubImage @0x3451a), +0x98/+0x9c = handles de imagen de assets fijos (GRP_DrawImage @0x34570/0x34582, y = 0x11e, x = 0x1e/0xeb). (+1) |
| 0xf62d8 | **u212**: cache del env/bridge de localizacion (.data, pool pc-rel @0x1cd88): getLocalizedString 0x1cc74 retorna 0 con __android_log_print(4,...) si es 0 (@0x1cc80..96); el bridge vive en *(GOT 0x791EC) = 0x202620 (.bss). Caché de texto: base *(GOT 0x7921C), contador *(GOT 0x79220), slots de 2048 B (~7, circular) @0x1cd32..60. (+1) |
| 0x1062dc | **u217**: jclass global cacheado de la clase de compra (requestPurchase 0x1c8c4 @0x1c8e8, [r7,#4] con r7 = 0xe9a08+pc = 0x1062d8; guard != 0). u230: callSystemPopup 0x1cf8c usa la MISMA jclass ([r6,#4] @0x1cfaa) para su método estático "callPopup". Escritor = inicialización JNI (pendiente de localizar). (+1) |
| 0x202620 | **u217**: caché del JNIEnv* de la familia JNI (slot 0x791ec, R_ARM_RELATIVE → &g202620; cola de .bss, LOAD2 memsz hasta 0x202629). Escritor = AttachCurrentThreadAsDaemon(vm, &g202620, 0) del preámbulo común (requestPurchase blx @0x1c8e6); cierra [u203] de contract_map §8: r1 es &env, no env por valor. (+1) |
| 0x202624 | **u217**: caché del jmethodID "requestPurchaseItem" (slot 0x791f0 → &g202624; str @0x1c90c en requestPurchase 0x1c8c4). u230 CORRECCIÓN: celda COMPARTIDA — callSystemPopup 0x1cf8c escribe allí su mid "callPopup" @0x1cfcc (la última llamada pisa el mid de la otra; sin uso de mid ajeno porque cada función re-escribe y relee el suyo). (+1) |
| 0x106988 | **u212b**: passCutScene (u8, .bss, GOT 0x794e8): cutSceneKey 0x47244 lo pone a 1 con bKey 0x1066f8 != 0 y keyCode 0x1066f4 == 0x23 (@0x4725c..64); setCutScene (Ghidra) lo reinicia a 0 al inicializar una cutscene (con cutSceneInit 0x106996 = 1, currentCutSceneId 0x106a34, cutSceneDataCount 0x106a30 = 0, cutSceneEffectCounter 0x10698a = -1, y setGameStatusGamePlaying(6)). (+1) |
| 0x106996 | **u212b**: cutSceneInit (u8, .bss, nombre Ghidra): setCutScene lo pone a 1 al arrancar una cutscene. (+1) |
| 0x106a34 | **u212b**: currentCutSceneId (u8, .bss, nombre Ghidra): setCutScene escribe el id de la cutscene. (+1) |
| 0x106a30 | **u212b**: cutSceneDataCount (u8, .bss, nombre Ghidra): setCutScene lo pone a 0. (+1) |
| 0x10698a | **u212b**: cutSceneEffectCounter (s16, .bss, nombre Ghidra): setCutScene lo pone a -1 (rsbs, halfword). (+1) |
