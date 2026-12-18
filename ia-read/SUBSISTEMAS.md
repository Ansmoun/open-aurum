# Inventario completo de subsistemas — 1492 funciones del binario

Generado por ALFA por orden de Ansmoun (2026-12-01, rama agent/alfa 5e2e837,
main 18b31b7 = mismo arbol de port/src).
Fuente: `extracted/pdc/INDEX.txt` (1492 funciones, dir = Ghidra; ELF = dir − 0x10000).

**Decision del usuario (2026-12-01): los servidores se OMITEN** — todo el bloque
de red/cash-shop/ranking/gifts/packages queda marcado `OMITIDA (red)` y no se porteara.

**Metodo**: estado por funcion determinado por escaneo de `port/src/*.c|*.h`: se marca
`PORTADA` si el NOMBRE de la funcion o su direccion (ELF o Ghidra, con frontera hex)
aparece citada en el port. Puede haber equivalencias funcionales con otro nombre
(p.ej. save.c de BRAVO cubre readData*/writeData* como `save_*`; raster.c/grp.c
sustituyen GL/GRP) — estas casuisticas se anotan por subsistema. `no aplica` =
middleware/sistema que el port sustituye globalmente (libc, JNI, GL, formatos).

Leyenda: PORTADA = citada/porteeada en port/src · FALTANTE = sin cobertura ·
no aplica = sistema/middleware sustituido · OMITIDA (red) = decision Ansmoun.

> **Nota 2026-12-18**: el censo de esta tabla es el original (2026-12-01).
> El estado VIVO del port se regenera en `docs/ASM-VERIFICACION.md` con
> `tools/gen_matriz_asm.py` — última regeneración: **767 portadas / 723
> con golden / 8 citas a revisar / 167 omitidas**, tras la jornada 17-dic
> (u521-u553 y u-BM5.x en main).

## Resumen por subsistema

| Subsistema | Total | Portadas | Faltantes | no aplica | omitidas (red) |
|---|---:|---:|---:|---:|---:|
| FORJA | 18 | 18 | 0 | 0 | 0 |
| TIENDA/ALQUIMIA/CRAFT | 36 | 34 | 2 | 0 | 0 |
| MENU IN-GAME | 16 | 12 | 0 | 4 | 0 |
| SAVE/LOAD/DATOS | 55 | 48 | 1 | 1 | 2 |
| COMBATE/SKILLS | 100 | 99 | 0 | 0 | 0 |
| BOSS | 13 | 13 | 0 | 0 | 0 |
| BUFFS | 27 | 27 | 0 | 0 | 0 |
| EFECTOS/PARTICULAS | 45 | 45 | 0 | 0 | 0 |
| UNIDADES/PROGRESION | 117 | 75 | 0 | 1 | 0 |
| ITEMS (DB/INTERFAZ) | 54 | 28 | 1 | 0 | 0 |
| INVENTARIO/EQUIPO | 67 | 28 | 0 | 0 | 0 |
| QUICKSLOTS | 12 | 2 | 8 | 2 | 0 |
| EVENTOS/CUTSCENE/DIALOGO/QUEST | 56 | 39 | 0 | 0 | 0 |
| MAPA/MOVIMIENTO/NPC/CAMARA | 47 | 26 | 0 | 0 | 0 |
| PAPERDOLL/OBJETOS ESCENA | 87 | 13 | 0 | 0 | 0 |
| HUD/UI COMUN | 58 | 37 | 3 | 0 | 0 |
| INPUT (TOUCH/KEY/PAD) | 21 | 8 | 0 | 0 | 0 |
| LOOP PRINCIPAL/JUEGO | 40 | 27 | 4 | 0 | 0 |
| BOOT/MENU/FLUJO | 14 | 8 | 1 | 1 | 0 |
| AUDIO/VIBRACION | 25 | 11 | 0 | 0 | 0 |
| TEXTO/FUENTE | 17 | 9 | 0 | 7 | 0 |
| EMOTICONES | 6 | 3 | 0 | 1 | 0 |
| MASCOTAS (PET) | 3 | 1 | 0 | 2 | 0 |
| DUNGEONS ESPECIALES | 8 | 2 | 0 | 6 | 0 |
| CARGA/GESTION IMAGENES | 5 | 3 | 0 | 2 | 0 |
| RENDER GL/GRP (middleware) | 138 | 38 | 0 | 100 | 0 |
| PUENTE JNI/ANDROID | 50 | 2 | 0 | 48 | 0 |
| FORMATOS/MIDDLEWARE | 31 | 7 | 0 | 24 | 0 |
| LIBC/COMPILADOR | 124 | 29 | 0 | 95 | 0 |
| PLATAFORMA/PANTALLA | 12 | 5 | 0 | 7 | 0 |
| UTIL/LOCALIZACION | 35 | 12 | 0 | 23 | 0 |
| RED/CASH-OMITIDA (decision Ansmoun) | 165 | 0 | 0 | 0 | 165 |
| OTROS | 5 | 3 | 0 | 2 | 0 |
| **TOTAL** | **1507** | **712** | **0** | **327** | **167** |

> REV. u-BM5.80: el total pasa de 1492 a 1507 (los 1492 del INDEX.txt + las
> 15 funciones del cluster 0x66b58..0x67ad0 que la REV. BRAVO 2026-12-15
> anadio con dynsym verificado). TOTAL recomputado de las filas.

## Detalle (todas las funciones, sin excepcion)

### FORJA — 18 funciones (portadas 18, faltantes 0, entendidas sin port 0)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x382ec | 0x482ec | `drawForgeCrystalCraft` | PORTADA | main.c, shop.c, shop.h |
| 0x389c8 | 0x489c8 | `drawForgeEquipCraft` | PORTADA | main.c, shop.c, shop.h |
| 0x41504 | 0x51504 | `drawForgeInchant` | PORTADA | main.c, shop.c (`shop_draw_forge_inchant`), shop.h |
| 0x411b8 | 0x511b8 | `drawForgeMelting` | PORTADA | main.c, shop.c (`shop_draw_forge_melting`), shop.h |
| 0x41a2c | 0x51a2c | `drawForgeSoketting` | PORTADA | main.c, shop.c (`shop_draw_forge_soketting`), shop.h |
| 0x38720 | 0x48720 | `forgeCrystalCraftKey` | PORTADA | main.c, shop.c, shop.h |
| 0x3883c | 0x4883c | `forgeCrystalCraftTouch` | PORTADA | main.c, shop.c, shop.h |
| 0x37d68 | 0x47d68 | `forgeEnchantKey` | PORTADA | main.c, shop.c (`shop_forge_enchant_key`), shop.h |
| 0x37f40 | 0x47f40 | `forgeEnchantTouch` | PORTADA | main.c, shop.c (`shop_forge_enchant_touch`), shop.h |
| 0x38e5c | 0x48e5c | `forgeEquipCraftKey` | PORTADA | main.c, shop.c, shop.h |
| 0x38f90 | 0x48f90 | `forgeEquipCraftTouch` | PORTADA | main.c, shop.c, shop.h |
| 0x39130 | 0x49130 | `forgeMeltingKey` | PORTADA | main.c, shop.c (`shop_forge_melting_key`), shop.h |
| 0x391fc | 0x491fc | `forgeMeltingTouch` | PORTADA | main.c, shop.c (`shop_forge_melting_touch`), shop.h |
| 0x38138 | 0x48138 | `forgeSokettingKey` | PORTADA | main.c, shop.c (`shop_forge_soketting_key`), shop.h |
| 0x381fc | 0x481fc | `forgeSokettingTouch` | PORTADA | main.c, shop.c (`shop_forge_soketting_touch`), shop.h |
| 0x65bf8 | 0x75bf8 | `getMeltingResultRate` | PORTADA | main.c, shop.c (`shop_get_melting_result_rate`), shop.h |
| 0x65d04 | 0x75d04 | `getMeltingResutItemId` | PORTADA | main.c, shop.c (`shop_get_melting_result_item_id`), shop.h |
| 0x41d30 | 0x51d30 | `handleForge` | PORTADA | main.c, shop.c (`shop_handle_forge`), shop.h |

### TIENDA/ALQUIMIA/CRAFT — 36 funciones (portadas 34, faltantes 2, entendidas sin port 0)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x2c068 | 0x3c068 | `buyMultiItemPopupKey` | PORTADA | shop.c, shop.h |
| 0x2c2e8 | 0x3c2e8 | `buyMultiItemPopupTouch` | PORTADA | shop.c, shop.h |
| 0x283b0 | 0x383b0 | `checkCraftAlchemy` | PORTADA | main.c, shop.c, shop.h |
| 0x2834c | 0x3834c | `checkCraftCrystal` | PORTADA | main.c, shop.c, shop.h |
| 0x2b274 | 0x3b274 | `craftItemPopupKey` | PORTADA | main.c, shop.c, shop.h |
| 0x28344 | 0x38344 | `craftItemPopupTouch` | PORTADA | main.c, shop.c, shop.h |
| 0x2b7d0 | 0x3b7d0 | `crystalEquipPopupSelect` | PORTADA | main.c, shop.c (`shop_crystal_equip_popup_select`), shop.h |
| 0x2ae4c | 0x3ae4c | `crystalEqupInvenQuestionPopupKey` | PORTADA | main.c, shop.c (`shop_crystal_equip_inven_question_popup_key`), shop.h |
| 0x2ad0c | 0x3ad0c | `crystalEqupInvenQuestionPopupTouch` | PORTADA | main.c, shop.c (`shop_crystal_equip_inven_question_popup_touch`), shop.h |
| 0x2b754 | 0x3b754 | `crystalExtractSelect` | PORTADA | main.c, shop.c (`shop_crystal_extract_select`), shop.h |
| 0x2884c | 0x3884c | `drawBuyMultiItemPopup` | PORTADA | shop.c (shop_draw_buy_multi, u104), shop.h, tests/shop_bmdraw_test.py |
| 0x2f684 | 0x3f684 | `drawCraftCrystalPopup` | PORTADA | main.c, shop.c, shop.h |
| 0x2f864 | 0x3f864 | `drawCraftItemPopup` | PORTADA | main.c, shop.c, shop.h |
| 0x28078 | 0x38078 | `drawCrystalEqupInvenQuestionPopup` | PORTADA | shop_draw_crystal_equip_inven_question_popup (port/src/shop.c u-BM5.76, contract_shop §31 u272 con 3 erratas corregidas por trazado capstone fresco: (a) y de Price = y+h-0x1e, (b) drawSimpleText y=w=A[0x10]-0x28 y 7º arg word@(Q+0x84), (c) Q[0x88] se usa como char* directo @0x2808a). Golden tests/shop_gemdraw_test.py (16 checks, espejo insn a insn, ASAN+UBSan). Sustitución documentada: Q NULL -> return | — |
| 0x3fc30 | 0x4fc30 | `drawGemShop` | PORTADA | shop_draw_gem_shop (port/src/shop.c u-BM5.76, contract_shop §30 u271 verificado contra binario; helper drawGameUIGemItemBoxIphone 0x3fb10 también portado; T_GEMS/T_PRICES byte a byte; hooks nuevos get_popup_info/get_str_half_height/grp_draw_box/draw_game_ui_active_box_ex 6 args). Golden tests/shop_gemdraw_test.py. Nota metodológica 30.3 válida: add rX,pc usa PC SIN alinear | — |
| 0x2f5bc | 0x3f5bc | `drawItemSimpleInfoUsingItemIdForCraft` | PORTADA | main.c, shop.c, shop.h |
| 0x285dc | 0x385dc | `drawSellMultiItemPopup` | PORTADA | shop.c (`shop_draw_sell_multi`, u103), shop.h, tests/shop_seldraw_test.py |
| 0x36928 | 0x46928 | `drawShop` | PORTADA | main.c, shop.c, shop.h |
| 0x36304 | 0x46304 | `drawShopInventory` | PORTADA | main.c, shop.c, shop.h |
| 0x3fe44 | 0x4fe44 | `gemShopTouch` | PORTADA | main.c, shop.c (`shop_gem_shop_touch`), shop.h |
| 0x284bc | 0x384bc | `getCheckCraftAlchemy` | PORTADA | main.c, shop.c, shop.h |
| 0x283a0 | 0x383a0 | `getCheckCraftCrystal` | PORTADA | main.c, shop.c, shop.h |
| 0x6436c | 0x7436c | `getCrystalSocketCount` | PORTADA | main.c, shop.c (`shop_get_crystal_socket_count`), shop.h |
| 0x65dd0 | 0x75dd0 | `getItemIdInShop` | PORTADA | main.c, shop.c (`shop_get_item_id_in_shop`), shop.h |
| 0x63b4c | 0x73b4c | `getItemSellPrice` | PORTADA | item.c, item.h, main.c … |
| 0x37b5c | 0x47b5c | `handleShopPopup` | PORTADA | main.c, shop.c, shop.h |
| 0x65004 | 0x75004 | `initUsingCrystalSlotInfo` | PORTADA | main.c, shop.c (`shop_init_using_crystal_slot_info`), shop.h |
| 0x64fc0 | 0x74fc0 | `isRecipeAll` | PORTADA | main.c, shop.c (`shop_is_recipe_all`), shop.h |
| 0x654dc | 0x754dc | `moveItemShopToInven` | PORTADA | shop.c (shop_move_item_shop_to_inven, u106), shop.h, inventory.c/h (inven_find_empty exportada), main.c (op shop mvitem + popup mvfail), tests/shop_mvitem_test.py |
| 0x62840 | 0x72840 | `removeShopItem` | PORTADA | shop.c (shop_remove_shop_item, u105), shop.h, tests/shop_rmitem_test.py |
| 0x2bd24 | 0x3bd24 | `sellMultiItemPopupKey` | PORTADA | shop.c, shop.h |
| 0x2be84 | 0x3be84 | `sellMultiItemPopupTouch` | PORTADA | shop.c, shop.h |
| 0x65f00 | 0x75f00 | `shopItemReset` | PORTADA | main.c, shop.c (`shop_item_reset`), shop.h |
| 0x65f80 | 0x75f80 | `shopItemSet` | PORTADA | hud.c, levelup.h, zone.c … |
| 0x36f00 | 0x46f00 | `shopKey` | PORTADA | main.c, shop.c, shop.h |
| 0x37510 | 0x47510 | `shopTouch` | PORTADA | main.c, shop.c, shop.h |

### MENU IN-GAME — 16 funciones (portadas 16, faltantes 0, entendidas sin port 0) — CERRADO u-BM5.77

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x2cbb0 | 0x3cbb0 | `changeInGameMenu` | PORTADA | ingamemenu.c, ingamemenu.h, main.c … |
| 0x2fc08 | 0x3fc08 | `drawInGameMenuCharInfo` | PORTADA | levelup.h |
| 0x3eb28 | 0x4eb28 | `drawInGameMenuHelp` | PORTADA | u-BM5.77: ingamemenu.c ingamemenu_draw_help (caja 0x61670(CX-0x8c, CY-0x5d, 0x118, 0xd8, 0, 1); título KEY_STR_3 @0x765ec (CX-0x82, CY-0x48, 0) font2 0xffba00; nombre de página KEY_STR_211+0x27*idx2 @0xca718 (CX+0x82, CY-0x48, 2) font1 0xff5000; idx2==0x24 ('$') → drawGameInfo (CX, CY-0x2f); si no drawSimpleText 0x622ac(HELP_EXP_0+385*idx2 @0xc6f73, (idx2==0x23)?CX:CX-0x78, CY-0x2f, 0xf0, 3, (idx2==0x23), 0xf4bd85) — ERRATA §13.2: el 6º arg es (idx2==0x23) (rsbs/adcs @0x3ebd8-e0), no (idx2==0); sprintf "%d / %d" (idx2+1, flag==1?0x25:0x24) — ERRATA §13.1: flag = *(u8*)(*(0x793e8)=0x106978) @0x3ec08-c, NO 0x13540c, y buffer = *(0x7922c)=0x10675c, NO 0x1e89a8; d (CX+2, CY+0x61, 1) c 0x7ba8d0; flechas *(0x79ebc)[0x20]/[0x24] en (CX-0x2b/CX+0x1d, CY+0x61); drawCancelButton; caller openPaint bl @0x427dc) |contract_ingamemenu §13.2 (u241: caja 0x61670(CX-0x8c, CY-0x5d, 0x118, 0xd8, 0, 1); título KEY_STR_3 @0x765ec (CX-0x82, CY-0x48, 0); nombre de página KEY_STR_211+0x27*idx2 (CX+0x82, CY-0x48, 2); idx2==0x24 ('$') → drawGameInfo 0x3ea84(CX, CY-0x2f); si no drawSimpleText 0x622ac(HELP_EXP_0+385*idx2, (idx2==0x23)?CX:CX-0x78, CY-0x2f, 0xf0, 3, (idx2==0), 0xf4bd85); sprintf "%d / %d" (idx2+1, *(0x13540c)==1?0x25:0x24) a 0x1e89a8 + GL_DrawString (CX+2, CY+0x61, 1); flechas *(0x79ebc)[0x20]/[0x24] a CY+0x61; drawCancelButton; caller ÚNICO openPaint bl @0x427dc) |
| 0x3cd6c | 0x4cd6c | `drawInGameMenuLostMemory` | PORTADA | u-BM5.77: ingamemenu.c ingamemenu_draw_lostmemory (pantalla completa 0x61670(CX-W/2, CY-H/2, W, H, 0, 2); W(bx+4,by+4,0x8c,0,0x11) + thick KEY_STR_239 @0x76561 font2; 6 filas y=0x3a paso 0x25: f(0x14,y-3,0xdc,0x15,0,2) 0x233145 + cursor 0x4263a6; flag = 0x110c50[6*(idx2/6)+i]; flag!=0 → 0x298ad9/0xffc000 + strcpy(tmp=0x10675c, 0xe7050+0x29*idx) d(0x82,y,1); flag==0 → 0xae9c9c/0xffc000 + KEY_STR_191 @0x763b7 d(0x8c,y,1) + img *(gp+0xcc) (0x18,y-2); panel ERRATA §13.5: f(CX+0xa, 0x28, W/2-0x14, H-0x41, 0, 2) 0x313958 @0x3cf28; idx2<=0x1d: flag==1 → dst nombre (CX+CX/2, 0x3c, W/2-0x50, 5, 1, 0xffc000) + dst 0xe3d92+433*idx2 (…, 0x64, …, 0xfff9d7); si no 0xfff9d7 + KEY_STR_191 (CX+CX/2, CY, 1); pips rareza ERRATA §13.5: AMBOS casos usan *(0x79ebc)[0x10] como sprite (solo difiere row: j==q?0:6) @0x3cfca-e4; F[0x98]/F[0x9c] en (0x1e/0xeb, 0x11e, 4, 1); drawCancelButton; caller openPaint bl @0x43482) |contract_ingamemenu §13.5 (u241: pantalla completa 0x61670(CX-W/2, CY-H/2, W, H, 0, 2); 6 filas de recetas: flag = tabla 0x110c50[6*(idx2/6)+i]; nombre 0xe7050+0x29*idx o KEY_STR_191; cursor sp[0x38]=idx2%6; detalle inferior drawSimpleText (0x29*idx, 433*idx + 0xe3d92) si flag==1; iconos de rareza desde *(0x79ebc)[0x10]/0x11b + F[0x98]/F[0x9c]; caller ÚNICO openPaint bl @0x43482) |
| 0x40534 | 0x50534 | `drawInGameMenuSelect` | PORTADA | u-BM5.77: ingamemenu.c ingamemenu_draw_select (drawDarkBackground(0) @0x401b4 ya portada (hook); caja 0x140×0xf0 en (CX-0xa0, CY-0x78) 0xc9ab76 font1; 9 celdas grid 3×3 (col=i%3, row=i/3): SubImage 0x24×0x24 de *(gp+0xb0) en (x0+0x6e*col, y0+0x46*row) con offsets col*0x24/row*0x24; nombre: i==7 → gate get_cash_dungeon_play_struct 0x50d90 (byte0!=0 → "Y_STR_15" @0x76716 = KEY_STR_15+2 / (s16)0x110a16==2 → "STR_15" @0x76718 / NULL); i==6 → can_i_save 0x34614 (true → NULL, false → KEY_STR_2035 @0x7671f); resto CHAR_NAME — ERRATA §14: stride 0x10 (lsls #4 @0x4077e), NO 0x39*id, base *(0x798b8)=0xb82ac; d(nombre, cellx, CY-0x3c+0x46*row, 1); bandera coins *(u8*)(*(0x79918)=0x10efe8): 1→*(gp+0xb4), 2→*(gp+0xb8), DrawImage (CX-0x6e, CY-0x50, 4, 0); pips coins: counts +0xc0/+0xc4 > 0 y *(0x10ead8)%6<=2 → SubImage 8×0x1e de *(gp+0xfc) offset 0x1e en (CX-0x5c, CY-0x60) y (CX-0x5c, CY-0x1a, [sp+8]=8); a 0x96; c 0x709f70; f(5,SH-0x1e,0x96,0x1a,0,2); a 0x96; GRP_DrawBox(5,SH-0x1e,0x96,0x1a,0,2); ERRATA pie §14: SIN drawThickString — getLocalizedString("Gem" @0x7660b) + sprintf "%s: %d" (oro *(0x110ae8)) @0x40726-40 + DrawImage *(gp+0x114) (0xa, SH-0x1b) + d(0x23, SH-0x19, 0) c 0xadc6bd; drawCancelButton; caller gameMenuPaint bl @0x42126) |contract_ingamemenu §14 (u241: caja 0x140×0xf0 en (CX-0xa0, CY-0x78); lista de 9 BLADEs: nombre CHAR_NAME+0x39*id, exp = SKILL_EXP[0x46*((s8)(*(0x110ae8)/5))], subimagen skillIconImg[(id<<3)+3] en Y+0x24*rank; rama gamePlaying: **(0x792d4)[0xb0/b4/b8] según *(0x11c5a1)==1/2 y dos GRP_DrawSubImage de coins si *(0x11181c)>0 y *(u8)((0x1ea100)/6)%2? (idiv 6, resto<=2); pie: GRP_FillBox (0x1e, Y-0x1e, 0x96, 0x1a, 2) + drawThickString KEY_STR_2035 + sprintf "%d %s" (gold 0x110ae8, 's' 0x76609) + GRP_DrawImage **(0x792d4)[0x18] + drawCancelButton; caller ÚNICO gameMenuPaint bl @0x42126) |
| 0x41f80 | 0x51f80 | `drawInGameMenuSetSystem` | PORTADA | u-BM5.77: ingamemenu.c ingamemenu_draw_setsystem (4 rows de 32B en stack: 3 words "KEY_STR_187"/"KEY_STR_2"/"KEY_STR_3"/"KEY_STR_188" (pools 0x4209c..0x420b4, inmediatos 0x32/0x33) + memset 0x14 @0x41f96-41fe2; drawDarkBackground @0x401b4 (YA PORTADA, hook; r0 = rows[3]+12 = retorno del memset); U(bx,by,bw,bh,0,2) + U(bx+0x27,by+0x29,bw-0x4e,bh-0x42,0,3); W(bx+4,by+4,0x55,0,0x11); c 0x94a6c4; font2; thick("KEY_STR_2" @0x75dd1, bx+0x2e, by+0xe, 4); bucle 4: W(btn[3], y, btn[0], 0, 0x10) + c 0xded7de + d(rows[i], btn[5], btn[2]+btn[4]+8+i*btn[8], 4) con ybase=btn[4]+8, pitch btn[8]; font1 final; caller openPaint bl @0x427d8) |contract_ingamemenu §15 (u241: trazado 1:1 completo [G] draw igual que Help; draw deferido al port igual que 0x3eb28; caller openPaint bl @0x427d8) |
| 0x30738 | 0x40738 | `inGameMenuCharInfoKey` | PORTADA | ingamemenu.c, ingamemenu.h, main.c … |
| 0x30918 | 0x40918 | `inGameMenuCharInfoTouch` | PORTADA | ingamemenu.c, ingamemenu.h, main.c |
| 0x36194 | 0x46194 | `inGameMenuHelpKey` | PORTADA (u125: ingamemenu.c ingamemenu_help_key; gate **0x1066f8 bKey @0x361a2 + kc **0x1066f4 @0x361a8; arbol adds/beq/bgt @0x361aa-c8: -3/0x34 -> pagina abajo @0x361cc (cur==0 -> 0x24, si no cur-1 u8; max 0x24 FIJO sin mirar 0x106978), 0x36/-4 -> pagina arriba @0x361de (cur==0x24 -> 0, si no cur+1), 0x30/-0x10 -> cerrar: changeInGameMenu(7,0) bl 0x2cbb0 @0x361fa + play(0x1c,0) bl 0x58a20 @0x36202; resto sin efecto; GOT 0x79eb4: 0x796fc->0x10ea3d cursor, 0x79254->0x1066f8, 0x79258->0x1066f4) | ingamemenu.c, ingamemenu.h |
| 0x36218 | 0x46218 | `inGameMenuHelpTouch` | PORTADA (u125: ingamemenu.c ingamemenu_help_touch; getTouchEvent bl 0x22e24 @0x3621c + readyTouchPress bl 0x22d60 @0x36234 (t[0x10]!=0 -> epilogo); CX=*(int*)0x1ec188 [sp+8] @0x3622c, CY=*(int*)0x1ec184 r4 @0x36232, SCRWIDTH=*(int*)0x1ec190 @0x362be; 3 cajas isTouchInBox @0x22fac: caja1 @0x36250 (CX-0x41, CY+0x56, 0x2d, 0x2d) -> cur = (byte 0x106978 ldrb @0x3625c ==1 ? 0x24 : 0x23) si cur==0, si no cur-1; caja2 @0x3628a (CX+0x14, CY+0x56, 0x2d, 0x2d) -> cur == (mode==1?0x24:0x23) ? 0 (r7=0 del subs @0x36254) : cur+1; caja3 @0x362ca (SCRWIDTH-0x1f, 0, 0x1f, 0x1f) -> changeInGameMenu(7,0) bl 0x2cbb0 @0x362d6 + play(0x1c,0) bl 0x58a20 @0x362e2; GOT 0x793e8->0x106978 (byte 0 de la int que dialog.c usa como close_timer2), 0x796fc->0x10ea3d) | ingamemenu.c, ingamemenu.h |
| 0x3d09c | 0x4d09c | `inGameMenuLostMemoryKey` | PORTADA (u127: ingamemenu.c ingamemenu_lostmemory_key; gate bKey **0x1066f8 @0x3d0a6 + kc **0x1066f4 @0x3d0ae; cursor COMPARTIDO con Help **(GOT 0x796fc) = 0x10ea3d (ldrb @0x3d0f8, strb comun @0x3d138); -1/0x32 arriba @0x3d0f4 ((s8)cur > 0 lsls/cmp/bgt @0x3d0fa-00 -> cur-1), -2/0x38 abajo @0x3d104 ((s8)cur <= 0x1c -> cur+1), -3/0x34 @0x3d116 ((s8)cur > 5 -> cur-6), -4/0x36 @0x3d128 ((s8)cur <= 0x17 -> cur+6), -0x10/0x30 @0x3d182 -> setGamePlayStatus(2) bl 0x22850 @0x3d184 + play(0x1c,0) bl 0x58a20 @0x3d18c; -5/0x35 confirmar @0x3d13c: cur=(s8)**0x10ea3d; tabla **(GOT 0xfffff604 -> 0x794b8 -> 0x110c50 .bss)[(s8)cur] == 1 (ldrb [r2,r3] @0x3d14a + cmp/bne) -> popup bl 0x2b334 @0x3d17a con r0 = 0x29*cur + **(GOT 0xfffff9dc -> 0x79890 -> 0xe7050, titulos stride 0x29 "KEY_STR_1871/1872/1873/1647/1874/1875"), r1=-1, r2 = 433*cur + **(GOT 0xfffff9e0 -> 0x79894 -> 0xe3d92, stride 0x1b1; 433 = ((3cur<<3 + 3cur)<<4) + cur @0x3d15a-6e), r3=0xfff9d7, [sp]=-1, [sp+4]=0x17 + play(0x1b,0) @0x3d17e-8c) | ingamemenu.c, ingamemenu.h |
| 0x3d1b4 | 0x4d1b4 | `inGameMenuLostMemoryTouch` | PORTADA (u127: ingamemenu.c ingamemenu_lostmemory_touch; getTouchEvent bl 0x22e24 @0x3d1b8 + readyTouchPress bl 0x22d60 @0x3d1ca (t[0x10]!=0 -> epilogo); cur = ldrb **(GOT 0x3c538+pc = 0x796fc -> 0x10ea3d) @0x3d1c4 (+copia [sp+0xc]); caja 1 @0x3d1e2 isTouchInBox @0x22fac (t0,t4, 0x0a, 0x10a, 0x28, 0x28) -> (s8)cur > 5 -> cur-6 @0x3d21a; caja 2 @0x3d206 (t0,t4, 0xd7, 0x10a, 0x28, 0x28) -> (s8)cur <= 0x17 -> cur+6; 6 barras @0x3d21e-6e (r5=idx 0..5, r6=y empieza 0x36 suma 0x25 @0x3d26a): isTouchInBox (t0,t4, x=0x14 fijo, y=0x36+0x25*i, w=0xdc, h=0x21); hit @0x3d236: *(byte)**(GOT 0x3c4ae+pc = 0x796f0 -> 0x10ea3e) = idx strb @0x3d242 + cur = idx + 6*(s8)(cur/6) (__aeabi_idiv blx 0x6e9b8 r1=6 @0x3d24a + muls/adds @0x3d250-64 + strb [r7] @0x3d258) + play(0x1b,0) @0x3d25e; cierre @0x3d270-86: r2 = *(int*)**(GOT 0x3bf7e+pc = 0x791f8 -> 0x1ec190) - 0x28 @0x3d27a-82, isTouchInBox (t0,t4 via ldm r4!,{r0,r1} @0x3d274, r2, y=0 (r7=r0=0 del ultimo miss @0x3d272), 0x28, 0x28); hit: setGamePlayStatus(2) @0x3d28e-90 + play(0x1b,0) @0x3d294-98 + *(byte)**(GOT 0x3bfb8+pc = 0x7925c -> 0x10edf1) = 2 strb @0x3d29e-a4 (misma global que la caja 2 del touch Select u126)) | ingamemenu.c, ingamemenu.h |
| 0x3b5c8 | 0x4b5c8 | `inGameMenuSelectKey` | PORTADA (u126: ingamemenu.c ingamemenu_select_key; gate bKey **0x1066f8 @0x3b5d6 + kc **0x1066f4 @0x3b5de; -1/0x32 arriba @0x3b62a (a3e=u8(a3e-3) @0x3b630-36; si bit7 @0x3b63a-40 -> a3e=u8(v+6) @0x3b65c), -2/0x38 abajo @0x3b642 (a3e=u8(a3e+3); si (s8)>8 @0x3b654-56 -> a3e=u8(v-6)), -3/0x34 izq @0x3b660 (0->8, si no a3e-1), -4/0x36 der @0x3b672 (8->0, si no a3e+1), -0x10/0x30 -> setGamePlayStatus(2) bl 0x22850 @0x3b79c, -5/0x35 confirmar @0x3b68a: sel=(s8)*0x10ea3e @0x3b690; sel>8 (bhi unsigned @0x3b692-96) -> change((s8)*0x10e98a,1) directo @0x3b78a-94; tabla __gnu_thumb1_case_uqi @0x3b69c (bytes crudos 05 09 0d 11 15 20 24 3d 73 @0x3b69c): 0/1/2->0x3b6a6/ae/b6 (strb 0/1/2 en **0x10e98a + change), 3->0x3b6be (strb 4), 4->0x3b6c6 (strb 0x16 en 0x10e98a, strb 2 en **0x10e9d1, checkCraftCrystal bl 0x2834c @0x3b6d6, sin change), 5->0x3b6dc (strb 5), 6->save 0x3b6e4 (canISave bl 0x34614: ret==0 -> popup rojo 0xf03300/-1/1 "KEY_STR_65" 0x764f2; si no popup 0xfff9d7/-1/4 tarifa 0x74d93 + setProcessingType(5) bl 0x27c10 @0x3b710 + **0x10ede0=0 @0x3b77e), 7->cash 0x3b716 (getCashDungeonPlayStruct bl 0x50d90 OMITIDA red; c=(s8)ret[0] @0x3b71c: c!=0 -> popup 0xfff9d7/-1/4 "KEY_STR_64" 0x764fd + **0x10ede0=0; canISave!=0 @0x3b72c -> popup 0xfff9d7/-1/4 tarifa + setProcessingType(6) @0x3b758 + **0x10ede0=0; si no popup rojo 0xf03300/-1/1), 8->0x3b782 (strb 7); change bl 0x2cbb0 @0x3b794 con r0=(s8)**0x10e98a, r1=1) | ingamemenu.c, ingamemenu.h |
| 0x3b7dc | 0x4b7dc | `inGameMenuSelectTouch` | PORTADA (u126: ingamemenu.c ingamemenu_select_touch; getTouchEvent bl 0x22e24 + readyTouchPress bl 0x22d60 (t[0x10]!=0 -> epilogo); CX=*(int*)0x1ec188, CY=*(int*)0x1ec184, SCRHEIGHT=*(int*)0x1ec18c; r7=0xff hit @0x3b7f6; loop 9 celdas @0x3b80c-6c: col=c%3 (idivmod 0x6ea94, resto r1) @0x3b81e, row=c/3 (idiv 0x6e9b8, cociente r0) @0x3b836, caja isTouchInBox @0x22fac (CX-0x76+0x6e*col-0x23, CY-0x50+0x46*row-0x19, 0x5a, 0x46) -> hit=c + *0x10ea3e=c @0x3b862; hit==-1 ((u8)r7>8 @0x3b874): caja cierre 1 @0x3b9a8 (0, SCRHEIGHT-0x23, 0x9b, 0x23) -> setGamePlayStatus(4) bl 0x22850 @0x3b9c8 + change(0x22,1) @0x3b9cc-d0; caja cierre 2 @0x3b9d6 (SCRWIDTH-0x28, SCRHEIGHT-0x23, 0x28, 0x28; r3=SCRHEIGHT-0x23 se arrastra del calculo de la caja 1 porque isTouchInBox @0x22fac..d2 no toca r1/r3) -> setGamePlayStatus(2) + *0x10edf1=2 strb @0x3b9f4-fa (GOT 0x7925c->0x10edf1); hit: case_uqi @0x3b87c (bytes crudos c1 c1 c1 05 07 c1 0f 11 13): 0,1,2,5->0x3b9fe (r7=r3=idx @0x3b870 adds r3,r7,#0), 3->0x3b886 (r7=4), 4->0x3b88a (strb 2 en **0x10e9d1 @0x3b890 + checkCraftCrystal bl 0x2834c @0x3b892, r7=0x16), 6->0x3b89a (r7=0x21), 7->0x3b89e (r7=0x12), 8->0x3b8a2 (r7=7); strb r7 en **0x10e98a @0x3b8b0; r7==0x12 @0x3b8b8 -> rama cash @0x3b934 (a16=(s16)**0x110a16 ldrsh GOT 0x7953c: ==2 -> popup 0xfff9d7/-1/4 "KEY_STR_2052" 0x76515 + **0x10ede0=0 @0x3b994-9a; si no c=(s8)ret[0] de 0x50d90: c!=0 -> popup "KEY_STR_64" + ede0=0, canISave!=0 -> popup tarifa + setProcessingType(6) + ede0=0, si no popup rojo; TODAS las vias salen sin 0x3b99c); r7==0x21 @0x3b8bc -> canISave bl 0x34614 @0x3b8c0: ret==0 -> popup 0xfff9d7/-1/1 "KEY_STR_2029" 0x76508 @0x3b8cc + s2 (byte **0x10e988)=1 @0x3b8d8 + **0x7cdb8=(u8)**0x106758 @0x3b8de-e4 + **0x7cdb9=in_game_status @0x3b8ea + r7=0x22 movs @0x3b8e4 (-> change(0x22,1)); ret!=0 -> do_can_i_save inline (setProcessingType 5/6 @0x3b8f4-908, **0x10ede0=0); default 0x3b99c: setGamePlayStatus(4) @0x3b9a0 + change((s8)r7,1) @0x3b9a4-a8; GOT 0x79884->0x7cdb8, 0x79888->0x7cdb9, 0x793d0->0x106758, 0x793d4->0x10ea41) | ingamemenu.c, ingamemenu.h |
| 0x34648 | 0x44648 | `inGameMenuSetSystemKey` | PORTADA (u128: ingamemenu.c ingamemenu_setsystem_key; sel = getSelectIndex bl 0x28d80 @0x3464a (**GOT 0x79650 -> 0x10ea98); gate bKey **0x1066f8 @0x34656-5e + kc **0x1066f4 @0x34660-64; -1/0x32 -> setSelectIndex((sel==0)?3:sel-1) bl 0x28d70 @0x346a4 SIN play, -2/0x38 -> (sel==3)?0:sel+1, -0x10/0x30 @0x3473a -> change(0x1c,0) bl 0x2cbb0 @0x3473e (caso 0x1c init=0: a3e=*0x10e98a @0x2cc32 + popup_type=0) + *0x10ea3e=8 strb @0x3474a (**GOT 0x796f0, DESPUES del change) + play(0x1c,0) @0x3474e; -5/0x35 @0x346aa: (u32)sel>3 bhi @0x346ac -> solo play(0x1b,0); tabla case_uqi @0x346b4 = 02 28 2a 2f (target = 0x346b4 + 2*byte, bl 0x6e990 @0x346b0): 0->0x346b8 canISave bl 0x34614 @0x346b8: !=0 -> popup(0,-1,0x76102 "KEY_STR_1898",0xfff9d7,-1,4) bl 0x2b334 @0x346d6 + *0x10ede0=0 strb @0x346e2 (**0x79238) + setPopupNextStepType(1) bl 0x277d8 @0x34732 (solo strb r0 @0x277de en byte **GOT 0x795d8 -> 0x10eb0c; r1/r2/r3 en la llamada son basura de registro) + play(0x1b,0); ==0 -> play(0x1b,r6=0) @0x346ea + popup(0,-1,0x75b76 "KEY_STR_2002",0xf03300,-1,1) @0x346fe + play(0x1b,0) SEGUNDO @0x3474e (DOBLE play); 1->0x34704 change(9,0) @0x3470c + play; 2->0x34708 change(0xa,0) + play; 3->0x34712 popup(0,-1,0x7610f "KEY_STR_1899",0xfff9d7,-1,4) @0x34724 + *0x10ede0=0 @0x34730 + setPopupNextStepType(3) @0x34732 + play; resto sin efecto epilogo @0x34752) | ingamemenu.c, ingamemenu.h |
| 0x3459c | 0x4459c | `inGameMenuSetSystemTouch` | PORTADA (u128: ingamemenu.c ingamemenu_setsystem_touch; getTouchEvent bl 0x22e24 @0x345a0 + getButtonUIInfo bl 0x28d64 @0x345a6 (**GOT 0x7964C -> 0x10ea9c = m_stUIButtonArea; OJO 0x79660 -> 0x10ede8 es OTRA global, correccion de pc-rel) + readyTouchPress bl 0x22d60 @0x345b2 (t[0x10]!=0 -> epilogo @0x3460c); r7 = btn[0x10]+8 = btn[4]+8 @0x345aa-ae; loop r6 0..3 @0x345ba-e8: isTouchInBox bl 0x22fac @0x345d2 (t0,t4, x=btn[3] @0x345ca, y=btn[4]+8+btn[8]*i @0x345bc-c4, w=btn[0] @0x345c6, h=btn[1] @0x345ce); hit -> setSelectIndex(i) bl 0x28d70 @0x345dc + pressTouchKeyEvent(-5) bl 0x22f88 @0x34608 (rsbs @0x34606; flag **0x79254 -> 0x1066f8 = 1 strb @0x22f96 + *(int*)**0x79258 -> 0x1066f4 = key str r0 @0x22f9e, store 32 bits que solapa el byte; CORRECCION u212b: la nota anterior decia 0x79248 -> 0x1066b4 / 0x7925c -> 0x10edf1, pc-rel erroneo — ver contract_events §12); cierre @0x345ea-fa: isTouchInBox (t0,t4, SCRWIDTH-0x1f (**0x791f8 -> 0x1ec190) - 0x1f, y heredada de la ultima iteracion i=3 = btn[4]+8+3*btn[8], 0x1f, 0x1f) -> pressTouchKeyEvent(-0x10); el touch NO llama a play) | ingamemenu.c, ingamemenu.h |

### SAVE/LOAD/DATOS — 55 funciones (portadas 48, faltantes 0, entendidas sin port 5, otras 2)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x6b030 | 0x7b030 | `MyReadFile` | PORTADA (u121) | save.c save_my_read_file; si len!=0 @0x6b034-6: dst[i]=(base+off)[i] @0x6b03a-44, cursor+=len @0x6b046-4a, return len @0x6b04c; port usa intptr_t* (adaptación 32→64) |
| 0x34614 | 0x44614 | `canISave` | PORTADA | zone.h |
| 0x606d4 | 0x706d4 | `checkSaveFile` | PORTADA (pre-u120: save.c save_check_save_file; golden u120 tests/save_checkfile_test.py; sprintf "save%d" @0x77150 + MC_fsIsExist bl 0x6c00e @0x60702; 1 si existe save0/1/2, si no 0; callers bl 0x1e8a8/0x1e994/0x1eb50) | save.c, save.h |
| 0x4d4a0 | 0x5d4a0 | `decapData` | PORTADA (pre-u119: save.c save_decap_data, inverso de encapData; guard 7 < size, byte alto con fixup de signo, lectura BE32 @0x6be10, loop xor con i y p[i%3], checksum p[3]; bl desde loadData @0x5d9fc) | save.c, save.h |
| 0x6e878 | 0x7e878 | `decodeDataWithKey` | PORTADA (u121) | save.c save_decode_data_with_key; par XOR: klen=strlen PLT 0x1acf8 @0x6e886, buf[i]^=key[k] @0x6e88e-a6, reset k=0 @0x6e88e-a4 (subs/sbcs/rsbs/ands); sin callers bl |
| 0x6b050 | 0x7b050 | `decodeLZMAImage` | PORTADA (u122) | save.c save_decode_lzma_image: en el binario es stub vacio, bx lr @0x6b050 (2 bytes) y SIN callers bl en .text 0x1ad00..0x6f000 (escaneo encodings BL); no-op 1:1; el binario gana sobre el nombre del catalogo |
| 0x3ae64 | 0x4ae64 | `drawLoadGame` | ENTENDIDO | contract_save §x.2 (u255, corrobora la fila diferida insn-a-insn): drawGameUIWidthBox(0,0x14,0x96,0,0x11) + titulo KEY_STR_1 @0x764d1 + 3 slots drawGameUIBox(CX-0xa0, CY-0x71+i*0x54, 0x140, 0x50) con colores 0x94a6c4/0xffffff; savePos[i]==-1 -> "Empty" @0x764db, si no drawSaveSlot(CX, y+0xc, i); cursor m_byIndex -> GRP_DrawImage(baseImg+0x18, x0+0x12c, y0-0x2b+i*0x54); drawCancelButton 0x60bdc |
| 0x2944c | 0x3944c | `drawOptionData` | PORTADA | grp.c, grp.h, optionsmenu.c … |
| 0x4cd5c | 0x5cd5c | `encapData` | PORTADA (pre-u119: save.c save_encap_data, p[0] con fixup de signo, 2 getRandom(0x7f)+1, intToByte(size>>8) BE @p[4..7], loop p[i] ^= p[i%3]^i, checksum acc en p[3]) | save.c, save.h |
| 0x6e7bc | 0x7e7bc | `encodeDataWithKey` | PORTADA (u121) | save.c save_encode_data_with_key; klen=strlen PLT 0x1acf8 @0x6e7ca, buf[i]^=key[k] @0x6e7d2-ea, reset k=0 solo si k==klen (subs/sbcs/rsbs/ands @0x6e7dc-e4); golden tests/u121_datakey_golden.c |
| 0x45d30 | 0x55d30 | `getArrayDataLength` | PORTADA | enemyai.h, paperdoll.c, rayapp.c |
| 0x6392c | 0x7392c | `getItemListFromData` | PORTADA | shop.c, shop.h, main.c (u115) |
| 0x63124 | 0x73124 | `getItemUseDataIdx` | PORTADA (u114: inven_get_item_use_data_idx en inventory.c; tabla use-item @0xe7ab2 34x8 volcada del binario; caller useItem @0x63150 PORTADA u143) | inventory.c, inventory.h, main.c |
| 0x630f8 | 0x730f8 | `getItemUseDataType` | ENTENDIDO (u114: inven_get_item_use_data_type en inventory.c; tabla @0xe7ab2, contract_save §7; caller useItem @0x63150 PORTADA u143; caller handlePressButton bl @0x349de/común @0x349d6-9ee DOCUMENTADO en contract_hud §16 paso 3 (sub-switch uqi 16 sobre type−7); wiring de port se hará al portear handlePressButton) | inventory.c, inventory.h, main.c |
| 0x22840 | 0x32840 | `getLoadType` | PORTADA (u120: save.c save_get_load_type; getter trivial, retorna *(int32_t*)*(GOT 0x793cc) @0x22844-6; sin callers bl directos) | save.c, save.h |
| 0x6b3a0 | 0x7b3a0 | `getStartDataP` | PORTADA (u121) | save.c save_get_start_data_p: return *(void**)0x79e2c @0x6b3a4; callers bl 0x29f9e/0x29faa |
| 0x21360 | 0x31360 | `handleReadData` | PORTADA (u124: save.c/save.h save_handle_read_data; switch 15 casos via __gnu_thumb1_case_uhi @0x6e9a4 con tabla @0x213e8 (targets 0x21406..0x22490); cabecera: canary GOT 0x792f4, getNetStruct bl 0x6b070, chequeo net[0x810]<=0x3ff, 4x UTIL_ByteToInt bl 0x6bd74 de net+0x810, anti-duplicado net[4/8/0xc]; helpers parse_gift_list 0x1d018 y package_popup 0x1fb74 (checkPackageItem 0x666bc, searchEmptyIdx 0x627ae, putItemToInven 0x65178); makeTempDataBuffer 0x6b24c publicada (save_make_temp_data_buffer); case4 semantica wrapper-exit (0x2249e/0x224a0 = bl 0x20914; b 0x224c4 -> salida comun SIEMPRE tras makeDataPacket); salida comun @0x224c4 reescribe net[4/8/0xc] + trio 0x6b0e4/0x6b128/0x6b16c; epilogo canary @0x2250c; strings 0x7549c..0x7590f; golden tests/u124_readdata_golden.c + espejo tests/save_readdata_test.py 1566 checks, 46+ escenarios S1..S4x) | save.c, save.h |
| 0x6b6bc | 0x7b6bc | `handleReadData1` | OMITIDA red (candidato) | ia-read/FASE0-HANDLEREADDATA.md: getNetworkP, packets recibidos, caller 0x6b810 en netCloseSocket (OMITIDA); decisión final COORD |
| 0x60288 | 0x70288 | `loadBaseImg` | PORTADA | boot.c |
| 0x4d9b0 | 0x5d9b0 | `loadData` | PORTADA | zone.c, zone.h |
| 0x2b580 | 0x3b580 | `loadGameKey` | PORTADA (u129: ingamemenu.c ingamemenu_loadgame_key; r4 = GOT base 0x4e92a+pc(0x2b58a) = 0x79eb4; gate bKey **0x1066f8 ldrb @0x2b58a + kc **0x1066f4 @0x2b594; -1/0x32 -> @0x2b5c2 *0x10edf1=(cur==0)?2:(u8)(cur-1) strb @0x2b5e8 SIN play, -2/0x38 -> @0x2b5d4 (cur==2)?0:(u8)(cur+1), -0x10/0x30 -> @0x2b62c setGameStatusGameMenu(7) bl 0x29eac @0x2b62e + *0x10edf1=1 @0x2b63a + play(0x1c,0) @0x2b63e, -5/0x35 -> @0x2b5ec *0x110a20=(u8)cur strb @0x2b5f6 (**0x7927c; CORRECCION: los apuntes decian 0x1ec1a8, el slot real es 0xfffff3c8 -> 0x7927c -> 0x110a20 por pyelftools) + r1=ldrsh *(s16*)(*0x79278 -> 0x110a22 + (s8)cur*2) @0x2b600: ==-1 popup(0,-1,0x75ca1 coreano "sin datos",0xf03300,-1,4) bl 0x2b334 @0x2b614 (r2=0x4a691+pc(0x2b610)) + *0x10ede0=0 @0x2b61e + play(0x1b,0); !=-1 setLoadType(2) bl 0x22884 @0x2b624 + play(0x1b,0) @0x2b628-3e; resto epilogo @0x2b642) | ingamemenu.c, ingamemenu.h |
| 0x606a0 | 0x706a0 | `loadGamePlayingImgs` | PORTADA | zone.c, zone.h |
| 0x2b39c | 0x3b39c | `loadGameTouch` | PORTADA (u129: ingamemenu.c ingamemenu_loadgame_touch; getTouchEvent bl 0x22e24 @0x2b3a0 + readyTouchPress bl 0x22d60 @0x2b3aa; x0=*0x1ec188-0xa0 (**0x79210) @0x2b3ba, y0=*0x1ec184-0x71 (**0x79214) @0x2b3c4; loop r6 0..2 @0x2b3c8-32: isTouchInBox bl 0x22fac @0x2b3da (x0, y0+0x54*i, 0x140, 0x50; sp[0x10]=res @0x2b3e2); hit -> *0x10edf1=i strb @0x2b3ee (**0x7925c) + *0x110a20=i strb @0x2b3f4 (**0x7927c) + r1=ldrsh [i*2] @0x2b3fa: ==-1 popup(0,-1,0x75c87 "KEY_STR_1894",0xf03300,-1,4) @0x2b40e (r2=0x4a87d+pc(0x2b40a)) + *0x10ede0=0 @0x2b418 SIN play, !=-1 setLoadType(2) @0x2b41e + play(0x1b,0) @0x2b460; cierre @0x2b446: isTouchInBox (t0,t4, SCRWIDTH-0x1f (**0x791f8), y=[sp,0x10]=0 (ultimo miss), 0x1f, 0x1f) -> setGameStatusGameMenu(7) @0x2b450 + *0x10edf1=1 @0x2b45e + play(0x1c, [sp,0x10]=0) @0x2b460) | ingamemenu.c, ingamemenu.h |
| 0x6057c | 0x7057c | `loadItemIconImgs` | ENTENDIDO | contract_save §5 (u188: trazado 1:1, itemIconImg[7] 0x11c5ec, quirk scratch GAME_VERSION) |
| 0x49e30 | 0x59e30 | `loadJoypadFromFile` | PORTADA | save.c `save_load_joypad_from_file` (u117) |
| 0x49acc | 0x59acc | `loadList` | PORTADA | save.c `save_load_list` (u118) |
| 0x5922c | 0x6922c | `loadMyBoots` | PORTADA | paperdoll.c `paperdoll_load_my_boots` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x60354 | 0x70354 | `loadOpenImgs` | PORTADA | boot.c, openimgs.h |
| 0x4f0d4 | 0x5f0d4 | `loadOption` | PORTADA | settings.c, settings.h |
| 0x603cc | 0x703cc | `loadPlayingImgs` | PORTADA | hud.h, objdraw.c |
| 0x23358 | 0x33358 | `loadTile` | PORTADA | map.c, map.h, zone.c … |
| 0x20914 | 0x30914 | `makeDataPacket` | PORTADA (u123: save.c/save.h save_make_data_packet; switch 15 casos via __gnu_thumb1_case_uhi @0x6e9a4 con tabla @0x20928 (targets 0x20946/0x20980/0x20a60/0x20b22/0x20b7c/0x20bcc/0x20c1a/0x20c6e/0x20c7c/0x20cc0/0x20d38/0x20d7e/0x20e12/0x20e62/0x20eec = tipos 1..15); cabecera comun UTIL_IntToByte @0x6bd8c type/arg/0/0 en buf=net+0x10; helpers append 0x1d108 (telefono+modelo+"ver 1.0.2" GOT 0x79228→0xc09ee) y 0x1f01c (send gift, GOT 0x79280 BSS); case3 arg1 = setSendSaveData bl 0x1d37c @0x20aa8 + escala off+20*(off/1024) + makeWriteDataBuffer bl 0x6b200 @0x20ab8; case9/12 comparten cuerpo @0x20c7c/0x20d7e; QUIRK: push/pop {r0,..} @0x20914/0x20f62 → retorna el type ORIGINAL; epilogo @0x20f4e-60: *(u8*)net=2 + trio 0x6b0e4/0x6b128/0x6b16c; guard net NULL defensivo port-only (el ASM @0x20946 bl 0x6b070 no comprueba NULL: solo se llama con red viva); callers bl: NINGUNO directos (bloque red OMITIDA); golden tests/u123_packet_golden.c + espejo tests/save_packet_test.py 106 checks) | save.c, save.h |
| 0x6b4a8 | 0x7b4a8 | `makeDataPacket1` | OMITIDA red (candidato) | u188: getNetworkP + NET_WriteIntInfo/NET_WriteStringInfo (packet saliente de red); llaman successConnectNetwork1 0x6b674 y runNetwork; decisión final COORD |
| 0x1d42c | 0x2d42c | `makeRecoverySaveData` | PORTADA (u119: save.c/save.h save_make_recovery_save_data; re-graba los 5 ficheros desde base+0xc14 con FILE_SaveNSData bl 0x6c214 @0x1d498 usando idx=(s8)buf[off+4] @0x1d486-8 y len BE32 (UTIL_ByteToInt @0x6bd74); callers bl: NINGUNO (bloque red OMITIDA)) | save.c, save.h |
| 0x2d660 | 0x3d660 | `optionDataKey` | PORTADA | optionsmenu.c, optionsmenu.h, rayapp.c |
| 0x2d7e8 | 0x3d7e8 | `optionDataTouch` | PORTADA (u521: optiontouch.c/optiontouch.h option_data_touch; env inyectable OptionTouchEnv + hooks get_touch_event 0x22e24 / ready_touch_press 0x22d60 / close_point_to_rect 0x22fac / press_touch_key_event 0x22f88 (recibe −5/−0x10 negados, igual que el rsbs @0x2d8a0) / change_in_game_menu 0x2cbb0 (r1-quirk = resultado del ÚLTIMO rect del loop 1, siempre 0) / is_pad 0x6c090; CX/CY inyectadas 0x1ec188/0x1ec184, SCRWIDTH literal 480 @0x2d8b0; trazado capstone re-verificado insn a insn 0x2d7e8..0x2d8a8, pool 0x2d8ac..0x2d8b8 contra contract_save §6 (u188): loop 5 filas (CX+0x28, CY−0x48+i*0x24, 0x46, 0x1e) → *selIndex=(u8)i + pressTouchKeyEvent(−5); pad (s8)inGameStatus 0x10ea41==9 && isPad → rect (CX−0xa, CY+0x6c, 0x78, 0x1e) → changeInGameMenu(0x25, quirk); esquina (SCRWIDTH−0x1f, 0, 0x1f, 0x1f) → pressTouchKeyEvent(−0x10). Golden tests/opttouch_test.py + opttouch_golden.c: 559 checks OK. Pendiente cableado en rayapp (Makefile = carril COORD)) | optiontouch.c, optiontouch.h |
| 0x49c38 | 0x59c38 | `readDataBoolean` | PORTADA | save.c `save_read_data_boolean` (entrada STALE: ya estaba portada, verificado u116) |
| 0x49a2c | 0x59a2c | `readDataByte` | PORTADA | dialog.c, dialog.h, map.h |
| 0x49a94 | 0x59a94 | `readDataInt` | PORTADA | save.c `save_read_data_int` (entrada STALE: ya estaba portada, verificado u116) |
| 0x637e4 | 0x737e4 | `readDataItem` | PORTADA | save.c `save_read_data_item` (entrada STALE: ya estaba portada, verificado u115) |
| 0x49a50 | 0x59a50 | `readDataShort` | PORTADA | cutscene.c, cutscene.h, dialog.c … |
| 0x4cfb8 | 0x5cfb8 | `saveData` | PORTADA | zone.h |
| 0x49d3c | 0x59d3c | `saveJoypad2File` | PORTADA | save.c `save_save_joypad_2_file` (u117) |
| 0x494b4 | 0x594b4 | `saveList` | PORTADA | zone.h |
| 0x49914 | 0x59914 | `saveOption` | PORTADA | optionsmenu.c, optionsmenu.h, rayapp.c … |
| 0x22884 | 0x32884 | `setLoadType` | PORTADA | boot.c, rayapp.c, selecthero.c … |
| 0x1c778 | 0x2c778 | `setSecurityKey` | no aplica (JNI: wrapper puro — log __android_log_print blx 0x1acc8 @0x1c788, FindClass com/oddyarts/AurumBladeEXNative/Natives @0x74ab8 via *(0x1062d8)/env *(0x791ec), GetMethodID "setSecurityKey" "(Ljava/lang/String;)V" @0x7490a/0x74919, NewStringUTF con la clave RSA @0x7492f, CallVoidMethod vtable 0x234 @0x1c7e2-f0, DeleteLocalRef 0x5c @0x1c7f4-8; efecto 100% en Java, caja negra JNI) | — |
| 0x1d37c | 0x2d37c | `setSendSaveData` | PORTADA (u119: save.c/save.h save_send_save_data; serializa save0/save1/save2/shareData/list a base+0xc14 (getNetworkStruct @0x6b070 hook): BE32 len (UTIL_IntToByte @0x6bd8c) + idx @+4 + FILE_LoadNSData bl 0x6c220 @0x1d3f0 con getFileSize bl 0x6be34 @0x1d3ca; retorna off; callers bl: NINGUNO) | save.c, save.h |
| 0x22b90 | 0x32b90 | `updateLoad` | PORTADA | boot.c, boot.h |
| 0x498ec | 0x598ec | `writeDataBoolean` | PORTADA | save.c `save_write_data_boolean` (entrada STALE: ya estaba portada, verificado u116) |
| 0x49404 | 0x59404 | `writeDataByte` | PORTADA | save.c `save_write_data_byte` (entrada STALE: ya estaba portada, verificado u116) |
| 0x49470 | 0x59470 | `writeDataInt` | PORTADA | settings.h |
| 0x6370c | 0x7370c | `writeDataItem` | PORTADA | save.c `save_write_data_item` (entrada STALE: ya estaba portada, verificado u115) |
| 0x496b8 | 0x596b8 | `writeDataLong` | PORTADA | save.c `save_write_data_long` (u116) |
| 0x49428 | 0x59428 | `writeDataShort` | PORTADA | save.c `save_write_data_short` (entrada STALE: ya estaba portada, verificado u116) |

### COMBATE/SKILLS — 100 funciones (portadas 99, faltantes 0, entendidas sin port 1) — 12 filas stale corregidas u-BM5.87/u-BM5.89 (beams/lasers §1.5-1.9, frees/loads §1.1/§6/§18.4: duplicadas de EFECTOS/CARGA IMAGENES)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x54070 | 0x64070 | `ACTION_ATTACK_commonAct` | PORTADA | combat.c, combat.h, enemyai.h … |
| 0x5afa4 | 0x6afa4 | `addHit` | PORTADA | combat.c, combat.h, main.c |
| 0x531bc | 0x631bc | `attackEnemyInCircle` | PORTADA | combat.c (walk + skillHit/normalHit + fly), combat.h, main.c (op aec) |
| 0x532e0 | 0x632e0 | `attackEnemyInRect` | PORTADA | combat.c (walk + skillHit/normalHit + fly), combat.h, main.c (op aer) |
| 0x57418 | 0x67418 | `attackEnemyUsingSkill` | PORTADA | combat.c (req + mult dir_tbl + setHitNewPos + search/skillHit + fly; area via rect/circle), combat.h, main.c (op aeu) |
| 0x32c9c | 0x42c9c | `bladeSimpleInfoKey` | PORTADA (u524: ingamemenu.c ingamemenu_bladesimpleinfo_key; asm re-verificado insn a insn: gate bKey **(0x1066f8) != 0; kc == -5 (adds #5 beq @0x32cb2) || kc == 0x35 (cmp beq @0x32cc6) caen AMBOS en bloque 0x32cc8 — CORRECCION §2.3: el reparto seleccionar/subir-nivel lo hace idx2==3, no la tecla; idx2==3 -> selectBlade(0x7d808)=idx + setPopupType(0) + play(0x1b,0); idx2!=3 -> lvl=bladeLevel[idx] (0x11bc09), (s8)lvl<=1 solo play(0x1b,0), si no bladeLevel[idx]=lvl-1 + bladePoints[idx*3 + (s8)idx2]+=1 (CORRECCION §2.3: offset idx*3+(s8)idx2, errata del "stride 4" de u153) + play(0x1b,0); cierre kc==0x30 || kc==-0x10 -> setPopupType(0) + play(0x1c,0). Golden tests/blsimpleinfo_test.py 667 checks) | ingamemenu.c, ingamemenu.h |
| 0x32d48 | 0x42d48 | `bladeSimpleInfoTouch` | PORTADA (u524: ingamemenu.c ingamemenu_bladesimpleinfo_touch; asm re-verificado: getTouchEvent 0x22e24, readyTouchPress 0x22d60 != 0 -> nada; closePointToRect 0x22fac(t.x, t.y, 0x136, SCRHEIGHT-0x41, 0x64, 0x23) — HIPÓTESIS §2.4 RESUELTA (r2 = 0x9b<<1 = 0x136, r3 = SCRHEIGHT-0x41); hit -> selectBlade(0x7d808) = idx (0x10ea3e) + setPopupType(0) + play(0x1b,0). Golden blsimpleinfo_test) | ingamemenu.c, ingamemenu.h |
| 0x5caa0 | 0x6caa0 | `callBossReadyAttackEffect` | PORTADO | port/src/combat.c combat_call_boss_ready_attack_effect (u549) + docs/contract_combate.md §10.1 + golden tests/bossready_test.py |
| 0x47734 | 0x57734 | `canBossDamage` | PORTADA | combat.c, combat.h |
| 0x4f440 | 0x5f440 | `checkCanUseSkillMap` | PORTADA | skill.c, skill.h |
| 0x29974 | 0x39974 | `checkRegistQuickSlotSkill` | PORTADA | inventory.c, inventory.h (u543, §2.1) |
| 0x4b87c | 0x5b87c | `checkSpecialComboKey` | PORTADA | combat.c, combat.h, main.c |
| 0x4b494 | 0x5b494 | `clearMissile` | PORTADA | skill.c, skill.h |
| 0x22fec | 0x32fec | `createAttackEffect` | PORTADA | combat.c (tablas 0x89444/0x89448/0x8944c + hooks effect), combat.h, main.c (op cae) |
| 0x56b5c | 0x66b5c | `createSkillEffect` | PORTADO | port/src/combat.c combat_create_skill_effect (u550) + docs/contract_combate.md §7.2 + golden tests/skillexec_test.py |
| 0x6b8b8 | 0x7b8b8 | `createSkillObject` | PORTADA | skill.c, skill.h, main.c |
| 0x56ad8 | 0x66ad8 | `createSkillScreenEffect` | PORTADO | port/src/combat.c combat_create_skill_screen_effect (u550) + docs/contract_combate.md §7.1 + golden tests/skillexec_test.py |
| 0x32810 | 0x42810 | `drawBladeSimpleInfo` | ENTENDIDO | docs/contract_combate.md §2.2 (u153, sin port) |
| 0x67628 | 0x77628 | `drawBossCanonBeam` | ENTENDIDO | docs/contract_combate.md §1.10 (u152, sin port) |
| 0x676bc | 0x776bc | `drawBossMardukBeam` | ENTENDIDO | docs/contract_combate.md §1.11 (u152, sin port) |
| 0x67568 | 0x77568 | `drawBossSkillLaser` | ENTENDIDO | docs/contract_combate.md §1.9 (u152, sin port) |
| 0x48c50 | 0x58c50 | `drawCriticalPrint` | PORTADA | combat.c, combat.h (u544, §5.2 con 4 correcciones) |
| 0x467c8 | 0x567c8 | `drawDamagePrint` | PORTADA | combat.c, combat.h (u545, §5.1 con 6 correcciones) |
| 0x4b5a8 | 0x5b5a8 | `drawGrenade` | PORTADO | port/src/combat.c combat_draw_grenade (u546) + docs/contract_combate.md §5.3 + golden tests/grenadedraw_test.py |
| 0x333f8 | 0x433f8 | `drawInGameMenuSkillTree` | ENTENDIDO | docs/contract_combate.md §4 (u155, sin port) |
| 0x67260 | 0x77260 | `drawLaser` | ENTENDIDO | docs/contract_combate.md §1.7 (u152, sin port) |
| 0x673dc | 0x773dc | `drawLaserEffect` | ENTENDIDO | docs/contract_combate.md §1.8 (u152, sin port) |
| 0x4b620 | 0x5b620 | `drawMissile` | PORTADO | port/src/combat.c combat_draw_missile (u547) + docs/contract_combate.md §5.4 + golden tests/missiledraw_test.py |
| 0x67158 | 0x77158 | `drawRedRushBeam` | ENTENDIDO | docs/contract_combate.md §1.5 (u152, sin port) |
| 0x32da4 | 0x42da4 | `drawSkillSimpleInfo` | ENTENDIDO | docs/contract_combate.md §3 (u154, sin port) |
| 0x67190 | 0x77190 | `drawYellowFocusBeam` | ENTENDIDO | docs/contract_combate.md §1.6 (u152, sin port) |
| 0x475e0 | 0x575e0 | `elementDamage` | PORTADA | combat.c, combat.h |
| 0x67038 | 0x77038 | `freeAttackEffectImages` | ENTENDIDO | docs/contract_combate.md §1.1 (u152, sin port) |
| 0x604d0 | 0x704d0 | `freeCombatEffectImgs` | PORTADA (u541: combat_free_effect_imgs en combat.c/h con CombatImgEnv — 17 entradas sobre *(GOT 0x79968) = 0x11c62c: GL_DestroyTexture 0x6cc84 si != 0 y slot = 0; *g_nFreeMemory (via 0x79458) = 0; anchors verificados con bytes crudos (0x604fc->0x79968, 0x60500->0x79458); golden combatimgs_test.py 4 casos) | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py |
| 0x60638 | 0x70638 | `freeSkillIconImgs` | PORTADA (u541: combat_free_skill_icon_imgs en combat.c/h — 3 entradas sobre *(GOT 0x797dc) = 0x11c5e0, mismo patrón; *g_nFreeMemory = 0; golden combatimgs_test.py) | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py |
| 0x32c9c | 0x42c9c | `bladeSimpleInfoKey` | PORTADA | blade.c (blade_info_blade_simple_info_key, u-BM5.83; golden tests/bladeinfo_test.py; stride 4 del bladePoints (idx*4) y gate lvl > 1 verificados) |
| 0x32d48 | 0x42d48 | `bladeSimpleInfoTouch` | PORTADA | blade.c (blade_info_blade_simple_info_touch, u-BM5.83; golden tests/bladeinfo_test.py; rect (0x136, SCRHEIGHT-0x41, 0x64, 0x23) confirmado) |
| 0x5caa0 | 0x6caa0 | `callBossReadyAttackEffect` | PORTADA | boss.c (boss_call_ready_attack_effect, u-BM5.88; golden tests/bossready_test.py; getBossDataValue vía port real boss_data_value con fase *(0x79c80); ramas 0x23/0x24 con flags 0/1 y offsets +0x3c/-0x3c/-0x73; total pedido ANTES de ajustar y) |
| 0x47734 | 0x57734 | `canBossDamage` | PORTADA | combat.c, combat.h |
| 0x4f440 | 0x5f440 | `checkCanUseSkillMap` | PORTADA | skill.c, skill.h |
| 0x29974 | 0x39974 | `checkRegistQuickSlotSkill` | PORTADA | blade.c (blade_info_check_regist_quickslot_skill, u-BM5.83; golden tests/bladeinfo_test.py; tabla *(0x795c4) filas 0xa, tipo s8 + id s16 @2) |
| 0x4b87c | 0x5b87c | `checkSpecialComboKey` | PORTADA | combat.c, combat.h, main.c |
| 0x4b494 | 0x5b494 | `clearMissile` | PORTADA | skill.c, skill.h |
| 0x22fec | 0x32fec | `createAttackEffect` | PORTADA | combat.c (tablas 0x89444/0x89448/0x8944c + hooks effect), combat.h, main.c (op cae) |
| 0x56b5c | 0x66b5c | `createSkillEffect` | PORTADA | combat.c (combat_create_skill_effect, u-BM5.87; golden tests/skillfx_test.py; gates 0x7b/0x7c con bit0 de unit[0xc] en condiciones OPUESTAS; dur = (s16)hit_data[skill*9] - f si (s8)moving <= 1, si no effectTotalFrame; skipMakeEffect port real; contador unit[0x30] con wrap 9->1, store en unit+(cnt+0xc)*4+4) |
| 0x6b8b8 | 0x7b8b8 | `createSkillObject` | PORTADA | skill.c, skill.h, main.c |
| 0x56ad8 | 0x66ad8 | `createSkillScreenEffect` | PORTADA | combat.c (combat_create_skill_screen_effect, u-BM5.87; golden tests/skillfx_test.py; ERRATA §7.1: setScreenEffect con 2 primeros args a 0 (r0/r1); color = colorSet[(s8)COLOR_DATA[fila*5+f]]; start < 0 aborta TODO) |
| 0x32810 | 0x42810 | `drawBladeSimpleInfo` | PORTADA | blade.c (blade_info_draw_blade_simple_info, u-BM5.83; golden tests/bladeinfo_test.py; erratas §2.2: solo v0/KEY_160 se divide por 10, color 0xfee86d en ambas ramas y=0x9a, skillId2>5 dibuja tmp SIN limpiar (no fila vacia), fila peso [sp]=3/[sp+4]=2 con 7o arg 0x4348b; icono id fija SKILL_DATA+0x1a y srcoff 0x276+idx*0x12) |
| 0x67628 | 0x77628 | `drawBossCanonBeam` | PORTADA | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) |
| 0x676bc | 0x776bc | `drawBossMardukBeam` | PORTADA | effectobj.c (B-M5.6; errata §1.11 — sin tabla de tipos; fila duplicada de EFECTOS, corregida u-BM5.87) |
| 0x67568 | 0x77568 | `drawBossSkillLaser` | PORTADA | effectobj.c (B-M5.8; erratas §1.9 corregidas; fila duplicada de EFECTOS, corregida u-BM5.87) |
| 0x48c50 | 0x58c50 | `drawCriticalPrint` | PORTADA | hud.c (hud_draw_critical_print, u-BM5.81; golden tests/hudcombat_test.py; erratas §5.2: solo dibuja tipo==0; y-0x2d y -6*scale van sobre la Y; icono = *(combat_imgs) SIN indice) |
| 0x467c8 | 0x567c8 | `drawDamagePrint` | PORTADA | hud.c (hud_draw_damage_print, u-BM5.81; golden tests/hudcombat_test.py; erratas §5.0/§5.1: pool *(0x7996c); 0x69240 = GRP_SetScale; casos 12/13 = SetColor+comun (no bloque numero+recorte, que son 14/15); casos 2/4 identicos; caso 0 muta rec[4] -6 persistente y dibuja con la y ORIGINAL; caso 9 cruz DIAGONAL) |
| 0x4b5a8 | 0x5b5a8 | `drawGrenade` | PORTADA | hud.c (hud_draw_grenade, u-BM5.81; golden tests/hudcombat_test.py; errata §5.0/§5.3: grenadeSlot = *(0x799ac), no 0x79eac) |
| 0x333f8 | 0x433f8 | `drawInGameMenuSkillTree` | ENTENDIDO | docs/contract_combate.md §4 (u155, sin port) |
| 0x67260 | 0x77260 | `drawLaser` | PORTADA | effectobj.c (effectobj_draw_laser, B-M5.7; errata §1.7 corregida; fila duplicada de EFECTOS, corregida u-BM5.87) |
| 0x673dc | 0x773dc | `drawLaserEffect` | PORTADA | effectobj.c (B-M5.8; erratas §1.8 corregidas; fila duplicada de EFECTOS, corregida u-BM5.87) |
| 0x4b620 | 0x5b620 | `drawMissile` | PORTADA | hud.c (hud_draw_missile, u-BM5.81; golden tests/hudcombat_test.py; erratas §5.0/§5.4: pool en *(0x79a38) (no 0x79a34 = toast timer quest); directPoint = *(0x7935c) (no 0x79358 = gate u8); srcx 0x10 si ctype==0, si no 0, con [sp+0x10]=1 en ambas ramas) |
| 0x67158 | 0x77158 | `drawRedRushBeam` | PORTADA | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) |
| 0x32da4 | 0x42da4 | `drawSkillSimpleInfo` | PORTADA | blade.c (blade_info_draw_skill_simple_info, u-BM5.84; golden tests/bladeinfo_test.py; erratas §3: titulo y fila nivel con nivel CRUDO (no lvlEff); selector de formula ACTIVA de ambas explicaciones = (s16)rec[+4] (no det[+4]); checks de locale via *(0x79de8) (no game_locale 0x793e8); [sp+8]=0xffffff en el titulo; sprintf de la explicacion con 2 args en activa sel!=0 y pasiva 0x58..0x60) |
| 0x67190 | 0x77190 | `drawYellowFocusBeam` | PORTADA | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) |
| 0x475e0 | 0x575e0 | `elementDamage` | PORTADA | combat.c, combat.h |
| 0x67038 | 0x77038 | `freeAttackEffectImages` | PORTADA | effectimg.c (effectimg_free_for_weapon; fila duplicada de EFECTOS, corregida u-BM5.89) |
| 0x604d0 | 0x704d0 | `freeCombatEffectImgs` | PORTADA | zone.c (zone_free_combat_effect_imgs; fila duplicada de CARGA IMAGENES, corregida u-BM5.89) |
| 0x60638 | 0x70638 | `freeSkillIconImgs` | PORTADA | zone.c (zone_free_skill_icon_imgs; fila duplicada, corregida u-BM5.89) |
| 0x569b8 | 0x669b8 | `getActiveSkillDetailDataIndex` | PORTADA | blade.c, blade.h |
| 0x5772c | 0x6772c | `getActiveSkillDetailDataTotalCounter` | PORTADA | blade.c, blade.h |
| 0x575f0 | 0x675f0 | `getActiveSkillRequireMp` | PORTADA | blade.c, blade.h |
| 0x5809c | 0x6809c | `getBladeDataValue` | PORTADA | blade.c, blade.h |
| 0x58608 | 0x68608 | `getBladeSkill` | PORTADA | blade.c, blade.h |
| 0x584cc | 0x684cc | `getBladeSkillValue` | PORTADA | blade.c, blade.h |
| 0x5c184 | 0x6c184 | `getBossSkillMotionAnimNumber` | PORTADA | bossanim.h, bossanim_tables.h, main.c |
| 0x5c0bc | 0x6c0bc | `getBossSkillReadyMotionAnimNumber` | PORTADA | bossanim.h, bossanim_tables.h, main.c |
| 0x6b974 | 0x7b974 | `getCurrentSkillCount` | PORTADA | skill.c, skill.h |
| 0x47698 | 0x57698 | `getElementDamageType` | PORTADA (u541: combat_get_element_damage_type en combat.c/h — mapeo cruzado verificado insn a insn: elem 1 -> 3 si d1<0 (ands signo), 2 -> 1 si d3<0, 3 -> 4 si d2<0, 4 -> 2 si d4<0, resto 0; tabla uqi 02 08 0c 11 @0x476b0; golden combatimgs_test.py) | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py |
| 0x47698 | 0x57698 | `getElementDamageType` | PORTADA | combat.c (combat_get_element_damage_type, u-BM5.81; golden tests/hudcombat_test.py; ERRATA §6.4: signo INVERTIDO, el asm prueba dX > 0 estricto (d1>0→3, d3>0→1, d2>0→4, d4>0→2; d==0→0), no dX < 0) |
| 0x58d68 | 0x68d68 | `getHeroSkillMotionAnimNumber` | PORTADA | bossanim.h, bossanim_tables.h, main.c … |
| 0x56a04 | 0x66a04 | `getMovingSkillIndex` | PORTADA | skill.c, skill.h, blade.c |
| 0x4b6f0 | 0x5b6f0 | `getNextComboType` | PORTADA | combat.c, combat.h |
| 0x569e0 | 0x669e0 | `getPassiveSkillDetailDataIndex` | PORTADA | blade.c, blade.h |
| 0x6b984 | 0x7b984 | `getPstSkillObject` | PORTADA | skill.c, skill.h |
| 0x5757c | 0x6757c | `getSkillDetailDataValue` | PORTADA | blade.c, blade.h, combat.c |
| 0x6b88c | 0x7b88c | `getSkillObject` | PORTADA | skill.c, skill.h |
| 0x47664 | 0x57664 | `hitElementDamage` | PORTADA | combat.c, combat.h |
| 0x53f04 | 0x63f04 | `hitSwordAttack` | PORTADA | combat.c, combat.h, main.c … |
| 0x52560 | 0x62560 | `hitTargetByLauncher` | PORTADA | skill.c, skill.h, combat.h |
| 0x5340c | 0x6340c | `hitWeaponAttack` | PORTADA | combat.c, combat.h, main.c … |
| 0x351fc | 0x451fc | `inGameMenuSkillTreeKey` | PORTADA (u130: ingamemenu.c ingamemenu_skilltree_key; r5 = GOT base 0x79eb4; dispatcher *0x10eddc (GOT 0x79704): ==1 -> buttonInfoWindowKey bl 0x350f4 @0x35216 (PORTADA shop.c) + return, !=0 y !=2 -> return @0x3520c-14; gate bKey **0x1066f8 ldrb @0x35220-26 + kc **0x1066f4; *0x10eddc=0 @0x3522c; tab = *0x10e9d3 (GOT 0x79674) ldrb @0x35232; cur = *0x10ea3e (GOT 0x796f0) ldrb @0x3527e/90. Tab 0: -0x10/0x30 -> cola comun 0x353d0 change(0x1c,0) bl 0x2cbb0 @0x353d4 + *0x10ea3e=3 @0x353e0 + play(0x1c,0) @0x353e4; -5/0x35 -> v = tabla **0x79550 -> 0x11bc09 [(s8)cur] ldrb (u8) @0x352ae: (s8)v<0 popup(0,-1,0x7628a coreano,0xfff9d7,-1,1) bl 0x2b334 @0x352da, v==0 popup 0x762da @0x352da, v>0 -> *0x10ea3e=3 @0x352e8 + setPopupType(0x16) bl 0x29e14 @0x352ea; SIEMPRE play(0x1b,0) @0x353cc-3e4; -1/0x32 -> (s8)cur>0 -> cur-1 @0x35280-8a SIN play, -2/0x38 -> (s8)cur<=4 -> cur+1 @0x35294-9e, 0x33 -> *0x10e9d3=1 @0x352f2 + *0x10ea3e=tab(0) @0x352f8 SIN play. Tab B: -1/0x32 (s8)cur>3 -> cur-4 @0x3534c, -2/0x38 (s8)cur<=0xb -> cur+4 @0x3535e, 0x34 -> md=(s8)cur%4 (ands 0x80000003 + idioma ((x-1)|-4)+1 @0x3536e-7e) >0 -> cur-1 @0x35382, -4/0x36 md!=3 -> cur+1 @0x353ac, -5/0x35 -> gate *0x10ea39 (GOT 0x79678) ldrb/bhi @0x353b6-ba >0x7f SIN play; si no *0x10eddc=1 @0x353c0 + setButtonInfoIndex(0) bl 0x29b5c @0x353c2 + setDrawItemInfoStartY(0x3e) bl 0x29e04 @0x353c8 (nombre corregido en u194: capstone f4f7 1cfd → 0x29e04) + play(0x1b,0); 0x33 -> nt=(u8)(tab+1) @0x353ea-ee, (s8)nt>2 -> nt=0 @0x353fa, *0x10ea3e=0 @0x35402 SIN play) | ingamemenu.c, ingamemenu.h |
| 0x35ab0 | 0x45ab0 | `inGameMenuSkillTreeTouch` | PORTADA (u130: ingamemenu.c ingamemenu_skilltree_touch; r5 = GOT base 0x79eb4; getTouchEvent bl 0x22e24 @0x35ab4 + readyTouchPress bl 0x22d60 @0x35aba !=0 -> epilogo; cierre 1 @0x35af4: isTouchInBox (x, y, *0x1ec190-0x24 (**0x791f8), *0x1ec184 - (*0x1ec18c (**0x79200 -> 0x1ec18c scrheight)/2)+4, 0x1f, 0x1f) -> setGamePlayStatus(4) bl 0x22850 @0x35b02 + change(0x1c, r1=[sp,8]=ready) bl 0x2cbb0 @0x35b0a + *0x10ea3e=3 @0x35b14 + play(0x1b,ready) @0x35bee-b5a; loop 3 tabs @0x35b1c-6a (0x18+0x46*i, 0x19, 0x3c, 0x1e) bl 0x22fac @0x35b2c: hit -> *0x10e9d3=i @0x35b3e + *0x10ea3e=0 @0x35b44 + *0x10eddc=1 @0x35b4a + setButtonInfoIndex(0) bl 0x29b5c @0x35b4c + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x35b52 + play(0x1b,0); tab=(s8)*0x10e9d3 ldrsb @0x35b72-4. Tab 0: loop 6 filas @0x35b7c-bac (0x14, 0x47+0x25*i, 0xdc, 0x24) bl 0x22fac @0x35b90 (sp[8]=res): hit -> *0x10ea3e=i @0x35b9e + play(0x1b,0) @0x35c64-8; cierre 2 @0x35bc2 (0x136=0x9b lsls 1, *0x1ec18c-0x41, 0x64, 0x23): miss -> epilogo SIN play; hit -> v=ldrsb *(*0x79550 -> 0x11bc09 + (s8)*0x10ea3e) @0x35bd4-da: v>0 -> *0x7d808 (GOT 0x7958c, selectBlade) = (u8)cur strb @0x35be8 + setPopupType(r0=[sp,8]=0) bl 0x29e14 @0x35bea + play(0x1b,0); v<=0 SIN play. Tab B: loop 16 celdas @0x35bf4-c72: col=r6&3 (bx = col<=1 ? 0x2d*col+0x24 : 0x2d*(col-2)+0x97 @0x35bf8-0e), row=r6/4 (by = r6<=7 ? 0x25*row+0x67 : 0x25*(row-2)+0xd9 @0x35c16-28); isTouchInBox (bx-5, by-5, 0x25, 0x25) @0x35c38: hit -> *0x10ea3e=r6 @0x35c44 + gate *0x10ea39 >0x7f ldrb/bhi @0x35c4a-4e -> SIN play; si no *0x10eddc=1 @0x35c58 + setButtonInfoIndex(0) @0x35c5a + setDrawItemInfoStartY2(0x3e) @0x35c60 + play(0x1b,0); cierre 1 (2a vez) @0x35c92 (ldm r4!,{r0,r1} @0x35c78): hit -> setGamePlayStatus(4) @0x35c9c + change(0x1c, r1=r7=0) @0x35ca4 + *0x10ea3e=3 @0x35cb2 + play(0x1b,0); miss -> si *0x10eddc==1 @0x35cba-be y (s8)*0x10e9d3!=0 @0x35cc4-8 y *0x10ea39<=0x7f @0x35cce-d2 -> buttonInfoWindowTouch2(*0x1ec188+0xa, 0x1e) bl 0x35924 @0x35cde (PORTADA main.c/shop.c), SIN play) | ingamemenu.c, ingamemenu.h |
| 0x46b68 | 0x56b68 | `initCriticalPrint` | PORTADA | hud.c, hud.h |
| 0x46b80 | 0x56b80 | `initDamagePrint` | PORTADA | hud.c, hud.h |
| 0x6b838 | 0x7b838 | `initSkillObject` | PORTADA | skill.c, skill.h |
| 0x66ebc | 0x76ebc | `loadAttackEffectImages` | PORTADA | effectimg.c (effectimg_load_for_weapon; fila duplicada de EFECTOS, corregida u-BM5.89) |
| 0x6048c | 0x7048c | `loadCombatEffectImgs` | PORTADA | objdraw.c |
| 0x605f4 | 0x705f4 | `loadSkillIconImgs` | PORTADA (u541: combat_load_skill_icon_imgs en combat.c/h — i 0..2: si slot vacio, sprintf(tmpBuffer 0x10675c, "res/img/skillicon/skillicon_%d.png" @0x773b3, i) + createImage 0x60280(&slot, tmpBuffer) como hook; fmt/tbl/tmp verificados con bytes crudos (0x6062c->fmt 0x773b3, 0x60630->0x797dc, 0x60634->0x7922c); golden combatimgs_test.py) | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py |
| 0x605f4 | 0x705f4 | `loadSkillIconImgs` | PORTADA | zone.c (zone_load_skill_icon_imgs; fila duplicada, corregida u-BM5.89) |
| 0x56cd0 | 0x66cd0 | `makeSkillEffect` | PORTADA | skill.c, skill.h, main.c |
| 0x51634 | 0x61634 | `normalHitUnit` | PORTADA | combat.c, combat.h, main.c … |
| 0x4b4f8 | 0x5b4f8 | `putMissile` | PORTADA | combat.c, combat.h, rayapp.c … |
| 0x6b928 | 0x7b928 | `releaseAllSkillObjects` | PORTADA | skill.c, skill.h |
| 0x4b980 | 0x5b980 | `resetCombo` | PORTADA | combat.c, combat.h, main.c … |
| 0x4b9d8 | 0x5b9d8 | `resetGrenade` | PORTADA | zone.c (zone_reset_grenade; slots 0x799ac/0x79364/0x79318; bl 0x58df0) |
| 0x4bb3c | 0x5bb3c | `searchCloseTarget` | PORTADA | combat.c, combat.h |
| 0x4bbe8 | 0x5bbe8 | `searchCloseTargetInsideRange` | PORTADA | combat.c, combat.h |
| 0x4b4d0 | 0x5b4d0 | `searchMissileSlot` | PORTADA | skill.c, skill.h |
| 0x4bef0 | 0x5bef0 | `searchSwordUnitAttack` | PORTADA | combat.c, combat.h, move.c … |
| 0x58518 | 0x68518 | `setBladeSkillEffect` | PORTADA | blade.c, blade.h, rayapp.c |
| 0x56c94 | 0x66c94 | `setBoomerangInitPos` | PORTADA | skill.c, skill.h |
| 0x4f3e0 | 0x5f3e0 | `setCanUseSkillMap` | PORTADA | zone.c (zone_set_can_use_skill_map; slots 0x79afc/0x79508) |
| 0x4b76c | 0x5b76c | `setCombo` | PORTADA | combat.c, combat.h, main.c |
| 0x46ba0 | 0x56ba0 | `setCriticalPrint` | PORTADA | hud.c, hud.h |
| 0x466c0 | 0x566c0 | `setDamagePrint` | PORTADA | blade.c, enemyai.h, rayapp.c, hud.c |
| 0x573e8 | 0x673e8 | `setHitNewPos` | PORTADA | combat.c, combat.h |
| 0x4bd34 | 0x5bd34 | `setUnitAttackDirection` | PORTADA | combat.c, combat.h, main.c |
| 0x48d38 | 0x58d38 | `setWeaponDamageEffect` | PORTADA | combat.c, combat.h, main.c |
| 0x4ba0c | 0x5ba0c | `shootGrenade` | PORTADA | combat.h |
| 0x52818 | 0x62818 | `skillHitUnit` | PORTADA | combat.c, combat.h, main.c |
| 0x6b990 | 0x7b990 | `updateAllSkillObject` | PORTADA | skill.c `skill_update_all_objects`, skill.h (u-BM5.89) |
| 0x56eb4 | 0x66eb4 | `updateBoomerangPos` | PORTADA | skill.c, skill.h, main.c |
| 0x4be14 | 0x5be14 | `updateCombo` | PORTADA | combat.c, combat.h, main.c … |
| 0x46bd4 | 0x56bd4 | `updateCriticalPrint` | PORTADA | hud.c, hud.h |
| 0x46734 | 0x56734 | `updateDamagePrint` | PORTADA | hud.c, hud.h |
| 0x57268 | 0x67268 | `updateGolemCanonPos` | PORTADA | skill.c, skill.h, main.c |
| 0x525ec | 0x625ec | `updateGrenade` | PORTADO | port/src/combat.c combat_update_grenade (u548) + docs/contract_combate.md §14.1 + golden tests/grenadeupd_test.py |
| 0x525ec | 0x625ec | `updateGrenade` | PORTADA | combat.c (combat_update_grenade, u-BM5.82; golden tests/grenadewtype_test.py; erratas §14.0/§14.1: equipItemInven = *(0x795c0), currentWeaponType = *(0x799a4); 1er arg de closeUnitBetweenPoint es la x; avance con signo s8; re-target con fallback sub[2]/sub[4] si target==0; slots +0x18/+0x1c modelados u32 1-based) |
| 0x57170 | 0x67170 | `updateMeteorPos` | PORTADA | skill.c, skill.h, main.c |
| 0x53bb8 | 0x63bb8 | `updateMissile` | PORTADA | rayapp.c, skill.c, skill.h |
| 0x57354 | 0x67354 | `updateShurikenAttakPos` | PORTADA | skill.c, skill.h, main.c |
| 0x57bc4 | 0x67bc4 | `updateSkill` | PORTADA | skill.c, skill.h, main.c |
| 0x5cd00 | 0x6cd00 | `useBossSkill` | PORTADA | boss.c, boss.h, bossanim.h … |
| 0x57674 | 0x67674 | `useSkill` | PORTADA | skill.c, skill.h, main.c |
| 0x4796c | 0x5796c | `warKeyFire` | ENTENDIDO | contract_combate.md §23 (u199, CERRADO 1:1): encola petición de disparo — firePressed 0x110f02=1 + shotReleased 0x110004=0 tras 4 guards (líder[+0x96]!=4, currentWeaponType 0x7d040>=0, comboDataIdx 0x7d028<0 CORRIGE globals.md "-1=sin arma"→"sin combo", granadas 0x10feec inactivas si arma==2); caller único fieldKeyPressed 0x4f5b8 @0x4f668 (teclas -5/0x35 + byte 0x11018c + checkAndDo); emulación rayapp difiere (guard status 2 no existe en binario). Sin port: deuda M2b | rayapp.c (cola de encadenado emulada, sin port 1:1) |
| 0x47ad8 | 0x57ad8 | `withinRange` | PORTADA | combat.c, combat.h, npcname.c … |

### BOSS — 13 funciones (portadas 13, faltantes 0, entendidas sin port 0)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x23810 | 0x33810 | `checkPositionMoveBoss` | PORTADA | boss.c, boss.h (u295a; tail corregido u542, §15.2) |
| 0x23810 | 0x33810 | `checkPositionMoveBoss` | PORTADA | boss.c `boss_check_position_move_boss` (u295; golden tests/bosstgt_test.py) |
| 0x5bf4c | 0x6bf4c | `createEventBoss` | PORTADA | camera.h |
| 0x5becc | 0x6becc | `getBossDataValue` | PORTADA | bossanim.h, bossanim_tables.h, main.c |
| 0x5c068 | 0x6c068 | `getBossStatusGuardOff` | PORTADA | boss.c, boss.h |
| 0x5bd5c | 0x6bd5c | `initEventBoss` | PORTADA | boss.c `boss_init_event` (u296; golden tests/bossevt_test.py) |
| 0x47778 | 0x57778 | `isBoss` | PORTADA | blade.c, combat.c, combat.h |
| 0x5cc30 | 0x6cc30 | `moveBoss2Target` | PORTADA | boss.h |
| 0x5c078 | 0x6c078 | `setBossDifficultiy` | PORTADA | boss.c, boss.h, bossanim.h … |
| 0x5bf3c | 0x6bf3c | `setBossGuardOff` | PORTADA | boss.c, boss.h |
| 0x5cb88 | 0x6cb88 | `setBossNextPattern` | PORTADA | boss.c, bossanim.c, bossanim.h … |
| 0x5cb34 | 0x6cb34 | `setBossTargetArea` | PORTADA | boss.h |
| 0x5ccb4 | 0x6ccb4 | `spawnBossMonster` | PORTADA | boss.h, bossanim.h, bossanim_tables.h … |
| 0x5cd68 | 0x6cd68 | `updateBossUnit` | PORTADA | boss.c, boss.h, main.c … |

### BUFFS — 27 funciones (portadas 27, faltantes 0, entendidas sin port 0)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x577ec | 0x677ec | `checkActivatedSkillBuff` | PORTADA | combat.c, combat.h, move.c |
| 0x4a71c | 0x5a71c | `clearDialogBuffer` | PORTADA | dialog.c, dialog.h, rayapp.c |
| 0x6e33c | 0x7e33c | `createBackBuffer` | PORTADA (u-BM5.79: boot.c/boot.h boot_create_back_buffer; errata §1: status==0x8cd5 -> glClear(0x4100)+GL_SetCurrentBuffer(2,a2,a3); fallo -> log KEY_STR_1940 y RETURN, SIN exit) | contract_render §1 (u242: FBO helper — glCheckFramebufferStatusOES(GL_FRAMEBUFFER_OES)==0x8cd5 o __android_log_print(4, "AurumBladeEX", msg, ...) + exit(0x41000); glViewport(0, 0, w, h) + GL_SetCurrentBuffer 0x6e1f0(2, w, h); SIN callers BL — patrón vtable render como u192/u239, no reclasificar OMITIDA red unilateralmente) |
| 0x6e280 | 0x7e280 | `createTempBuffer` | PORTADA | boot.c |
| 0x6e180 | 0x7e180 | `deleteBackBuffer` | ENTENDIDO | contract_render §1 (u242: if(arg!=0): GL_DestroyTexture 0x6cc84(*(0x79e84)=buf 0x1ec178), glDeleteRenderbuffersOES(1,&buf)+buf=0, glDeleteFramebuffersOES(1,&fbo 0x1ec17c)+fbo=0; SIN callers BL) |
| 0x6e1b8 | 0x7e1b8 | `deleteTempBuffer` | ENTENDIDO | contract_render §1 (u242: clon byte a byte de deleteBackBuffer con los buffers TEMP: temp_render 0x1ec170 (slot 0x79e8c) y temp_frame 0x1ec174 (slot 0x79e90); SIN callers BL) |
| 0x57e50 | 0x67e50 | `drawHeroBuffIcon` | ENTENDIDO | docs/contract_combate.md §10.5 (u160, sin port) |
| 0x57f20 | 0x67f20 | `drawMonsterBuffIcon` | ENTENDIDO | docs/contract_combate.md §10.6 (u160, sin port) |
| 0x58018 | 0x68018 | `getPlusAbilityByBuf` | PORTADO | port/src/combat.c combat_get_plus_ability_by_buf (u553) + docs/contract_combate.md §10.2 + golden tests/plusability_test.py |
| 0x6e180 | 0x7e180 | `deleteBackBuffer` | PORTADA (u-BM5.79: boot.c/boot.h boot_delete_back_buffer; errata §1: GL_DestroyTexture recibe el ARG de la funcion, no *(0x79e84)) | contract_render §1 (u242: if(arg!=0): GL_DestroyTexture 0x6cc84(*(0x79e84)=buf 0x1ec178), glDeleteRenderbuffersOES(1,&buf)+buf=0, glDeleteFramebuffersOES(1,&fbo 0x1ec17c)+fbo=0; SIN callers BL) |
| 0x6e1b8 | 0x7e1b8 | `deleteTempBuffer` | PORTADA (u-BM5.79: boot.c/boot.h boot_delete_temp_buffer, gemela del back con celdas temp_render/temp_frame) | contract_render §1 (u242: clon byte a byte de deleteBackBuffer con los buffers TEMP: temp_render 0x1ec170 (slot 0x79e8c) y temp_frame 0x1ec174 (slot 0x79e90); SIN callers BL) |
| 0x57e50 | 0x67e50 | `drawHeroBuffIcon` | PORTADA (u-BM5.79: combat.c/combat.h combat_draw_hero_buff_icon; errata §10.5: COLUMNA vertical x=2, y=0x41+0x14*drawn) |
| 0x57f20 | 0x67f20 | `drawMonsterBuffIcon` | PORTADA (u-BM5.79: combat.c/combat.h combat_draw_monster_buff_icon; fila horizontal x0+0x14*i con sx=0x12*idx) |
| 0x58018 | 0x68018 | `getPlusAbilityByBuf` | PORTADA (u-BM5.79: combat.c/combat.h combat_get_plus_ability_by_buf; gates 0x2c/0x2f-0x32/0x35 activado y 0x51-0x53 hp<=40%) |
| 0x56a84 | 0x66a84 | `getUnitAffectedBuffIndex` | PORTADA | combat.c, combat.h |
| 0x56a54 | 0x66a54 | `getUnitUseBuffIndex` | PORTADA | combat.c, combat.h |
| 0x6ba6c | 0x7ba6c | `initBuffStruct` | PORTADA | mystat.c, skill.c, skill.h |
| 0x56982 | 0x66982 | `initUnitAffectedBuff` | PORTADA (u-BM5.79: combat.c/combat.h combat_init_unit_affected_buff, 4 structs @+0x1a8) |
| 0x569a0 | 0x669a0 | `initUnitAllBuffInfo` | PORTADA | mystat.c, mystat.h |
| 0x56948 | 0x66948 | `initUnitUseBuff` | PORTADA (u-BM5.79: combat.c/combat.h combat_init_unit_use_buff, 11 structs @+0xdc) |
| 0x4a77c | 0x5a77c | `loadDialogBuffer` | PORTADA | dialog.c, dialog.h, main.c … |
| 0x6b24c | 0x7b24c | `makeTempDataBuffer` | PORTADA | save.c (save_make_temp_data_buffer, u124), save.h |
| 0x6b200 | 0x7b200 | `makeWriteDataBuffer` | PORTADA (u123: save.c/save.h save_make_write_data_buffer; cur = *(int*)(net+0x12414) @0x6b210; dst = net+cur+0xc14 @0x6b212-1e; n = off-cur @0x6b216; si n>0x3eb @0x6b220-2: memcpy(net+0x24,dst,0x3ec) + cursor+=0x3ec @0x6b22c-3a; si no: memcpy(net+0x24,dst,n) + cursor=off @0x6b224-8; retorna dst (memcpy); caller bl 0x20ab8/0x20b1e (makeDataPacket u123)) | save.c, save.h |
| 0x577d4 | 0x677d4 | `readDataBuff` | PORTADO | docs/contract_combate.md §10.4 (u160, port/src/combat.c combat_write_data_buff + combat_read_data_buff (u552) + golden tests/databuff_test.py) |
| 0x57838 | 0x67838 | `setSkillAffectedBuff` | PORTADO | port/src/combat.c combat_set_skill_affected_buff (u551) + docs/contract_combate.md §7.3 + golden tests/skillbuff_test.py |
| 0x57958 | 0x67958 | `setSkillAllAffectedBuff` | ENTENDIDO | docs/contract_combate.md §7.4 (u158, sin port) |
| 0x57b18 | 0x67b18 | `setSkillBuff` | ENTENDIDO | docs/contract_combate.md §7.5 (u158, sin port) |
| 0x5867c | 0x6867c | `setSummonAffectedBuff` | ENTENDIDO | docs/contract_combate.md §11.2 (u161, sin port) |
| 0x586b8 | 0x686b8 | `setSummonBuff` | ENTENDIDO | docs/contract_combate.md §11.1 (u161, sin port) |
| 0x6ba7a | 0x7ba7a | `updateBuffStruct` | PORTADA | skill.c, skill.h |
| 0x57dd8 | 0x67dd8 | `updateSkillBuff` | PORTADA | skill.c, skill.h |
| 0x577bc | 0x677bc | `writeDataBuff` | PORTADO | docs/contract_combate.md §10.3 (u160, port/src/combat.c combat_write_data_buff + combat_read_data_buff (u552) + golden tests/databuff_test.py) |
| 0x577d4 | 0x677d4 | `readDataBuff` | PORTADA (ERRATA u-BM5.79: ya estaba portada en save.c como save_read_data_buff; fila desactualizada) |
| 0x57838 | 0x67838 | `setSkillAffectedBuff` | PORTADA (u-BM5.79: combat.c/combat.h combat_set_skill_affected_buff; errata §7.3: writes/coords sobre arg2 target, caster solo alimenta isHeroUnit) |
| 0x57958 | 0x67958 | `setSkillAllAffectedBuff` | PORTADA (u-BM5.79: combat.c/combat.h combat_set_skill_all_affected_buff; errata §7.4: modo >= 2 sale antes del loop) |
| 0x57b18 | 0x67b18 | `setSkillBuff` | PORTADA (u-BM5.79: combat.c/combat.h combat_set_skill_buff; errata §7.5: gate INVERTIDO, rec[0]==1 SALE) |
| 0x5867c | 0x6867c | `setSummonAffectedBuff` | PORTADA (u-BM5.79: combat.c/combat.h combat_set_summon_affected_buff; errata §11.1: getBladeSkill(4) con resultado descartado) |
| 0x586b8 | 0x686b8 | `setSummonBuff` | PORTADA (u-BM5.79: combat.c/combat.h combat_set_summon_buff; errata §11.2: rec fijo en offset 0x3f6 de skill_tbl0x12, NO 85*0x12) |
| 0x6ba7a | 0x7ba7a | `updateBuffStruct` | PORTADA | skill.c, skill.h |
| 0x57dd8 | 0x67dd8 | `updateSkillBuff` | PORTADA | skill.c, skill.h |
| 0x577bc | 0x677bc | `writeDataBuff` | PORTADA (ERRATA u-BM5.79: ya estaba portada en save.c como save_write_data_buff; fila desactualizada) |

### EFECTOS/PARTICULAS — 45 funciones (portadas 45, faltantes 0, entendidas sin port 0)

> REV. u-BM5.80: RECONCILIACION COMPLETA — las 32 filas que quedaban como
> "ENTENDIDO sin port" ya estaban porteadas por unidades anteriores (u83/u84
> screenfx/effectstate, B-M5.3..B-M5.9 effectobj/particle/effectimg) con
> auditoria u-BM5.29 CONFORME en screenfx/effectstate; verificado direccion
> por direccion contra port/src. drawTouchEffect 0x22e6c (la ultima
> pendiente real) porteada en u-BM5.80 (hud.c, hud_draw_touch_effect, golden
> tests/hudtouch_test.py; 5 erratas del contrato hud §14 corregidas con
> trazado capstone fresco). BLOQUE CERRADO 45/45.
> REV. BRAVO 2026-12-15 ([C04]): el trazado del clúster 0x66b58..0x67158
> (docs/fase0_efectos_particulas.md §4) añade 6 funciones NO listadas:
> freeEffectObjectUsingIndex 0x66b68, getEffectObjectUsingIndex 0x66bcc,
> createEffectObject 0x66c64, loadAttackEffectImages 0x66ebc,
> freeAttackEffectImages 0x67038, updateAllEffectObject 0x67060 —
> + familia laser/beam 0x67158..0x676bc (7 fns) e initEffectObject
> 0x67ad0 sin fila. Filas añadidas abajo tras la tabla original.

> REV. BRAVO 2026-12-16 (u-BM5.15): las 15 filas prometidas AÑADIDAS
> abajo (6 del clúster + initEffectObject + 7 laser/beam +
> drawEffectObject PORTADA via effectobj.c). Nombres verificados contra
> dynsym del .so; drawEffectObject sigue sin dynsym (ADDR-NO-EN-INDEX
> esperado en la validación del generador).

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x4b4b4 | 0x5b4b4 | `clearAllUiEffects` | PORTADA | zone.h |
| 0x68ed8 | 0x78ed8 | `drawBackAllEffect` | PORTADA | effectobj.c (effectobj_draw_back_all, B-M5.9; golden tests/effectobj_test.py) |
| 0x679ac | 0x779ac | `drawBackScreenEffect` | PORTADA | screenfx.c (screenfx_draw_back, u83; auditoria u-BM5.29 CONFORME; golden tests/screenfx_test.py) |
| 0x68e64 | 0x78e64 | `drawFrontAllEffect` | PORTADA | effectobj.c (effectobj_draw_front_all, B-M5.9; golden tests/effectobj_test.py) |
| 0x67a04 | 0x77a04 | `drawFrontScreenEffect` | PORTADA | screenfx.c (screenfx_draw_front, u83; auditoria u-BM5.29 CONFORME; golden tests/screenfx_test.py) |
| 0x22e6c | 0x32e6c | `drawTouchEffect` | PORTADA | hud.c (hud_draw_touch_effect, u-BM5.80; golden tests/hudtouch_test.py; 5 erratas del contrato hud §14 — ver ESTADO-BRAVO §u-BM5.80). Origen: contract_hud §14 (u244) con 5 erratas corregidas por trazado capstone fresco: gate 1 = game status **(0x793d0)=0x106758 == 4 (no nextFieldMap); gate 2 = contador de press *(0x7932c → 0x1066d0) +0x14 en [1,4] (no load_type); switch uqi 0x6e990 sobre contador-1, tabla @0x22e92 = 02 04 09 06 (SetAlpha 0x7d en caso 3, no caso 2); obj = *(0x792bc) (no 0x792b8/0x10ee04); GRP_DrawImageEX 0x69736 (r3=4, [sp]=7, [sp+4]=1); caller ÚNICO paintGame2 0x22ec4 bl @0x22f5e) |
| 0x5b464 | 0x6b464 | `drawUnitEffect` | PORTADA | rayapp.c |
| 0x66e84 | 0x76e84 | `freeAllEffectImages` | PORTADA | effectimg.c (effectimg_free_all, B-M5.4) |
| 0x67ce0 | 0x77ce0 | `freeAllParticleImages` | PORTADA | particle.c (particle_free_images) |
| 0x66d70 | 0x76d70 | `freeEffectImage` | PORTADA | effectimg.c (release por tipo en effectimg_release_tipo, B-M5.4) |
| 0x66f60 | 0x76f60 | `freeEffectImagesByEffectType` | PORTADA | effectimg.c (B-M5.4) |
| 0x66b58 | 0x76b58 | `getEffectTotalFrame` | PORTADA | effectstate.c (effectstate_total_frame, u84; hook combat.h effect_total_frame) |
| 0x23b2c | 0x33b2c | `getMapParticleIndex` | PORTADA | effectstate.c (effectstate_map_particle_index, u84) |
| 0x67924 | 0x77924 | `getScreenEffect` | PORTADA | screenfx.c (screenfx_state, u83; auditoria u-BM5.29 CONFORME) |
| 0x66d60 | 0x76d60 | `getWeaponEffectDataIndex` | PORTADA | combat.c, combat.h |
| 0x66ce8 | 0x76ce8 | `loadAllEffectImages` | PORTADA | effectimg.c (effectimg_preload_all, B-M5.4) |
| 0x67c7c | 0x77c7c | `loadAllParticleImages` | PORTADA | particle.c (particle_load_images) |
| 0x66be0 | 0x76be0 | `loadEffectImage` | PORTADA | effectimg.c (loader dentro de effectimg_make, B-M5.4) |
| 0x66b80 | 0x76b80 | `releaseAllEffectObjects` | PORTADA | effectimg.c (familia 0x66b80-0x66ea8: effectimg_init/effectimg_free_all, B-M5.4; liberacion en zone.c) |
| 0x67c28 | 0x77c28 | `releaseAllParticleObjects` | PORTADA | particle.c (particle_release_all) |
| 0x476de | 0x576de | `resetCardEffect` | PORTADA | enemyai.c |
| 0x466a4 | 0x566a4 | `resetCutSceneAlphaEffect` | PORTADA | effectstate.c (effectstate_reset_cutscene_alpha, u84) |
| 0x47712 | 0x57712 | `setBaseWeaponEffect` | PORTADA | blade.c, combat.c, rayapp.c |
| 0x23b1c | 0x33b1c | `setMapParticleIndex` | PORTADA | effectstate.c (effectstate_set_map_particle_index, u84) |
| 0x67904 | 0x77904 | `setScreenEffect` | PORTADA | screenfx.c (screenfx_set, u83; auditoria u-BM5.29 CONFORME) |
| 0x48124 | 0x58124 | `setShake` | PORTADA | combat.c, combat.h |
| 0x66d50 | 0x76d50 | `setWeaponEffectDataIndex` | PORTADA | combat.c, combat.h |
| 0x56a9c | 0x66a9c | `skipMakeEffect` | PORTADA | effectstate.c (effectstate_skip_make_effect, u84) |
| 0x67930 | 0x77930 | `updateScreenEffect` | PORTADA | screenfx.c (screenfx_update, u83; auditoria u-BM5.29 CONFORME) |
| 0x48fa8 | 0x58fa8 | `updateShake` | PORTADA | screenfx.c (screenfx_update_shake, u83; auditoria u-BM5.29 CONFORME) |
| 0x66b68 | 0x76b68 | `freeEffectObjectUsingIndex` | PORTADA | skill.c (skill_free_effect_object; rec[8]=-1 por índice + lista 0x79d90 a 0) |
| 0x66bcc | 0x76bcc | `getEffectObjectUsingIndex` | PORTADA | skill.c (skill_get_effect_object) |
| 0x66c64 | 0x76c64 | `createEffectObject` | PORTADA | effectimg.c (effectimg_make; golden tests/effectimg_test.py) |
| 0x66ebc | 0x76ebc | `loadAttackEffectImages` | PORTADA | effectimg.c (effectimg_load_for_weapon; golden loadw) |
| 0x67038 | 0x77038 | `freeAttackEffectImages` | PORTADA | effectimg.c (effectimg_free_for_weapon; golden freew) |
| 0x67060 | 0x77060 | `updateAllEffectObject` | PORTADA | effectimg.c (effectimg_tick_all; golden tick_expiry) |
| 0x67ad0 | 0x77ad0 | `initEffectObject` | PORTADA | effectimg.c (effectimg_init_master; golden initm) |
| 0x67158 | 0x77158 | `drawRedRushBeam` | PORTADA | effectobj.c (B-M5.6; golden tests/effectobj_test.py) |
| 0x67190 | 0x77190 | `drawYellowFocusBeam` | PORTADA | effectobj.c (B-M5.6; golden tests/effectobj_test.py) |
| 0x67260 | 0x77260 | `drawLaser` | PORTADA | effectobj.c (effectobj_draw_laser, B-M5.7; errata §1.7 corregida) |
| 0x673dc | 0x773dc | `drawLaserEffect` | PORTADA | effectobj.c (B-M5.8; erratas §1.8 corregidas) |
| 0x67568 | 0x77568 | `drawBossSkillLaser` | PORTADA | effectobj.c (B-M5.8; erratas §1.9 corregidas) |
| 0x67628 | 0x77628 | `drawBossCanonBeam` | PORTADA | effectobj.c (B-M5.6) |
| 0x676bc | 0x776bc | `drawBossMardukBeam` | PORTADA | effectobj.c (B-M5.6; errata §1.11 — sin tabla de tipos) |
| 0x6776c | 0x7776c | `drawEffectObject` | PORTADA | effectobj.c (effectobj_draw; SIN dynsym — nombre por evidencia; 1:1 contract_combate §19.1 + fase0_efectos_particulas §8; golden tests/effectobj_test.py) |

### UNIDADES/PROGRESION — 117 funciones (portadas 75, faltantes 0, entendidas sin port 42)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x5af28 | 0x6af28 | `addKill` | PORTADA | combat.c, combat.h, kill.c … |
| 0x46df8 | 0x56df8 | `addNewUnit` | PORTADA | cutscene.c, cutscene.h, event.c … |
| 0x47088 | 0x57088 | `checkAndRemoveWarUnitToTarget` | PORTADA (u540: unitpool_check_and_remove_war_unit_to_target en unitpool.c/h — grupo 1: for i < (s8)counts[1]: return_unit_to_pool(units + index[0x28+i]*0x1e0); counts[1] = 0; anchors verificados con bytes crudos: 0x470b8 lit 0x32432 -> 0x794c4, 0x470bc lit 0x3227a -> 0x79318; golden cluster12_test.py 6 casos) | unitpool.c, unitpool.h, tests/cluster12_golden.c, tests/cluster12_test.py |
| 0x47088 | 0x57088 | `checkAndRemoveWarUnitToTarget` | PORTADA | unitpool.c (unitpool_check_and_remove_war_unit_to_target, u-BM5.85; golden tests/fieldunits_test.py; returnUnitToPool 0x46d64 como hook; slots unit_index = indices en host) |
| 0x4e078 | 0x5e078 | `checkDropObjOk` | PORTADA | drop.c, drop.h |
| 0x1d34c | 0x2d34c | `checkExperienceNotRegist` | PORTADA (u534: save_check_experience_not_regist en save.c/save.h — SIEMPRE return 0, stub movs r0,#0; bx lr; rama UI desactivada; golden initdropitem_test.py) | save.c, save.h, tests/initdropitem_golden.c, tests/initdropitem_test.py |
| 0x5fd48 | 0x6fd48 | `checkLevelUp` | PORTADA | levelup.c, levelup.h |
| 0x635b4 | 0x735b4 | `checkUseStatInit` | PORTADA | inventory.c (u145, inven_check_use_stat_init), inventory.h |
| 0x4e038 | 0x5e038 | `clearDropItem` | PORTADA (u290: drop.c drop_clear_all; strh id=-1 ANTES del test, +0x1c = -1 si >= 0, dropItemCheckFlag = 0; golden tests/dropget_test.py) | drop.c, drop.h |
| 0x47a54 | 0x57a54 | `clearFieldAllUnit` | PORTADA (u532: unitpool_clear_field_all_unit en unitpool.c/h; flag = mode>=1 (subs/sbcs, r0 sigue siendo mode); **CORRECCION u532 al contract_unidades §3: semántica INVERTIDA** — el grupo 0 se limpia con flag != 0 (bne 0x47a72 → borrado 0x47a82) y se preserva con flag == 0 (b 0x47a74 → 0x47a98); callers: updateGamePlaying mode=0 (preserva grupo propio, limpia enemigos/NPC), updateLoad mode=1 (borra los 3); count (s8) ldrsb leído UNA vez, returnUnitToPool hook (R), count[g]=0 strb; spawnUnit (0x110020) = 0 word; anchors 0x79318/0x794c4/0x79984 verificados; golden clearfieldallunit_test.py 9 casos (modes 0/1/2)) | unitpool.c, unitpool.h, tests/clearfieldallunit_golden.c, tests/clearfieldallunit_test.py |
| 0x23624 | 0x33624 | `clearUnitPosition` | PORTADA (u537: move_clear_unit_position en move.c/h — w=(s8)board[0x5155] leido UNA vez (ip), h=(s8)board[0x5156] releyendo por pasada exterior, board[0x472c + 0x33*i + j] = 0xff; QUIRK del contrato RESUELTO con capstone: el bucle exterior corre DOS pasadas identicas reales (movs r2,#2; subs/beq 0x23652-0x23656), no artefacto de r2dec; literal 0x5155 @0x23660 y 0x5156 @0x23668 verificados; golden resetmapboard_test.py 4 casos) | move.c, move.h, tests/resetmapboard_golden.c, tests/resetmapboard_test.py |
| 0x47b52 | 0x57b52 | `closeUnitBetween` | PORTADA | combat.c, combat.h |
| 0x47b22 | 0x57b22 | `closeUnitBetweenO` | PORTADA (u540: combat_close_unit_between_o en combat.c/h — 1 si radio^2 >= (u92-x)^2 + (u94-y)^2, truco adcs fiel: carry de cmp unsigned + signos; cuerpo IDENTICO a closeUnitBetweenUP (§12.4) → una implementacion con dos simbolos; golden cluster12_test.py) | combat.c, combat.h, tests/cluster12_golden.c, tests/cluster12_test.py |
| 0x47ae8 | 0x57ae8 | `closeUnitBetweenP` | PORTADA | enemyai.c, rayapp.c |
| 0x47cfc | 0x57cfc | `closeUnitBetweenPoint` | PORTADA | combat.c, combat.h |
| 0x47cd0 | 0x57cd0 | `closeUnitBetweenUP` | PORTADA (u540: combat_close_unit_between_up en combat.c/h — alias de closeUnitBetweenO, cuerpos identicos byte a byte verificados 0x47b22-0x47b50 == 0x47cd0-0x47cfa; golden cluster12_test.py) | combat.c, combat.h, tests/cluster12_golden.c, tests/cluster12_test.py |
| 0x434e4 | 0x534e4 | `createNewUnitImage` | PORTADA (u539: atlas_create_new_unit_image en atlas.c/h con AtlasUnitImgEnv de hooks FILE_GetResourceData 0x6c20c / UTIL_ByteToInt 0x6bd74 / UTIL_ByteToShort 0x6bd9e / GL_CreateSubTextureByImage 0x6cab4 / MC_knlFree 0x6bfc4; **CORRECCION u539 al contract_unidades §16 (trazado u244)**: el ByteToInt(buf,0) es el OFFSET del header (T), NO el count — el count es el primer BE s16 en buf+T y es la cota del bucle; args reales: r0=img (va a GL_ como r1), r1=res (recurso), r2=texOut (puntero que AVANZA 4 por sprite); rejilla 5 columnas: GL_CreateSubTextureByImage(&out[i], img, (i%5)*cw, (i/5)*ch, w_i, h_i) con idivmod 0x6ea94 + idiv 0x6e9b8; coincide con c05_fase2_retrazado.md:3524; golden createnewunitimage_test.py 4 casos) | atlas.c, atlas.h, tests/createnewunitimage_golden.c, tests/createnewunitimage_test.py |
| 0x49088 | 0x59088 | `deleteGroupUnit` | PORTADA | cutscene.c, cutscene.h, enemyai.h … |
| 0x4911c | 0x5911c | `deleteUnit` | PORTADA | boss.c, combat.h, enemyai.h … |
| 0x49338 | 0x59338 | `destroyMonster` | PORTADA (u540: unitpool_destroy_monster en unitpool.c/h — grupo 1 desde el SLOT 1 (ldm r6! con r6 = unitIndex+0xa4): for i=1; (s8)i < (s8)counts[1]; i++ con wrap u8: setUnitStatus(units + index[0x28+i]*0x1e0, 4); anchors verificados con bytes crudos: 0x49368 -> 0x79318, 0x4936c -> 0x794c4; setUnitStatus 0x58df0 como hook; golden cluster12_test.py 6 casos) | unitpool.c, unitpool.h, tests/cluster12_golden.c, tests/cluster12_test.py |
| 0x5ca54 | 0x6ca54 | `drawAlphaUnit` | ENTENDIDO | docs/contract_combate.md §13.3 (u163, sin port) |
| 0x4eb48 | 0x5eb48 | `drawDropItem` | PORTADA (u538: drop_draw_item en drop.c/h con DropDrawEnv de hooks GRP/strings — 15 records x 0x54 sobre drop_array; skip id==-1; blink (int)f18<=0x13 exige g_nGameCounter&1 y el skip salta TAMBIEN la anim del tail; sx/sy = px/py - (s16)fieldMap[0x519e/0x51a0]; oro -2: sprintf "%d %s" (fmt @0x75b40, KEY_STR_190 @0x75b09), sombra = *(GOT 0x79af0) = itemShadow (shadow_sitem.png, loader 0x60288 — anchor omitido por el contrato), icono = gpi[0x39] UNA deref, color fijo 0xf7f1ed (pool @0x4edb8), FillBox x = sx + (id - len/2); cupon 0x311: icono = gpi[0x45] UNA deref (gpi+0xfc+0x18); item: icono itemIconImg[(s8)ITEM_DATA[id*9+8]], suby (s8)ITEM_DATA[id*9+3]*0x12, color getItemStrColor((s8)rec->+0x10) NO (s8)id; etiqueta withinRange <= 0x384; anim: f14-1, wrap 0x19, frames gpi[0xa - t] con t ORIGINAL; 7 CORRECCIONES anotadas en contract_unidades §7; golden dropdrawitem_test.py 4 casos) | drop.c, drop.h, tests/dropdrawitem_golden.c, tests/dropdrawitem_test.py |
| 0x47a54 | 0x57a54 | `clearFieldAllUnit` | ENTENDIDO | contract_unidades §3 |
| 0x23624 | 0x33624 | `clearUnitPosition` | PORTADA | unitpool.c (unitpool_clear_unit_position, u-BM5.85; golden tests/fieldunits_test.py; QUIRK §12.2 CONFIRMADO: bucle exterior DOS pasadas identicas, filas una vez +0x5155, cols por fila +0x5156, buffer +0x472c, 0x33/fila) |
| 0x47b52 | 0x57b52 | `closeUnitBetween` | PORTADA | combat.c, combat.h |
| 0x47b22 | 0x57b22 | `closeUnitBetweenO` | PORTADA | unitpool.c (unitpool_close_unit_between_o, u-BM5.85; golden tests/fieldunits_test.py; truco adcs: 1 si radio^2 >= dist^2) |
| 0x47ae8 | 0x57ae8 | `closeUnitBetweenP` | PORTADA | enemyai.c, rayapp.c |
| 0x47cfc | 0x57cfc | `closeUnitBetweenPoint` | PORTADA | combat.c, combat.h |
| 0x47cd0 | 0x57cd0 | `closeUnitBetweenUP` | PORTADA | unitpool.c (unitpool_close_unit_between_up, u-BM5.85; golden tests/fieldunits_test.py; duplicado byte a byte de closeUnitBetweenO — una impl, dos simbolos) |
| 0x434e4 | 0x534e4 | `createNewUnitImage` | ENTENDIDO | contract_unidades §16 (u244: FILE_GetResourceData 0x6c20c → tabla s16 [n, fw, fh, (x,y)*n]; por sprite i<n: grid 5 col (idiv 5) + GL_CreateSubTextureByImage 0x6cab4; MC_knlFree 0x6bfc4 al final; 10 callers bl región 0x43xxx; fórmula exacta de sy citada por registros, A/B del golden en el port) |
| 0x49088 | 0x59088 | `deleteGroupUnit` | PORTADA | cutscene.c, cutscene.h, enemyai.h … |
| 0x4911c | 0x5911c | `deleteUnit` | PORTADA | boss.c, combat.h, enemyai.h … |
| 0x49338 | 0x59338 | `destroyMonster` | PORTADA | unitpool.c (unitpool_destroy_monster, u-BM5.85; golden tests/fieldunits_test.py; arg1 sin uso CONFIRMADO; entradas 1..n-1 de la lista tipo 1 con setUnitStatus(u,4) port real) |
| 0x5ca54 | 0x6ca54 | `drawAlphaUnit` | PORTADA | combat.c (combat_draw_alpha_unit, u-BM5.86; golden tests/unitdraw_test.py; u[0xc9]=3, *(int*)(u+0xcc)=0x64, drawUnit(u, u[0x92]-scrollX, u[0x94]-scrollY, -1) 4 args (CONFIRMADO u-BM5.53), u[0xc9]=0 al final) |
| 0x4eb48 | 0x5eb48 | `drawDropItem` | ENTENDIDO | contract_unidades §7 |
| 0x3b07c | 0x4b07c | `drawHeroInfo` | ENTENDIDO | contract_unidades §10 (u188: trazado 1:1 completo, 3 tarjetas por heroInfo[0], slots GOT verificados, sin callers estáticos) |
| 0x5b11c | 0x6b11c | `drawKill` | PORTADA | kill.c, kill.h |
| 0x22a00 | 0x32a00 | `drawLoadStatus` | PORTADA | boot.c, boot.h |
| 0x47eb0 | 0x57eb0 | `drawNPCName` | PORTADA | main.c, npcname.c, npcname.h … |
| 0x44d50 | 0x54d50 | `drawNormalSizeUnit` | PORTADA | paperdoll.c, paperdoll.h |
| 0x454b8 | 0x554b8 | `drawScalingUnit` | PORTADA | main.c, paperdoll.c, paperdoll.h … |
| 0x40adc | 0x50adc | `drawSelectHero` | ENTENDIDO | contract_unidades §12 (u188: trazado 1:1 completo, coordina con selectHeroTouch §11, strings/arrays verificados) |
| 0x30990 | 0x40990 | `drawStatUpgrade` | ENTENDIDO | contract_ingamemenu §9 (u187: trazado 1:1 completo, strings verificados) |
| 0x5c83c | 0x6c83c | `drawUnit` | PORTADA | camera.h, main.c, paperdoll.c … |
| 0x46eb8 | 0x56eb8 | `drawUnitHalo` | PORTADA | combat.c (combat_draw_unit_halo, u-BM5.86; golden tests/unitdraw_test.py; tabla halos ELF 0x77840 = {0,4,2,3,-1,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,4,0}; ERRATAS §13.2: img = combat_imgs[tipo+6] no idx+6; SetAlpha de 1 arg, no (alpha,200); DrawImageEX (img,x,y,4,7,1) no (x,y,img); tipo 0x68 SÍ dibuja — tabla[0x15]=0) |
| 0x60730 | 0x70730 | `drawUnitImg` | PORTADA | boss.h, paperdoll.c, paperdoll.h |
| 0x4bfd4 | 0x5bfd4 | `drawWarStat` | PORTADA | hud.c, hud.h, levelup.c … |
| 0x238cc | 0x338cc | `dropUnit` | PORTADA | cutscene.c, cutscene.h, event.c … |
| 0x4e0f4 | 0x5e0f4 | `dropValidCheck` | PORTADA | drop.c, drop.h |
| 0x4ee08 | 0x5ee08 | `getAutoLootState` | PORTADA (u290: drop.c drop_get_auto_loot + drop_auto_loot 0x1101e1; golden droptick_test) | drop.c, drop.h |
| 0x5b338 | 0x6b338 | `getCurrentWeaponType` | PORTADA | combat.c (combat_get_current_weapon_type, u-BM5.82; golden tests/grenadewtype_test.py; errata §14.2: s1==2 devuelve 2 SIN mirar style2 y style2==3 devuelve 0 — el contrato inventaba style2 in {2,3} -> 4) |
| 0x4e7f8 | 0x5e7f8 | `getDropItem` | PORTADA (u291: drop.c drop_get_item + DropGetEnv con globals inyectados verificados en ELF; CORRECCIONES §16.1: gate solo id==-1, putItemToInven(id,1,(s8)rec[0x10]), GEM llena consume el drop sin dar gema, getWeaponItemType==-1 consume sin copia, mod del ret 3/4 sobre rec[+0x18] % 0xdc; golden dropget_test 13 escenarios con stubs) | drop.c, drop.h |
| 0x5b44c | 0x6b44c | `getEnemyType` | PORTADA | blade.c, rayapp.c, reward.c … |
| 0x5fd74 | 0x6fd74 | `getExp` | PORTADA | event.c, levelup.c, levelup.h … |
| 0x479f0 | 0x579f0 | `getGameReadyStatus` | PORTADA | zone.h |
| 0x28da0 | 0x38da0 | `getLogoStatus` | PORTADA | boot.c, shop.c |
| 0x1d33c | 0x2d33c | `getRegistExperience` | PORTADA (u534: save_get_regist_experience en save.c/save.h — ldrb byte m_bRegistExperience 0x1066ae (save_regist_experience), anchor lit 0x5bf0a @0x1d338 base 0x1d334 -> 0x7923e verificado; caller saveOption @0x499a6 — hook regist_experience_get del SaveCtx sigue disponible para wiring) | save.c, save.h |
| 0x50d9c | 0x60d9c | `getRewardFromTarget` | PORTADA | enemyai.h, levelup.h, reward.c … |
| 0x5c258 | 0x6c258 | `getSetNameDefineIdx` | PORTADA | paperdoll.c, paperdoll.h, rayapp.c |
| 0x2471c | 0x3471c | `getStatusValue` | PORTADA | event.c, event.h, main.c … |
| 0x60da2 | 0x70da2 | `getTargetDirection` | PORTADA | skill.c, skill.h |
| 0x60dd2 | 0x70dd2 | `getTargetDirection1` | PORTADA | enemyai.c |
| 0x60d3c | 0x70d3c | `getTargetDirectionU` | PORTADA | combat.c, combat.h |
| 0x46dc0 | 0x56dc0 | `getUnitFromPool` | PORTADA | rayapp.c, unitpool.c, unitpool.h |
| 0x55e24 | 0x65e24 | `goBackTownHero` | ENTENDIDO | contract_unidades §6 |
| 0x4e9b0 | 0x5e9b0 | `handleLootDropItem` | PORTADA (u555: drop.c drop_loot_at(x, y, DropLootEnv*) — withinRange 0x47ad8 hook, getDropItem 0x4e7f8 via hook/real drop_get_item, play 0x58a20 hook, currentComboType u8 (slot 0x79a54, errata del §17 corregida); umbral 0x384; golden tests/droplot_golden.c + droplot_test.py 8 casos) | drop.c, drop.h |
| 0x4ee18 | 0x5ee18 | `handleRemoveDropItem` | PORTADA (u290: drop.c drop_handle_remove; CORRECCIONES §16.3: modulo = (timer tras decremento) % 0x14 — no (timer+1); en tick de pickup el chequeo timer<0 NO se ejecuta; retorno de createParticleObject ignorado; getDropItem como hook 0x4e7f8; golden droptick_test 48 seeds) | drop.c, drop.h |
| 0x4eddc | 0x5eddc | `initDropItem` | PORTADA (u534: drop_init_drop_item en drop.c/drop.h — NO es memset completo: por record de 0x54 escribe SOLO halfword +0x00 = -1 (strh @0x4edf0) y word +0x1c = -1 (str @0x4edf2), 15 records (cota 0x4ec literal @0x4ee04); termina setAutoLootState(0) bl 0x4edcc @0x4edfa; anchor stDropItem lit 0x2accc @0x4ee00 base 0x4ede8 -> 0x79ab4 -> 0x1101e4 verificado; caller initFunction @0x22746; golden initdropitem_test.py 3 casos) | drop.c, drop.h, tests/initdropitem_golden.c, tests/initdropitem_test.py |
| 0x56964 | 0x66964 | `initUnitUseSummon` | ENTENDIDO | docs/contract_combate.md §8.7 (u159, sin port) |
| 0x4b30c | 0x5b30c | `isAlert` | PORTADA | alert.c, alert.h |
| 0x58d48 | 0x68d48 | `isHeroUnit` | PORTADA | combat.c, combat.h, cutscene.h … |
| 0x5b804 | 0x6b804 | `isThisPortalUnit` | PORTADA | minimap.c, minimap.h |
| 0x5fca4 | 0x6fca4 | `levelUp` | PORTADA | levelup.c, levelup.h |
| 0x47ab8 | 0x57ab8 | `loadFieldEnemy` | PORTADA (u531: unitpool_load_field_enemy en unitpool.c — 30 halfwords a 0 en board+0x523e+i*0xa, i en 0..0x12c paso 0xa; literal directa 0x523e @0x47ad4 sin GOT, verificado insn a insn; caller updateGamePlaying +0xf0; golden setallunitposition_test.py 12 casos, dump FLD) | unitpool.c, unitpool.h, tests/setallunitposition_golden.c, tests/setallunitposition_test.py |
| 0x5a2b4 | 0x6a2b4 | `moveFieldUnitToTarget` | PORTADA | enemyai.c, enemyai.h |
| 0x58c80 | 0x68c80 | `newGameUnit` | PORTADA (u529: unitpool_new_game_unit en unitpool.c; 6 words +0x14..+0x28=1, +0x11=0, +0x2c=1, +0x2d=1, +0x2e=0, +0x83=9, word +0x88=0, WORD +0x8c=0xa — CORRECCION u529: el contrato decía byte, el str limpia también +0x8d..+0x8f —, +0x96/0x97=0, +0xc8=0xff, u[0]=type, +0x90=1, +0xc0/+0xc4=0, comboCount 0x11c48c=0 via slot 0x79c2c doble indirección (lit 0x20f70 @0x58cd4, base 0x58cbc, verificado); caller updateLoad +0xba; golden tests/newgameunit_test.py 16 checks) | unitpool.c, unitpool.h, tests/newgameunit_test.py |
| 0x4b3f0 | 0x5b3f0 | `nextAlert` | PORTADA | alert.c, alert.h, popup.c … |
| 0x4b350 | 0x5b350 | `putNewAlert` | PORTADA | alert.c, alert.h, event.c … |
| 0x5aace | 0x6aace | `readDataUnit` | PORTADA (preexistente en save.c save_read_data_unit @save.c:353, orden/offsets del pdc + hooks loadMy* con gates != -1; fila desactualizada, corregida u535 sin cambios de código) | save.c, save.h |
| 0x47d78 | 0x57d78 | `removeUnitFromGroup` | PORTADA (u533: unitpool_remove_unit_from_group en unitpool.c/h — arg3!=0 -> returnUnitToPool(unitIndex[g*0x28+slot]) hook (bl 0x46d64 @0x47d94); count = (u8)unitIndexCount[g] ldrb; compactación j = slot+1 .. (s8)count-1 desplazando u32 hacia la izquierda; store (u8)(count-1) — QUIRK: bound del bucle usa count CON signo, el store SIN signo: count=0 -> 0xff, count=0xff -> 0xfe; anchors GOT base 0x79eb4 (lit 0x32130 @0x47dd4), 0x79318 (0xfffff464), 0x794c4 (0xfffff610) verificados; golden removeunitfromgroup_test.py 10 casos) | unitpool.c, unitpool.h, tests/removeunitfromgroup_golden.c, tests/removeunitfromgroup_test.py |
| 0x23598 | 0x33598 | `removeUnitPosition` | PORTADA | camera.c, camera.h, combat.c … |
| 0x4fa8c | 0x5fa8c | `resetJoyPad4iPad` | PORTADA (u535: ingamemenu_reset_joypad_4_ipad en ingamemenu.c/h, JoyPadEnv {joypad_data 0x10fe1c, joypad_data2 0x10fe7c, joypad_touch_data 0x10fddc, game_playing_img, scr_width/height, hook load_joypad_from_file 0x49e30}; gate isPad() bl 0x6c090 (ldrb g_bScreenScale 0x1ec180); **CORRECCIONES u535 al contract_unidades §4**: store 0x50 es WORD no byte, y JOYPAD_DATA +0x10 = SCRHEIGHT-0x3c (añadido); tabla común 23 words + quirk joypadData+0x10=SCH-0x2d / JOYPAD_DATA+0x10=SCH-0x3c, +0x1c=SCH-0x2d; golden resetjoypad_test.py 3 casos) | ingamemenu.c, ingamemenu.h, tests/resetjoypad_golden.c, tests/resetjoypad_test.py |
| 0x4fb5c | 0x5fb5c | `resetJoyPadTouchdata4iPad` | PORTADA (u535: ingamemenu_reset_joypad_touchdata_4_ipad en ingamemenu.c/h; 8 pares (w,h) u32 = paperdoll_calc_scaled_size(GL_GetImageW/H(img), joypadData[k]); **CORRECCION u535**: imágenes exactas gamePlayingImg[0x47] (par 1), [0x1e] (2), [0x14] (3) y tras adds r6,#4 @0x4fbc6 [0x20] (pares 4-8) — el "+0x7c" del contrato es relativo al puntero ya incrementado; getters 0x6cc9a=[img+0x14] / 0x6cc9e=[img+0x18]; escalas +8/+0x14/+0x20/+0x2c/+0x38/+0x44/+0x50/+0x5c; golden resetjoypad_test.py) | ingamemenu.c, ingamemenu.h, tests/resetjoypad_golden.c, tests/resetjoypad_test.py |
| 0x5aeb4 | 0x6aeb4 | `resetKill` | PORTADA | kill.c, kill.h, zone.c … |
| 0x691c4 | 0x791c4 | `resetLCDInfo` | ENTENDIDO | contract_unidades §1 |
| 0x2366c | 0x3366c | `resetMapBoard` | PORTADA (u537: move_reset_map_board en move.c/h — byte +0x5155 = x, byte +0x5156 = y, halfword +0x5158 = 0x12*x, halfword +0x515a = 0x12*y (muls por 0x12), termina con move_clear_unit_position; literales directos 0x5155/0x5158/0x5156/0x515a @0x2368c..0x23698 verificados por decodificacion de la codificacion str r5,[r2,r5]=0x5155 etc.; caller loadMap @0x25c48; golden resetmapboard_test.py 4 casos) | move.c, move.h, tests/resetmapboard_golden.c, tests/resetmapboard_test.py |
| 0x60e54 | 0x70e54 | `resetMyMoney` | PORTADA | shop.c, shop.h |
| 0x5d174 | 0x6d174 | `resetMyStat` | PORTADA | ingamemenu.c, ingamemenu.h, levelup.c … |
| 0x5ad1a | 0x6ad1a | `resetOurUnitStat` | PORTADA (preexistente en unitpool.c unitpool_reset_our_unit_stat, port 1:1 con golden propio; fila desactualizada, corregida u536 sin cambios de código) | unitpool.c, unitpool.h |
| 0x284cc | 0x384cc | `resetSlotSum` | PORTADA (u113: inven_reset_copy_sum en inventory.c; worker de la copy tab @0x10ff9e: t==3 o (s16)rec[2]<0 -> rec[4]=0; si no rec[4] = getItemTotalCount del cat del item bl 0x65018 @0x28520; hook save.c → real con fallback) | inventory.c, inventory.h, save.c |
| 0x28548 | 0x38548 | `resetSlotSumItemId` | PORTADA (u113: inven_reset_slot_sum_item_id en inventory.c; scan 8 records de la copy tab @0x10ff9e salta t==3, primer (s16)rec[2]==id → resetSlotSum((s8)i); callers @0x6529e/@0x652fe/@0x62ffc) | inventory.c, inventory.h, main.c |
| 0x46d64 | 0x56d64 | `returnUnitToPool` | PORTADA | paperdoll.c `paperdoll_return_unit_to_pool` (u559, cadena 11 freeMy + clearMyField como hook u209 + *g_nFreeMemory=0; golden tests/freemy_golden.c `r` + tests/freemy_test.py 29/29); anterior: ENTENDIDO (PENDIENTE de portar, bloqueada por freeMy<Slot> §3.2, todos porteados en u558) |
| 0x47b80 | 0x57b80 | `searchAndSetEnemyTarget` | PORTADA | combat.c, enemyai.c, enemyai.h |
| 0x491e4 | 0x591e4 | `searchUnit` | PORTADA (u536: unitpool_search_unit en unitpool.c/h — barrido 40 records de directPoint (env->units, slot 0x7935c); type = ldrh [rec+2] s16, (s16)<=0xe se trata como vacio (0); match -> rec base, agotado -> 0; anchor lit 0x3016e @0x4921c base 0x491ee verificado; golden searchunit_test.py 4 casos) | unitpool.c, unitpool.h, tests/searchunit_golden.c, tests/searchunit_test.py |
| 0x49220 | 0x59220 | `searchUnitByPos` | PORTADA (u536: unitpool_search_unit_by_pos en unitpool.c/h — match si cPtO((s16)+0x92)==x && cPtO((s16)+0x94)==y; return rec base o 0; anchor lit 0x30130 @0x49268 base 0x4922c verificado (slot 0x7935c compartido); golden searchunit_test.py) | unitpool.c, unitpool.h, tests/searchunit_golden.c, tests/searchunit_test.py |
| 0x3a7b0 | 0x4a7b0 | `selectHeroTouch` | ENTENDIDO | contract_unidades §11 (u188: trazado 1:1 completo, 4 rects, addNewUnit(idx*6,0) verificado, globals por .dynsym) |
| 0x474a0 | 0x574a0 | `setAllUnitPosition` | PORTADA (u531: unitpool_set_all_unit_position en unitpool.c/h, SetAllUnitPositionEnv {pool, board, hooks check_gate_pos 0x47364 + put_event 0x245dc}; grupo 2 (unitIndex+0x140, count ldrsb [2]) luego grupo 1 (+0xa0, ldrsb [1]) con setUnitMapObjPosition(board, cPtO(+0x92), cPtO(+0x94), (s8)rec[0], 1) REALES; checkGatePos(unitIndex[0]) hook; héroe: (s16)+0x92>=0 -> cPtO, si no -> (s8)board[0x5155]>>1/(s8)board[0x5156]>>1 (literales directas @0x475d8/dc); dropUnit(...,1) real; putEvent(board,2,0,cPtO(+0x92),cPtO(+0x94)) hook releyendo tras dropUnit; anchors 0x79318/0x794c4 verificados; putEvent=0x245dc vaddr correcto en el contrato (0x345dc es la convención offset de contract_events, SIN errata); golden setallunitposition_test.py 12 casos con board+units completos) | unitpool.c, unitpool.h, tests/setallunitposition_golden.c, tests/setallunitposition_test.py |
| 0x4edcc | 0x5edcc | `setAutoLootState` | PORTADA (u534: drop_set_auto_loot_state en drop.c/drop.h — r0 -> byte m_bAutoLoot 0x1101e1 (drop_auto_loot), anchor lit 0x2ad22 @0x4edd8 base 0x4edd2 -> 0x79af4 verificado; callers initDropItem/checkAutoLootItem 0x4f08e/removeCopyItem 0x62dae/putItemToInven 0x651f2/+0x1 0x119705) | drop.c, drop.h |
| 0x4e6ec | 0x5e6ec | `setDropItem` | PORTADA | drop.c, drop.h, reward.h |
| 0x596f4 | 0x696f4 | `setEnemyUnitType` | PORTADA | unitpool.c, unitpool.h |
| 0x22850 | 0x32850 | `setGamePlayStatus` | PORTADA | boot.c, boot.h, ingamemenu.c … |
| 0x479e0 | 0x579e0 | `setGameReadyStatus` | PORTADA (u536: unitpool_set_game_ready_status en unitpool.c/h — r0 -> byte m_byGPlayReadyStatus 0x1101e0, nuevo campo gplay_ready_status en UnitPoolEnv; anchor lit 0x31fca @0x479ec base 0x479e6 -> 0x799b0 verificado) | unitpool.c, unitpool.h, tests/searchunit_golden.c, tests/searchunit_test.py |
| 0x29eac | 0x39eac | `setGameStatusGameMenu` | PORTADA | boot.c, boot.h, ingamemenu.c … |
| 0x4a8c4 | 0x5a8c4 | `setGameStatusGamePlaying` | PORTADA | audio.h, cutscene.c, cutscene.h … |
| 0x58db4 | 0x68db4 | `setHeroStartPos` | PORTADA (u530: unitpool_set_hero_start_pos en unitpool.c/h — hero = unitIndex[0] (indice x0x1e0 sobre units, patron spawn_my_unit), +0x92 = 0x120 (strh), +0x94 = 0x1c2 (strh), +0x97 = 4 (strb), nextFieldMap (0x110efc) = 1 (strh; slots 0x79318/0x79328 via literales directas 0x2055a/0x2054e, bases 0x58dbe/0x58dda); caller setNewUnitAndItem @0x4d92a: hook de u527 sustituido por llamada real con env.next_field_map añadido a SetNewUnitAndItemEnv; golden setnewunitanditem ampliado con NEXTMAP + startpos en dump UNITS, 11 casos OK) | unitpool.c, unitpool.h, tests/setnewunitanditem_golden.c, tests/setnewunitanditem_test.py |
| 0x63bb0 | 0x73bb0 | `setItemLevel` | ENTENDIDO | contract_inventario §6 (u184: trazado 1:1 completo, 6 case tables verificadas byte a byte) |
| 0x28d90 | 0x38d90 | `setLogoStatus` | PORTADA | boot.c |
| 0x5fda8 | 0x6fda8 | `setMyStat` | PORTADA | levelup.h, main.c, move.c … |
| 0x5a870 | 0x6a870 | `setNewTarget` | PORTADA | enemyai.c, enemyai.h |
| 0x4d76c | 0x5d76c | `setNewUnitAndItem` | PORTADA (u527: unitpool_set_new_unit_and_item en unitpool.c/unitpool.h; hero=addNewUnit(0,0), heroID=(byte)selectUnitId, stats base 0xc records 0x100460 -> heroStr1/Vit1/Int1/Dex1 (orden ASM STR,VIT,INT,DEX), 17 flags equip-available con QUIRK inversion 0<->1, equip-detail [cls]/[cls+3] invertidos, equipo inicial CLASS_BASE_ITEM records 0xe: rec+0->slot 3 SIN gate, rec+4->slot 6 gate>=0, freeMyShield SIEMPRE (fuera del gate armor, 0x4d89c), rec+2->slot 4 gate, rec+6->slot 1 gate; resetMyStat + HP/MP=max + setHeroStartPos; initRankingScore((s8)currentSavePos[0]) [red OMITIDA] + loadGemDataFromFile + shareLoadData [red OMITIDA] + initUnitAllBuffInfo; cutscene alpha=1/color=0/alphaValue=0xff; 18 slots GOT verificados (base 0x79eb4, pools 0x4d964-0x4d9ac); golden tests/setnewunitanditem_test.py 11 casos, hooks P/W/S/R/H/K/G/L/B) | unitpool.c, unitpool.h, tests/setnewunitanditem_test.py |
| 0x59724 | 0x69724 | `setNpcUnitType` | PORTADA | npc.h, unitpool.c, unitpool.h |
| 0x5975c | 0x6975c | `setOurUnitType` | PORTADA | npc.h, unitpool.c, unitpool.h |
| 0x1d32c | 0x2d32c | `setRegistExperience` | PORTADA (u534: save_set_regist_experience en save.c/save.h — strb r0 -> byte 0x1066ae; callers initFunction @0x22780, loadOption @0x4f18c) | save.c, save.h |
| 0x58de8 | 0x68de8 | `setUnitDirection` | PORTADA | boss.h, combat.c, combat.h … |
| 0x59290 | 0x69290 | `setUnitImageNumber` | PORTADA | main.c, paperdoll.c, paperdoll.h … |
| 0x235d0 | 0x335d0 | `setUnitMapObjPosition` | PORTADA | camera.c, camera.h, main.c … |
| 0x58d94 | 0x68d94 | `setUnitObjPosition` | PORTADA | npc.h, unitpool.c, unitpool.h |
| 0x58df0 | 0x68df0 | `setUnitStatus` | PORTADA | blade.c, boss.c, boss.h … |
| 0x4926c | 0x5926c | `spawnMonster` | PORTADA | main.c, unitpool.c, unitpool.h … |
| 0x5b898 | 0x6b898 | `spawnMyUnit` | PORTADA (preexistente en unitpool.c unitpool_spawn_my_unit + SpawnMyUnitEnv, port 1:1 con golden propio; fila desactualizada, corregida u536 sin cambios de código) | unitpool.c, unitpool.h |
| 0x30cb0 | 0x40cb0 | `statUpgradeTouch` | PORTADA (u525: ingamemenu.c ingamemenu_stat_upgrade_touch; asm re-verificado insn a insn + pools 0x30e5c..0x30e8c con pyelftools: celdas i=0..3 rects (CX+0x23, CY-0x46+i*0x26, w=0xaa, h=0x1e) — CORRECCION §10: arg5=w arg6=h, el contrato los listaba intercambiados; hit -> pts=líder+0xc0 > 0, (s16)stat <= 399 (lit 0x30e6c, máx 400), stat+=1, pts-=1, resetMyStat, play(0x1e,0); botón A (CX+0x21, CY+0x50, 0x50, 0x23) -> temp=pend + setPopupType([sp+0x14] quirk=0) + play(0x1c,0); botón B (CX+0x7f, CY+0x50, 0x50, 0x23) -> por stat: diff += (s16)heroX1-(s16)tempHeroX ANTES de heroX1=tempHeroX, pts+=diff, resetMyStat, setPopupType(1), play(0x1c,1). Golden tests/statupgradetouch_test.py 539 checks) | ingamemenu.c, ingamemenu.h |
| 0x54808 | 0x64808 | `unitWarMove` | PORTADA | main.c, move.c, move.h … |
| 0x570b0 | 0x670b0 | `updateChaseEnemyPos` | PORTADA | skill.c, skill.h, main.c |
| 0x54710 | 0x64710 | `updateEnemyParty` | ENTENDIDO | contract_combate §21 (u185: dispatcher, gate de pausa, estados muerte 9/10) |
| 0x54260 | 0x64260 | `updateEnemyUnitCommon` | PORTADA | enemyai.c, enemyai.h, rayapp.c |
| 0x5b078 | 0x6b078 | `updateKill` | PORTADA | kill.c, kill.h |
| 0x56f28 | 0x66f28 | `updateMovingToEnemyPos` | PORTADA | skill.c, skill.h, main.c |
| 0x5bacc | 0x6bacc | `updateOurUnit` | ENTENDIDO | contract_combate §22 (u186: seguidor/invocación, 6 estados, caller itera unitIndex[1..] excluyendo héroe) |
| 0x58ecc | 0x68ecc | `updateUnitActionCount` | PORTADA | main.c, rayapp.c, selecthero.c … |
| 0x56f88 | 0x66f88 | `updateUnitMovingForward` | PORTADA | skill.c, skill.h, main.c, unitpool.c |
| 0x5a8f6 | 0x6a8f6 | `writeDataUnit` | PORTADA (preexistente en save.c save_write_data_unit @save.c:170; fila desactualizada, corregida u535 sin cambios de código) | save.c, save.h |

### ITEMS (DB/INTERFAZ) — 54 funciones (portadas 28, faltantes 1, entendidas sin port 25)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x4f070 | 0x5f070 | `checkAutoLootItem` | PORTADA | zone.c, zone.h |
| 0x64a20 | 0x74a20 | `checkCardItem` | ENTENDIDO | contract_items §5 (u222: kind ∈ {0x11,0x12}; sin callers BL, probablemente puntero/muerto) |
| 0x2c5e0 | 0x3c5e0 | `deleteMultiItemPopupKey` | PORTADA | shop.c, shop.h (u100) |
| 0x2c770 | 0x3c770 | `deleteMultiItemPopupTouch` | PORTADA | shop.c, shop.h (u100) |
| 0x28ad8 | 0x38ad8 | `drawDeleteMultiItemPopup` | PORTADA | shop.c, shop.h (u101) |
| 0x30ed8 | 0x40ed8 | `drawGold` | PORTADA | shop.c, shop.h |
| 0x3221c | 0x4221c | `drawItemSelectPopup` | ENTENDIDO | contract_items §1 (u218: popup v1 centrado en screen_a; grid drawItemTmpInven; info drawItemSimpleInfo del record 0x6a*Q[tab]) |
| 0x325a8 | 0x425a8 | `drawItemSelectPopup2` | ENTENDIDO | contract_items §1 (u218: popup v2 x fijos 0/0x1e/0x78; grid drawItemTmpInven2; misma lista Q = *(0x11c93c)) |
| 0x2e0ec | 0x3e0ec | `drawItemSimpleInfo` | ENTENDIDO | contract_items §8 (u266) |
| 0x2e9e8 | 0x3e9e8 | `drawItemSimpleInfo2` | PORTADA | shop.c, shop.h |
| 0x2f318 | 0x3f318 | `drawItemSimpleInfoUsingItemId` | PORTADA | main.c, shop.c, shop.h |
| 0x2ba70 | 0x3ba70 | `drawMakingItemPopup` | ENTENDIDO | contract_items §7 (u224: popup fabricación + completación; caller handleItemInvenPopup 0x3e4ac bl @0x3e5d2; frames 0..29 solo dibujo con icono random de ITEM_DATA por rango de tipo (0x284/0/0x13e/0x1d6); desde frame 30 y gate *(0x10ea58)!=0: setProcessingCounter(0)+setPopupNextStepType(0)+useItem(material), getNew*OpenCashBox (OMITIDA red) → putItemToInven(id,1,(s8)ITEM_DATA[id*9+1]); sel!=1 → rec=último de cat0, setItemLevel(lvl=max(count raiz+0x90, ITEM_OPTION_DATA[id*0x1a+6])+5, clamp count>99), rec+0x10=count, sprintf(rec+0x2a,"%s %s",loc KEY_STR_123,loc namebase 0xf69ad+0x2d*id); común setPopupInfo(KEY_STR_1957,0xffffff,name,id,3,getItemStrColor) + saveData((s8)*0x110a20)+saveList) |
| 0x39e24 | 0x49e24 | `drawProcessItem` | ENTENDIDO | contract_items §9 (u267) |
| 0x4bf4c | 0x5bf4c | `drawSimpleInfoAni` | ENTENDIDO | contract_items §6 (u223: banner getSimpleInfo; espera 30 frames, fade-in 0x32*t<=0x64, tabla rodata 0x77840+0x2e; drawGameUIWidthBox+GL_DrawString; caller drawWarStat) |
| 0x605c0 | 0x705c0 | `freeItemIconImgs` | ENTENDIDO | contract_save §7 (u195: libera itemIconImg[0..6] con GL_DestroyTexture 0x6cc84 + g_nFreeMemory 0x10670c=0 via slot 0x79458; caller freeAllImgs 0x606c6) |
| 0x65964 | 0x75964 | `gatherOverlapItem` | PORTADA (u137: inven_gather_overlap_item en inventory.c; n<=0->return @0x65968-6a; entries=malloc(6*n) blx 0x1acb0 @0x65974 + memset 0xff blx 0x1ad10 @0x65980 (r1=-1 via rsbs @0x65978-7c); fase 1 @0x65984-ce recolecta apilables (b5==0, b5=(s8)ITEM_DATA[id*9+5] via GOT 0x792e0, literal W 0x13948 @0x65a3c) en entries de 6 bytes: idx u16 strh @0x659b2, id @0x659ba, count @0x659c0, r4=(u16)(r4+1) @0x659b6-be; r4==0 -> bl MC_knlFree 0x6bfc4 @0x65a34; fase 2 @0x659d4-a2 DESCENDENTE (r5=0,-6..-6*(r4-1), [sp,#4]=-6*r4 via lsls/subs @0x659da-e0): bl removeItemFromInvenUseIdx 0x62f88 @0x65a02 opera sobre la array de la CATEGORIA del id, no sobre arr; fase 3 @0x65a0c-30 ASCENDENTE: bl putItemToInven 0x65178 @0x65a24 (id,count,0); cola free @0x65a34. Efecto: quita apilables y los re-inserta para fusionarlos) | inventory.c, inventory.h, tests/inven_gov_test.py |
| 0x2cb90 | 0x3cb90 | `getDrawItemInfoStartY` | ENTENDIDO | contract_ingamemenu §11 (u194: accesor 16 B → \*(0x10eaf8 m_nScrollStartY) via slot 0x79694; callers 0x2d99a/0x2db3a/0x2dc60/0x2dec4/0x2e102/0x2e91c/0x35102) |
| 0x2d948 | 0x3d948 | `getDrawItemInfoStartY2` | ENTENDIDO | contract_ingamemenu §11 (u194: accesor 16 B → \*(0x10eaf0 m_nScrollStartY2) via slot 0x796f4; callers 0x2e9fe/0x2f254/0x35946) |
| 0x63a44 | 0x73a44 | `getFoodGroupItemId` | PORTADA (u142: inventory.c inven_get_food_group_item_id(map_data, cur_map, db); re-verificado u142, CORRIGE 3 errores del trazado u138: (1) mapData se lee de la var @0xbe2d6 via GOT 0x79508 (ldr r3,[pc] @0x63a48 + add r3,pc @0x63a50 + ldr @0x63a52), NO via GOT 0x79308/0x106480 (globals.md:152 cita el slot mal); (2) el barrido 2 filtra tipo 0x19 (cmp @0x63ad4), NO 0x12; (3) fuera de rango de group el match es (s8)item[2] != -1: adds #1 + beq @0x63aa2-a8 con beq saltando al avance). Trazado insn a insn: idx = (s16)*cur_map ldrsh @0x63a56 (r2 = *(GOT 0x79324) = &currentFieldMap 0x110efe); entry = map_data + 0x24*idx (movs #0x24 + muls @0x63a58-5c + adds @0x63a5e); group = (u16)ldrh [entry+0xc] @0x63a60 (r5), (s16)group en r2 lsls/asrs @0x63a68-72 (el asm compara con esta vista: cmp r2,#0 @0x63a9e, cmp r1,r2 @0x63a8e), r6 = group&1 (ands @0x63a6a); barrido 1 @0x63a76-0x63ab4 de ITEM_DATA (r7 = ITEM_DATA + 0x1e84 literal @0x63a64-6c, fin = 868*9): t = (s8)item[0] @0x63a78 == 0x12 @0x63a7a-c -> g = (s16)group-1 @0x63a7e; (unsigned)g <= 0xe (cmp/bhi @0x63a80-2): (group&1)==1 -> match v == (s16)group @0x63a8a-90 (ldrsb [item+2]), resto -> match v == g @0x63a94-9a; fuera: (s16)group < 0 -> return -1 (cmp/blt @0x63a9e-a0 -> 0x63b20, literal 0xffff @0x63b38), resto match v != -1; match -> count++ u16 @0x63aaa-ae; count==0 -> return -1 @0x63ab6-b8; n = (s16)count @0x63aba-c; pick = getRandom(n)+1 (bl 0x6baf4 @0x63abe-c2 + adds @0x63ac8); barrido 2 @0x63ac4-0x63b1e: tipo 0x19 @0x63ad4-6 SIN check group<0, mismo predicado; match -> ord++ u16 @0x63afe-802; pick == (s16)ord (lsls/asrs + cmp/beq @0x63b04-0a) -> return (s16)id @0x63b22-4 (id = contador u16 de items @0x63b0c-10); no-0x19 saltan al avance sin check ordinal (bne 0x63b0c); limite (s16)id != 868 (movs #0xd9 + lsls #2 @0x63b14-1a); agotado -> -1. Hallazgo: la tabla real ITEM_DATA NO tiene items tipo 0x19 (tipos presentes {0..16,18,20,22,24,26,28,30}) -> en el juego real la funcion retorna -1 siempre; el port toma db como parametro (precedente inv_itemdb en shop.c) para probar el barrido 2 con tabla sintetica (golden fgix) | inventory.c, inventory.h |
| 0x2d968 | 0x3d968 | `getItemInfoTotalLine` | ENTENDIDO | contract_ingamemenu §11 (u194: accesor 16 B ← \*(0x10eaf4 m_nItemInfoTotalLine); callers 0x2d994/0x2db32/0x2dc5a/0x2debe/0x350fc/0x35940) |
| 0x643b4 | 0x743b4 | `getItemList` | PORTADA (u141: shop.c shop_get_item_list; r6 = GOT base 0x79eb4 (W@0x6467c = 0x15af0 + pc 0x643c4). Prologo @0x643ba-0x64402: bl freeTmpItemInven 0x638dc @0x643ba; *0x10ea4f = 0 (GOT 0x79638) @0x643c8; *0x11c941 = 0 (GOT 0x796d8) @0x643d0; *0x11c940 = 0x70 (GOT 0x796dc) @0x643d4; malloc(0x70) blx 0x1acb0 @0x643d6 -> el MISMO ptr en *0x11c93c (GOT 0x79608) @0x643e0 y *0x11c948 (GOT 0x796e0) @0x643ea; fill buf[i] = 0xff para i < (s8)*0x11c940 (leido por iteracion, ldrsb @0x643fa) @0x643ee-0x64402. Selector: r7 = [sp] (arg); cmp #0xe + bls 0x6440c / b 0x64a10 (return) @0x64404-0a UNSIGNED. Switch Thumb-1 bl 0x6e9a4 __gnu_thumb1_case_uhi @0x6440e con tabla u16 INLINE @0x64412 (15 entradas), dest = 0x64412 + 2*entry: caso 0 -> 0x64494, 1 -> 0x64488, 2 -> 0x6447c, 3 -> 0x645c2, 4 -> 0x646a8, 5 -> 0x64470, 6 -> 0x64464, 7 -> 0x64458, 8 -> 0x64448, 9 -> 0x644f8, 10 -> 0x648cc, 11 -> 0x64918, 12 -> 0x6497c, 13 -> 0x6443c, 14 -> 0x64430. Caso 9 SIN main-inven @0x644f8-0x6450a: cardn = (s8)*(GOT 0x794b0 -> 0x120645) (ldrsb @0x64500); loop @0x644e2-0x64508: buf[(s8)*0x11c941] = k (k = contador 0..cardn-1), *0x11c941++. Casos main-inven (count byte = (s8)*(GOT 0x792e4 -> 0x123b49), records GOT 0x792e8 -> 0x123b4a stride 0x6a, id = (s16)rec[0], type = ITEM_DATA[id*9] via GOT 0x792e0 -> 0xeeaf0; el asm tiene UN loop por caso, el port hoistea el loop): 0: (s8)type == 0xe @0x6451e-22; 1: == 0xb @0x6455a-5e; 2: (u8)type - 0xf <= 1 @0x64596-9c (ldrb + subs + cmp + bhi UNSIGNED); 3: flag = (s8)*0x11c5a1 (GOT 0x794a4, ldrsb @0x645ce) + getWeaponItemType(id) bl 0x63894 == 0 @0x645e4: flag==2 -> (u8)type ∈ {7,8} (subs #7 + cmp #1 + bhi UNSIGNED @0x645fa-600), flag!=2 -> ∉ {7,8} (bls @0x6464c-e); 4: flag = (u8)*0x11c5a1 (ldrb @0x646ac): flag==0 -> sl = (s8)mySkillLevel[0x42] (GOT 0x795ec -> 0x11c37f, ldrsb @0x646c0-c4): sl>0 -> (u8)type <= 9 (cmp/bhi @0x646d8-dc) Y (1 << (s8)type) & 0x20f (literal @0x64978, tst @0x646e6-8), sl<=0 -> (s8)type == 9 @0x646f6-fa; flag==1 -> sl = (s8)mySkillLevel[0x44] @0x6473a-e: sl>0 -> mask 0x9c << 2 = 0x270 @0x6475a-62, sl<=0 -> type == 9 @0x64772-6; flag==2 -> type == 9 (loop @0x647b0-c6); otro flag -> return @0x64726-a2; 5: == 0xa @0x6483a-e; 6: == 0xc @0x64876-a; 7: == 0xd @0x647fe-802; 8: checkEquipItem((s8)type) bl 0x63b3c != 0 @0x644ae-b4; 10: checkBlockSocketItem(&rec) bl 0x642d0 != 0 @0x648ae-b4; 11: checkEmptySocketItem(&rec) bl 0x64320 != 0 @0x648fa-900; 12: getCrystalSocketCount(&rec) bl 0x6436c > 0 (cmp #0/ble @0x6494a-c); 13: (s8)rec[0xc] <= 0xe (movs #0xc + ldrsb + cmp/bgt @0x6499e-a2) Y (u8)type <= 0x10 (ldrb + cmp/bhi @0x649b6-ba); 14: (u16)((u16)rec[0] - 0x31b) <= 1 (ldrh @0x649e0 + ldr r6 constante -0x31b @0x649e2-6 + lsls/lsrs #16 + cmp #1/bhi @0x649e6-ec). Match comun @0x644b8-c4 y similares: buf[(s8)*0x11c941] = (u8)i (ldrsb idx + ldr buf [r4] + strb); *0x11c941 = (u8)(*0x11c941 + 1). NOTA: global 0x11c5a1 SIN documentar en docs/globals.md (byte flag de casos 3/4) | shop.c, shop.h, main.c (CLI shop gil), tests/inven_gil_test.py |
| 0x28324 | 0x38324 | `getItemSelectIndex` | PORTADA | shop.c |
| 0x29b40 | 0x39b40 | `getItemStrColor` | PORTADA | main.c, shop.c, shop.h |
| 0x65018 | 0x75018 | `getItemTotalCount` | PORTADA | inventory.c, inventory.h, main.c … |
| 0x65046 | 0x75046 | `getItemTotalNum` | PORTADA | inventory.c, inventory.h |
| 0x638c0 | 0x738c0 | `getItemWeaponStyle` | PORTADA | resetstat.h |
| 0x626ec | 0x726ec | `getLegendBonusValue` | ENTENDIDO | contract_inventario.md §8.2 (u200): base+incremento por statId (switch uqi jumptable 0x626fe, tabla Legend: +200/+300/+8/+30/+5/...), gates level>99 y statId<=0x21; callers 0x63cee/0x63d00 = paso Legend de setItemLevel (cierra HIPÓTESIS de §6) |
| 0x64df4 | 0x74df4 | `getNewItem` | ENTENDIDO | contract_items §5 (u222: elige al azar par anim 0xeeaf0/shop 0xe7bc2 kind+type 3/4 con tolerancia 10..200 sobre count *(raiz+0x90); caller getNewWeaponOpenCashBox) |
| 0x28d80 | 0x38d80 | `getSelectIndex` | PORTADA | shop.c |
| 0x65da4 | 0x75da4 | `getSetBonusIdx` | ENTENDIDO | contract_inventario §7 (u196: busca s16 en tabla 0xe76e6 107 entradas × 8 B via slot 0x79794, stride 8; return idx o -1; callers 0x2e608/0x2ef3e/0x5e566) |
| 0x62654 | 0x72654 | `getSetBonusValue` | ENTENDIDO | contract_inventario.md §8.1 (u200): (setIdx<0)->0; rec = *(0x79794)+8*setIdx (MISMA tabla 0xe76e6 de getSetBonusIdx u196, layout {s16,s16 statId,s16 base}); statId==0x1d o level<=99 o statId>0x21 -> base sin incremento; si no base+INC[statId] (switch uqi 0x6267e: +1000/+500 stats mayores, +150 grupo 5-12, ...); callers 0x2e68c/0x2efc2/0x5e592 (drawItemInfo, nivel item en +0x10) |
| 0x639f0 | 0x739f0 | `getSetItemTypeId` | ENTENDIDO | contract_inventario §3 |
| 0x4bf40 | 0x5bf40 | `getSimpleInfo` | ENTENDIDO | contract_inventario §7 (u196: return &m_stSimpleInfo 0x11019c via slot 0x79a74, UNA deref; caller drawSimpleInfoAni 0x4bf4e) |
| 0x630d4 | 0x730d4 | `getSortIndex` | PORTADA | question.c, question.h |
| 0x63894 | 0x73894 | `getWeaponItemType` | PORTADA | inventory.c, item.c, item.h |
| 0x4aa30 | 0x5aa30 | `handleGameOverUseItem` | ENTENDIDO | contract_save §8 (u228, corrige u226 que trazó la dirección G por error: la función ELF 0x5a8f6 era writeDataUnit, ya ENTENDIDA; real 0x4aa30..0x4aac4 92 hw: revive con item — searchItemFromInven(0x310), si falta popup rojo KEY_STR_2010 + setPopupNextStepType(0x12); si hay removeItemFromInven(id,1), [raiz+0x1c]=[raiz+0x20], [raiz+0x24]=[raiz+0x28], setUnitStatus, [raiz+0x98]=0xff, *(0x10fee0)=0x12, *(0x11bba8)=0x1e, setGamePlayStatus(2)+setGameStatusGamePlaying(1)+play(música mapa 0xbe2d6+0x24*currentFieldMap+0x12); caller gamePlayingPaint 0x55f80 bl @0x564d2) |
| 0x6263c | 0x7263c | `initItemFunction` | ENTENDIDO | contract_save §7 (u195: memset(PLT 0x1ad10) de m_anItemGroupTypeData 0x11c920 20 B; caller initFunction 0x225b0 @0x225b8) |
| 0x64fdc | 0x74fdc | `isCardAll` | ENTENDIDO | contract_items §5 (u222: 99 records de tabla 0x120646 stride 0x6a, todos (s16)+0 >= 0; callers checkEvent x2) |
| 0x65144 | 0x75144 | `itemCountPlusIdx` | PORTADA | inventory.c, inventory.h |
| 0x2db30 | 0x3db30 | `itemSelectPopupKey` | PORTADA (u526: ingamemenu.c ingamemenu_item_select_popup_key; asm re-verificado insn a insn + pools: scrolls solo con L>3, rango [0x7a−0x14*L, 0x3e]; −3/−4 ciclan sel 0x10ea4f con cnt (s8)0x11c941 (sel==0 -> cnt−1) y resetean scroll 0x3e; −5 setItemSelectIndex((s8)sel)+setSelectedButtonType(0x11) sin reset; −0x10 setPopupType(0)+freeTmpItemInven+play(0x1c,0). Golden tests/itemselectpopup_test.py) | ingamemenu.c, ingamemenu.h |
| 0x2dc50 | 0x3dc50 | `itemSelectPopupTouch` | PORTADA (u526: ingamemenu.c ingamemenu_item_select_popup_touch; asm re-verificado + pools S1 0x79210/S2 0x79214/SCRW 0x791f8: setItemSelectIndex(−1) preventivo; memo 0x10e97c si t[+0x14]==1; scroll cruzado filas info; CORRECCIONES §3 u526: Cerrar = (SCRWIDTH−0x1e, ret fila2 = 0, 0x1e, 0x1e) — el y es el ret del rect anterior, no screen_b−0x1e; Página−5 = (S2−0x4f, S1−0x96) ejes intercambiados y sel==0 -> cnt−1 / sel<=4 -> (u8)ret_confirmar; Página+5 BUG 0x84 reproducido (byte bajo del ptr 0x1ec184); grid 5 celdas sel' = (u8)((s8)sel/5*5 + hit) con divisor 5 via quirk r1, gate (s8)cnt<=0 sin coda. Golden itemselectpopup_test 1027 checks) | ingamemenu.c, ingamemenu.h |
| 0x2deb4 | 0x3deb4 | `itemSelectPopupTouch2` | PORTADA (u528: ingamemenu_item_select_popup_touch2 en ingamemenu.c; gemelo v2 de §3. 5 CORRECCIONES a contract_items §4.1 anotadas in situ: (1) rects info fila1/fila2 = (0x14 fijo, S2+0xa/S2+0x28, 0xf0, 0x1e) — el contrato decía x=screen_b y 0xf0×0x14; (2) Cerrar y = ret del rect fila 2 (=0, quirk como §3), no screen_b; x = SCRWIDTH−0x1e correcto (slot 0x791f8); (3) Página−5 = (ret Confirmar=0, 0x55, 0x1e, 0x28) — w/h del contrato intercambiados — y rama sel==0 → cnt−1 omitida; (4) Página+5 = (0xe6, 0x55, 0x28, 0x28) y su wrap escribe (u8)[sp+0x10] = L (total_line del prólogo @0x2dec2), NO 0 — la confirmación de la hipótesis §3.2.3 queda sin efecto; (5) grid: store incondicional por hit (gana el ÚLTIMO; irrelevante con rects disjuntos) + gate adicional (s8)sel<=0 sin coda @0x2e0a2; divisor explícito r6=5 confirmado. Slot scroll propio v2 0x10e980 (trío 0x10e978/7c/80) → campo item_info_scroll_memo2. Anchors verificados: S2 0x79214, SCRWIDTH 0x791f8, sel 0x79638, cnt 0x796d8. Golden tests/itemselectpopup_test.py ampliado con modo touch2: 1536 checks (+509)) | ingamemenu.c, ingamemenu.h, tests/itemselectpopup_test.py |
| 0x65344 | 0x75344 | `itemUseFirstIdx` | PORTADA (u139: inven_item_use_first_idx en inventory.c; pura, sin llamadas ni globals: r6 = 0x6a*r1 muls @0x6534c, k = r3, while condicion (s8)k < r1 ANTES de iterar @0x6536a-70; cuerpo @0x65350-8: r4 -= 0x6a, rec = arr + 0x6a*r1 + r4 = indice count-1-k (barrido DESCENDENTE), rid = (s16)ldrsh [rec] @0x65354; rid == r2 -> ret = (u8)((r1-1)-k) @0x6535a-60, return (s8)ret @0x65374-6 (el INDICE del record hallado, el de id igual mas cercano al final); agotado -> r3 = 0xff @0x65372, return -1) | inventory.c, inventory.h, tests/inven_ufi_test.py |
| 0x627ae | 0x727ae | `searchEmptyIdx` | PORTADA | inventory.c, inventory.h |
| 0x62784 | 0x72784 | `searchItemIdx` | PORTADA | inventory.c, inventory.h |
| 0x29e04 | 0x39e04 | `setDrawItemInfoStartY` | PORTADA | popup.c, popup.h, shop.c … |
| 0x2cba0 | 0x3cba0 | `setDrawItemInfoStartY2` | PORTADA | ingamemenu.c, ingamemenu.h, shop.c … |
| 0x64230 | 0x74230 | `setItem` | PORTADA | inventory.c, inventory.h, item.c … |
| 0x2d958 | 0x3d958 | `setItemInfoTotalLine` | ENTENDIDO | contract_ingamemenu §11 (u194: accesor 16 B → \*(0x10eaf4 m_nItemInfoTotalLine) via slot 0x79780; callers 0x2e904/0x2f23c) |
| 0x282f8 | 0x382f8 | `setItemSelectIndex` | ENTENDIDO | contract_inventario §3 |
| 0x28d70 | 0x38d70 | `setSelectIndex` | PORTADA | ingamemenu.c, ingamemenu.h |
| 0x4bf24 | 0x5bf24 | `setSimpleInfo` | PORTADA | reward.h, unitstatus.c, unitstatus.h … |
| 0x5f9b8 | 0x6f9b8 | `stripItem` | ENTENDIDO | contract_items §6 (u223: switch slot via case_uqi 0x6e990 tabla 0x5f9da; slots 2/5 sin handler; slot 6 desequipa 5 por fallthrough; refresh charSet+resetMyStat; callers runResult/handlePressButton/wearItem/wearItemWithData) |
| 0x63150 | 0x73150 | `useItem` | PORTADA (u143: inven_use_item en inventory.c/h, env InvenUseItemEnv con globals inyectables + hooks; switch de 12 casos (0-6/13/14/15/18/20) insn a insn; remocion inven_remove_item_use_idx + popup getLocalizedString/setPopupInfo; espejo tests/inven_usi_test.py 231 checks; golden modo usi en tests/inventory_golden.c; wiring en main.c PENDIENTE) | inventory.c, inventory.h, tests/inventory_golden.c, main.c |

### INVENTARIO/EQUIPO — 67 funciones (portadas 28, faltantes 0, entendidas sin port 39)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x49cd0 | 0x59cd0 | `addGem` | PORTADA (u522: save.c save_add_gem(int32_t *my_gem, int n); asm re-verificado insn a insn: adds/str + cap 0x3e8 (0xfa<<2) @0x49cd0..0x49ce6; QUIRK de retorno: devuelve la suma SIN cap, el cap solo escribe memoria @0x49ce4. Golden tests/gemwrite_test.py) | save.c, save.h |
| 0x642d0 | 0x742d0 | `checkBlockSocketItem` | PORTADA (u140: item.c item_check_block_socket; NULL -> 0 (subs/beq @0x642d4-6); id = (s16)rec[0] (ldrsh @0x642dc); checkEquipItem((s8)ITEM_DATA[id*9]) bl 0x63b3c @0x642e8, beq 0x64314 -> 0 (ITEM_DATA via GOT 0x792e0 -> 0xeeaf0); sockets = (s8)rec[4] (ldrsb @0x64304); lim = (s16)ITEM_OPTION_DATA[id*0x1a + 0x18] (muls 0x1a @0x642f8, GOT 0x795f0 -> 0xe7bc2, ldrsh [r3,0x18] @0x64308); r0 = 1 @0x642fe, cmp/blt @0x6430a-c -> 1 si sockets < lim, si no 0 (movs @0x6430e); retorno (u8) @0x64310-2) | item.c, item.h, tests/inven_sck_test.py |
| 0x64320 | 0x74320 | `checkEmptySocketItem` | PORTADA (u140: item.c item_check_empty_socket; NULL -> 0; id < 0 -> 0 (cmp/blt @0x6432e-30); checkEquipItem == 0 -> 0 (bl 0x63b3c @0x6433e); n = (s8)rec[4] (ldrsb @0x64348); loop b cond 0x6435a (cmp r3,r2; blt 0x6434e): adds r4,#2 + ldrsh r1,[r4,#4] -> slot = (s16)rec[6 + 2k]; slot < 0 -> return 1 (blt 0x64362 @0x64356); agotado -> 0 (movs @0x6435e)) | item.c, item.h, tests/inven_sck_test.py |
| 0x5d0c0 | 0x6d0c0 | `checkEquipGroupTypeItem` | PORTADA (u281: inventory.c inven_check_equip_group_type_item(equip_inven 0x11e872, type); asm re-verificado u554: rh=(s16)+0x13e, lh=(s16)+0x1a8, (s8)ITEM_DATA[9*id] == type; golden tests/equipgrp_golden.c) | inventory.c, inventory.h |
| 0x63b3c | 0x73b3c | `checkEquipItem` | PORTADA | drop.h, item.c, item.h … |
| 0x65074 | 0x75074 | `checkFullInven` | PORTADA | inventory.c, inventory.h, main.c … |
| 0x65644 | 0x75644 | `checkFullStashInven` | PORTADA (u134: inven_check_full_stash en inventory.c; b5=(s8)ITEM_DATA[id*9+5] @0x65658-66; rama b5!=0 @0x656d4: idioma asrs/lsrs/cmp/adcs/adds#2 @0x656e0-e8 -> 2+(a<0)+(b<0)+((u32)a>=(u32)b) con a=(s8)*0x11ebc3 b=(s8)*0x11ebc2, a==b->3; rama b5==0: cap0=ldrh [0x11c934] @0x65674, bl searchItemFromInven 0x6295c @0x65676, si !=0 bl getItemTotalCount 0x65018 @0x65690 con r0 DESCARTADO (ASM literal) y r5=ldrsh [0x11c934] @0x65698; q=n/r5 trunc blx __divsi3 0x6e9b8 @0x6569e, rem blx __aeabi_idivmod 0x6ea94 @0x656a8, slots=(s8)(u8)(q+(rem!=0)) @0x656a4-c2; bgt @0x656ce -> 3 : 2 @0x656ca/d0) | inventory.c, inventory.h, tests/inven_stash_test.py |
| 0x4f224 | 0x5f224 | `checkInvenItemUse` | PORTADA (u282: inventory.c inven_check_item_use; loop quickSlot 0x795c4 (8x0xa), group 0x1a -> (u32)(c|(c-1))>>31; golden tests/invenhelper_golden.c) | inventory.c, inventory.h |
| 0x5d144 | 0x6d144 | `checkLefthandEquipGroupTypeItem` | PORTADA (u281: inventory.c inven_check_lefthand_equip_group_type_item; solo +0x1a8; golden tests/equipgrp_golden.c) | inventory.c, inventory.h |
| 0x5d114 | 0x6d114 | `checkRighthandEquipGroupTypeItem` | PORTADA (u281: inventory.c inven_check_righthand_equip_group_type_item; solo +0x13e, rsbs/adcs; golden tests/equipgrp_golden.c) | inventory.c, inventory.h |
| 0x2b888 | 0x3b888 | `checkWearItem` | ENTENDIDO | contract_inventario §4 | — |
| 0x281a0 | 0x381a0 | `checkWearItemInven` | PORTADA | shop.c, shop.h |
| 0x30f54 | 0x40f54 | `drawCharEquip` | ENTENDIDO | contract_inventario §10.2 (u249: héroe *(0x11181c) drawUnit(0,0x78,0x91), paginación de 3 via idiv/idivmod, marco selección GRP_SetScale 0x69241(3)+GRP_DrawSubImageEX 0x69669, nombre sprintf "+%d %s" sobre tmpBuffer 0x10675c con getItemStrColor 0x29b41; caller drawInGameMenuEquipItem bl @0x316b0) |
| 0x31180 | 0x41180 | `drawEquipDetail` | ENTENDIDO | contract_inventario §10.3 (u249: panel de stats, caja (x+0xe,y+0x73,0xd4,0x4e), labels R.ATK/L.ATK/CRI/DMG/DEF/HIT @0x75f14-2c, bonuses getPlusAbilityByBuf 0x58019(hero,0x2f) en verde 0x2c99bd; caller drawInGameMenuEquipItem bl @0x316a8) |
| 0x3fb10 | 0x4fb10 | `drawGameUIGemItemBoxIphone` | PORTADA | shop_draw_gem_item_box_iphone (port/src/shop.c u-BM5.76; gating (u32)idx>5 return @0x3fb1e; errata (a): ambos GL_DrawString a y+h-0x1e, no y+h-0xb). Golden tests/shop_gemdraw_test.py | — |
| 0x31528 | 0x41528 | `drawInGameMenuEquipItem` | ENTENDIDO | contract_inventario §10.1 (u249: memset buffer 0x90 con literales "NECK"/"HEAD"/"RING"/"R HAND"/"L HAND", bucle 10 entradas con vst2.16, drawEquipDetail 0x31180(0xa, CY-(sp[0x18]>>1)+0x64) + drawCharEquip 0x30f54(0,0); caller gameMenuPaint bl @0x421ea) |
| 0x31e00 | 0x41e00 | `drawInGameMenuInventory` | ENTENDIDO | contract_inventario §9.2 (u248: caja pantalla completa 0x1ec190/0x1ec18c, título "KEY_STR_9"@0x75c15, switch (s8)*0x10ea3a inventorySelectidx → 3 pestañas {0x123b49/4a main, 0x122e07/8 stuff, 0x120645/6 card}, drawMyInventoryOnMenu 0x31ca4(0,0x39,size,arr), FillBox(CX+0xa,0x28,SCRW/2-0x14,SCRH-0x41), tooltip drawItemSimpleInfo2 0x2e9e8(0x6a,CX+0xa,arr+0x6a*idx,0x1e) si *(s8)0x10eddc==1; caller gameMenuPaint bl @0x42268) |
| 0x3c0ec | 0x4c0ec | `drawInGameMenuStash` | ENTENDIDO | contract_inventario §12.3 (u262: pantalla STASH, pestañas STASH/INVEN via putMyInvenToStashStatus, drawMyStashInven(0x1e,0x5f) / drawMyInventoryOnMenu, tooltip drawItemSimpleInfo2) |
| 0x29b30 | 0x39b30 | `drawInvenPopup` | ENTENDIDO | contract_inventario §9.1 (u248: wrapper trivial drawGameUIBox 0x61670(x,y,w,h,0,5); callers bl @0x32240 + bl @0x325c4, función estática sin dynsym 0x32214..0x326xx) |
| 0x31f3c | 0x41f3c | `drawItemTmpInven` | ENTENDIDO | contract_inventario §11.1 (u250: grid 5/página del popup, idiv/5, marco activo scale 3 + drawGameUIActiveBox 0x617a5, velo rojo alpha 0x50 si checkWearItemInven 0x281a1 falla, drawImageNumber 0x6084d, drawCharInfoBox 0x2fa9d; globals 0x11c940/0x11c948 junto a lista Q 0x11c93c; caller drawItemSelectPopup bl @0x3225e) |
| 0x322dc | 0x422dc | `drawItemTmpInven2` | ENTENDIDO | contract_inventario §11.2 (u250: GEMELA de drawItemTmpInven, diff de callees vacío, mismos gating/constantes; caller drawItemSelectPopup2 bl @0x325e0) |
| 0x31778 | 0x41778 | `drawMyInventory` | ENTENDIDO | contract_inventario §12.1 (u262: grid 4×4 + banner seleccionado (+%d %s / ITEM_NAME / inline +0x2a), velo checkWearItemInven, pips celdas de 16, drawGold) |
| 0x31ca4 | 0x41ca4 | `drawMyInventoryOnMenu` | PORTADA | shop.c, shop.h |
| 0x3bc18 | 0x4bc18 | `drawMyStashInven` | ENTENDIDO | contract_inventario §12.2 (u262: gemela stash de §12.1; selectStashItemIdx/inGameMenuSelectIdx2, sin velo, pips x0=0x82−5*cells) |
| 0x65d30 | 0x75d30 | `equipSetItemTypeCount` | ENTENDIDO | contract_inventario §3 |
| 0x66afc | 0x76afc | `equiplimitvalue` | PORTADA (u281: inventory.c inven_equip_limit_value; golden tests/equipgrp_golden.c) | inventory.c, inventory.h |
| 0x49cec | 0x59cec | `fakeSaveGemData` | PORTADA (u522: save.c save_fake_save_gem_data; asm re-verificado: malloc(0x3e8) @0x49cf2, writePoint=4 (slot 0x79460 VERIFICADO con pool 0x49d2c), saveArray=buf (0x7945c, pool 0x49d30), writeDataInt(myGEM 0x79400) cae en buf[4..7], FILE_SaveNSData("shareGData" 0x76ea8, buf, 4) guarda buf[0..3] NO ESCRITOS — CORRECCION a §1.5: el fichero NO contiene myGEM, es un fake/señuelo real (coherente con el nombre); MC_knlFree @0x49d24. Golden gemwrite_test) | save.c, save.h |
| 0x638dc | 0x738dc | `freeTmpItemInven` | PORTADA | shop.c, shop.h, main.c (u115; hook legacy free_tmp_item_inven conservado) |
| 0x64cec | 0x74cec | `getEquipGroupItemId` | PORTADA (u281: inventory.c inven_get_equip_group_item_id; CORRECCIONES binarias u281 confirmadas u554 insn a insn: count==0 -> -1 (ldr r5,0xffff @0x64d88, no "return 0") y group<0 es comodin SOLO en pasada 2 (cmp r7,#0 blt @0x64d4e; pasada 1 compara siempre); pick = getRandom((s16)count)+1 @0x64d36-3c; golden tests/equipgrp_golden.c) | inventory.c, inventory.h |
| 0x639c4 | 0x739c4 | `getEquipItemPosFromInvenItem` | ENTENDIDO | contract_inventario §3 |
| 0x64a34 | 0x74a34 | `getEquipItemWithEnemyLevel` | ENTENDIDO | contract_inventario §4 | — |
| 0x30e90 | 0x40e90 | `getEquipPosX` | ENTENDIDO | contract_inventario §3 |
| 0x30eb4 | 0x40eb4 | `getEquipPosY` | ENTENDIDO | contract_inventario §3 |
| 0x4f214 | 0x5f214 | `getInvenCooltimeCounter` | PORTADA (u282: inventory.c inven_get_cooltime_counter; byte 0x110198 slot 0x79af8; golden tests/invenhelper_golden.c) | inventory.c, inventory.h |
| 0x62930 | 0x72930 | `getItemInvenType` | PORTADA | inventory.c, inventory.h, main.c … |
| 0x28334 | 0x38334 | `getMainInvenItemIndex` | ENTENDIDO | contract_inventario §3 |
| 0x3e4ac | 0x4e4ac | `handleItemInvenPopup` | ENTENDIDO | contract_ingamemenu §16 (BRAVO u11: dispatcher popups con jumptable case_uhi, portado + golden 55 casos; re-verificado insn-a-insn por ALFA u263) |
| 0x1fa28 | 0x2fa28 | `handlePutCouponItemToInven` | ENTENDIDO | contract_inventario §4 | — |
| 0x3571c | 0x4571c | `inGameMenuEquipItemKey` | PORTADA (u132: ingamemenu.c ingamemenu_equipitem_key; r4 = GOT base 0x79eb4 (0x4478e + pc(0x35726)); literales 0xfffff850 -> 0x79704 (&0x10eddc), 0xfffff3a0 -> 0x79254 (&0x1066f8 bKey), 0xfffff3a4 -> 0x79258 (&0x1066f4 kc), 0xfffff83c -> 0x796f0 (&0x10ea3e cursor), 0xfffff70c -> 0x795c0 (&0x11e872 equipItemInven), 0xfffff770 -> 0x79624 (&0x10ea58), 0xfffff874 -> 0x79728 (&0x10e98b); SIN gate 0x10ea3b en toda la unidad. Dispatcher @0x35726-34: *0x10eddc ==1 -> buttonInfoWindowKey bl 0x350f4 @0x35736 (PORTADA shop.c) + return; ==2 o ==0 -> sigue; resto -> epilogo @0x35902. Gate bKey @0x3573c-46: *(u8*)0x1066f8 ==0 -> return; *0x10eddc = 0 (movs r1,#0 @0x3574a + str @0x3574c); kc = *(int*)0x1066f4 @0x3574e-50. UP (-1/0x32) @0x357a6: cur = ldrb *0x10ea3e @0x357aa; (s8)cur > 7 (lsls/asrs/cmp/bls @0x357ac-b4) -> return; switch Thumb-1 bl 0x6e990 __gnu_thumb1_case_uqi @0x357b6 (helper libgcc, NO llamada de negocio) con tabla @0x357ba = {4,4,4,6,8,8,10,6}, dest = lr + 2*tbl[cur], casos 0x357c2 (+5) / 0x357c6 (-3) / 0x357ca (-2) / 0x357ce (movs r2,#1), store comun strb @0x35900 -> mapping cur 0..7 = [5,6,7,0,2,3,1,4]. DOWN (-2/0x38) @0x357d2: igual, tabla @0x357e6 = {6,10,8,8,6,4,4,4}, casos 0x357ee (-5) / 0x357f2 (+3) / 0x357f6 (+2) / 0x357fa (movs r2,#6) -> mapping [3,6,4,5,7,0,1,2] (inversa exacta de UP). LEFT (-3/0x34) @0x357fe: cur > 7 (cmp/bls @0x35806-a) -> return; r0 = 1 << (s8)cur @0x35810-12; tst 0xe0 @0x35816 -> cur 5,6,7 @0x35840-4a: cur==5 -> 7, resto (u8)(cur-1); tst 0x18 @0x3581c -> cur 3,4 @0x35832-3a: idioma subs r1,#3; subs r3,r1,#1; sbcs; movs r3,#4; subs r1,r3,r1 = 4-(cur-3) (swap 3<->4) + strb @0x3583c; resto cur 0,1,2 @0x35820-30: cur==0 -> 2 (movs r2,#2 @0x35824 + beq @0x35828), resto (u8)(cur-1) @0x3582a-30; store comun @0x3584c. RIGHT (-4/0x36) @0x35850: cur > 7 (cmp/bhi @0x35858-5c) -> return; tst 0xe0 @0x35866 -> cur 5,6,7 @0x35886-90: cur==7 -> 5, resto (u8)(cur+1); ands 0x18 @0x3586c -> cur 3,4 @0x3587a-80: idioma subs r1,#4; subs r3,r1,#1; sbcs; adds r1,#3 = swap 3<->4 + strb @0x35882; resto @0x35870-90: cur==2 -> 0 (r3 = 0 del ands via b 0x35878), resto (u8)(cur+1); store comun strb r3,[r5] @0x35892. Confirmar (-5/0x35) @0x35896: r5 = &0x10ea3e, r6 = 0x6a, r7 = &0x11e872; cur = ldrb + (s8) @0x3589e-a4; v = ldrsh [0x11e872 + 0x6a*(s8)cur] (muls @0x358a8 + ldrsh @0x358aa): v<0 -> getItemList(r0 = (s8)cur residual) bl 0x643b4 @0x358b0 + setPopupType(0xb) bl 0x29e14 @0x358b4-b6 + b 0x358da; v>=0 -> *0x10eddc=1 (movs r3,#1 + str r3,[r2] @0x358bc-be, r2 = &0x10eddc intacto del prologo) + setButtonInfoIndex(0) bl 0x29b5c @0x358c0-c2 + setDrawItemInfoStartY(0x3e) bl 0x29e04 @0x358c6-c8 (-> 0x10eaf8) + *0x10ea58 = 0x11e872 + 0x6a*(s8)cur (ldrsb @0x358ce + muls @0x358d2 + adds @0x358d6 + str @0x358d8); AMBAS rutas -> play(0x1b,0) @0x358da-ea. Cerrar (-0x10/0x30) @0x358de: change(0x1c,0) bl 0x2cbb0 @0x358e2 + play(0x1c,0) (cae en 0x358e8-ea). 0x23 @0x358f0: r3 = &0x10e98b; ==2 -> strb r1 (=0 del prologo) @0x358fa, resto adds r2,#1 + strb @0x358fe-900; ciclo 0->1->2->0) | ingamemenu.c, ingamemenu.h |
| 0x36034 | 0x46034 | `inGameMenuEquipItemTouch` | PORTADA (u132: ingamemenu.c ingamemenu_equipitem_touch; r4 = GOT base 0x79eb4 (0x43e70 + pc(0x36044)); getTouchEvent bl 0x22e24 @0x36038 (r6 = struct touch); readyTouchPress bl 0x22d60 @0x36042 (t[0x10] != 0) -> epilogo @0x36170; r5 = retorno (0) = INDICE DE LOOP: i = 0..8 (adds r5,#1 + cmp #9 + bne 0x36052 @0x36108-0c), i==4 -> continue @0x36052-4. Por iteracion: col = i%3 (blx 0x6ea94 __aeabi_idivmod, r1 = resto @0x3606e-74); tbl = (u32)(i-3) <= 2 (subs/cmp/bhi @0x36058-5e, i 3,4,5) -> (s8)[0x777e8 + i] (ldrb + sign extend @0x36060-6; r7 = 0x41788 + pc(0x36054) = 0x777DC; tabla @0x777e8 = s8 {-32,0,32,-32,0,32,1,5}, solo i=3 usa -32 @0x777eb e i=5 usa +32 @0x777ed); bx = 0x29*(i%3) + 0x43 + tbl (muls/adds @0x36072-7c); row = i/3 (blx 0x6e9b8 __divsi3 @0x36082); by = 0x2c*(i/3) + 0x3c @0x36086-98; idx = (i <= 4) ? i : i-1 (str r5,[sp,8] @0x3608a + ble @0x3608c-e + subs/str @0x36090-2); caja isTouchInBox (x, y, bx-5, by, 0x22, 0x28) bl 0x22fac @0x360aa -> cajas (x0,y0): i=0 (62,60), i=1 (103,60), i=2 (144,60), i=3 (30,104), i=5 (176,104), i=6 (62,148), i=7 (103,148), i=8 (144,148), grid 3x3 con hueco central. Hit @0x360b2-06: *0x10ea3e = (u8)idx (lsls/lsrs/strb @0x360ba-c0) + *0x10ea58 = 0x11e872 + 0x6a*(s8)idx (muls @0x360ca + adds/str @0x360d0-2, ANTES del check) + v = ldrsh @0x360d4: v<0 -> getItemList(r0 = (s8)idx residual) bl 0x643b4 @0x360da + setPopupType(0xb) bl 0x29e14 @0x360de-e0 + b 0x36136; v>=0 -> *0x10eddc=1 @0x360e8-ee + setButtonInfoIndex(0) bl 0x29b5c @0x360f0 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x360f6 (-> 0x10eaf0) + *0x10ea58 = 0x11e872 + 0x6a*(s8)cursor recargado (ldrsb @0x360fc + muls @0x36100 + adds/str @0x36102-4, mismo valor) + b 0x36136; AMBAS rutas -> play(0x1b,0) @0x36136-3a. Cierre @0x3610e-32 (tras las 9 misses): ldm r6!,{r0,r1} @0x36110 recarga x,y; isTouchInBox (x, y, *0x1ec190 - 0x28 (GOT 0xfffff344 -> 0x791f8, scrwidth), 0, 0x28, 0x28) @0x36120 (esquina superior derecha): hit -> setGamePlayStatus(4) bl 0x22850 @0x3612a + change(0x1c,0) bl 0x2cbb0 @0x36132 + (cae a 0x36136) play(0x1b,0). Miss/biwt2 @0x36140-6c: *0x10eddc != 1 -> epilogo SIN play; v = ldrsh [0x11e872 + 0x6a*(s8)*0x10ea3e] (ldrb @0x36154 + muls @0x3615a + ldrsh @0x3615c) <0 -> epilogo; si no buttonInfoWindowTouch2(*0x1ec188 + 0xa (GOT 0xfffff35c -> 0x79210, screen_a), 0x1e) bl 0x35924 @0x3616c (PORTADA), SIN play) | ingamemenu.c, ingamemenu.h |
| 0x3543c | 0x4543c | `inGameMenuItemInvenKey` | PORTADA (u131: ingamemenu.c ingamemenu_iteminven_key; r4 = GOT base 0x79eb4; prologo @0x35446-aa: d = *0x10ea3a (inventorySelectidx, GOT 0x79730) ldrb; d==1 -> count **(GOT 0x794a8 -> 0x122e06 stuffInvenMaxSize) + rows = (u8)((s8)count/4) (idioma asrs/lsrs/asrs @0x3547c-82, C trunc) + arr = **(GOT 0x7961c -> 0x122e08 stuffItemInven); (s8)d==2 -> 0x120644/0x120646 card (GOT 0x79310/0x79314); (s8)d==0 -> 0x123b48/0x123b4a main (GOT 0x792f8/0x792e8); resto rows=0 @0x354a8 + arr=0 @0x354aa. Dispatcher @0x354ac-c6: *0x10eddc (simpleInfoStatus, GOT 0x79704) ==1 -> buttonInfoWindowKey bl 0x350f4 @0x354c2 (PORTADA shop.c) + return; !=0 y !=2 -> return; gate bKey **0x1066f8 (GOT 0x79254) ==0 -> return @0x354cc-d2; *0x10eddc=0 @0x354d6-d8; kc = **0x1066f4 (GOT 0x79258) @0x354de. -1 @0x35502 -> arriba @0x3553c: gate (s8)*0x10ea3b (inventoryStatus, GOT 0x7972c) ldrb/lsls/asrs/cmp/bne @0x3553e-4a; cur = *0x10ea51 (selectItemIdx, GOT 0x796cc) ldrb @0x35550; (s8)cur>3 -> cur-=4 @0x35556/5a4; cola @0x355a6-f2: cur ldrsb @0x355aa -> *0x10ea3e (inGameMenuSelectIdx, GOT 0x796f0) = (u8)((s8)cur%16) (ands 0x8000000f + idioma ((x-1)|-16)+1 @0x355e2-f2 + strb @0x35680, C trunc) SIN play; -2/0x38 @0x3555e -> abajo: (s8)cur < (s8)rows*4-4 (lsls 0x18/asrs 0x16 @0x35570-2) -> cur+=4 @0x3557e/5d6 + cola idem; -3/0x34 @0x35586 -> izq: (s8)cur>0 -> cur-=1 @0x355a2/5a4 + cola; -4/0x36 @0x355b0 -> der: (s8)cur < (s8)rows*4-1 @0x355c2-d2 -> cur+=1 @0x355d4/5d6 + cola; -5/0x35 @0x355f4 -> confirmar: gate (s8)*0x10ea3b==1 (ldrsb @0x355fa) sino return; cur ldrb @0x3560a; *0x10ea4e (selectCardItemIdx, GOT 0x796e8) strb @0x3560c + *0x10ea50 (selectPocketItemIdx, GOT 0x796ec) strb @0x35612 ANTES del check; v = ldrsh [arr + 0x6a*(s8)cur] (muls r7=0x6a @0x35618 + ldrsh @0x3561a): v<0 -> return SIN nada; si no *0x10eddc=1 @0x35622 + setButtonInfoIndex(0) bl 0x29b5c @0x35626 + setDrawItemInfoStartY(0x3e) bl 0x29e04 @0x3562c (-> 0x10eaf8, NO 0x2cba0) + *0x10ea58 (selectItem, GOT 0x79624) = arr + 0x6a*(s8)cur (ldrsb @0x35632 + muls @0x35636 + adds @0x3563a + str @0x3563c); SIN play; -0x10/0x30 @0x35640 -> cerrar: gate byte crudo *0x10ea3b==1 (ldrb/cmp/bne @0x35642-8) sino return; change(0x1c,0) bl 0x2cbb0 @0x3564e + play(0x1c,0) bl 0x58a20 @0x35656; 0x2a @0x3568a -> (s8)cur>0xf -> cur-=0x10 @0x35698/5a SIN gate ni play; 0x23 @0x3569e -> count segun (s8)d (d==1 GOT 0x794a8 @0x356b0, d==2 GOT 0x79310 @0x356b4, d==0 GOT 0x792f8 @0x356ac, resto movs r3,#0 @0x356a6 sin load: count=0) + limit = (s8)count-0x10 @0x356bc-c2: (s8)cur>=limit -> return, sino cur+=0x10 @0x356ce/5d0 SIN play; 0x31 @0x35684 -> sortAllItemInven(0) bl 0x65b78 (PORTADA shop.c); 0x33 @0x3565c -> ciclo: d==1 -> *0x10ea3a=2 @0x3566c, d==2 -> =0 @0x35672, d==0 -> =1 @0x35664, resto no escribe; *0x10ea51=0 @0x35678-7a + *0x10ea3e=0 @0x3567c-80 SIN play; resto -> epilogo @0x356d2) | ingamemenu.c, ingamemenu.h |
| 0x35d14 | 0x45d14 | `inGameMenuItemInvenTouch` | PORTADA (u131: ingamemenu.c ingamemenu_iteminven_touch; r4 = GOT base 0x79eb4; getTouchEvent bl 0x22e24 @0x35d18; d = *0x10ea3a ldrb @0x35d26; arr por d (0x122e08/0x120646/0x123b4a, resto 0 @0x35d36); readyTouchPress bl 0x22d60 @0x35d4a !=0 -> epilogo @0x35fe2; x=[r5] @0x35d5c, y=[r5,#4] @0x35d5e. Loop 3 tabs @0x35d54-dca: isTouchInBox (x, y, 0x72+0x2d*i, 0x1b, 0x28, 0x28) bl 0x22fac @0x35d68: hit -> *0x10ea3a=i @0x35d7e-8e + arr de i @0x35d80-90 + *0x10ea51=0 @0x35d96-9c + *0x10ea3e=0 @0x35da0 + arr[0] ldrsh @0x35da4 <0 -> epilogo; si no COLA COMUN @0x35dac-dcc: *0x10eddc=1 (GOT 0x79704) @0x35db2 + setButtonInfoIndex(0) bl 0x29b5c @0x35db4 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x35dba (-> 0x10eaf0) + *0x10ea58 (selectItem, GOT 0x79624) = base + 0x6a*(s8)cur (ldrsb @0x35dc0 + muls 0x6a @0x35dc6 + adds/str @0x35dca-dcc); SIN play; return. Sort box @0x35ddc-fa: isTouchInBox (x, y, 0xa, 0x1b, 0x28, 0x28) @0x35dea: hit -> sortAllItemInven(0) bl 0x65b78 @0x35df6 (PORTADA shop.c); SIN play. Grid 16 celdas @0x35dfe-e82: bx = 0x32*(i&3)+0x21 @0x35e02-14, by = 0x28*(i>>2)+0x65 @0x35e08-1a; isTouchInBox (bx, by, 0x23, 0x23) @0x35e1e: hit -> *0x10ea3e=(u8)i @0x35e2a-30 + cur = (s8)*0x10ea51 ldrsb @0x35e38 + nw = (u8)((u8)i + ((s8)cur/16)*16) (idioma asrs 0x1f/lsrs 0x1c/adds/asrs 4/lsls 4 @0x35e3a-44, C trunc) + *0x10ea51=nw @0x35e4c + *0x10ea4e=nw @0x35e50 + *0x10ea50=nw @0x35e56 + gate byte crudo *0x10ea3b==1 (ldrb/lsls/asrs/cmp @0x35e5a-66) sino epilogo; v = ldrsh [arr + 0x6a*(s8)nw] @0x35e68-70 <0 -> epilogo; si no cola comun @0x35ede-f8 (b 0x35ede, cur ldrsb recargado @0x35eee); SIN play. Pagina arriba @0x35e84-efa: isPad bl 0x6c090 @0x35e84 (JNI -> hook); bx = (pad!=0) ? *0x1ec184+0x78 (GOT 0x79214, screen_b) : 0x11a @0x35e8c-98; bx -= 0x14 @0x35ea0; isTouchInBox (x, y, 0xb, bx, 0x28, 0x28) @0x35ea8: hit -> cur ldrb @0x35eb4: (s8)cur<=0xf @0x35eb6-be -> epilogo; cur = (u8)(cur-0x10) @0x35ec0-c6 + v ldrsh @0x35ec8-d0 <0 -> epilogo; si no cola @0x35ed8-f8; SIN gate 0x10ea3b aqui; SIN play. Pagina abajo @0x35efc-f72: isPad @0x35efc; bx igual; isTouchInBox (x, y, 0xd1, bx, 0x28, 0x28) @0x35f20: hit -> count segun d (d==1 GOT 0x794a8 @0x35f4a, d==2 GOT 0x79310 @0x35f34-6, d==0 GOT 0x792f8 @0x35f38-3c, resto movs r2,#0 sin load: count=0) + limit = (s8)count-0x10 @0x35f4e-54: (s8)cur>=limit @0x35f58-e -> epilogo; cur = (u8)(cur+0x10) @0x35f60-6 + v ldrsh @0x35f68-70 -> b 0x35ed2 <0 -> epilogo; si no cola; SIN play. Cierre @0x35f74-b4 (ldm r5!,{r0,r1} recarga x,y @0x35f76): isTouchInBox (x, y, *0x1ec190-0x24 (GOT 0x791f8, scrwidth), *0x1ec184 - (*0x1ec18c (GOT 0x79200, scrheight)/2)+4 (asrs 1 @0x35f8a), 0x1f, 0x1f) @0x35f96: hit -> setGamePlayStatus(4) bl 0x22850 @0x35fa0 + change(0x1c, r1=r6=0) bl 0x2cbb0 @0x35fa8 + play(0x1b,0) bl 0x58a20 @0x35fb0; return. Miss rama biwt2 @0x35fb6-fde: *0x10eddc != 1 @0x35fb6-be -> epilogo; v = ldrsh [arr + 0x6a*(s8)*0x10ea51] (ldrb @0x35fc6 + muls @0x35fcc + ldrsh @0x35fce) <0 -> epilogo; si no buttonInfoWindowTouch2(*0x1ec188+0xa (GOT 0x79210, screen_a), 0x1e) bl 0x35924 @0x35fde (PORTADA), SIN play) | ingamemenu.c, ingamemenu.h |
| 0x3c3a4 | 0x4c3a4 | `inGameMenuStashKey` | PORTADA (u133: ingamemenu.c ingamemenu_stash_key; prologo @0x3c3a8-ae: r4 = GOT base (0x3d69a + pc(0x3c3ac) = 0x79eb4); d = ldrb *(u8*)0x10ea3a (GOT 0xfffff868 -> 0x79730) @0x3c3ae. Seleccion de array/rows @0x3c3b4-12: d==1 -> count = ldrb **(u8**)GOT 0xfffff5f4 -> &0x122e06 stuffInvenMaxSize @0x3c3de-ee, rows = (u8)((s8)count/4) trunc (lsls 0x18/asrs 0x16 @0x3c3e2-6 + idioma division /4), arr = **GOT 0xfffff768 -> &0x122e08 stuffItemInven @0x3c3f0; d==2 -> count **GOT 0xfffff45c -> &0x120644 cardInvenMaxSize, arr = **GOT 0xfffff460 -> &0x120646 cardItemInven @0x3c406; d==0 -> count **GOT 0xfffff444 -> &0x123b48 mainInvenMaxSize, arr = **GOT 0xfffff434 -> &0x123b4a mainItemInven @0x3c3d6; resto movs r1,#0 @0x3c410 + adds r5,r1,#0 @0x3c412 (rows=0, arr=NULL). Dispatcher @0x3c418-26: *0x10eddc (GOT 0xfffff850 -> 0x79704) ==1 -> buttonInfoWindowKey bl 0x350f4 @0x3c428 (PORTADA) + b 0x3c7de; ==2 o ==0 -> sigue; resto -> epilogo. Gate bKey @0x3c432-8: *(u8*)0x1066f8 (GOT 0xfffff3a0 -> 0x79254) ==0 -> return; *0x10eddc = 0 (movs r4,#0 @0x3c43c + str @0x3c43e); kc = *(int*)0x1066f4 (GOT 0xfffff3a4 -> 0x79258) @0x3c442. UP (-1/0x32) @0x3c468-a2: gate *(u8*)0x10ea3b (GOT 0xfffff84c -> 0x7972c): ==1 @0x3c4a8-b0 -> cur = ldrb *0x10ea51 (GOT 0xfffff818 -> 0x796cc) @0x3c4be, (s8)cur > 3 (lsls/asrs/cmp/bgt @0x3c4c0-c8) -> cur-4 (subs @0x3c4c4 + strb @0x3c54e), cola *0x10ea3e (GOT 0xfffff83c -> 0x796f0) = (u8)((s8)*0x10ea51 % 16) (ldrb + ands 0x8000000f + idioma ((x-1)|-16)+1 @0x3c56a-7c + strb @0x3c57e-80); ==2 @0x3c4b2-8 -> cur = ldrb *0x10ea4d (GOT 0xfffff8c4 -> 0x79754) @0x3c4d0, mismo limite/cola con *0x10ea3d (GOT 0xfffff848 -> 0x796c8) @0x3c564-80; resto -> epilogo SIN play. DOWN (-2/0x38) @0x3c46c-f2: gate==1 @0x3c4e2-ea -> limit = (s8)rows*4-4 (lsls 0x18/asrs 0x16 @0x3c4f6-8 + subs #4 @0x3c4fc), cur < limit (cmp/blt @0x3c506-8) -> cur+4 (adds @0x3c504 + strb @0x3c5ae), cola a3e %16 @0x3c5b0-fc (ldrsb @0x3c5b4); gate==2 @0x3c4ec-f2 -> cnt = (s8)*0x11ebc2 (GOT 0xfffff974 -> 0x79828, ldrb + sxtb @0x3c514-1a), limit = cnt-4 (subs r4,#4 @0x3c51e), cur < limit -> +4 (strb @0x3c5e0), cola a3d %16 @0x3c5e2-fc. LEFT (-3/0x34) @0x3c44c-e/0x3c47e-80: gate==1 @0x3c52e-36 -> (s8)cur > 0 (lsls/cmp/ble @0x3c546-4a) -> cur-1 (subs @0x3c54c + strb @0x3c54e), cola a3e @0x3c550-80; gate==2 @0x3c538-3e -> igual con ea4d/a3d @0x3c562-80. RIGHT (-4/0x36) @0x3c45a-e/0x3c48e-92: gate==1 @0x3c586-8e -> limit = (s8)rows*4-1 (lsls/asrs @0x3c59a-9c + subs #1 @0x3c5a0), cur < limit (cmp/bge @0x3c5a8-aa) -> cur+1 (adds @0x3c5ac + strb @0x3c5ae), cola a3e @0x3c5b0-fc; gate==2 @0x3c590-6 -> cnt = (s8)*0x11ebc2 @0x3c5c2-c8, limit = ((s8)cnt/4)*4-1 (asrs 2/lsls 2 @0x3c5ca-d2 + subs #1 @0x3c5d6, division TRUNC), cur < limit -> +1 (strb @0x3c5e0), cola a3d @0x3c5e2-fc. CONFIRMAR (-5/0x35) @0x3c454-8/0x3c494-6: gate==1 @0x3c604-c -> cur = (s8)*0x10ea51 (ldrb + extend @0x3c61c-20), v = ldrsh [arr + 0x6a*cur] (muls r1,r0,r1 @0x3c622 + adds r5,r5,r1 @0x3c624 + ldrsh [r5,0] @0x3c628); v<0 (cmp/bge @0x3c62a-c) -> return SIN play @0x3c62e; v>=0 -> *0x10eddc = 1 (str r2,[r7] @0x3c634, r2 = (s8)gate = 1, ANTES del store de ptr) + *0x10ea58 = base + 0x6a*cur (adds r5,r5,r1 + str r5,[r3] @0x3c636, GOT 0xfffff770 -> 0x79624) + setButtonInfoIndex(0) (movs r0,#0 @0x3c65e + bl 0x29b5c @0x3c660) + setDrawItemInfoStartY(0x3e) (movs r0,#0x3e @0x3c664 + bl 0x29e04 @0x3c666 -> 0x10eaf8, NO 0x2cba0) + return @0x3c66a; gate==2 @0x3c60e-14 -> cur = ldrsb *0x10ea4d @0x3c642, v = ldrsh [*0x11ebc4 + 0x6a*cur] (muls @0x3c646 + ldrsh [r1,r2] @0x3c64a, GOT 0xfffff8c8 -> 0x7977c); v<0 -> return @0x3c650; v>=0 -> *0x10ea58 = 0x11ebc4 + 0x6a*cur (adds r2,r1,r2 @0x3c654 + str r2,[r3] @0x3c658, ANTES de eddc) + *0x10eddc = 1 (movs r3,#1 @0x3c65a + str @0x3c65c) + cola 0x3c65e-6a (binfo 0 + sy 0x3e) + return. CLOSE (-0x10/0x30) @0x3c444-8/0x3c460-6: *0x10ea3e = 0 @0x3c6c4 + *0x10ea51 = 0 @0x3c6ca + *0x10ea4d = 0 @0x3c6d0 (NO resetea 0x10ea3d) + setGameStatusGamePlaying bl 0x4a8c4 @0x3c6d2 (PORTADA main.c) + setGamePlayStatus(2) (movs r0,#2 @0x3c6d6 + bl 0x22850 @0x3c6d8) + play(0x1c,0) (movs r0,#0x1c @0x3c6dc + adds r1,r4,#0 @0x3c6de + bl 0x58a20 @0x3c6e0) + return. 0x31 @0x3c484-8c (ciclo de tab GATEADO): *(u8*)0xdd08e (GOT 0xfffff7cc -> 0x79800) ==0 -> return @0x3c6f0 SIN efecto; d==1 -> *0x10ea3a = 2 (movs r2,#2 @0x3c702 + strb [r6] @0x3c708); d==2 -> 0 (movs @0x3c706); d==0 -> 1 (movs @0x3c6fa + cmp/beq @0x3c6fc-fe); d>2 NO escribe a3a (b @0x3c700); luego *0x10ea3e = 0 (movs @0x3c70e + strb @0x3c710) + *0x10ea51 = 0 (b 0x3c778 strb [r3]) + return SIN play. 0x33 @0x3c482-8c: sortAllItemInven(1) (movs r0,#1 @0x3c718 + bl 0x65b78 @0x3c71a) + return. 0x39 @0x3c49c-a2 (toggle de vista): *0xdd08e = NOT viejo (rsbs/adcs @0x3c726-8 + strb @0x3c72a) + *0x10ea3b = (nuevo==0)?2:1 (rsbs/adcs @0x3c72c-e + adds #1 @0x3c732 + strb @0x3c736) + *0x10ea51 = 0 @0x3c73c + *0x10ea4d = 0 @0x3c742 + *0x10ea3e = 0 @0x3c748 + *0x10ea3d = 0 @0x3c74e + return SIN play. 0x2a @0x3c476-c: gate==1 (cmp r1,#1 bne @0x3c75c-62) -> cur = ldr *0x10ea51 (literal 0xfffff818 @0x3c760); gate==2 (cmp r2,#2 bne @0x3c764-6) -> cur = ldr *0x10ea4d (0xfffff8c4 @0x3c768); resto -> return @0x3c766; (s8)cur > 0xf (lsls/asrs/cmp/ble @0x3c76e-4) -> cur-0x10 (subs r2,#0x10 @0x3c776); store al cursor correspondiente (strb r2,[r3] @0x3c778) + return. 0x23 @0x3c470-4: gate==1 @0x3c780-8 -> count segun d (d==1 **0x122e06 ldrb @0x3c79c (0xfffff5f4), d==2 **0x120644 @0x3c7a0 (0xfffff45c), d==0 **0x123b48 @0x3c798 (0xfffff444), resto movs r2,#0 @0x3c792 sin load), limit = (s8)count-0x10 (lsls/asrs @0x3c7a8-aa + subs #0x10 @0x3c7ae), cur = ldrb *0x10ea51 @0x3c7b0, (s8)cur >= limit (lsls/asrs/cmp/bge @0x3c7b2-b8) -> return; cur+0x10 (adds @0x3c7da + strb @0x3c7dc); gate==2 @0x3c7bc-be -> cnt = (s8)*0x11ebc2 (0xfffff974 @0x3c7c2-6), limit = cnt-0x10 @0x3c7ce-d2, cur = ldrb *0x10ea4d @0x3c7c8, (s8)cur >= limit (cmp/bge @0x3c7d6-8) -> return; cur+0x10 (strb @0x3c7dc-8). SIN play en NINGUNA ruta; epilogo comun @0x3c7de) | ingamemenu.c, ingamemenu.h |
| 0x3c808 | 0x4c808 | `inGameMenuStashTouch` | PORTADA (u133: ingamemenu.c ingamemenu_stash_touch; getTouchEvent bl 0x22e24 @0x3c80c (r5 = struct touch); r4 = GOT base 0x79eb4 (0x3d69a + pc(0x3c816)); prologo @0x3c818-3c: d = ldrb *0x10ea3a (GOT 0xfffff868 -> 0x79730) @0x3c81a (ptr [sp,0x14]); array r6 segun d: d==1 -> **GOT 0xfffff768 -> 0x122e08 stuffItemInven @0x3cb18, d==2 -> **GOT 0xfffff460 -> 0x120646 cardItemInven @0x3cb1c, d==0 -> **GOT 0xfffff434 -> 0x123b4a mainItemInven @0x3cb20, resto movs r6,#0 @0x3c82a; readyTouchPress bl 0x22d60 @0x3c83e: t[0x10] != 0 -> epilogo @0x3cd36. Rect 1 @0x3c848-b6: isTouchInBox(x, y, *0x1ec188 - 0x55 (GOT 0xfffff35c -> 0x79210, screen_a), 0, 0x50, 0x1e) bl 0x22fac @0x3c864 (resultado [sp,0xc]); hit @0x3c874-b6: *0xdd08e = 0 (GOT 0xfffff7cc, strb r7 = 0 @0x3c87a) + *0x10ea3b = 2 (movs r3,#2 @0x3c87c + strb @0x3c87e) + *0x10ea51 = 0 @0x3c884 + *0x10ea4d = 0 @0x3c88a + *0x10ea3e = 0 @0x3c890 + *0x10ea3d = 0 @0x3c896 + v = ldrsh [*0x11ebc4 (GOT 0xfffff8c8), 0] @0x3c89e: v<0 -> epilogo @0x3c8a4; v>=0 -> *0x10ea58 = 0x11ebc4 (str r3,[r2] @0x3c8ac, GOT 0xfffff770) + *0x10eddc = 1 @0x3c8ae-b4 + b 0x3ca68: setButtonInfoIndex(0) bl 0x29b5c @0x3ca68 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x3ca6e (-> 0x10eaf0). Rect 2 @0x3c8b8-94a: isTouchInBox(x, y, *0x1ec188 + 5 (adds r2,#5 @0x3c8c6), r3 = [sp,0xc] = 0, 0x50, 0x1e) bl 0x22fac @0x3c8ca; hit @0x3c8d2-94a: *0x10ea3b = 1 @0x3c8da + *0xdd08e = 1 (strb r3 @0x3c8de) + r1 = t[0xc] (ldrb [sp],#0xc @0x3c8e2-4) + *0x10ea51 = r1 @0x3c8ea + *0x10ea4d = r1 @0x3c8ee + *0x10ea3e = r1 @0x3c8f4 + *0x10ea3d = r1 @0x3c8fa + re-carga r6 = array por d @0x3c8fc-1c + v = ldrsh [r6,0] @0x3c920: v<0 -> epilogo; v>=0 -> *0x10eddc = 1 @0x3c930 + setButtonInfoIndex(0) bl 0x29b5c @0x3c932 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x3c938 + cur = (s8)*0x10ea51 (ldrsb @0x3c93e) + r6 = arr + 0x6a*cur (muls @0x3c944 + adds @0x3c948) + b 0x3cbbc: *0x10ea58 = r6 (str r6,[r3] @0x3cbbc). Tabs (solo (s8)*0x10ea3b == 1, ldrsb @0x3c950-4; miss de ambos rects) @0x3c94c-d2: loop i = 0..2 @0x3c95c-e2 (r7 init = r0 = resultado rect 2 = 0 @0x3c95a; tabx += 0x2d por miss @0x3c9da): isTouchInBox(x, y, 0x72 + 0x2d*i, 0x1b, 0x28, 0x28) bl 0x22fac @0x3c96a; hit @0x3c972-d2: *0x10ea3a = i (strb r3,[r0] @0x3c982 i=0 GOT 0xfffff434 / strb r7,[r1] @0x3c98c i=1 GOT 0xfffff768 / strb r7,[r2] @0x3c994 i=2 GOT 0xfffff460) + r5 = array de i + *0x10ea51 = 0 @0x3c99a-a0 + *0x10ea3e = 0 @0x3c9a4 + v = ldrsh [r5,0] @0x3c9a8: v<0 -> epilogo; v>=0 -> *0x10eddc = 1 @0x3c9b0-6 + setButtonInfoIndex(0) bl 0x29b5c @0x3c9b8 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x3c9be + cur = (s8)*0x10ea51 (= 0, ldrsb @0x3c9c4) + *0x10ea58 = arr + 0x6a*cur (muls @0x3c9ca + adds @0x3c9ce + str [r3] @0x3c9d0). SIN play. Grid tab1 (gate==1, miss de los 3 tabs) @0x3c9f0-a7e: loop i = 0..15 ([sp,0xc] = i @0x3c9f6): bx = 0x32*(i&3) + 0x21 (ands/muls/adds @0x3c9f8-e), by = 0x28*((s8)i/4) + 0x65 (lsls 0x18/asrs 0x1a/muls/adds @0x3ca00-14); isTouchInBox(x, y, bx, by, 0x23, 0x23) bl 0x22fac @0x3ca18; hit @0x3ca20-72: *0x10ea3e = i (strb r7,[r3] @0x3ca28, GOT 0xfffff83c) + cur = (s8)*0x10ea51 (ldrsb @0x3ca30) + nw = (u8)(i + ((s8)cur/16)*16) (idioma asrs 0x1f/lsrs 0x1c/adds/asrs 4/lsls 4 @0x3ca32-40, division TRUNC + adds r3,r0,r3 @0x3ca3c) + *0x10ea51 = nw (strb [r2] @0x3ca42) + v = ldrsh [arr + 0x6a*(s8)nw] (muls @0x3ca4a + adds r6,r6,r3 @0x3ca4c + ldrsh [r6,0] @0x3ca50): v<0 -> epilogo; v>=0 -> *0x10ea58 = arr + 0x6a*(s8)nw (str r6,[r3] @0x3ca5c) + *0x10eddc = 1 (movs r2,#1 @0x3ca60 + str @0x3ca66) + b 0x3ca68 (binfo 0 + scroll 0x3e). SIN play. Grid tab2 ((s8)gate == 2, cmp r3,#2 bne @0x3ca80-2) @0x3ca80-d8: loop i = 0..15 mismas cajas @0x3ca8e-aa; hit @0x3cab0-d2: *0x10ea3d = i (strb r7,[r3] @0x3cab8, GOT 0xfffff848) + cur = (s8)*0x10ea4d (ldrsb @0x3cac0) + nw = (u8)(i + ((s8)cur/16)*16) @0x3cac2-d0 + b 0x3cbd8: *0x10ea4d = nw (strb [r2] @0x3cbdc) + b 0x3cc9a: v = ldrsh [*0x11ebc4 + 0x6a*(s8)nw] (muls @0x3cca2 + ldrsh [r3,r2] @0x3cca6): v<0 -> epilogo; v>=0 -> *0x10ea58 = 0x11ebc4 + 0x6a*(s8)nw (adds r2,r3,r2 @0x3ccae + str [r1] @0x3ccb2) + b 0x3ca5e: *0x10eddc = 1 @0x3ca60-4 + binfo 0 bl 0x29b5c @0x3ca68 + scroll 0x3e bl 0x2cba0 @0x3ca6e. SIN play. Sort @0x3cade-fa: isTouchInBox(x, y, 0xa, 0x1b, 0x28, 0x28) bl 0x22fac @0x3caec; hit -> sortAllItemInven(1) (movs r0,#1 @0x3caf4 + bl 0x65b78 @0x3caf6); SIN play. Page-up @0x3cafc-bbe: isPad bl 0x6c090 @0x3cafc (JNI -> hook); bx = (pad != 0) ? *0x1ec184 + 0x78 (GOT 0xfffff360 -> 0x79214, screen_b) : 0x11a (movs 0x8d + lsls 1 @0x3cb50-2); bx -= 0x14 (subs @0x3cb5a); isTouchInBox(x, y, 0xb, bx, 0x28, 0x28) bl 0x22fac @0x3cb62; hit -> gate (s8) (ldrb+extend @0x3cb6a-72): ==1 -> cur = ldrb *0x10ea51 @0x3cb7a: (s8)cur <= 0xf (lsls/asrs/cmp/bgt @0x3cb7c-4) -> epilogo; cur = (u8)(cur-0x10) (subs @0x3cb86 + strb @0x3cb8c) + v = ldrsh [arr + 0x6a*(s8)cur] (muls r7=0x6a @0x3cb94 + ldrsh [r2,r6] @0x3cb96): v<0 -> epilogo; v>=0 -> *0x10eddc = 1 (str [r2] @0x3cba2) + setButtonInfoIndex(0) bl 0x29b5c @0x3cba6 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x3cbac + cur = (s8)*0x10ea51 (ldrsb @0x3cbb2) + *0x10ea58 = arr + 0x6a*cur (muls @0x3cbb6 + adds r6,r6,r7 @0x3cbba + str [r3] @0x3cbbc); ==2 -> cur = ldrb *0x10ea4d @0x3cbca: (s8)cur <= 0xf -> epilogo; cur = (u8)(cur-0x10) @0x3cbd6-dc + b 0x3cc9a (cola stash); resto -> epilogo @0x3cbc4. SIN play. Page-down @0x3cbe0-cca: isPad bl 0x6c090 @0x3cbe0; bx igual @0x3cbe8-f4; isTouchInBox(x, y, 0xd1, bx, 0x28, 0x28) bl 0x22fac @0x3cc04 (resultado [sp,0xc] @0x3cc08); hit -> gate (s8) ==1 @0x3cc0e-18 -> count segun d (d==1 **0x122e06 ldrb @0x3cc3c (0xfffff5f4 @0x3cd54), d==2 **0x120644 @0x3cd58 (0xfffff45c), d==0 **0x123b48 @0x3cd50 (0xfffff444), resto movs r2,#0 @0x3cc2a sin load) + limit = (s8)count - 0x10 @0x3cc46 + cur = ldrb *0x10ea51 @0x3cc48: (s8)cur >= limit (cmp/blt @0x3cc4e-50) -> epilogo; cur = (u8)(cur+0x10) (adds @0x3cc54 + strb @0x3cc5a) + v = ldrsh [arr + 0x6a*(s8)cur] (muls r7=0x6a @0x3cc62 + ldrsh [r3,r6] @0x3cc64): v<0 -> epilogo; v>=0 -> *0x10eddc = 1 (movs r2,#1 @0x3cc6c + str @0x3cc70) + b 0x3cba4 (binfo 0 + scroll 0x3e + cur ldrsb @0x3cbb2 + store 0x10ea58 @0x3cbb6-bc); ==2 @0x3cc74-98 -> count = (s8)*0x11ebc2 (GOT 0xfffff974 @0x3cd5c) @0x3cc80-6 + cur = ldrb *0x10ea4d @0x3cc82: (s8)cur >= (s8)count - 0x10 (cmp/bge @0x3cc8e-90) -> epilogo; cur = (u8)(cur+0x10) @0x3cc92-98 + b 0x3cc9a (cola stash); resto -> epilogo @0x3cc76. SIN play. Cierre @0x3ccb6-e4 (ldm r5!,{r0,r1} @0x3ccb8 recarga x,y): r2 = *0x1ec190 - 0x28 (GOT 0xfffff344 -> 0x791f8, scrwidth) @0x3ccbc-c2; r3 = [sp,0xc] = resultado page-down = 0; isTouchInBox(x, y, scrwidth - 0x28, 0, 0x28, 0x28) bl 0x22fac @0x3ccc6; hit -> setGamePlayStatus(2) (movs r0,#2 @0x3ccce + bl 0x22850 @0x3ccd0) + play(0x1b, 0) (movs r0,#0x1b @0x3ccd4 + r1 = [sp,0xc] = 0 @0x3ccd6 + bl 0x58a20 @0x3ccd8) + *0x10edf1 = 2 (GOT 0xfffff3a8 -> 0x7925c; strb r2,[r3] @0x3cce2); return. Miss/biwt2 @0x3cce6-d4: *0x10eddc != 1 (GOT 0xfffff850, ldr/cmp/bne @0x3ccea-ee) -> epilogo; (s8)*0x10ea3b == 2 (ldrsb @0x3ccf6-fa) -> v = ldrsh [*0x11ebc4 + 0x6a*(s8)*0x10ea4d] (GOT 0xfffff8c4/0xfffff8c8 @0x3ccfc-d00, muls @0x3cd0a, ldrsh @0x3cd0c): v<0 -> epilogo; si no (gate != 2) v = ldrsh [arr + 0x6a*(s8)*0x10ea51] (GOT 0xfffff818 @0x3cd18, muls @0x3cd22, ldrsh [r3,r6] @0x3cd24): v<0 -> epilogo; si no buttonInfoWindowTouch2(*0x1ec188 + 0xa (GOT 0xfffff35c -> 0x79210), 0x1e) bl 0x35924 @0x3cd32 (PORTADA); SIN play fuera del cierre) | ingamemenu.c, ingamemenu.h |
| 0x4d510 | 0x5d510 | `loadGemDataFromFile` | PORTADA (u523: save.c save_load_gem_data_from_file(SaveCtx*, int32_t *my_gem, void (*show_warning)(void)); asm re-verificado insn a insn: existe (raw MC_fsIsExist==0, wrapper file_exist!=0) -> saveGemData + return 0 (ERRATA al quirk de §1.6: se carga SOLO si existe); no existe -> malloc(0x3e8), pos=8, FILE_LoadNSData 0x6c220, size 0x6c240, decapData 0x4d4a0; decap 0 o consistencia rota (v1=i1-0x2f4 lit 0x4d5d4, v2=i2, v3=i3+0x1a9; v1==v3 && v2-0xed==v1) -> myGEM=0 + saveGemData + free + showGemDataChangeWarning 0x6c0c4 + return 0; OK -> myGEM=v1 + free + return 1; 4 readDataByte de ruido. Golden gemwrite_test) | save.c, save.h |
| 0x4d5d8 | 0x5d5d8 | `loadTempGemFile` | PORTADA (u523: save.c save_load_temp_gem_file(SaveCtx*); asm re-verificado: no existe (raw != 0) -> return -1; existe -> malloc(0x400)+memset, pos=8, FILE_LoadNSData, size, decapData; decap != 0 OK (bne @0x4d62a; ERRATA §1.7 tenia ramas invertidas) -> pos=0xf0, candidato = (readDataInt >>s 1) + lit 0x4d664 (-0x603), free, return candidato; decap 0 -> setGamePlayStatus(1) 0x22850 + setGameStatusGameMenu(0x18) 0x29eac + free + return 0. Caller startGameInit 0x229b6-d0 verificado: r5 = raw MC_fsIsExist de bladex.png (0 real, no hipotesis); candidato != myGEM -> myGEM=0 + saveGemData + warning. Golden gemwrite_test 88 checks) | save.c, save.h |
| 0x65750 | 0x75750 | `moveItemInvenToStash` | PORTADA (u135: inven_move_item_inven_to_stash en inventory.c; rec=arr+0x6a*idx y *0x10ea58=rec str @0x65768 (GOT 0x79624, global inven_sel_rec_10ea58); id=(s16)rec[0] ldrsh @0x6576e, count=(s16)rec[2] @0x65778-80; id<0->1 @0x65772-6; bl checkFullStashInven 0x65644 @0x65782 !=2->0 @0x65786; b5=(s8)ITEM_DATA[id*9+5] @0x6578e-9e. NO apilable @0x658f8: bl fn_627ae @0x65906 <0->0, bl setItem 0x64230 @0x65922, memcpy(rec[empty], rec, 0x6a) blx PLT 0x1ad04 @0x6592c SOBREESCRIBE el record completo, *0x11ebc3+=1 @0x65930-8, ->1 @0x6593a. Apilable @0x657a6: stackmax=ldrh [0x11c934] @0x657ac; bl searchItemFromStash 0x65708 @0x657b0. Merge @0x658ea: while (s16)k<count @0x658ea-f4, bl itemCountPlusIdx 0x65144 @0x658a4, rid=ldrsh [stash+0x6a*e] @0x658ac, rid>=0 (bge @0x658b0) -> *(u16*)(rec+2)+=1 @0x658de-82, si no @0x658b2 bl fn_627ae @0x658ba + bl setItem 0x64230 @0x658cc (count=1 SIN overwrite) + *0x11ebc3+=1 @0x658d0-d8; k++ @0x658e4-8; ->1 @0x6593a. hit==0 @0x657c2: q=(s8)(count/(s16)stackmax) blx __divsi3 0x6e9b8 @0x657cc sx @0x657d0-4; q>0 -> bl fn_627ae @0x657ea UNA vez, loop (s8)j<q @0x65836-3c: empty+j<0 ->0 adds/bpl @0x657fc-fe->0x6593e, bl setItem 0x64230 @0x65812, *(u16*)(rec[empty+j]+2)=stackmax strh @0x6582a, *0x11ebc3+=1 @0x6582c-34; resto @0x65840: blx __aeabi_idivmod 0x6ea94 @0x65844, rem=(u16)rem @0x65848-4a, (s16)rem<=0->1 @0x65852, bl fn_627ae @0x6586c <0->0 @0x65870-2, bl setItem @0x65886, count=rem strh @0x6588e, *0x11ebc3+=1 @0x65930-8. DESVIO: setItem weapon (getWeaponItemType!=-1) llama setItemLevel @0x73bb0 PENDIENTE no-op; goldens ids no-weapon) | inventory.c, inventory.h, tests/inven_mvs_test.py |
| 0x6537c | 0x7537c | `moveItemStashToInven` | PORTADA (u136: inven_move_item_stash_to_inven en inventory.c; rec=stash+0x6a*idx @0x65386-90 y *0x10ea58=rec str @0x65398 ANTES de gates; id=(s16)rec[0] @0x6539a-aa, count=(s16)rec[2] @0x6539c-a0; idx<0->0 @0x653a2-6; id<0->1 @0x653ae-b2; cat=getItemInvenType bl 0x62930 @0x653b6: cat1 (0x122e06 GOT 0x794a8/0x122e07 0x794ac/0x122e08 0x7961c), cat2 (0x120644 0x79310/0x120645 0x794b0/0x120646 0x79314), cat0 (0x123b48 0x792f8/0x123b49 0x792e4/0x123b4a 0x792e8), otro->0 @0x653c6-8; bl checkFullInven 0x65074 @0x65416 !=2->0 @0x6541a-1c; b5=(s8)ITEM_DATA[id*9+5] @0x6541e-2e: b5==0 -> bl putItemToInven 0x65178 @0x65438 (id,count,0) y return (ret==0) rsbs/adcs @0x6543c-3e; b5!=0 -> bl fn_627ae @0x6544a <0->0 @0x6544e-50, bl setItem 0x64230 @0x65468 con (s8)(*0x10ea58)[0x12] @0x6545e-66, memcpy 0x6a PLT 0x1ad04 @0x65472 SOBREESCRIBE, *cur+=1 solo en cat elegida @0x65476-9c, ->1 @0x6549e. DESVIO setItem weapon -> setItemLevel 0x73bb0 pendiente) | inventory.c, inventory.h, tests/inven_mst_test.py |
| 0x65178 | 0x75178 | `putItemToInven` | PORTADA | event.c, inventory.c, inventory.h … |
| 0x6301c | 0x7301c | `removeItemFromInven` | PORTADA | inventory.c, inventory.h, shop.c (era stale: solo cita en event.c, sin cuerpo) |
| 0x62f88 | 0x72f88 | `removeItemFromInvenUseIdx` | PORTADA | inventory.c, inventory.h, shop.c, shop.h, main.c |
| 0x627d8 | 0x727d8 | `removeStashItem` | PORTADA (u134: inven_remove_stash_item en inventory.c; control ANTES de cuerpo (b 0x62802): while (idx+n) < (s8)*0x11ebc3-1 @0x62802-18 con cur releido cada pasada; cuerpo: memcpy(rec[idx+n], rec[idx+n+1], 0x6a) blx PLT 0x1ad04=memcpy (GOT 0x79ee4) @0x627fe; cola @0x6281a-2e: si (s8)*0x11ebc3>0 strh 0xffff SOLO en id de rec[(s8)cur-1] @0x6282a conservando count, strb *0x11ebc3=(u8)(byte-1) SIEMPRE @0x6282e (byte 0 -> 0xff); sin callers BL directos 0x10000..0x77a00, llegan via blx/veneer) | inventory.c, inventory.h, tests/inven_stash_test.py |
| 0x4cf0c | 0x5cf0c | `saveGemData` | PORTADA (u522: save.c save_save_gem_data = save_save_gem_data_2_file + save_save_temp_gem_file en ese orden (asm @0x4cf0c: push {r3,lr}; bl 0x4cdd0; bl 0x4ce7c; pop), retorna r0 del segundo (=1). Golden gemwrite_test) | save.c, save.h |
| 0x4cdd0 | 0x5cdd0 | `saveGemData2File` | PORTADA (u522: save.c save_save_gem_data_2_file(SaveCtx*, int32_t *my_gem); asm re-verificado insn a insn: malloc(0x3e8), pos=8, 3 pares (byte (s8)getRandom(0x64) + int myGEM+0x2f4 @0x4ce0a / +0xed @0x4ce20 / -0xaa-0xff @0x4ce38) + byte de ruido FINAL @0x4ce46 — CORRECCION a §1.3: son 3 pares + 1 byte (pos=24), no "4 pares"; encapData @0x4ce4e, FILE_SaveNSData("bladex.png", buf, 24) @0x4ce5a, MC_knlFree @0x4ce60, fakeSaveGemData @0x4ce64, return 1. Golden gemwrite_test 67 checks byte-exactos) | save.c, save.h |
| 0x4ce7c | 0x5ce7c | `saveTempGemFile` | PORTADA (u522: save.c save_save_temp_gem_file; asm re-verificado: malloc(0x400)+memset 0, pos=8, bucle r7=2..0x3f (62 ints): r7==0x3c -> writeDataInt((myGEM+0x603)<<1) @0x4cebc (offset 0xf0), resto -> writeDataInt(getRandom(myGEM+0x5c7)) @0x4cecc; encapData @0x4ced8, FILE_SaveNSData("tempdata", buf, 256) @0x4cee4, MC_knlFree @0x4ceea, return 1. Golden gemwrite_test) | save.c, save.h |
| 0x6295c | 0x7295c | `searchItemFromInven` | PORTADA | ingamemenu.h, inventory.c, inventory.h … |
| 0x65708 | 0x75708 | `searchItemFromStash` | PORTADA (u134: inven_search_item_from_stash en inventory.c; r6=(s8)*0x11ebc2 via slot 0x79828 (literal add-pc 0x14116 @pool 0x65748 + pc 0x65712), r4=*(0x7977c)=0x11ebc4 (0x14060 @pool 0x6574c); loop while (s8)i<(s8)count @0x6573a-40, (s16)rec[i].id==id -> return arr+0x6a*i (muls word @0x65732-6); agotado -> 0 @0x65742) | inventory.c, inventory.h, tests/inven_stash_test.py |
| 0x4e284 | 0x5e284 | `setDropItemForEquip` | PORTADA | drop.h, reward.h |
| 0x4f204 | 0x5f204 | `setInvenCooltimeCounter` | PORTADA (u282: inventory.c inven_set_cooltime_counter; golden tests/invenhelper_golden.c) | inventory.c, inventory.h |
| 0x4f294 | 0x5f294 | `setInvenSameGroupTypeCooltime` | PORTADA (u282: inventory.c inven_set_same_group_type_cooltime; CORRECCION binaria confirmada u554 insn a insn: el set del contador 0x3c ocurre cuando NO se encontro ningun slot (cmp r1,#0 bne @0x4f2e8), no "si found"; golden tests/invenhelper_golden.c) | inventory.c, inventory.h |
| 0x6c0c4 | 0x7c0c4 | `showGemDataChangeWarning` | PORTADA (u554: save.c save_show_gem_data_change_warning(SaveCtx*) con hooks get_localized_string 0x1cc74 / call_system_popup 0x1cf8c; literal verificado: w(0x6c0d4)=0xb3f6 + pc 0x6c0cc -> 0x774c2 = "KEY_STR_2042" (ERRATA en contract_events §18: citaba 0x7ccc2); retorno = jboolean del popup; golden tests/gemwarn_golden.c + gemwarn_test.py) | save.c, save.h |
| 0x65b78 | 0x75b78 | `sortAllItemInven` | PORTADA | shop.c, shop.h |
| 0x629d8 | 0x729d8 | `sortInventory` | PORTADA | inventory.c, inventory.h, shop.c (u111; 6 casos via tabla uhi @0x629ea, caso 4 no-op; callers reales solo arg 0) |
| 0x65a40 | 0x75a40 | `sortItemInven` | PORTADA | shop.c, shop.h |
| 0x5f874 | 0x6f874 | `stripItemInven` | ENTENDIDO | contract_inventario §4 | — |
| 0x5fa70 | 0x6fa70 | `wearItem` | PORTADA | question.h |
| 0x665e0 | 0x765e0 | `wearItemWithData` | ENTENDIDO | contract_inventario §4 | — |

### QUICKSLOTS — 12 funciones (portadas 2, faltantes 1, entendidas sin port 9)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x299a4 | 0x399a4 | `checkQuickSlotItem` | ENTENDIDO | contract_hud §17.0 (u256): scan 8 records ×0xa de quickSlot 0x10ff9e; tipo 0 (item) y (s16)rec[2]==id → 1; tipo 1 (skill) y ==id → devuelve el id (QUIRK: item→1, skill→id); no match → 0 |
| 0x3ddf8 | 0x4ddf8 | `drawQuickSlot` | ENTENDIDO | contract_hud §17.1 (u256): isPad → drawQuickSlot4iPad; fondo gamePlayingImg[qsPos−1+0x14] en (SCRWIDTH−0xe3, SCRHEIGHT−0x34); 4 slots visibles desde qsPos*4 (posición por variante isThisTouchPhone); item: icono itemIconImg[ITEM_DATA[9t+8]] off [9t+3]*0x12 + drawImageNumber count; skill: skillIconImg[SKILL_DATA[0x1a*s]] + marco 0x18 + checkCanUseSkillMap; cooltime wedge ct*0x26/total (skills: rec[8] y gate MP con getActiveSkillRequireMp(mySkillLevel+addSkillLevel)); blade gauge: gamePlayingImg[32] en (SCRWIDTH−0x32, SCRHEIGHT−0xdc), icono selectBlade*0x12+0x276, drawKeyInfo(0x39), getBladeDataValue(...,8), barra bladeCoolTimeCounter*0x26/bladeCoolTimeTotalCounter |
| 0x3d840 | 0x4d840 | `drawQuickSlot4iPad` | ENTENDIDO | contract_hud §17.2 (u256): variante iPad del mismo pipeline; posiciones desde joypadData (0x10fe1c, +0x24..+0x4c por qsPos) y joypadTouchData (0x10fddc, +0x18..+0x34); GRP_DrawImageEX + calcScaledSize 0x4fa5c en vez de DrawImage; mismos records/iconos/cooltime/blade gauge |
| 0x3e324 | 0x4e324 | `drawQuickSlotPopup` | ENTENDIDO | contract_hud §17.3 (u256): velo GRP_SetAlpha(200)+FillBox fullscreen + drawQuickSlot(0,0); caja (CX−0x96, CY−0x28, 0xc8, 0x64) + KEY_STR_2030; icono parpadeante (g_nGameCounter%5≤2) del tmpQuickSlotType==3 ? skillIconImg[SKILL_DATA[0x1a*tmpSkillId]] : itemIconImg[ITEM_DATA[9t+8]]; KEY_STR_2031 + drawCancelButton |
| 0x3ad84 | 0x4ad84 | `drawSaveSlot` | ENTENDIDO | contract_save §x.1 (u255): color 0xceb67b; sprintf "%d/%d/%d %d:%d" de saveDate (0x1109d0, 5xu32 stride 0x14) + DrawString(x,y,1); savePos[i]>=0 -> MAP_NAME (0xbad9f) + v*0x31 en y+0x12; sprintf "LV%d" de saveLevel (0x110a2c s16) en (x-0x2d, y+0x25, 0); HERO_STR (0xb7e4c) + saveHeroId (0x110a28 s8)*0x10 en (x+0xa, y+0x25, 0) |
| 0x2a874 | 0x3a874 | `quickSlotPopupKey` | ENTENDIDO | contract_events §24.1 (u257): 0x30/-0x10 cerrar, -4/0x34 y -3/0x36 cursor popupSelectIdx2 (0..3 wrap), 0x31 toggle quickSlotPos, -5/0x35 asignar slot qsPos*4+idx (item: id de mainItemInven[selectItemIdx] + setRegistQuickSlotCooltime + setInvenCooltimeCounter si kind 0x1a; skill: tmpSkillId + cooltime SKILL_DATA[+6]*0xa; desdup rec_j[2]=-1) |
| 0x2aa58 | 0x3aa58 | `quickSlotPopupTouch` | ENTENDIDO | contract_events §24.2 (u257): toggle página (rect isPad joypadData/joypadTouchData : (0x110,0xfe,0x2a,0x32)); 4 slots con posiciones de drawQuickSlot; asignación como 24.1 (desdup también rec_j[4]=0); back (SCRWIDTH−0x24, 0x1f, 0x1f, 0x1f) QUIRK r3 sin inicializar (hereda y del último slot) |
| 0x49a7c | 0x59a7c | `readDataQuickSlot` | PORTADA (pre-u119: save.c save_read_data_quickslot; byte->[0], short->[2], *(u16*)(qs+6)=0; usada por loadData x8 @0x795c4 stride 0xa) | save.c, save.h |
| 0x4f318 | 0x5f318 | `setQuickSlotSameGroupTypeCooltime` | ENTENDIDO | contract_events §23 (u240: cooldown 0x3c en +6/+8 de los 5 slots de QS 0x10ff9e (slot 0x795c4, stride 0xa) cuyo byte de grupo ITEM_DATA 0xeeaf9 [tipo*9 + slot[0]] coincide con el del argumento; skip slot[0]==3; caller ÚNICO useSlot 0x4f450 bl @0x4f538) |
| 0x4f36c | 0x5f36c | `setRegistQuickSlotCooltime` | ENTENDIDO | contract_events §23 (u240: copia el cooldown (+6/+8) del primer slot de equipItemInven 0x11e872 (slot 0x795c0, stride 0xa — QUIRK mezcla de strides) con mismo 'grupo' al slot del argumento; HIPÓTESIS bug del original: compara contra itemIconImg 0x11c5ec (slot 0x792dc) en vez de ITEM_DATA, bytes de punteros, no corregir sin A/B; caller ÚNICO quickSlotPopupKey 0x2a874 bl @0x2a966) |
| 0x4f450 | 0x5f450 | `useSlot` | PORTADA (u520: inventory.c/inventory.h inven_use_slot; env inyectable InvenUseSlotEnv + registro de hooks; trazado capstone re-verificado insn a insn: gate (s8)ctx[0x96]==4 @0x4f46e-74; slot 9 = toggle g_bSpawnUnit 0x10fedc @0x4f47e-88; t=(s16)rec[2]<0 o cooltime (s16)rec[6]>0 -> salida sin resetSlotSum; type 3 skill: checkCanUseSkillMap 0x4f440 + useSkill 0x57674 + rec[6]=rec[8]=(u16)(SKILL_DATA 0xe339e[0x1a*t+6]*0xa); type 0 item: kind=(s8)ITEM_DATA 0xeeaf0[9*t], 0x18 scroll con canISave 0x34614 / mapa 0x110efe==0 / KEY_STR_1996 0x76143 / KEY_STR_1994 0x76183 / useItem(t, **unitIndex 0x11181c, -1) [QUIRK: solo la rama scroll]; resto useItem(t, ctx, idx) [CORRECCION 2: ctx, no *unitIndex]; CORRECCION 1: itemUseFirstIdx 0x65344 recibe (inven 0x123b4a, (s8)*0x123b48, id); otros tipos -> solo resetSlotSum 0x284cc; salida temprana SIN reset en status4/slot9/t<0/cooltime>0/count<=0. Golden tests/useslot_test.py + useslot_golden.c: 515 checks OK) | inventory.c, inventory.h |
| 0x49458 | 0x59458 | `writeDataQuickSlot` | PORTADA (pre-u119: save.c save_write_data_quickslot; ldrsb->[0], ldrsh->[2]; usada por saveData @0x5d2b8-ca) | save.c, save.h |

### EVENTOS/CUTSCENE/DIALOGO/QUEST — 56 funciones (portadas 39, faltantes 0, entendidas sin port 17)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x24890 | 0x34890 | `checkEvent` | PORTADA | event.c, event.h, main.c … |
| 0x24640 | 0x34640 | `checkHaveEvent` | PORTADA | event.c, event.h, questmenu.c … |
| 0x63634 | 0x73634 | `checkQuestItemNum` | PORTADA (u112: cuerpo real en inventory.c; la entrada era stale sin cuerpo; tabla quest-item @0xcb820 38x6 volcada del binario; callers bl @0x6529a/@0x652fa; questEmoticonCheck @0x24e74 PENDIENTE no-op) | inventory.c, inventory.h, main.c |
| 0x25274 | 0x35274 | `checkRunCutScene` | PORTADA | cutscene.c, cutscene.h, rayapp.c |
| 0x33db0 | 0x43db0 | `checkShowQuest` | PORTADA | questbook.c, questbook.h |
| 0x4a008 | 0x5a008 | `clearDialogVariable` | PORTADA | dialog.c, dialog.h, rayapp.c |
| 0x47244 | 0x57244 | `cutSceneKey` | ENTENDIDO | contract_events §12 (u212b) |
| 0x4720c | 0x5720c | `cutSceneTouch` | ENTENDIDO | contract_events §12 (u212b) |
| 0x4abac | 0x5abac | `dialogKeyPressed` | PORTADA | dialog.c, dialog.h, rayapp.c |
| 0x4aae8 | 0x5aae8 | `dialogTouch` | ENTENDIDO | contract_events §13 (u213: caller gamePlayingPaint 0x55f80 bl @0x5635e; gates dialogueCounter 0x110938 + 0x110952/0x110953; skip rect (W−0x4b,0,0x4b,0x23); canal común closeDialog 0x4a71c + putEvent(env,2,6,9,*0x1109c0) + setGameStatusGamePlaying((s8)*0x110f00); callees nuevos 0x4a68c/0x4a6b8/0x4a71c trazados) |
| 0x22db8 | 0x32db8 | `dragGameTouchEvent` | ENTENDIDO | contract_events §10 (u211) |
| 0x23204 | 0x33204 | `dragTouchEvent` | ENTENDIDO | contract_events §10 (u211) |
| 0x48154 | 0x58154 | `drawCutScene` | PORTADA | cutscene.h, main.c, rayapp.c |
| 0x4ac54 | 0x5ac54 | `drawDialog` | PORTADA | rayapp.c |
| 0x4b388 | 0x5b388 | `drawEventPopup` | PORTADA | popupdraw.h, question.c, question.h |
| 0x6131c | 0x7131c | `drawGameUIBaseDialogueBox` | ENTENDIDO | contract_events §14 (u214: 9-slice real de la caja de diálogo; caller drawGameUIDialogueBox 0x618ac PORTADA bl @0x61950; cfg 0x11c8b4 slot 0x79d30; esquinas sel 0/2/6/8 + bordes con sx/sy y remates 1px; FillBox central + indicador 0x17x0x14 color 0x2d2e59) |
| 0x618ac | 0x718ac | `drawGameUIDialogueBox` | PORTADA | rayapp.c |
| 0x34144 | 0x44144 | `drawInGameMenuQuestBook` | ENTENDIDO | contract_events §11 (u212) |
| 0x27f50 | 0x37f50 | `drawLeftRightQuestionPopup` | ENTENDIDO | contract_events §15 (u215: caller handleItemInvenPopup 0x3e4ac bl @0x3e5d8 + touch 0x2af78 @0x3e5dc; gate popup+0x88; texto popup+0x7c; botones drawGameUIWidthBox + etiquetas KEY_STR_1977/1978; cursor (s8)*0x10ede0) |
| 0x27ab0 | 0x37ab0 | `drawQuestionPopup` | PORTADA | popupdraw.c, popupdraw.h, shop.c … |
| 0x24658 | 0x34658 | `eventGateCheck` | PORTADA | event.c, event.h, main.c … |
| 0x4b440 | 0x5b440 | `eventPopupKey` | PORTADA | popup.c, popup.h |
| 0x4b3ba | 0x5b3ba | `eventPopupTouch` | PORTADA | popup.h |
| 0x471d8 | 0x571d8 | `freeCutSceneImage` | PORTADA | cutscene.c, cutscene.h |
| 0x2778c | 0x3778c | `getDrawEventTime` | PORTADA | eventtime.c, eventtime.h |
| 0x2779c | 0x3779c | `getEventPlayTime` | PORTADA | eventtime.c, eventtime.h, shop.c |
| 0x277ac | 0x377ac | `getEventTotalPlayTime` | PORTADA | eventtime.c, eventtime.h |
| 0x29910 | 0x39910 | `getQuestList` | PORTADA | quest.h, questbook.c, questbook.h |
| 0x22e24 | 0x32e24 | `getTouchEvent` | PORTADA | ingamemenu.c, ingamemenu.h, popup.h … |
| 0x33e5c | 0x43e5c | `inGameMenuQuestBookKey` | ENTENDIDO | contract_events §11 (u212) |
| 0x33c54 | 0x43c54 | `inGameMenuQuestBookTouch` | ENTENDIDO | contract_events §11 (u212) |
| 0x22e50 | 0x32e50 | `initTouchEvent` | ENTENDIDO | contract_events §10 (u211) |
| 0x2b050 | 0x3b050 | `leftRightQuestionPopupKey` | PORTADA | question.c, question.h |
| 0x2af78 | 0x3af78 | `leftRightQuestionPopupTouch` | ENTENDIDO | contract_events §16 (u216: pareja del draw §15; botones izq/der → wearItem(*(int*)0x11181c, getSortIndex((s8)*0x10ea51), 3|4) + setPopupType(0); rect flecha 0x28x0x28 → setPopupType(0)+play(0x1c,0); NO togglea 0x10ede0, la KEY 0x2b050 sí) |
| 0x470c0 | 0x570c0 | `loadCutSceneImage` | PORTADA | cutscene.c, cutscene.h, rayapp.c |
| 0x24584 | 0x34584 | `loadEvent` | PORTADA | event.c, event.h, main.c … |
| 0x4a6b8 | 0x5a6b8 | `nextDialogSetting` | PORTADA | cutscene.h, dialog.c, dialog.h … |
| 0x22d74 | 0x32d74 | `pressGameTouchEvent` | ENTENDIDO | contract_events §10 (u211) |
| 0x23104 | 0x33104 | `pressTouchEvent` | ENTENDIDO | contract_events §10 (u211) |
| 0x22f88 | 0x32f88 | `pressTouchKeyEvent` | PORTADA | popup.h |
| 0x245dc | 0x345dc | `putEvent` | PORTADA | boss.h, cutscene.c, cutscene.h … |
| 0x46c58 | 0x56c58 | `putQuestReceiveData` | PORTADA | event.c, quest.c, quest.h … |
| 0x2b1f8 | 0x3b1f8 | `questionPopupKey` | PORTADA | main.c, popupdraw.h, question.c … |
| 0x27b84 | 0x37b84 | `questionPopupTouch` | PORTADA | main.c, shop.c, shop.h |
| 0x22dec | 0x32dec | `releaseGameTouchEvent` | ENTENDIDO | contract_events §10 (u211) |
| 0x2318c | 0x3318c | `releaseTouchEvent` | ENTENDIDO | contract_events §10 (u211) |
| 0x46ca4 | 0x56ca4 | `removeQuestReceiveData` | PORTADA | event.c, quest.c, quest.h |
| 0x1c8c4 | 0x2c8c4 | `requestPurchase` | ENTENDIDO | contract_events §17 (u217: JNI compra; caller gemShopTouch 0x3fe44; AttachCurrentThreadAsDaemon + GetStaticMethodID "requestPurchaseItem" + NewStringUTF + CallStaticObjectMethod + DeleteLocalRef; cierra [u203] vtable+0x10 de contract_map §8) |
| 0x252c8 | 0x352c8 | `runCutScene` | PORTADA | camera.h, cutscene.c, cutscene.h … |
| 0x276e0 | 0x376e0 | `runEvent` | PORTADA | event.c, event.h, main.c … |
| 0x275b8 | 0x375b8 | `runEventOneLine` | PORTADA | event.c, event.h |
| 0x24d40 | 0x34d40 | `searchDialogCheck` | PORTADA | event.c, event.h, questemoti.h |
| 0x2516c | 0x3516c | `setCutScene` | PORTADA | cutscene.c, cutscene.h, event.c … |
| 0x4af8c | 0x5af8c | `setEventPopup` | PORTADA | alert.h |
| 0x261a8 | 0x361a8 | `startEventPlayTime` | PORTADA | eventtime.c, eventtime.h, rayapp.c … |
| 0x2771c | 0x3771c | `updateEventPlayTime` | PORTADA | eventtime.c, eventtime.h |

### MAPA/MOVIMIENTO/NPC/CAMARA — 47 funciones (portadas 26, faltantes 0, entendidas sin port 21)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x60d04 | 0x70d04 | `cOtP` | PORTADA | camera.c, camera.h, drop.c … |
| 0x60d10 | 0x70d10 | `cPtO` | PORTADA | camera.c, camera.h, combat.c … |
| 0x47364 | 0x57364 | `checkGatePos` | ENTENDIDO | contract_map §7.8 (u204: si el héroe está sobre capa3==0xC8 (portal) o en celda no transitable, lo empuja a la celda adyacente libre no-portal según tabla gate-ids u32 @0x7785c {2,3,1} → pares (s8 dx,dy) @0x7d8d2: (0,-1)/(1,0)/(-1,0) en ese orden; unit[+0x92/94] = cOtP(nx/ny) + setUnitDirection(unit, getMiniDirectionOld(gateId)); QUIRK 4ª entrada 0x07050301 fuera del .so; caller único setAllUnitPosition @0x4754e) | — |
| 0x55204 | 0x65204 | `checkMoreFieldSpawn` | ENTENDIDO | contract_map §7.15 (u210) |
| 0x2452c | 0x3452c | `checkNextFieldMovePos` | PORTADA | move.c, move.h |
| 0x2447c | 0x3447c | `checkNpcBox` | PORTADA | event.c, event.h, questmenu.c |
| 0x2369c | 0x3369c | `checkPositionMove` | PORTADA | map.c, move.c, move.h |
| 0x23728 | 0x33728 | `checkPositionMoveO` | PORTADA | boss.c, combat.c, combat.h … |
| 0x1b460 | 0x2b460 | `clearLocalBitmap` | ENTENDIDO | contract_map §7.7 (u203: vm=*(0x1062d8) + env=*(0x791ec); vm->vtable[0x10](vm,env,0) preámbulo común JNI + DeleteLocalRef(env,obj) vtable 0x5c @0x1b482; 11 callers BL: 10 checkAndCreate* paperdoll 0x43700..0x44a1c + GL_MakeTexture 0x6ca28) | — |
| 0x23300 | 0x33300 | `clearMapTile` | ENTENDIDO | contract_map §7.6 (u203: *(s16*)(board+0x515c)=-1 (VV invalidado), free atlas +4/+8 GL_DestroyTexture 0x6cc84, GRP_SetBufferEffect(0,0,0,0,0,0,-1,-1,-1) setter puro 0x69788 (record *(0x79df4), init GRP_Init 0x6995c), *(u32)0x10670c=0 slot 0x79458; callers BL: updateGamePlaying 0x557a0, createFullMap 0x39bba, updateLoad 0x22ca0) | — |
| 0x58cd8 | 0x68cd8 | `clearMyField` | PORTADA | paperdoll.c `paperdoll_clear_my_field` (u560, hook freeParticleObjectUsingIndex 0x67c10; golden tests/freemy_golden.c `c`/`h` + tests/freemy_test.py 34/34); anterior: contract_map §7.14 (u209) |
| 0x6ba94 | 0x7ba94 | `closeRectBetweenRect` | ENTENDIDO | contract_map §7.14 (u209) |
| 0x394e0 | 0x494e0 | `createDetailMiniMap` | PORTADA | main.c, minimap.c, minimap.h … |
| 0x39aa4 | 0x49aa4 | `createFullMap` | PORTADA | main.c, map.c, map.h … |
| 0x3d30c | 0x4d30c | `drawDetailMiniMap` | PORTADA | main.c, minimap.h, rayapp.c |
| 0x3d4f8 | 0x4d4f8 | `drawDetailMiniMap2` | PORTADA | minimap.c, minimap.h, rayapp.c |
| 0x61a98 | 0x71a98 | `drawGameUIMapBox` | ENTENDIDO | contract_map §7.14 (u209) |
| 0x23b3c | 0x33b3c | `drawMap` | PORTADA | camera.h, main.c, map.c … |
| 0x3931c | 0x4931c | `drawMapBoard` | ENTENDIDO | contract_map §7.11 (u206: marco completo trazado — 4 franjas alpha 0xd8 color 0, biseles 0x2d1f04/0xa68b32/0x48360d y+0..2 / y+h-4..h-1, esquinas img *(0x79cbc)+0x18 (flip vertical abajo), interior drawMapBox(x+1,y+0xf,w-2,h-0x1e); 0 callers BL: handler id 0x1c4 de la tabla de despacho UI @0x4930..0x49bc, dispatcher FALTANTE) | — |
| 0x392ec | 0x492ec | `drawMapBox` | ENTENDIDO | contract_map §7.11 (u206: SetColor(0xfffe3) + FillBox(x+0xb, y+0xb, w-0x16, h-0x16); caller único drawMapBoard @0x394c8; handler id 0x30 de la misma tabla) | — |
| 0x41098 | 0x51098 | `drawMiniMap` | PORTADA | main.c, minimap.c, minimap.h … |
| 0x407ec | 0x507ec | `drawWarpGate` | ENTENDIDO | contract_map §7.13 (u208) |
| 0x4f5b8 | 0x5f5b8 | `fieldKeyPressed` | ENTENDIDO | contract_map §7.14 (u209) |
| 0x60e16 | 0x70e16 | `getDivideDirection` | PORTADA | skill.c, skill.h |
| 0x60e80 | 0x70e80 | `getIndexFromPosY` | ENTENDIDO | contract_ingamemenu §12 (u197: r2*(r0-r1)/r3 via __divsi3, sin callers BL) | — |
| 0x60d9c | 0x70d9c | `getLargeDirection` | ENTENDIDO | contract_ingamemenu §12 (u197: (s8)((r0<<25)>>25) sign-extend 7 bits; caller 0x4746c) | sin cita ni implementacion; reward.h/levelup.h citan 0x60d9c (Ghidra) como getRewardFromTarget, otra funcion |
| 0x60d20 | 0x70d20 | `getMiniDirectionOld` | PORTADA | enemyai.h, paperdoll.c, paperdoll.h |
| 0x60dfe | 0x70dfe | `getRotateDirection` | PORTADA | move.c, move.h, rayapp.c |
| 0x59a74 | 0x69a74 | `getWallDirection` | PORTADA | enemyai.c, enemyai.h |
| 0x25b6c | 0x35b6c | `loadMap` | PORTADA | main.c, map.c, map.h … |
| 0x39c78 | 0x49c78 | `miniMapKey` | ENTENDIDO | contract_map §7.12 (u207) |
| 0x39bd4 | 0x49bd4 | `miniMapTouch` | ENTENDIDO | contract_map §7.12 (u207) |
| 0x59cc8 | 0x69cc8 | `moveMap` | PORTADA | main.c, move.c, move.h … |
| 0x5a12c | 0x6a12c | `moveMapP` | PORTADA | combat.c, combat.h, cutscene.c … |
| 0x23510 | 0x33510 | `newGameMap` | ENTENDIDO | contract_map §7.6 (u203: 9 halfwords 0x5192..0x51a2 a 0 (cámara X/Y 0x519e/0x51a0 incl.), byte 0x51a6, words 0x5368..0x5374 (count/tail/match_count eventos) a 0; cierra newGameMapTile(board,board) @0x23554 → self-ptr en +0x00; caller único updateLoad 0x22bd4) | — |
| 0x232f4 | 0x332f4 | `newGameMapTile` | ENTENDIDO | contract_map §7.6 (u203: *(tile)=world; tile[+4]=0; tile[+8]=0; 12 B; caller único newGameMap @0x23554) | — |
| 0x47a04 | 0x57a04 | `portalVisitCheck` | ENTENDIDO | contract_map §7.9 (u204: marca visited[i]=1 (@0x1164fe) y *(u8*)(*(0x79360))=i (@0x1164fd) para el i cuyo PORTALS[i].map (tabla 9×3 B @0xc3562, mapIds {0,9,20,28,47,53,69,88,104}) == (s16)currentFieldMap 0x110efe; callers: runResult @0x266fe/@0x2676a + gameMenuPaint @0x43370) | — |
| 0x2507c | 0x3507c | `pushFootStep` | ENTENDIDO | contract_map §7.10 (u204: paso del líder — dir = getRotateDirection((s8)lider[+0x97],4) o **(0x794c8)→0x10ff6d si >0x7f con dist 0x24 (2 tiles); dist 0x12 normal; setUnitStatus(lider,0) si estado 2/0xb; removeUnitPosition 0x23598 + avance px/py con directionResult 0x7d8c0 (slot 0x79490) + setUnitMapObjPosition 0x235d0; caller único runResult @0x2677e, mismo handler que portalVisitCheck) | — |
| 0x62d60 | 0x72d60 | `removeCopyItem` | PORTADA | inventory.c, inventory.h, shop.c (u110; wrapper u26_remove_copy_item firma 1:1 (id, idx), hook solo op legacy a2) |
| 0x23fe4 | 0x33fe4 | `setCamera` | PORTADA | camera.c, camera.h, cutscene.c … |
| 0x49370 | 0x59370 | `setNewFreeMove` | PORTADA | enemyai.c, enemyai.h |
| 0x56d80 | 0x66d80 | `updateBaseMovingPos` | PORTADA | skill.c, skill.h, main.c |
| 0x24098 | 0x34098 | `updateCamera` | PORTADA | camera.c, camera.h, cutscene.c … |
| 0x571d0 | 0x671d0 | `updateRandomRotationMovingPos` | PORTADA | skill.c, skill.h, main.c |
| 0x56ddc | 0x66ddc | `updateStraightPauseMovingPos` | PORTADA | skill.c, skill.h, main.c |
| 0x3aa68 | 0x4aa68 | `warpGateKey` | ENTENDIDO | contract_map §7.13 (u208) |
| 0x3abbc | 0x4abbc | `warpGateTouch` | ENTENDIDO | contract_map §7.13 (u208) |

### PAPERDOLL/OBJETOS ESCENA — 87 funciones (portadas 13, faltantes 0, entendidas sin port 74 — reconciliación u201: las filas con trazado 1:1 en contract_paperdoll §2-§8 pasan de FALTANTE a ENTENDIDO)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x59884 | 0x69884 | `changeArmor` | PORTADA | paperdoll.c `paperdoll_change_armor` (u562, u8 @0xc, free gate <= 0x7f (bhi), load gate >= 0 SIGNED (blt); loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x597e4 | 0x697e4 | `changeBody` | PORTADA | paperdoll.c `paperdoll_change_body` (u562, s16 @8, free 0x58fd8 / load 0x59020, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x598fc | 0x698fc | `changeEtclayer` | PORTADA | paperdoll.c `paperdoll_change_etclayer` (u562, u8 @0x10, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x59864 | 0x69864 | `changeHead` | PORTADA | paperdoll.c `paperdoll_change_head` (u562, s8 @7, free 0x58f80 / load 0x58fc8, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x59844 | 0x69844 | `changeHelmet` | PORTADA | paperdoll.c `paperdoll_change_helmet` (u562, s8 @6, free 0x58f28 / load 0x58f70, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x598c0 | 0x698c0 | `changeLefthand` | PORTADA | paperdoll.c `paperdoll_change_lefthand` (u562, u8 @0xe, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x598a2 | 0x698a2 | `changeRighthand` | PORTADA | paperdoll.c `paperdoll_change_righthand` (u562, u8 @0xd, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x59804 | 0x69804 | `changeSetAnim` | PORTADA | paperdoll.c `paperdoll_change_setanim` (u562, s16 @4, free 0x590d8 / load 0x59120, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x597c4 | 0x697c4 | `changeShield` | PORTADA | paperdoll.c `paperdoll_change_shield` (u562, s8 @0xb, free 0x59084 / load 0x590c8, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x59824 | 0x69824 | `changeSword` | PORTADA | paperdoll.c `paperdoll_change_sword` (u562, s8 @0xa, free 0x59030 / load 0x59074, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x43fdc | 0x53fdc | `checkAndCreateArmor` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §5 (u148, sin port) |
| 0x43978 | 0x53978 | `checkAndCreateBody` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §5 (u148, sin port) |
| 0x44874 | 0x54874 | `checkAndCreateEtclayer` | ENTENDIDO | solo doc de convencion (paperdoll.c: etclayer id<0x0e -> bootsImage); cuerpo sin port; entendido en docs/contract_paperdoll.md §5 (u148) |
| 0x43778 | 0x53778 | `checkAndCreateHead` | ENTENDIDO | sin cita ni implementacion; entendido en docs/contract_paperdoll.md §5 (u148) |
| 0x4357c | 0x5357c | `checkAndCreateHelmet` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §5 (u148, sin port) |
| 0x44410 | 0x54410 | `checkAndCreateLefthand` | ENTENDIDO | sin cita en la direccion de la fila (paperdoll.c cita @0x544b8: discrepancia a revisar); cuerpo sin port; entendido en docs/contract_paperdoll.md §5 (u148) |
| 0x441f4 | 0x541f4 | `checkAndCreateRighthand` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §5 (u148, sin port) |
| 0x44a9c | 0x54a9c | `checkAndCreateSetAndAnim` | ENTENDIDO | sin cita ni implementacion; entendido en docs/contract_paperdoll.md §5 (u148) |
| 0x43d94 | 0x53d94 | `checkAndCreateShield` | ENTENDIDO | solo doc de convencion (paperdoll.c: shield id<0x21 -> swordImage); cuerpo sin port; entendido en docs/contract_paperdoll.md §5 (u148) |
| 0x43b78 | 0x53b78 | `checkAndCreateSword` | ENTENDIDO | solo doc (estela del arma via loadMySword, paperdoll.c/rayapp.c); cuerpo sin port; entendido en docs/contract_paperdoll.md §5 (u148) |
| 0x441ac | 0x541ac | `checkAndFreeArmor` | PORTADA | paperdoll.c `paperdoll_check_and_free_armor` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x43b30 | 0x53b30 | `checkAndFreeBody` | PORTADA | paperdoll.c `paperdoll_check_and_free_body` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x44a54 | 0x54a54 | `checkAndFreeEtclayer` | PORTADA | paperdoll.c `paperdoll_check_and_free_etclayer` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x43930 | 0x53930 | `checkAndFreeHead` | PORTADA | paperdoll.c `paperdoll_check_and_free_head` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x43730 | 0x53730 | `checkAndFreeHelmet` | PORTADA | paperdoll.c `paperdoll_check_and_free_helmet` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x44610 | 0x54610 | `checkAndFreeLefthand` | PORTADA | paperdoll.c `paperdoll_check_and_free_lefthand` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x443c8 | 0x543c8 | `checkAndFreeRighthand` | PORTADA | paperdoll.c `paperdoll_check_and_free_righthand` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x44d30 | 0x54d30 | `checkAndFreeSetAndAnim` | PORTADA | paperdoll.c `paperdoll_check_and_free_setanim` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x43f94 | 0x53f94 | `checkAndFreeShield` | PORTADA | paperdoll.c `paperdoll_check_and_free_shield` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x43d4c | 0x53d4c | `checkAndFreeSword` | PORTADA | paperdoll.c `paperdoll_check_and_free_sword` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x4a100 | 0x5a100 | `checkDialogHeadAndEmoticon` | ENTENDIDO | cuerpo 1:1 cerrado en docs/contract_paperdoll.md §9 (u151, sin port); logica esencial ya distribuida en rayapp.c (dlg_head_of + marcadores) |
| 0x58d1c | 0x68d1c | `checkMonsterCostumeStatus` | PORTADA | paperdoll.c, paperdoll.h |
| 0x66c64 | 0x76c64 | `createEffectObject` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §8.2 (u150, sin port) |
| 0x67b50 | 0x77b50 | `createParticleObject` | ENTENDIDO | solo hook declarado en drop.h; cuerpo sin port — entendido en docs/contract_paperdoll.md §8.5 (u150, sin port) |
| 0x57074 | 0x67074 | `deleteMovingEffectObject` | PORTADA | skill.c, skill.h, main.c |
| 0x46094 | 0x56094 | `drawMapObject` | PORTADA | camera.h, main.c, map.c … |
| 0x45f58 | 0x55f58 | `drawObjectAnimation` | PORTADA | objdraw.h |
| 0x466a0 | 0x566a0 | `drawObjectEffect` | PORTADA | map.c `map_draw_object_effect` (u563, STUB original: bx lr verificado en ASM — no-op; port 1:1 vacío; golden tests/objscene_test.py); anterior: — — entendido en docs/contract_paperdoll.md §7 (u149, sin port) |
| 0x45f10 | 0x55f10 | `drawObjectShadow` | PORTADA | objdraw.c, objdraw.h |
| 0x68d74 | 0x78d74 | `drawParticleObject` | ENTENDIDO | docs/contract_paperdoll.md §8.8 (u150) + contract_combate.md §19 (u169: refs de cámara resueltas, GOT 0x79468/0x7946c; sin port) |
| 0x46f3c | 0x56f3c | `drawShadow` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §7 (u149, sin port) |
| 0x4a09c | 0x5a09c | `freeDialogHeadImg` | PORTADA | dialog.c, dialog.h, rayapp.c … |
| 0x66b68 | 0x76b68 | `freeEffectObjectUsingIndex` | PORTADA | skill.c, skill.h, main.c |
| 0x45e14 | 0x55e14 | `freeImageGameObject` | PORTADA | map.c `map_free_image_game_object` (u563, if (obj[1]) GL_DestroyTexture 0x6cc84 + null (u201 confirmada); golden tests/objscene_test.py); anterior: contract_paperdoll §7 (u201 verificada: if (obj[+4]) GL_DestroyTexture 0x6cc84 + null; 12 B; callers loadObject 0x472d0 / freeObject 0x47344) |
| 0x590d8 | 0x690d8 | `freeMyAnim` | PORTADA | paperdoll.c `paperdoll_free_my_anim` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x59140 | 0x69140 | `freeMyArmor` | PORTADA | paperdoll.c `paperdoll_free_my_armor` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x58fd8 | 0x68fd8 | `freeMyBody` | PORTADA | paperdoll.c `paperdoll_free_my_body` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x59780 | 0x69780 | `freeMyEtclayer` | PORTADA | paperdoll.c `paperdoll_free_my_etclayer` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x58f80 | 0x68f80 | `freeMyHead` | PORTADA | paperdoll.c `paperdoll_free_my_head` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x58f28 | 0x68f28 | `freeMyHelmet` | PORTADA | paperdoll.c `paperdoll_free_my_helmet` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x591e8 | 0x691e8 | `freeMyLefthand` | PORTADA | paperdoll.c `paperdoll_free_my_lefthand` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x59194 | 0x69194 | `freeMyRighthand` | PORTADA | paperdoll.c `paperdoll_free_my_righthand` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x59084 | 0x69084 | `freeMyShield` | PORTADA | paperdoll.c `paperdoll_free_my_shield` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x59030 | 0x69030 | `freeMySword` | PORTADA | paperdoll.c `paperdoll_free_my_sword` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x47330 | 0x57330 | `freeObject` | ENTENDIDO | hook zone.h + call-site zone.c @0x5578e; cuerpo sin port (wiring NULL en rayapp.c); entendido en docs/contract_paperdoll.md §7 (u149) |
| 0x67c10 | 0x77c10 | `freeParticleObjectUsingIndex` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §8.6 (u150, sin port) |
| 0x5993c | 0x6993c | `getBodyCostumeImgIdx` | PORTADA | paperdoll.c `paperdoll_get_body_costume_img_idx` (u561, 172 pares (s16,s16) en *(GOT 0x798f4)=0x7c912, cota 0xac iter; no-match -> -1 literal @0x59978; golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) |
| 0x5999c | 0x6999c | `getBootsCostumeImgNo` | PORTADA | paperdoll.c `paperdoll_get_boots_costume_img_no` (u561, fold id<=0xe -> (s8)id, si no (s8)(u8)(id-0x25); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) |
| 0x5b19c | 0x6b19c | `getCharSetType` | ENTENDIDO | sin cita ni implementacion; entendido en docs/contract_paperdoll.md §7 (u149) |
| 0x5991c | 0x6991c | `getCostumeImgNo` | PORTADA | paperdoll.c `paperdoll_get_costume_img_no` (u561, tabla *(GOT 0x795f0)=0xe7bc2 stride 0x1a, byte +4; id<0 -> 0; golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) |
| 0x66bcc | 0x76bcc | `getEffectObjectUsingIndex` | PORTADA | skill.c, skill.h, main.c |
| 0x599ac | 0x699ac | `getEtclayerCostumeImgNo` | PORTADA | paperdoll.c `paperdoll_get_etclayer_costume_img_no` (u561, fold id<=0xe -> (s8)id, si no (s8)(u8)(id-0x27); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) |
| 0x5998c | 0x6998c | `getLefthandCostumeImgNo` | PORTADA | paperdoll.c `paperdoll_get_lefthand_costume_img_no` (u561, fold id<=0xe -> (s8)id, si no (s8)(u8)(id-0x23); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) |
| 0x56a28 | 0x66a28 | `getMultiObjectCount` | PORTADA | skill.c, skill.h |
| 0x5997c | 0x6997c | `getRighthandCostumeImgNo` | PORTADA | paperdoll.c `paperdoll_get_righthand_costume_img_no` (u561, fold id<=0xe SIGNED (errata §4) -> (s8)id, si no (s8)(u8)(id-0x14); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) |
| 0x67ad0 | 0x77ad0 | `initEffectObject` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §8.1 (u150, sin port) |
| 0x67a5c | 0x77a5c | `initParticleEffectObject` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §8.4 (u150, sin port) |
| 0x4a0b8 | 0x5a0b8 | `loadDialogHeadImg` | PORTADA | rayapp.c, selecthero.c, selecthero.h |
| 0x45d4c | 0x55d4c | `loadImageGameObject` | PORTADA | map.c, map.h |
| 0x59120 | 0x69120 | `loadMyAnim` | PORTADA | paperdoll.c `paperdoll_load_my_anim` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (hook s->load_my, bl 0x59120 @0x5ab24); cuerpo sin port (hook sin wiring); entendido en docs/contract_paperdoll.md §3.1 (u147) |
| 0x59130 | 0x69130 | `loadMyArmor` | PORTADA | paperdoll.c `paperdoll_load_my_armor` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x59020 | 0x69020 | `loadMyBody` | PORTADA | paperdoll.c `paperdoll_load_my_body` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x59280 | 0x69280 | `loadMyEtclayer` | PORTADA | paperdoll.c `paperdoll_load_my_etclayer` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x58fc8 | 0x68fc8 | `loadMyHead` | PORTADA | paperdoll.c `paperdoll_load_my_head` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (bl 0x58fc8 @0x5ab40); cuerpo sin port; entendido en docs/contract_paperdoll.md §3.1 (u147) |
| 0x58f70 | 0x68f70 | `loadMyHelmet` | PORTADA | paperdoll.c `paperdoll_load_my_helmet` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x591d8 | 0x691d8 | `loadMyLefthand` | PORTADA | paperdoll.c `paperdoll_load_my_lefthand` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x59184 | 0x69184 | `loadMyRighthand` | PORTADA | paperdoll.c `paperdoll_load_my_righthand` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x590c8 | 0x690c8 | `loadMyShield` | PORTADA | paperdoll.c `paperdoll_load_my_shield` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| 0x59074 | 0x69074 | `loadMySword` | PORTADA | paperdoll.c `paperdoll_load_my_sword` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (SAVE_LMY_SWORD, bl 0x59074); estela del arma adaptada en rayapp.c; cuerpo sin port; entendido en docs/contract_paperdoll.md §3.1 (u147) |
| 0x472a4 | 0x572a4 | `loadObject` | ENTENDIDO | hook zone.h + call-site zone.c @0x557f2; cuerpo sin port (wiring NULL en rayapp.c); entendido en docs/contract_paperdoll.md §7 (u149) |
| 0x5a1c0 | 0x6a1c0 | `moveMapSword` | PORTADA | combat.c, combat.h, main.c … |
| 0x45d46 | 0x55d46 | `newGameObject` | PORTADA | map.c `map_new_game_object` (u563, obj[0] = id (1 word); golden tests/objscene_golden.c + tests/objscene_test.py 26/26); anterior: — — entendido en docs/contract_paperdoll.md §7 (u149, sin port) |
| 0x46cf4 | 0x56cf4 | `setHeroCharSetNumber` | PORTADA | u564 port/src/paperdoll.c/h + golden tests/herochs_*; errata §7 (arg0 via tabla 0x14) |
| 0x45e28 | 0x55e28 | `showHideObject` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §7 (u149, sin port) |
| 0x67060 | 0x77060 | `updateAllEffectObject` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §8.3 (u150, sin port) |
| 0x67d14 | 0x77d14 | `updateAllParticleObject` | ENTENDIDO | contract_paperdoll.md §8.7 (u198, CERRADO 1:1): doble bucle manual (externo 0x126a44/0x126a48, interno stride 0x28), switch uhi jumptable 0x67d5c, 18 casos trazados (8.7.5) con bloques compartidos (8.7.4: común 0x68b08, órbita 0x680c8 Q10 10°/frame, variantes gate temporal frame>0x14), helpers PRNG corregidos 8.7.3 (0x6baf4=rand_n xorshift128+srand48(time+xorshift)+3x lrand48; 0x6bbd4 rand_sim; 0x6bb80 rand_pct quirk p|100; 0x6bbf2 isqrt), limpieza post-bucle 0x68cd0 (sort desc por +0xc, count vivos, sort asc). Evidencia cruda: ia-read/TRAZADO-u198-updateAllParticleObject-casos.md |
| 0x56e34 | 0x66e34 | `updateRighthandRotationMovingPos` | PORTADA | skill.c, skill.h, main.c |

### HUD/UI COMUN — 58 funciones (portadas 37, faltantes 3, entendidas sin port 18)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x350f4 | 0x450f4 | `buttonInfoWindowKey` | PORTADA | shop.c, shop.h |
| 0x2d978 | 0x3d978 | `buttonInfoWindowTouch` | ENTENDIDO | contract_events §28.6 (u261: scroll ±0x14 y botones por closePointToRect → pressTouchKeyEvent(-5)/(-0x10)) |
| 0x35924 | 0x45924 | `buttonInfoWindowTouch2` | PORTADA | main.c, shop.c, shop.h |
| 0x1cf8c | 0x2cf8c | `callSystemPopup` | ENTENDIDO | contract_events §18 (u230: puente JNI estático — mismo preámbulo que requestPurchase (AttachCurrentThreadAsDaemon via vm 0x1062d8 + env cache g202620); GetStaticMethodID(env, jclass 0x1062dc, "callPopup" @0x74c50, "(Ljava/lang/String;)Z" @0x74835) -> mid a g202624 (QUIRK: celda COMPARTIDA con requestPurchase); NewStringUTF + CallStaticBooleanMethod (idx 117, firma Z sin mismatch) + DeleteLocalRef; mid==0 -> return 0 (al revés que requestPurchase que devuelve 1); caller ÚNICO showGemDataChangeWarning 0x6c0c4 bl @0x6c0ce con KEY_STR_2042) |
| 0x2c92c | 0x3c92c | `changeWeaponPopupSelect` | ENTENDIDO | contract_inventario §13.1 (u265: gate (s8)currentTmpInvenSize>0; arr=*(0x11c93c), *(0x11c948)=arr; idx=(s8)arr[(s8)*0x10ea4f]; id=(u16)mainItemInven[0x6a*idx][0]; checkWearItem(item,(s8)*0x10ea3e)==0 → resetMyStat+freeTmpItemInven+play(0x1b,0) SIN setPopupType; slot==4 → getItemWeaponStyle((s8)ITEM_DATA[9*id]) (byte 0 del record) y regla doble empuñadura por clase (heroID 1: mySkillLevel+0x44; heroID 0: +0x42) puede forzar inGameMenuSelectIdx=3; wearItem(*unitIndex, idx, slot, sel); epílogo setPopupType(0)+resetMyStat+freeTmpItemInven+play(0x1b,0)) |
| 0x2b2d8 | 0x3b2d8 | `drawBasePopup` | PORTADA | popupdraw.c, popupdraw.h, shop.c … |
| 0x29b20 | 0x39b20 | `drawBaseResultPopup` | ENTENDIDO | contract_events §28.2 (u261: gemela de drawInvenPopup → drawGameUIBox(x,y,w,h,0,5)) |
| 0x29b9c | 0x39b9c | `drawButtonInfoWindow` | ENTENDIDO | contract_events §28.4 (u261: box 0x118×h, layouts de botones, img [+0xc0], color 0x443419) |
| 0x29cf0 | 0x39cf0 | `drawButtonInfoWindow2` | ENTENDIDO | contract_events §28.5 (u261: como §28.4 sin box, h 0xac/0x108, otros layouts) |
| 0x60bdc | 0x70bdc | `drawCancelButton` | PORTADA | mainmenu.h, optionsmenu.h, selecthero.c … |
| 0x2fa9c | 0x3fa9c | `drawCharInfoBox` | ENTENDIDO | contract_hud §18 (u265: 12 GRP_FillBox leaf — fondo 0x392b20 (x+2,y+2,w-2,h-3) + franja inferior, 6 píxeles de esquina 0x36291e/0x110d0a/0x16110d/0x1c1510/0x291f17, bordes interiores 0x19130e/0x2e231a) |
| 0x60b5c | 0x70b5c | `drawDownArrow` | ENTENDIDO | contract_hud §1.4 (u202): wrapper DrawSubImage(x,y,0xd,0xb, baseImg+0x5c, sx=0xd, 0, arg2, 1); sin mode |
| 0x617a4 | 0x717a4 | `drawGameUIActiveBox` | PORTADA | shop.c, shop.h |
| 0x60ea8 | 0x70ea8 | `drawGameUIBase4EdgeBox` | PORTADA | grp.c, grp.h |
| 0x61208 | 0x71208 | `drawGameUIBaseWidthBox` | PORTADA | grp.c, grp.h, mainmenu.c |
| 0x61814 | 0x71814 | `drawGameUIBoardBox` | ENTENDIDO | contract_hud §19.1 (u268) |
| 0x61670 | 0x71670 | `drawGameUIBox` | PORTADA | grp.c, grp.h, minimap.c … |
| 0x61aec | 0x71aec | `drawGameUISubjectBox` | ENTENDIDO | contract_hud §19.2 (u268) |
| 0x61964 | 0x71964 | `drawGameUIWidthBox` | PORTADA | grp.c, grp.h, mainmenu.h … |
| 0x6084c | 0x7084c | `drawImageNumber` | PORTADA | kill.h |
| 0x2797c | 0x3797c | `drawImagePopup` | PORTADA | popupdraw.c, popupdraw.h, question.c … |
| 0x3ba68 | 0x4ba68 | `drawInGameBagButton` | ENTENDIDO | contract_hud §4 (u228, corrige u227 que trazó la dirección G por error: la función ELF 0x4ba0c era shootGrenade, PORTADA; real 0x3ba68..0x3bc16 216 hw: botón de aviso de mochila en gameMenuPaint 0x420b8 bl @0x4226c — gates count 0x123b48 ≤ 0x6f y count−0x123b49 ≤ 0xa; caja parpadeante 280×26 (alpha diente de sierra 0x14*q, q=*(0x1ea100)/12) + icono 18×18 (itemIconImg[ITEM_DATA[0x1be9]], off 0x12*ITEM_DATA[0x1be4]) + KEY_STR_2032; gate *(0x10edd8)==0; touch → setPopupInfo(0,−1,KEY_STR_2033 si *(0x110ae8)>8 si no KEY_STR_2034, 0x1b/0x1c) + *0x10ede0=0) |
| 0x3d2bc | 0x4d2bc | `drawKeyInfo` | PORTADA | minimap.h |
| 0x60aa8 | 0x70aa8 | `drawLeftArrow` | ENTENDIDO | contract_hud §1.1 (u202): wrapper DrawSubImage(x,y,(0xf,0xd)|mode?+(0x10,0xe), baseImg+0x14|0x58, 0,0, arg2, 1); 4 callers (0x1e358/0x1f8c6/0x2064e/0x3f1c0) |
| 0x27910 | 0x37910 | `drawMutiBoxPopup` | PORTADA | popupdraw.c, popupdraw.h, question.c … |
| 0x28580 | 0x38580 | `drawOkPopupBox` | PORTADA | shop.c, shop.h (u102) |
| 0x27c34 | 0x37c34 | `drawProcessingPopup` | PORTADA | popupdraw.c, popupdraw.h |
| 0x60aec | 0x70aec | `drawRightArrow` | ENTENDIDO | contract_hud §1.2 (u202): espejo del izquierdo, frames vecinos sx=0xf/0x10 (QUIRK solapa 1px); mismos 4 callers |
| 0x27868 | 0x37868 | `drawSimpleBaseBGPopup` | PORTADA | popupdraw.c, popupdraw.h |
| 0x278b8 | 0x378b8 | `drawSimplePopup` | PORTADA | popupdraw.c, popupdraw.h, question.c … |
| 0x60c10 | 0x70c10 | `drawUDCursor` | ENTENDIDO | contract_hud §1.5 (u202): DrawImage(baseImg+0x18, x+w-0x14, y+(idx>>1)+(idx+arg5)*arg6, 0,0) — fórmula Y literal anotada; 6 callers |
| 0x60b34 | 0x70b34 | `drawUpArrow` | ENTENDIDO | contract_hud §1.3 (u202): wrapper DrawSubImage(x,y,0xd,0xb, baseImg+0x5c, 0,0, arg2, 1); r3 ignorado |
| 0x299e8 | 0x399e8 | `getActionPopupType` | ENTENDIDO | contract_events §28.1 (u261: switch inGameStatus, k=ITEM_DATA[9*id+7], tabla uqi @0x29acc) |
| 0x28cf4 | 0x38cf4 | `getBoxUIInfo` | PORTADA | ingamemenu.c, ingamemenu.h, shop.c |
| 0x29b6c | 0x39b6c | `getButtonInfoIndex` | ENTENDIDO | contract_ingamemenu §12 (u197: return *(0x10eb04) via slot 0x79684, par de setButtonInfoIndex; callers 0x350f6/0x35a7e) | — |
| 0x28d64 | 0x38d64 | `getButtonUIInfo` | PORTADA | shop.c |
| 0x277bc | 0x377bc | `getPopupArea` | PORTADA | main.c, popup.c, popup.h … |
| 0x2785c | 0x3785c | `getPopupInfo` | PORTADA | popup.c, popup.h, popupdraw.c … |
| 0x277e8 | 0x377e8 | `getPopupNextStepType` | PORTADA | popup.c, popup.h |
| 0x277c8 | 0x377c8 | `getPopupType` | PORTADA | popup.c, popup.h, popupdraw.c … |
| 0x29b8c | 0x39b8c | `getSelectedButtonType` | PORTADA (u144: ingamemenu_get_selected_button_type en ingamemenu.c/h; lectura plana del mismo 0x10eb00 via GOT 0x79688, lit @0x29b98) | ingamemenu.c, ingamemenu.h, tests/ingamemenu_golden.c |
| 0x3477c | 0x4477c | `handlePressButton` | ENTENDIDO | contract_hud §16 (u253): dispatcher 19 casos uhi (tabla @0x347ac, corroborado BRAVO). Caso 0 equipar (two-hand guards via helpers 0x3500a/0x3501a, wearItem@0x5fa70), 2 desequipar (swap slots 0x13e/0x1a8 de equipItemInven), 3 usar item (pre-switch scrolls kind 0x18/0x1e con canISave; sub-switch uqi 16 @0x349ee sobre getItemUseDataType−7; helper 0x3503a popup prefijo KEY_STR_1993+ITEM_NAME[t*0x2d]), 4/5 quickslot, 6 confirmar forja (forgeStatus=1), 8 subir nivel skill (gasta *(unit+0xc4), resetMyStat), 13/14 shop, 15/16 stash (main/stuff/card via inventorySelectidx), 18 cerrar forja (memcpy 0x6a + changeInGameMenu 0x16); default setSelectedButtonType |
| 0x2cb30 | 0x3cb30 | `initPopupInfo` | PORTADA | popup.c, popup.h |
| 0x60e90 | 0x70e90 | `initUIBaseBox` | ENTENDIDO | contract_hud §5 (u231: 9 hw memset(*(GOT 0x79d30) = 0x11c8b4, 0, 0x2c) — reset de la struct cfg 9-slice de 44 B (contract_events 14.1); caller ÚNICO initFunction 0x225b0 bl @0x22742 en la cadena de init) |
| 0x28cd0 | 0x38cd0 | `setBoxUIInfo` | PORTADA | ingamemenu.c, ingamemenu.h |
| 0x29b5c | 0x39b5c | `setButtonInfoIndex` | PORTADA | ingamemenu.c, ingamemenu.h, popup.c … |
| 0x28d00 | 0x38d00 | `setButtonUIBaseInfo` | PORTADA | ingamemenu.c, ingamemenu.h |
| 0x28d2c | 0x38d2c | `setButtonUIInfoByBoxInfo` | PORTADA | ingamemenu.c, ingamemenu.h |
| 0x2b334 | 0x3b334 | `setPopupInfo` | PORTADA | combat.c, ingamemenu.c, ingamemenu.h … |
| 0x277d8 | 0x377d8 | `setPopupNextStepType` | PORTADA | popup.c, popup.h |
| 0x277fc | 0x377fc | `setPopupPos` | PORTADA | popup.c, popup.h |
| 0x29e14 | 0x39e14 | `setPopupType` | PORTADA | boot.c, ingamemenu.c, ingamemenu.h … |
| 0x27d00 | 0x37d00 | `setPressNumberButton` | ENTENDIDO | contract_hud §5 (u231: setter puro 5 hw `*(GOT 0x795e8) = r0` -> escribe 0x10eb08 (nueva: botón numérico presionado, lector sin identificar — pendiente); 3 callers: networkSendGiftKey @0x1f4fc y netInputPhoneNumberPopupTouch @0x27d82 (OMITIDAS red, reset -1) y handleItemInvenPopup @0x3ea2a (reset -1 epílogo)) |
| 0x29b7c | 0x39b7c | `setSelectedButtonType` | PORTADA (u144: ingamemenu_set_selected_button_type en ingamemenu.c/h; store plano *(int*)0x10eb00 = r0, GOT 0x79688; 0x10eb00 SIN doc en globals.md; golden modo sbt tests/ingamemenu_sbt_test.py 16 checks) | ingamemenu.c, ingamemenu.h, tests/ingamemenu_golden.c |
| 0x48ff8 | 0x58ff8 | `settingDisplayTxt` | PORTADA | zone.h |
| 0x2b294 | 0x3b294 | `totalPopupKey` | PORTADA | popupdraw.c, popupdraw.h |
| 0x27a78 | 0x37a78 | `totalPopupTouch` | PORTADA | popupdraw.c, popupdraw.h, shop.c |
| 0x4eec4 | 0x5eec4 | `updateDrawWar` | PORTADA (u289: war.c/war.h, WarEnv con globals inyectados + hooks remove_drop_item 0x4ee18 / update_shake 0x48fa8 / put_event 0x245dc; CORRECCIONES §25: strcpy(p,p+0x32)/strcpy(p+0x32,p+0x64) resueltos, putEvent lleva r1=2 (putEvent(board,2,0xd,0,0)), rec = *(u32*)0x11181c + 0x90 (una sola desreferencia); el clear de línea del queue es 1 byte (strb), no strlen; golden war_test 60 seeds) | war.c, war.h |

### INPUT (TOUCH/KEY/PAD) — 21 funciones (portadas 8, faltantes 0, entendidas sin port 13)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x60b88 | 0x70b88 | `checkReturnKey` | ENTENDIDO | contract_hud §1.6 (u202): 1 si *(u32)0x10ee18==3 o getPopupType()==0x14 o (estado==2 y byte 0x110f01==1 y lider[+0x96]==0xb); callers 0x2310e/0x2320e |
| 0x50248 | 0x60248 | `controlCustomTouch` | ENTENDIDO | contract_events §26.1 (u259: rama drag (readyTouchPress!=0 + controlDragDetect 0x10fdd8 + t[0x11]) mueve rec de joypadData por inGameMenuSelectIdx2 con gap; tap: back (controlChanged 0x10fdd9 -> popup "Save Changes?" 0x7719e / si no changeInGameMenu(7)), Reset copia JOYPAD_DATA->joypadData + resetJoyPadTouchdata4iPad, Save -> saveJoypad2File (QUIRK: controlChanged = byte bajo de cercanía del rect Reset), 6 rects slot -> inGameMenuSelectIdx3=slot y rec[8]=slot-2, scan 8 jt rects -> selecciona rec i, gapX/Y = t−rec) |
| 0x4ff78 | 0x5ff78 | `drawControlCustom` | ENTENDIDO | contract_events §26.2 (u259: fondo baseImg[+0xc4] en CX/CY con SetScale(3); UP/ataque con imagen+box de joypadData/joypadTouchData, recs 2..7 sólo box; color sel 0xff9c00/0xa0a0a0; drawQuickSlot(0,0); panel Reset "Reset"/"Save" ("Save" gris si !controlChanged), título "Size"; loop 6 iconos img[+0x80] x=0x32+i*0x28 con drawGameUIActiveBox si inGameMenuSelectIdx3==i; drawCancelButton) |
| 0x4f768 | 0x5f768 | `drawVirtualPad` | ENTENDIDO | contract_events §25.1 (u258: UP img[+0xfc+0x20] en (0x50,SCRHEIGHT−0x50); 4 casos nextFieldMove (4/0/2/6) gated por pressedTouch 0x1066e9 con flips GL 7/4/5/3; ataque img[+0x78] en (SCRWIDTH−0x29, SCRHEIGHT−0x29); combo img[+0x7c] si (s8)initComboCounter 0x106701>0; canISave -> alpha 0xaa img[+0x48] + 0xff img[+0xfc+0x14]) |
| 0x4fc64 | 0x5fc64 | `drawVirtualPad4iPad` | ENTENDIDO | contract_events §25.2 (u258: igual a 25.1 pero coords/scale desde joypadData 0x10fe1c (jd[0/4/8] UP, jd[0xc/0x10/0x14] ataque) con GRP_SetScale; ataque consume y resetea fireKeyPressedDraw 0x10fdcc; offsets iPad casos 2 (x+0x19,y−0xa) y 6 (y−0xc)) |
| 0x2a4ac | 0x3a4ac | `gameTitleKey` | PORTADA | boot.c, boot.h, rayapp.c |
| 0x2a4d0 | 0x3a4d0 | `gameTitleTouch` | PORTADA | boot.c, boot.h, rayapp.c |
| 0x22b20 | 0x32b20 | `keyPressed2` | PORTADA | keyevt.c, keyevt.h |
| 0x22b58 | 0x32b58 | `keyReleased2` | PORTADA | keyevt.c, keyevt.h |
| 0x2a1ac | 0x3a1ac | `mainMenuHelpKey` | ENTENDIDO | contract_ingamemenu §17.3 (u254): gate bKey 0x1066f8; k==-3/0x34 prev página (wrap 0->0x24), k==-4/0x36 siguiente (wrap 0x24->0), k==-0x10/0x30 cancel → setGameStatusGameMenu(7) + m_byIndex=3 + play(0x1c,0) |
| 0x2a238 | 0x3a238 | `mainMenuHelpTouch` | ENTENDIDO | contract_ingamemenu §17.4 (u254): flechas (CX∓, CY+0x53, 0x2d, 0x2d) prev/next página de m_byIndex con wrap dependiente de game_locale 0x106978 (1→0x24, otro→0x23); back (SCRWIDTH−0x1f, 0, 0x1f, 0x1f) → status 7 + m_byIndex=3 + play(0x1c,0) |
| 0x2a324 | 0x3a324 | `mainMenuKey` | PORTADA | boot.h, mainmenu.c, mainmenu.h … |
| 0x2a3d0 | 0x3a3d0 | `mainMenuTouch` | PORTADA | boot.h, mainmenu.c, mainmenu.h … |
| 0x2b668 | 0x3b668 | `newGameKey` | ENTENDIDO | contract_ingamemenu §17.2 (u254): k==-1/0x32 arriba, -2/0x38 abajo (cursor m_byIndex 3 slots); -5/0x35 confirmar → currentSavePos=m_byIndex, savePos[i]==-1 → status 0x17, si no popup coreano inline @0x75cd9 + selectKeyType=1; -0x10/0x30 → status 7 |
| 0x2b490 | 0x3b490 | `newGameTouch` | ENTENDIDO | contract_ingamemenu §17.1 (u254): 3 slots rect (CX−0xa0, CY−0x71+i*0x54, 0x140, 0x50) → currentSavePos=i; savePos[i]==-1 → status 0x17, si no popup KEY_STR_1895 @0x75c94 + selectKeyType=1; play(0x1b,0); back (SCRWIDTH−0x1f,0,0x1f,0x1f) → status 7 + m_byIndex=0 |
| 0x22d60 | 0x32d60 | `readyTouchPress` | PORTADA | ingamemenu.c, ingamemenu.h, mainmenu.h … |
| 0x3a938 | 0x4a938 | `selectWeaponKey` | PORTADA | selecthero.c, selecthero.h, zone.c |
| 0x32658 | 0x42658 | `stuffPocketKey` | ENTENDIDO | contract_inventario §13.2 (u265: gate bKey 0x1066f8; kc=-1/0x32 UP (cur-5, wrap 0→size-1, tope 0 si cur<=4), -3/0x34 LEFT (cur-1 wrap), -4/0x36 RIGHT (cur+1 o 0 si cur==kc-1), -2/0x38 DOWN (cur+5 o size-1), -5/0x35 TOGGLE (0x10ea54=1 + 0x10ea57=0 + play 0x1b), -0x10/0x30 CANCEL (0x10ea3c=0 + play 0x1c); gates (s8)currentStuffInvenSize>0 y *(s16*)0x10ea54==0) |
| 0x22e30 | 0x32e30 | `updateTouchPressCounter` | ENTENDIDO | contract_events §10.1 (u229: 11 hw; contador de frames desde el press en m_stTouchEvent 0x1066d0+0x14 — incremento en [0,9], a 10 salta a -1 congelado (QUIRK), guard v<0 return; caller ÚNICO initTouchEvent bl @0x22e52 (por frame via paintGame2); lectores ==1 = press fresco: buttonInfoWindowTouch @0x2d9a4 y buttonInfoWindowTouch2 @0x35950) |
| 0x4fe0c | 0x5fe0c | `virtualPad4iPadTouch` | ENTENDIDO | contract_events §25.4 (u258: CLON insn-a-insn de virtualPadTouch — mismos 4 rects fijos (0,0,0xa0,0x28)/(SCRWIDTH−0x32,0,0x32,0x32)/(SCRWIDTH−0x88,0,0x3c,0x28)/(SCRWIDTH−0xd2,0,0x32,0x28), gate readyTouchPress()==0, cola común changeInGameMenu(0x1c/0x17/0x21,1), btn3 con canISave+setPopupInfo KEY_STR_1898+selectKeyType=0; NO lee joypadData pese al nombre) |
| 0x4f8f0 | 0x5f8f0 | `virtualPadTouch` | ENTENDIDO | contract_events §25.3 (u258: btn1 ataque — gate currentFieldMap==1, stop/stopVib/play(0x1c,0), lastHitTargetNumber=0xff, setUnitStatus(*unitIndex), firePressed=0, setGamePlayStatus(4), changeInGameMenu(0x1c,1); btn2 menú 0x17 sin gate; btn3 menú 0x14+popup KEY_STR_1898+selectKeyType=0 con gate canISave; btn4 menú 0x21 con gate canISave; QUIRK: 2º arg de play = cercanía residual de closePointToRect) |

### LOOP PRINCIPAL/JUEGO — 40 funciones (portadas 27, faltantes 0, entendidas sin port 13)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x23098 | 0x33098 | `GameMainInit` | PORTADA | boot.h |
| 0x54f6a | 0x64f6a | `caseD_4` | PORTADA | move.c |
| 0x4ea18 | 0x5ea18 | `checkAndDo` | PORTADA | rayapp.c |
| 0x53bb4 | 0x63bb4 | `checkDefenseMode` | PORTADA | combat.c |
| 0x225a2 | 0x325a2 | `destroyGameInfo` | ENTENDIDO | contract_loop §1 (u252: wrapper 10 B — NET_CloseSocket1(1) @0x6b2a0 dynsym #145; teardown RED → OMITIDA-red; corroborado fase0_loop_principal) |
| 0x39d50 | 0x49d50 | `drawGage` | PORTADA | hud.h |
| 0x3ea84 | 0x4ea84 | `drawGameInfo` | PORTADA | u-BM5.77: ingamemenu.c ingamemenu_draw_game_info (página '$' del Help — c 0x249200 + f(CX-0x82, y, 0x104, 0x73, 0, 0) + 6 filas de dos GRP_DrawBox 0x87×0x13 / 0x7d×0x13 blancas con GAME_INFO_LEFT *(0x798a0)=0xb9420 / GAME_INFO_RIGHT *(0x798a4)=0xb9360 (stride 32) a y+2; slots GOT verificados; callers: drawInGameMenuHelp @0x3ebb8 + drawMainMenuHelp @0x3ed7a) |contract_ingamemenu §13.3 (u241: página '$' del Help — GRP_FillBox (CX-0x82, y, 0x104, 0x73, 0, 0) color 0x249200 + 6 filas de dos GRP_DrawBox 0x87×0x13 / 0x7d×0x13 blancas con GAME_INFO_LEFT 0xb9420 / GAME_INFO_RIGHT 0xb9360 (stride 32) a y+2; callers: drawInGameMenuHelp @0x3ebb8 + drawMainMenuHelp @0x3ed7a) |
| 0x47de0 | 0x57de0 | `drawHPMPGage` | PORTADA | hud.h, main.c, rayapp.c |
| 0x61c98 | 0x71c98 | `drawProcessingAni` | PORTADA | popupdraw.c, popupdraw.h |
| 0x2a7f0 | 0x3a7f0 | `drawViolence` | PORTADA | boot.c |
| 0x4778c | 0x5778c | `flyMeToTheMoon` | PORTADA | combat.h, rayapp.c |
| 0x606b8 | 0x706b8 | `freeGamePlayingImgs` | PORTADA (u286: CORRECCIÓN u252 — capstone+dynsym: 5 bl a los LOAD (loadPlayingImgs 0x603cc, loadCombatEffectImgs 0x6048c, loadEmoticonImgs 0x60504, loadItemIconImgs 0x6057c, loadSkillIconImgs 0x605f4), NO a los free* y sin freeTmpImgs; nombre dynsym engañoso, es un (re)cargador; zone.c zone_free_game_playing_imgs con hooks, golden gpi_test) | zone.c, zone.h |
| 0x4f75c | 0x5f75c | `gamePlayingKeyPressed` | PORTADA | keyevt.c, keyevt.h |
| 0x47274 | 0x57274 | `gamePlayingKeyReleased` | PORTADA | keyevt.c, keyevt.h |
| 0x55f80 | 0x65f80 | `gamePlayingPaint` | PORTADA | hud.c, hud.h, levelup.h … |
| 0x5053c | 0x6053c | `gamePlayingPressTouch` | ENTENDIDO | contract_events §27.1 (u260: gates menuStatus==2/gameStatus==1/unit[0x96]!=0xb; a3==0: 6 rects quickslots (toggle qs^=1, slots qs*4+{0,0x10,0x20,0x30} via useSlot, rec6 = useSlot(9) spawn) — slots 16+ OOB de los 8 records, anotado; joystick ancla (0x47,SCRHEIGHT−0x47) radio 100 con dir 0/2/4/6, transposición (y,SCRHEIGHT−x) si viewType!=2; epílogo dir: nextFieldMove 0x110f05 + 0x110f04 + 0x10fedd + forceTurnPressed=1 + 0x110f03; botón ataque radio 40: a3==0 sintetiza tecla −5 (0x106700++, 0x1066eb=a3, 0x1066fc=−5, 0x1066ea=1); currentWeaponType==2 -> nextFieldMove=8) |
| 0x5092c | 0x6092c | `gamePlayingPressTouch4iPad` | ENTENDIDO | contract_events §27.3 (u260: misma estructura que §27.1 con rects/anclas de joypadData/joypadTouchData records 2..7 inflados ±5 (rec2=toggle, rec3-6=slots qs*4+{0,0x10,0x20,0x30}, rec7=useSlot(9)); ancla joystick (jd[0],jd[4]) radio jt[0]/2+0x28; ataque (jd[0xc],jd[0x10]) radio jt[8]/2+5; misma síntesis −5 y gate currentWeaponType==2) |
| 0x50854 | 0x60854 | `gamePlayingReleaseTouch` | ENTENDIDO | contract_events §27.2 (u260: release en botón ataque (radio 36) sintetiza release −5 (0x1066eb=1, 0x1066f0=−5); fuera: nextFieldMove=8 + justOneMove 0x110f04=8 + shotReleased 0x110004=1 si era 0; transposición viewType!=2) |
| 0x50c84 | 0x60c84 | `gamePlayingReleaseTouch4iPad` | ENTENDIDO | contract_events §27.4 (u260: clon de §27.2 con centro (jd[0xc],jd[0x10]) y radio jt[8]/2+5) |
| 0x61db4 | 0x71db4 | `getProcessTime` | PORTADA | boot.c, boot.h |
| 0x27c20 | 0x37c20 | `getProcessingType` | ENTENDIDO | contract_loop §2 (u252: return (s8)*0x10eb0d vía GOT 0x795e4; par de setProcessingType 0x27c10, mismo slot) |
| 0x53b04 | 0x63b04 | `initDefenseMode` | ENTENDIDO | contract_loop §4 (u252: reset oleadas waveSpawnCount/Index=0, waveLevel=1; b4MapNumber/XPos/YPos = mapa+héroe (escritor del par que freePigDungeonInfo restaura); scan tabla DEFENSE_WAVE_DATA 0xb94e0 (350×0xe, 7 grupos × 50) por crystalDungeonNumber−10 → waveSpawnTotalNumbers 0x10fdba = índice+1; caller único updateGamePlaying bl @0x562fc) |
| 0x225b0 | 0x325b0 | `initFunction` | PORTADA | mystat.h |
| 0x536c8 | 0x636c8 | `initGamePlaying` | PORTADA | boot.c, quest.c, quest.h … |
| 0x230e4 | 0x330e4 | `paintGame` | PORTADA | boot.h |
| 0x22ec4 | 0x32ec4 | `paintGame2` | PORTADA | audio.h, boot.c, boot.h … |
| 0x225ac | 0x325ac | `pauseGameInfo` | ENTENDIDO | contract_loop §1 (u252: stub `bx lr` 2 B — NO-OP, el pause real vive en paintGame2/updateGame2) |
| 0x225ae | 0x325ae | `resumeGameInfo` | ENTENDIDO | contract_loop §1 (u252: stub `bx lr` 2 B — NO-OP) |
| 0x262ec | 0x362ec | `runResult` | PORTADA | event.c, event.h, levelup.h … |
| 0x23e78 | 0x33e78 | `setDrawLimit` | PORTADA | camera.c, camera.h, main.c … |
| 0x4f0a0 | 0x5f0a0 | `setGameSpeed` | ENTENDIDO | contract_loop §1 (u252: switch case_uqi tabla 0x4f0b2 {70,55,40,25,10} → *(s16)gameSleepTime 0x106744 (GOT 0x7933c, dynsym #405); gate 1..5 unsigned; caller loadOption bl @0x4f13e; CORRECCIÓN globals.md 0x106744 + wiring zone.c/rayapp.c 0x110a16 → PREGUNTA al COORD) |
| 0x61d9c | 0x71d9c | `setProcessTime` | PORTADA | boot.c |
| 0x27c00 | 0x37c00 | `setProcessingCounter` | ENTENDIDO | contract_items §7.3 (u228: 8 hw `*(*(0x795e0))=r0` → escribe 0x10eb10; 2 callers: drawMakingItemPopup @0x2bb66 reset 0 tras frame 29 → ciclo CADA 30 frames, y handleItemInvenPopup @0x3e722) |
| 0x27c10 | 0x37c10 | `setProcessingType` | PORTADA | popup.c, popup.h |
| 0x22934 | 0x32934 | `startGameInit` | PORTADA | boot.c, boot.h |
| 0x230d8 | 0x330d8 | `updateGame` | PORTADA | boot.h, rayapp.c |
| 0x22d0c | 0x32d0c | `updateGame2` | PORTADA | boot.c, boot.h, kill.c … |
| 0x55718 | 0x65718 | `updateGamePlaying` | PORTADA | cutscene.h, dialog.c, dialog.h … |
| 0x54f78 | 0x64f78 | `updateOurLeader` | PORTADA | rayapp.c |
| 0x22d40 | 0x32d40 | `updateTimeCount` | PORTADA | kill.c, kill.h |

### BOOT/MENU/FLUJO — 14 funciones (portadas 8, faltantes 1, entendidas sin port 5)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x598de | 0x698de | `changeBoots` | PORTADA | paperdoll.c `paperdoll_change_boots` (u562, u8 @0xf, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| 0x44658 | 0x54658 | `checkAndCreateBoots` | ENTENDIDO | — — entendido en docs/contract_paperdoll.md §5 (u148, sin port) |
| 0x4482c | 0x5482c | `checkAndFreeBoots` | PORTADA | paperdoll.c `paperdoll_check_and_free_boots` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| 0x28ee0 | 0x38ee0 | `drawGameTitle` | PORTADA | boot.c, openimgs.h, optionsmenu.c … |
| 0x29338 | 0x39338 | `drawMainMenu` | PORTADA | mainmenu.c, mainmenu.h, openimgs.h … |
| 0x292b4 | 0x392b4 | `drawMainMenuBG` | PORTADA | boot.c, mainmenu.c, mainmenu.h … |
| 0x3ecb0 | 0x4ecb0 | `drawMainMenuHelp` | ENTENDIDO | contract_ingamemenu §13.4 (u241: espejo de drawInGameMenuHelp para el menú principal — drawGameUIWidthBox(0, 0x14, 0x96, 0x11) previo, título KEY_STR_3 fijo (0x4b, 0x1e, 4), caja (CX-0x8c, CY-0x6f, 0x118, 0xe6, 0, 0), subrayado GRP_SetAlpha(0x7d)+GRP_FillBox(CX-0x51, CY-0x65, 0xf0, 2), resto idéntico con offsets ±5 px (CY+0x5e vs CY+0x61); caller ÚNICO openPaint bl @0x40dca seguido de mainMenuHelpTouch 0x2a238) |
| 0x2d8bc | 0x3d8bc | `drawMainMenuOption` | PORTADA | grp.c, optionsmenu.c, optionsmenu.h … |
| 0x3af70 | 0x4af70 | `drawNewGame` | PORTADA | mainmenu.h, rayapp.c, selecthero.h |
| 0x28e3c | 0x38e3c | `drawOddyArtsLogo` | PORTADA | boot.c |
| 0x2a4e8 | 0x3a4e8 | `drawPublishLogo` | PORTADA | boot.c |
| 0x5923c | 0x6923c | `freeMyBoots` | PORTADA | paperdoll.c `paperdoll_free_my_boots` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| 0x420b8 | 0x520b8 | `gameMenuPaint` | ENTENDIDO | contract_ingamemenu §18 (u273: dispatcher 0x142c B verificado insn-a-insn contra docs/fase0_gamemenupaint_jt.md — getPopupType r4 + estado (s8)*0x10ea41 (GOT 0x793d4), tabla u16 38 casos @0x420da, salida común 0x4349c = add sp+pop (return puro); cada bloque draw + touch/key gated r4==0 + drawBasePopup en ruta popup; casos RED 11-19/33 OMITIDOS; todas las llamadas ya trazadas/porteadas en sus contratos) | — |
| 0x28db4 | 0x38db4 | `handleLogo` | PORTADA | boot.c, boot.h |

### AUDIO/VIBRACION — 25 funciones (portadas 11, faltantes 0, entendidas sin port 14)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x6c168 | 0x7c168 | `BGM_GetSoundNumber` | PORTADA | audio.c, audio.h, rayapp.c |
| 0x6c10c | 0x7c10c | `BGM_GetVolume` | ENTENDIDO | contract_audio §1 (u232: stub `movs r0,#0` — return 0; SIN callers BL, código muerto en este build) |
| 0x6c134 | 0x7c134 | `BGM_LoadResource` | PORTADA | audio.h |
| 0x6c106 | 0x7c106 | `BGM_PauseMusic` | PORTADA | audio.h |
| 0x6c0fe | 0x7c0fe | `BGM_PlayMusic` | PORTADA | audio.h |
| 0x6c0f6 | 0x7c0f6 | `BGM_ReleaseResource` | ENTENDIDO | contract_audio §1 (u232: wrapper tail-call bl 0x1c408 JNI_ReleaseBGMResource; caller ÚNICO startSound 0x58a94 bl @0x58aaa) |
| 0x6c108 | 0x7c108 | `BGM_ResumeMusic` | ENTENDIDO | contract_audio §1 (u232: stub bx lr no-op; SIN callers BL) |
| 0x6c114 | 0x7c114 | `BGM_SetSoundNumber` | PORTADA | audio.h |
| 0x6c110 | 0x7c110 | `BGM_SetSoundSpeed` | ENTENDIDO | contract_audio §1 (u232: stub bx lr no-op; SIN callers BL) |
| 0x6c10a | 0x7c10a | `BGM_SetVolume` | ENTENDIDO | contract_audio §1 (u232: stub bx lr no-op; SIN callers BL) |
| 0x6c124 | 0x7c124 | `BGM_StopMusic` | PORTADA | audio.c, audio.h, boot.c … |
| 0x6c0da | 0x7c0da | `getAudioChanelType` | ENTENDIDO | contract_ingamemenu §12 (u197: (r0>12)?1:0; callers 0x58a9a en play/0x6c152) | — |
| 0x58c7c | 0x68c7c | `getVibLevel` | ENTENDIDO | contract_ingamemenu §12 (u197: return 100 constante, stub vibración; caller 0x22962) | — |
| 0x5888c | 0x6888c | `initSound` | ENTENDIDO | contract_audio §3.1 (u251: bloque globals 0x11c3f8..0x11c41c, max clamp 100/5, volumen inicial max/2+1, quirk register-reuse del divisor, AV_Init 0x6c144; caller initFunction bl @0x22988) |
| 0x58a20 | 0x68a20 | `play` | PORTADA | audio.h, boot.c, boot.h … |
| 0x58b64 | 0x68b64 | `play2` | PORTADA | audio.h, rayapp.c |
| 0x58ad0 | 0x68ad0 | `runSound` | PORTADA | audio.h |
| 0x60cbc | 0x70cbc | `runVib` | ENTENDIDO | contract_audio §1 (u232: 29 hw; caller ÚNICO updateGame2 bl @0x22d16 por frame; flag 0x11c5c8 + nivel (s8)*0x106749 > 0 + contador 0x11c5c0: ==0 -> stopVib, !=0 -> bl 0x1c968 JNI_StartVibrator; flag = 0; QUIRK: nivel <= 0 sale SIN limpiar flag) |
| 0x58948 | 0x68948 | `soundSetting` | ENTENDIDO | contract_audio §3.2 (u251: vol *0x11c408 > 0 → efectivo *0x11c414 = idiv(100,div)*vol clamp 100, flag 0x11c418=1; si no mute: flags 0, *0x11c400=-1, efectivo=0; callers bl @0x4f122 + volumeDown/Up) |
| 0x58a94 | 0x68a94 | `startSound` | ENTENDIDO | contract_audio §3.5 (u251: getAudioChanelType 0x6c0da==0 → BGM (check JNI_IsPlayingBGMSound 0x1c4e0, BGM_LoadResource 0x6c134 + BGM_PlayMusic 0x6c0fe(id, loop!=0)); si no SND_PlaySound 0x6c0e6; caller play 0x58a20 bl @0x58af0) |
| 0x58b48 | 0x68b48 | `stop` | PORTADA | cutscene.c, rayapp.c, stb_image.h … |
| 0x60ca0 | 0x70ca0 | `stopVib` | ENTENDIDO | contract_audio §1 (u232: 11 hw; limpia flag 0x11c5c8 = 0 y contador 0x11c5c0 = 0 via slots 0x79d2c/0x79d28; QUIRK: NO llama a JNI de paro; 11 callers: 9 handlers 0x4f6xx-0x4ffxx, 0x55c6a, runVib @0x60ce6) |
| 0x60c40 | 0x70c40 | `vib` | PORTADA | optionsmenu.c, settings.h |
| 0x589c8 | 0x689c8 | `volumeDown` | ENTENDIDO | contract_audio §3.3 (u251: (*0x11c408)-=1, wrap al máximo *0x11c40c si <0, soundSetting; SIN callers BL — callback vía puntero) |
| 0x589f4 | 0x689f4 | `volumeUp` | ENTENDIDO | contract_audio §3.4 (u251: (*0x11c408)+=1, wrap a 0 si > máximo — volumen CÍCLICO, 0 = mute; soundSetting; SIN callers BL — callback vía puntero) |

### TEXTO/FUENTE — 17 funciones (portadas 9, faltantes 0, entendidas sin port 8)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x623c4 | 0x723c4 | `calculTextImage` | ENTENDIDO | contract_events §22 (u238: cálculo de líneas del diálogo — currentStartLineNum 0x11086c = 0, currentPrintEnableHeight 0x110864 = maxW/15, currentPrintEnableRemain 0x110860 = (maxW/15)/2, currentTotalLineNum 0x110868 = nº de líneas (partiendo en '\n' y midiendo con 0x6c364 vs maxW), skip KS (u8)(c+0x50)>=0x18; frame de 0x41c bytes + guard/restore de m_stUIBox 0x11c8b4 con free defensivo (quirk); caller ÚNICO checkDialogHeadAndEmoticon 0x4a100 bl @0x4a64e) |
| 0x62608 | 0x72608 | `checkStringLineNum` | PORTADA | popup.h |
| 0x624c4 | 0x724c4 | `drawCharString` | ENTENDIDO | contract_events §21 (u237: layout por líneas/segmentos sobre drawChars — paginación con tmpOffset 0x11c8e4/charNum 0x11c8ec/charIdx 0x11c8e8 (dynsym #1472..74), skip KS de pares (u8)(c+0x50)>=0x18, wrap por getSubImageStringLength 0x61e74, split por '|', GRP_SetAlpha(0xff) final, retorno ligado a dialogMonologueEnd 0x110950; caller ÚNICO handleGameOverUseItem bl @0x4ace6) |
| 0x61eb8 | 0x71eb8 | `drawChars` | ENTENDIDO | contract_events §19 (u235: motor de la fuente bitmap bajo drawCharString/calculTextImage — bucle con escapes '`'+dígito (salva 0x1066b8 en 0x11c8f0 + GRP_SetColor(FONT_COLOR[idx] 0x7ebc8)) y '$' (restaura); dígitos/letras vía GRP_DrawFontImage 0x69768 (off = 9*c − 0xb1/− 0x1ef/− 0x25) con avance x += 6; camino coreano KStoJohabBytes 0x61de0 + 3 tablas Johab (0x7d954/0x7d936/0x79d54) y avance x += 10; callers drawCharString bl @0x62556/@0x625f2) |
| 0x60998 | 0x70998 | `drawImageAlphabet` | PORTADA | optionsmenu.h, popupdraw.c, popupdraw.h … |
| 0x622ac | 0x722ac | `drawSimpleText` | PORTADA | boot.c, popupdraw.c, popupdraw.h … |
| 0x622cc | 0x722cc | `drawTextImage` | PORTADA | rayapp.c |
| 0x61e82 | 0x71e82 | `drawThickString` | PORTADA | selecthero.c, selecthero.h, shop.c … |
| 0x6bcae | 0x7bcae | `getDecimalNumber` | ENTENDIDO | contract_events §20 (u236: out[0] = b/a; out[1] = ((10*n)*a/b) % (10*n) via __aeabi_idiv/__aeabi_idivmod; SIN caller estático — blsweep 0 + barrido manual BL/BLX + pools + relocs vacíos, huérfana verificada, no OMITIDA red) |
| 0x61e64 | 0x71e64 | `getImageStringLength` | PORTADA | main.c, npcname.c, npcname.h … |
| 0x1cc74 | 0x2cc74 | `getLocalizedString` | PORTADA | alert.h, gamedata.h, item.h … |
| 0x62622 | 0x72622 | `getStrHalfHeight` | PORTADA | popupdraw.c, popupdraw.h, strhalf.c … |
| 0x61e74 | 0x71e74 | `getSubImageStringLength` | ENTENDIDO | contract_ingamemenu §12 (u197: wrapper GL_GetSubStringWidth 0x6c384 con r3=0xe y stackarg=0; callers 0x62522/0x62598) | — |
| 0x49c60 | 0x59c60 | `readDataString` | PORTADA | dialog.c, dialog.h |
| 0x61ea0 | 0x71ea0 | `specialFont` | ENTENDIDO | contract_events §19 (u235: ancho de glifo ASCII — tabla sbyte @0x7795C para 0x21..0x7e, 0x20 por defecto; caller ÚNICO drawChars bl @0x61fc8) |
| 0x4961c | 0x5961c | `writeDataNumberToString` | ENTENDIDO | contract_save §9 (u239: serializa int al buffer de guardado — '0'/'-' + dígitos desde el final con idiv/idivmod, sin NUL (quirk); buf = saveArray 0x1109c4 (#581), cursor = writePoint 0x1109c8 (#582, slot 0x79460); SIN callers estáticos, cluster de vtables del save como u192) |
| 0x49c9c | 0x59c9c | `writeDataString` | ENTENDIDO | contract_save §9 (u239: copia len bytes al buffer de guardado en writePoint y avanza el cursor, sin NUL; base del buffer vía slot 0x79458 → 0x10670c — QUIRK: reutiliza la dirección documentada como g_nFreeMemory; SIN callers estáticos) |

### EMOTICONES — 6 funciones (portadas 3, faltantes 0, entendidas sin port 3)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x4a68c | 0x5a68c | `clearAllDialogEmoticon` | PORTADA | dialog.c, dialog.h, rayapp.c |
| 0x599bc | 0x699bc | `drawEmoticon` | ENTENDIDO | contract_save §9 (u234: dibuja m_stMachineInfo[id] (0x1e88f8, NO emoticonImg 0x11c608 — corrección sobre u233) con guardas id==-1/img==0/id>8; dispatch case_uqi 0x6e990 tabla bytes @0x599e0 → 4 casos: ids 0,1 GRP_DrawImage completo; ids 2..8 GRP_DrawSubImage 17×15 con sx = 17*g / 17*((g%15)/5) / 17*(g%3) según id, g = contador de frames *(0x1ea100) — QUIRK ids 2,6,7: sx = 17*g sin módulo; caller ÚNICO drawUnitEffect 0x5b464 bl @0x5b7e6 con id=(s8)unit[+0xc8] de setEmoticionType) |
| 0x60548 | 0x70548 | `freeEmoticonImgs` | ENTENDIDO | contract_save §9 (u233: libera los 9 slots de 0x11c608 con GL_DestroyTexture 0x6cc84 + NULL y resetea g_nFreeMemory 0x10670c = 0 (quirk u195); caller ÚNICO freeItemIconImgs bl @0x606c2) |
| 0x60504 | 0x70504 | `loadEmoticonImgs` | ENTENDIDO | contract_save §9 (u233: carga perezosa de 9 emoticons sobre 0x11c608 via slot 0x79c30 — sprintf(buf 0x10675c, "res/img/emot/emot_%d.png" @0x77379, i) + createImage 0x60280 si el slot está vacío; caller ÚNICO loadItemIconImgs bl @0x606aa) |
| 0x24e74 | 0x34e74 | `questEmoticonCheck` | PORTADA | event.c, quest.c, quest.h … |
| 0x5aeac | 0x6aeac | `setEmoticionType` | PORTADA | questemoti.c, questemoti.h |

### MASCOTAS (PET) — 3 funciones (portadas 1, faltantes 0, entendidas sin port 2)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x5bd10 | 0x6bd10 | `deletePet` | ENTENDIDO | contract_pets §1 (u243: pet = pets[idx] (array *(0x79c70) = 0x11c474, idx<<2); cPtO 0x60d10 x2 de pet[+0x92]/[+0x94] (coords) + removeUnitPosition 0x23598(*(0x79420) = 0x116508 fieldMap, x, y, 0) + freePet 0x46d64(pet) + pets[idx] = 0; caller ÚNICO updateSkillBuff 0x57dd8 bl @0x57e1c) |
| 0x5b87c | 0x6b87c | `initAllPet` | PORTADA | combat.c, combat.h, main.c |
| 0x5ba94 | 0x6ba94 | `updateAllPet` | ENTENDIDO | contract_pets §1 (u243: loop sobre N pets del array *(0x796d8) = 0x11c941 (stride 0x18, límite base+0x18); si pet!=0: *(u16*)(pet+0xac) += 1 (u16 wrap); si > 0x752f?? NO — el umbral r4 = *(pool 0x796d0) = literal 0x752f cargado del pool @0x5bac8 como VALOR 0x752f?? ver §1: pool word 0x752f es el string "KEY_STR_2938"... trazado §1 manda) |

### DUNGEONS ESPECIALES — 8 funciones (portadas 8, faltantes 0, entendidas sin port 0) — CERRADO u-BM5.78

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x49fbc | 0x59fbc | `checkFreePowerDungeon` | PORTADA | ingamemenu.h |
| 0x49f5c | 0x59f5c | `checkNewFreePowerDungeon` | PORTADA | zone.h |
| 0x403c4 | 0x503c4 | `drawPowerDungeonMenu` | PORTADA | u-BM5.78: zone.c zone_dungeon_menu_draw_power (gemelo de drawSetDungeonMenu, esqueleto común: dark 0x401b4; U(CX-0x8c, CY-0x78, 0x118, 0xf0, 0, 0); título "KEY_STR_242"@0x766f2 (CX, CY-0x6e, 1) font3 0xded7de; cuerpo "KEY_STR_58"@0x766fe drawSimpleText(CX-0x6e, CY-0x50, 0xdc, 2, 0, 0xc9ab76); GRP_DrawBox(CX-0x6e, CY+0xf, 0xdc, 0x32, 0, 2) 0xaaaaaa font2; línea 1 sprintf(tmp=0x10675c, getLocalizedString("KEY_STR_60"@0x766da) COMO FMT, (s8)*0x10ea3d) + d(CX, CY+0x14, 1) 0xc9ab76 — detalle nuevo vs contrato: el fmt viene de loc; línea 2 sprintf "%s: %d"@0x75e46 (loc("KEY_STR_1540"@0xff404), (s8)*0x10ea3c) + d(CX, CY+0x28, 1); widthbox(CX, CY+0x4b, 0xc8, 1, 0xf); pie "KEY_STR_59"@0x76709 (CX, CY+0x50, 1) font3 0xded7de; font2 + drawCancelButton; caller gameMenuPaint bl @0x42f84) |contract_map §7.16.4 (u247: gemelo de drawSetDungeonMenu; título "KEY_STR_242"@0x766f2, cuerpo "KEY_STR_58"@0x766fe, pie "KEY_STR_59"@0x76709, drawGameUIWidthBox width 0xc8; mismas 2 líneas sprintf con *(s8)0x10ea3d/0x10ea3c sobre tmpBuffer 0x10675c; caller gameMenuPaint bl @0x42f84) |
| 0x40254 | 0x50254 | `drawSetDungeonMenu` | PORTADA | u-BM5.78: zone.c zone_dungeon_menu_draw_set (gemelo byte a byte de drawPowerDungeonMenu; solo cambian los literales: título "KEY_STR_2046"@0x766c0, cuerpo "KEY_STR_2047"@0x766cd, pie "KEY_STR_2048"@0x766e5 y el ANCHO del widthbox del pie = 0xf0, no 0xc8; mismo fmt línea 1 loc("KEY_STR_60") y misma línea 2 con (s8)*0x10ea3d/0x10ea3c sobre tmpBuffer 0x10675c; caller gameMenuPaint bl @0x4309e) |contract_map §7.16.3 (u247: drawDarkBackground 0x401b4, caja 0x61670(CX-0x8c,CY-0x78,0x118,0xf0), título "KEY_STR_2046"@0x766c0, cuerpo "KEY_STR_2047"@0x766cd, sprintf KEY_STR_60 + *(s8)0x10ea3d y "%s: %d"+KEY_STR_1540 0xff404 + *(s8)0x10ea3c sobre tmpBuffer 0x10675c, pie "KEY_STR_2048"@0x766e5, drawCancelButton; caller gameMenuPaint bl @0x4309e) |
| 0x261dc | 0x361dc | `freePigDungeonInfo` | PORTADA | u-BM5.78: zone.c zone_dungeon_menu_free_pig (restaura mapId *(u16)0x110efc = *(u16)0x10fdb8 @0x261ec-f0; pos héroe *(u16*)(hero+0x92) = *(u16)0x10fdb6 y +0x94 = *(u16)0x10fdb4 (hero = *(0x79318) = ptr 0x11181c); setUnitStatus 0x58df0(hero, 0); pigMapStatus 0x110a16 = 0 (strh); questData *(u16*)(0x110dae + 0x14a BYTES = índice 0xa5) = 0; lastAskedQuest 0x110af4 = 0xa5; ERRATA §7.16: removeQuestReceiveData 0x46ca4 se llama con r0 = 0xa5 @0x2622c (movs r0,#0xa5 @0x26216 sobrevive), NO con 0; endEvenPlayTime 0x261c8 (OMITIDA red); setGameStatusGameMenu 0x29e14(0); setGamePlayStatus 0x22850(2); setGameStatusGamePlaying 0x4a8c4(0); callers gameMenuPaint bl @0x42180 + bl @0x43274) |contract_map §7.10 (u246: restaura mapId *(u16)0x110efc = *(u16)0x10fdb8, pos héroe +0x92/+0x94 desde 0x10fdb6/0x10fdb4, setUnitStatus 0x58df0, pigMapStatus 0x110a16 = 0, questData 0x110dae[0x14a] = 0, lastAskedQuest 0x110af4 = 0xa5, removeQuestReceiveData 0x46ca4(0), endEvenPlayTime 0x261c8 (OMITIDA red), setGameStatusGameMenu 0x29e14(0), setGamePlayStatus 0x22850(2), closeUI 0x4a8c4(0); callers gameMenuPaint bl @0x42180 + bl @0x43274) |
| 0x4000c | 0x5000c | `powerDungeonMenuTouch` | PORTADA | u-BM5.78: zone.c zone_dungeon_menu_touch_power (getTouchEvent 0x22e24 + readyTouchPress 0x22d60; !=0 → epilogo; OK rect isTouchInBox 0x22fac (t0, t4[bytes+4], CX-0x64, CY+0x4b, 0xc8, 0x23) → setPopupInfo 0x2b334(0, -1, str, 0xfff9d7, -1, 4) con str = (s8)*0x10ea3d>0 ? "KEY_STR_61"@0x7669f : ((s8)*0x10ea3c>0 ? "KEY_STR_62"@0x766aa : "KEY_STR_63"@0x766b5); cerrar rect ERRATA §7.16.1: (SCRW-0x1f, 0x23, 0x1f, 0x1f) — y = 0x23 heredado de r7 @0x40096 (callee-saved), no y=0 → setGamePlayStatus 0x22850(2), setGameStatusGamePlaying 0x4a8c4(1), play 0x58a20(0x1b, 0x23) — ERRATA: r1 = r7 = 0x23, no flag 0; caller gameMenuPaint bl @0x42f94) |contract_map §7.16.1 (u247: readyTouchPress 0x22d60 gate; OK rect (CX-0x64,CY+0x4b,0xc8,0x23) via closePointToRect 0x22fac → setPopupInfo 0x2b334(0,-1,"KEY_STR_61/62/63",0x13FA51,-1,4) según *(s8)0x10ea3d/0x10ea3c; cerrar rect (*(0x1ec190)-0x1f,0,0x1f,0x1f) → setGamePlayStatus 0x22850(2), 0x4a8c4(1), play 0x58a20(0x1b,0); caller gameMenuPaint bl @0x42f94) |
| 0x49fd8 | 0x59fd8 | `saveUseFreePowerDungeon` | PORTADA | u-BM5.78: zone.c zone_dungeon_menu_save_use_free (getCurrentTime 0x47d28 resultado NO usado (quirk u117); ERRATA §7.16.5: la copia es 12 B desde *(0x794a0) = 0x10fff0 (obj.currentTime, la MISMA fuente que checkNewFreePowerDungeon u-BM5.67), NO desde questData 0x110dae vía 0x7949c como decía el contrato → m_stFreeTicket 0x11bbb0 [0..2], flag [3]=0; saveJoypad2File 0x49d3c; callers gameMenuPaint bl @0x42fc6 + bl @0x430e2) |contract_map §7.16.5 (u247: getCurrentTime 0x47d28 resultado NO usado (quirk u117); copia 12 B questData 0x110dae (GOT 0x7949c) → m_stFreeTicket 0x11bbb0 (GOT 0x799e4) [0..2], flag [3]=0, saveJoypad2File 0x49d3c; callers gameMenuPaint bl @0x42fc6 + bl @0x430e2) |
| 0x400e0 | 0x500e0 | `setDungeonMenuTouch` | PORTADA | u-BM5.78: zone.c zone_dungeon_menu_touch_set (GEMELA byte a byte de powerDungeonMenuTouch, mismos slots/rects/strings KEY_STR_61/62/63 y cierre; solo cambia la base del pool GOT; caller gameMenuPaint bl @0x430ae) |contract_map §7.16.2 (u247: GEMELA byte-a-byte de powerDungeonMenuTouch, mismos slots/strings/cierre, solo literales de pool distintos; caller gameMenuPaint bl @0x430ae) |

### CARGA/GESTION IMAGENES — 5 funciones (portadas 3, faltantes 0, entendidas sin port 2)
| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x601d4 | 0x701d4 | `createChangePaletteImage` | PORTADA | atlas.c, rayapp.c |
| 0x60280 | 0x70280 | `createImage` | PORTADA | boot.c, rayapp.c, selecthero.c … |
| 0x60398 | 0x70398 | `freeOpenImgs` | ENTENDIDO | contract_hud §15 (u245: GL_DestroyTexture 0x6cc84 sobre 7 imgs del array 0x11c798 (slot 0x79664) + contador *(0x10670c)=0 (slot 0x79458, reutilización quirk de u239); callers initFunction 0x225b0 bl @0x228b4/@0x228dc) |
| 0x60454 | 0x70454 | `freePlayingImgs` | PORTADA (u287: CORRECCIÓN u245 — son 74 slots (scan 0..0x128 step 4), no 37; GL_DestroyTexture 0x6cc84 + slot=0 + *(0x10670c)=0 (contador compartido por las 5 free*); zone.c zone_free_playing_imgs con hook, golden freeimgs_test) | zone.c, zone.h |
| 0x6066c | 0x7066c | `freeTmpImgs` | PORTADA | boot.c |

### RENDER GL/GRP (middleware) — 138 funciones (portadas 38, faltantes 0, entendidas sin port 0, otras 100)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x6de90 | 0x7de90 | `GL_CopyScreen` | no aplica | — |
| 0x6cc30 | 0x7cc30 | `GL_CreateDataMultiTextTexture` | no aplica | — |
| 0x6cbec | 0x7cbec | `GL_CreateDataTextTexture` | no aplica | — |
| 0x6cb9c | 0x7cb9c | `GL_CreateMultiTextTexture` | PORTADA | selecthero.h |
| 0x6ca94 | 0x7ca94 | `GL_CreateSubTexture` | no aplica | — |
| 0x6cab4 | 0x7cab4 | `GL_CreateSubTextureByImage` | PORTADA | raster.h |
| 0x6cb58 | 0x7cb58 | `GL_CreateTextTexture` | PORTADA | mainmenu.h |
| 0x6ca80 | 0x7ca80 | `GL_CreateTexture` | no aplica | — |
| 0x6cc80 | 0x7cc80 | `GL_CreateTextureWithData` | no aplica | — |
| 0x6cc84 | 0x7cc84 | `GL_DestroyTexture` | no aplica | — |
| 0x6c6b4 | 0x7c6b4 | `GL_DrawDataMultiString` | PORTADA | tables.h |
| 0x6c5dc | 0x7c5dc | `GL_DrawDataString` | no aplica | — |
| 0x6dba8 | 0x7dba8 | `GL_DrawImage` | no aplica | — |
| 0x6de50 | 0x7de50 | `GL_DrawImageEX` | PORTADA | grp.h |
| 0x6cee8 | 0x7cee8 | `GL_DrawLine` | no aplica | — |
| 0x6c4f4 | 0x7c4f4 | `GL_DrawMultiString` | PORTADA | selecthero.c, selecthero.h |
| 0x6cf94 | 0x7cf94 | `GL_DrawRect` | no aplica | — |
| 0x6e020 | 0x7e020 | `GL_DrawShadowImage` | PORTADA | objdraw.c, rayapp.c |
| 0x6d968 | 0x7d968 | `GL_DrawShadowTexture` | no aplica | — |
| 0x6c414 | 0x7c414 | `GL_DrawString` | PORTADA | boot.c, mainmenu.c, mainmenu.h … |
| 0x6da80 | 0x7da80 | `GL_DrawSubImage` | PORTADA | boot.c, grp.c, grp.h … |
| 0x6dd00 | 0x7dd00 | `GL_DrawSubImageEX` | PORTADA | boot.c, grp.c, grp.h … |
| 0x6dbe0 | 0x7dbe0 | `GL_DrawSubImageFull` | PORTADA | map.c |
| 0x6d178 | 0x7d178 | `GL_DrawTexture` | no aplica | — |
| 0x6d288 | 0x7d288 | `GL_DrawTextureEX` | no aplica | — |
| 0x6d084 | 0x7d084 | `GL_FillRect` | PORTADA | hud.h |
| 0x6c2b8 | 0x7c2b8 | `GL_FontInit` | no aplica | — |
| 0x6cdd0 | 0x7cdd0 | `GL_GetAlpha` | no aplica | — |
| 0x6cdf0 | 0x7cdf0 | `GL_GetAlphaFloat` | no aplica | — |
| 0x6ce5c | 0x7ce5c | `GL_GetColor` | no aplica | — |
| 0x6ced8 | 0x7ced8 | `GL_GetFlipType` | no aplica | — |
| 0x6c320 | 0x7c320 | `GL_GetFontName` | no aplica | — |
| 0x6c348 | 0x7c348 | `GL_GetFontSize` | no aplica | — |
| 0x6c288 | 0x7c288 | `GL_GetFontType` | PORTADA | strhalf.c, strhalf.h |
| 0x6cc9e | 0x7cc9e | `GL_GetImageHeight` | no aplica | — |
| 0x6cc9a | 0x7cc9a | `GL_GetImageWidth` | no aplica | — |
| 0x6c3de | 0x7c3de | `GL_GetMultilineStringHeight` | PORTADA | strhalf.c, strhalf.h |
| 0x6c3f8 | 0x7c3f8 | `GL_GetMultilineStringLineCount` | no aplica | — |
| 0x6ceb8 | 0x7ceb8 | `GL_GetRotate` | no aplica | — |
| 0x6ce98 | 0x7ce98 | `GL_GetScale` | no aplica | — |
| 0x6c3dc | 0x7c3dc | `GL_GetStringDimensions` | no aplica | — |
| 0x6c364 | 0x7c364 | `GL_GetStringWidth` | no aplica | — |
| 0x6c384 | 0x7c384 | `GL_GetSubStringWidth` | no aplica | — |
| 0x6cca6 | 0x7cca6 | `GL_GetTextureHeight` | no aplica | — |
| 0x6cca2 | 0x7cca2 | `GL_GetTextureWidth` | no aplica | — |
| 0x6c820 | 0x7c820 | `GL_GraphicInit` | no aplica | — |
| 0x6c7b0 | 0x7c7b0 | `GL_Init` | no aplica | — |
| 0x6c8a8 | 0x7c8a8 | `GL_MakeTexture` | no aplica | — |
| 0x6c248 | 0x7c248 | `GL_ReleaseFont` | no aplica | — |
| 0x6cda0 | 0x7cda0 | `GL_SetAlpha` | PORTADA | boot.c, grp.c, grp.h … |
| 0x6cce8 | 0x7cce8 | `GL_SetClip` | no aplica | — |
| 0x6ce00 | 0x7ce00 | `GL_SetColor` | PORTADA | rayapp.c |
| 0x6e1f0 | 0x7e1f0 | `GL_SetCurrentBuffer` | no aplica | — |
| 0x6cec8 | 0x7cec8 | `GL_SetFlipType` | no aplica | — |
| 0x6c298 | 0x7c298 | `GL_SetFontInfo` | no aplica | — |
| 0x6c278 | 0x7c278 | `GL_SetFontType` | PORTADA | mainmenu.h, selecthero.h, shop.c … |
| 0x6cea8 | 0x7cea8 | `GL_SetRotate` | no aplica | — |
| 0x6ce88 | 0x7ce88 | `GL_SetScale` | PORTADA | grp.c, paperdoll.c |
| 0x69968 | 0x79968 | `GRP_BufferEffect` | no aplica | — |
| 0x6a6f8 | 0x7a6f8 | `GRP_BufferEffectExceptImage` | no aplica | — |
| 0x69994 | 0x79994 | `GRP_BufferEffectUsingImage` | no aplica | — |
| 0x6a924 | 0x7a924 | `GRP_CopyBuffer` | no aplica | — |
| 0x6cb04 | 0x7cb04 | `GRP_CreateUIImageWithData` | no aplica | — |
| 0x69468 | 0x79468 | `GRP_DrawBox` | PORTADA | grp.c, grp.h, npcname.h |
| 0x6a72c | 0x7a72c | `GRP_DrawBuffer` | no aplica | — |
| 0x6a730 | 0x7a730 | `GRP_DrawBufferAlpha` | no aplica | — |
| 0x69768 | 0x79768 | `GRP_DrawFontImage` | no aplica | — |
| 0x6964a | 0x7964a | `GRP_DrawImage` | PORTADA | kill.h, mainmenu.c, mainmenu.h … |
| 0x69736 | 0x79736 | `GRP_DrawImageEX` | PORTADA | grp.h, objdraw.c, shop.h |
| 0x69368 | 0x79368 | `GRP_DrawLine` | PORTADA | zone.h |
| 0x696f2 | 0x796f2 | `GRP_DrawMapImage` | no aplica | — |
| 0x69714 | 0x79714 | `GRP_DrawMapRectImage` | no aplica | — |
| 0x696ba | 0x796ba | `GRP_DrawMapScaleImage` | no aplica | — |
| 0x695f8 | 0x795f8 | `GRP_DrawRectImage` | no aplica | — |
| 0x69618 | 0x79618 | `GRP_DrawSubImage` | PORTADA | boot.c, grp.h, hud.c … |
| 0x69668 | 0x79668 | `GRP_DrawSubImageEX` | PORTADA | minimap.c, objdraw.c, shop.c … |
| 0x694ea | 0x794ea | `GRP_FillBorderBox` | PORTADA | hud.h |
| 0x69370 | 0x79370 | `GRP_FillBox` | PORTADA | boot.c, grp.c, grp.h … |
| 0x695f0 | 0x795f0 | `GRP_FillMapRect` | PORTADA | drop.h, item.c, item.h |
| 0x69218 | 0x79218 | `GRP_Get16bitColor` | no aplica | — |
| 0x69238 | 0x79238 | `GRP_GetAlpha` | PORTADA | main.c, question.h, shop.h |
| 0x692c0 | 0x792c0 | `GRP_GetBufOPLevel` | no aplica | — |
| 0x6995c | 0x7995c | `GRP_GetBufferEffect` | no aplica | — |
| 0x692a8 | 0x792a8 | `GRP_GetFlipType` | no aplica | — |
| 0x6926c | 0x7926c | `GRP_GetScale` | no aplica | — |
| 0x691f8 | 0x791f8 | `GRP_GetTransparentColor` | PORTADA | ingamemenu.c, main.c, shop.c … |
| 0x697b4 | 0x797b4 | `GRP_Init` | PORTADA | mystat.h |
| 0x692d0 | 0x792d0 | `GRP_ResetDrawPos` | no aplica | — |
| 0x69208 | 0x79208 | `GRP_Set16bitColor` | no aplica | — |
| 0x6ccaa | 0x7ccaa | `GRP_SetAlign` | PORTADA | boot.c, grp.c, grp.h … |
| 0x69230 | 0x79230 | `GRP_SetAlpha` | PORTADA | grp.c, objdraw.c, rayapp.c … |
| 0x692b0 | 0x792b0 | `GRP_SetBufOPLevel` | no aplica | — |
| 0x69788 | 0x79788 | `GRP_SetBufferEffect` | no aplica | — |
| 0x69228 | 0x79228 | `GRP_SetColor` | PORTADA | boot.c, grp.h, map.c … |
| 0x692a0 | 0x792a0 | `GRP_SetFlipType` | PORTADA | paperdoll.c |
| 0x69240 | 0x79240 | `GRP_SetScale` | PORTADA | boot.c, grp.c, grp.h … |
| 0x6927c | 0x7927c | `GRP_SetScaleType` | PORTADA | boot.c, kill.h |
| 0x691e8 | 0x791e8 | `GRP_SetTransparentColor` | no aplica | — |
| 0x6928c | 0x7928c | `GRP_getScaleType` | PORTADA | boot.c |
| 0x1aefc | 0x2aefc | `glActiveTexture` | no aplica | — |
| 0x1af5c | 0x2af5c | `glBindFramebufferOES` | no aplica | — |
| 0x1af80 | 0x2af80 | `glBindRenderbufferOES` | no aplica | — |
| 0x1ae24 | 0x2ae24 | `glBindTexture` | no aplica | — |
| 0x1adf4 | 0x2adf4 | `glBlendFunc` | PORTADA | grp.c, grp.h, map.c |
| 0x1af98 | 0x2af98 | `glCheckFramebufferStatusOES` | no aplica | — |
| 0x1acd4 | 0x2acd4 | `glClear` | no aplica | — |
| 0x1ace0 | 0x2ace0 | `glClearColor` | no aplica | — |
| 0x1ae90 | 0x2ae90 | `glColor4f` | no aplica | — |
| 0x1af50 | 0x2af50 | `glDeleteFramebuffersOES` | no aplica | — |
| 0x1af44 | 0x2af44 | `glDeleteRenderbuffersOES` | no aplica | — |
| 0x1ae60 | 0x2ae60 | `glDeleteTextures` | no aplica | — |
| 0x1ae84 | 0x2ae84 | `glDisable` | no aplica | — |
| 0x1aec0 | 0x2aec0 | `glDisableClientState` | no aplica | — |
| 0x1aeb4 | 0x2aeb4 | `glDrawArrays` | no aplica | — |
| 0x1ae6c | 0x2ae6c | `glEnable` | no aplica | — |
| 0x1ae9c | 0x2ae9c | `glEnableClientState` | no aplica | — |
| 0x1af8c | 0x2af8c | `glFramebufferTexture2DOES` | no aplica | — |
| 0x1af68 | 0x2af68 | `glGenFramebuffersOES` | no aplica | — |
| 0x1af74 | 0x2af74 | `glGenRenderbuffersOES` | no aplica | — |
| 0x1ae18 | 0x2ae18 | `glGenTextures` | no aplica | — |
| 0x1add0 | 0x2add0 | `glLoadIdentity` | no aplica | — |
| 0x1adc4 | 0x2adc4 | `glMatrixMode` | no aplica | — |
| 0x1addc | 0x2addc | `glOrthof` | no aplica | — |
| 0x1af20 | 0x2af20 | `glPopMatrix` | no aplica | — |
| 0x1af14 | 0x2af14 | `glPushMatrix` | no aplica | — |
| 0x1af2c | 0x2af2c | `glReadPixels` | no aplica | — |
| 0x1af08 | 0x2af08 | `glRotatef` | no aplica | — |
| 0x1ae78 | 0x2ae78 | `glScissor` | no aplica | — |
| 0x1aecc | 0x2aecc | `glTexCoordPointer` | no aplica | — |
| 0x1ae3c | 0x2ae3c | `glTexEnvf` | no aplica | — |
| 0x1aef0 | 0x2aef0 | `glTexEnvfv` | no aplica | — |
| 0x1aee4 | 0x2aee4 | `glTexEnvi` | no aplica | — |
| 0x1ae48 | 0x2ae48 | `glTexImage2D` | no aplica | — |
| 0x1ae30 | 0x2ae30 | `glTexParameterf` | no aplica | — |
| 0x1af38 | 0x2af38 | `glTexParameteri` | no aplica | — |
| 0x1aed8 | 0x2aed8 | `glTranslatef` | no aplica | — |
| 0x1aea8 | 0x2aea8 | `glVertexPointer` | no aplica | — |
| 0x1ade8 | 0x2ade8 | `glViewport` | no aplica | — |

### PUENTE JNI/ANDROID — 50 funciones (portadas 2, faltantes 0, entendidas sin port 0, otras 48)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x6c0d8 | 0x7c0d8 | `AV_Destroy` | no aplica | — |
| 0x6c144 | 0x7c144 | `AV_Init` | no aplica | — |
| 0x1ae00 | 0x2ae00 | `AndroidBitmap_getInfo` | no aplica | — |
| 0x1ae0c | 0x2ae0c | `AndroidBitmap_lockPixels` | no aplica | — |
| 0x1ae54 | 0x2ae54 | `AndroidBitmap_unlockPixels` | no aplica | — |
| 0x1bb3c | 0x2bb3c | `JNI_CreateANSIMultiTextImage` | no aplica | — |
| 0x1ba5c | 0x2ba5c | `JNI_CreateANSITextImage` | no aplica | — |
| 0x1cbd8 | 0x2cbd8 | `JNI_CreateBitmapImage` | no aplica | — |
| 0x1b698 | 0x2b698 | `JNI_CreateDataImage` | no aplica | — |
| 0x1b490 | 0x2b490 | `JNI_CreateImage` | no aplica | — |
| 0x1b53c | 0x2b53c | `JNI_CreateSubImage` | no aplica | — |
| 0x1b600 | 0x2b600 | `JNI_CreateSubImageByImage` | no aplica | — |
| 0x1b808 | 0x2b808 | `JNI_CreateUTFMultiTextImage` | no aplica | — |
| 0x1b748 | 0x2b748 | `JNI_CreateUTFTextImage` | no aplica | — |
| 0x1bd00 | 0x2bd00 | `JNI_GetANSIMultiTextHeight` | no aplica | — |
| 0x1bc2c | 0x2bc2c | `JNI_GetANSITextWidth` | no aplica | — |
| 0x1c304 | 0x2c304 | `JNI_GetDataSize` | no aplica | — |
| 0x1cb0c | 0x2cb0c | `JNI_GetPhoneModel` | no aplica | — |
| 0x1ca40 | 0x2ca40 | `JNI_GetPhoneNumber` | no aplica | — |
| 0x1bf04 | 0x2bf04 | `JNI_GetResourceData` | no aplica | — |
| 0x1c008 | 0x2c008 | `JNI_GetResourceSize` | no aplica | — |
| 0x1b994 | 0x2b994 | `JNI_GetUTFMultiTextHeight` | no aplica | — |
| 0x1b8d8 | 0x2b8d8 | `JNI_GetUTFTextWidth` | no aplica | — |
| 0x1c4e0 | 0x2c4e0 | `JNI_IsPlayingBGMSound` | no aplica | — |
| 0x1c398 | 0x2c398 | `JNI_LoadBGMResource` | no aplica | — |
| 0x1c190 | 0x2c190 | `JNI_LoadData` | no aplica | — |
| 0x1c62c | 0x2c62c | `JNI_PlayEffectSound` | no aplica | — |
| 0x1c408 | 0x2c408 | `JNI_ReleaseBGMResource` | no aplica | — |
| 0x1c26c | 0x2c26c | `JNI_RemoveData` | no aplica | — |
| 0x1c0bc | 0x2c0bc | `JNI_SaveData` | no aplica | — |
| 0x1c470 | 0x2c470 | `JNI_StartBGMSound` | no aplica | — |
| 0x1c968 | 0x2c968 | `JNI_StartVibrator` | no aplica | — |
| 0x1c69c | 0x2c69c | `JNI_StopAllEffectSound` | no aplica | — |
| 0x1c554 | 0x2c554 | `JNI_StopBGMSound` | no aplica | — |
| 0x1c9d8 | 0x2c9d8 | `JNI_StopVibrator` | no aplica | — |
| 0x1c5bc | 0x2c5bc | `JNI_loadEffectSound` | no aplica | — |
| 0x1c81c | 0x2c81c | `Java_com_oddyarts_AurumBladeEXNative_Natives_nativeStart` | no aplica | — |
| 0x1b3e4 | 0x2b3e4 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkCloseSocket` | no aplica | — |
| 0x1b3de | 0x2b3de | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyPress` | no aplica | — |
| 0x1b3e0 | 0x2b3e0 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyRelease` | no aplica | — |
| 0x1b3e2 | 0x2b3e2 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyRepeat` | no aplica | — |
| 0x1b398 | 0x2b398 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLDraw` | PORTADA | boot.h |
| 0x1b2f0 | 0x2b2f0 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLInit` | PORTADA | popupdraw.c, popupdraw.h |
| 0x1b3e6 | 0x2b3e6 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResultPurchaseInt` | no aplica | — |
| 0x1b3f4 | 0x2b3f4 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResultPurchaseStr` | no aplica | — |
| 0x1b45c | 0x2b45c | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResumeStatus` | no aplica | — |
| 0x1b338 | 0x2b338 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkSurfaceChanged` | no aplica | — |
| 0x1b3d2 | 0x2b3d2 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchDrag` | no aplica | — |
| 0x1b3ba | 0x2b3ba | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchPress` | no aplica | — |
| 0x1b3c6 | 0x2b3c6 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchRelease` | no aplica | — |

### FORMATOS/MIDDLEWARE — 31 funciones (portadas 7, faltantes 0, entendidas sin port 0, otras 24)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x6c234 | 0x7c234 | `FILE_FileExist` | no aplica | — |
| 0x6c240 | 0x7c240 | `FILE_GetNSDataSize` | no aplica | — |
| 0x6c20c | 0x7c20c | `FILE_GetResourceData` | PORTADA | cutscene.h |
| 0x6c220 | 0x7c220 | `FILE_LoadNSData` | no aplica | — |
| 0x6c228 | 0x7c228 | `FILE_RemoveData` | no aplica | — |
| 0x6c214 | 0x7c214 | `FILE_SaveNSData` | PORTADA | settings.h |
| 0x61de0 | 0x71de0 | `KStoJohabBytes` | no aplica | — |
| 0x61e20 | 0x71e20 | `KStoJohabUint16` | no aplica | — |
| 0x6a968 | 0x7a968 | `LzmaDecode` | no aplica | — |
| 0x6a926 | 0x7a926 | `LzmaDecodeProperties` | no aplica | — |
| 0x6c00e | 0x7c00e | `MC_fsIsExist` | no aplica | — |
| 0x6bff2 | 0x7bff2 | `MC_grpGetImageProperty` | PORTADA | objdraw.h |
| 0x6bfc4 | 0x7bfc4 | `MC_knlFree` | PORTADA | dialog.c |
| 0x6bfd0 | 0x7bfd0 | `MC_knlGetResourceID` | no aplica | — |
| 0x6bf0c | 0x7bf0c | `PNG_Calculate_CRC` | no aplica | — |
| 0x6bf92 | 0x7bf92 | `PNG_GetColorPalette` | no aplica | — |
| 0x6befc | 0x7befc | `PNG_Get_PLTE_Count` | no aplica | — |
| 0x6bec0 | 0x7bec0 | `PNG_Get_PLTE_POS` | no aplica | — |
| 0x6be3c | 0x7be3c | `PNG_Make_CRC_Table` | no aplica | — |
| 0x6bea8 | 0x7bea8 | `PNG_ReadInt` | no aplica | — |
| 0x6bf60 | 0x7bf60 | `PNG_ReadPalette` | no aplica | — |
| 0x6be94 | 0x7be94 | `PNG_WriteInt` | no aplica | — |
| 0x6bfac | 0x7bfac | `PNG_WritePColoralette` | no aplica | — |
| 0x6bf7a | 0x7bf7a | `PNG_WritePalette` | no aplica | — |
| 0x6bf3c | 0x7bf3c | `PNG_Write_CRC` | PORTADA | atlas.c |
| 0x6c0e6 | 0x7c0e6 | `SND_PlaySound` | no aplica | — |
| 0x6c0ee | 0x7c0ee | `SND_StopSound` | no aplica | — |
| 0x6bd74 | 0x7bd74 | `UTIL_ByteToInt` | no aplica | — |
| 0x6bd9e | 0x7bd9e | `UTIL_ByteToShort` | no aplica | — |
| 0x6bd8c | 0x7bd8c | `UTIL_IntToByte` | PORTADA (u123: save.c save_util_int_to_byte, ya usada por u113-u122; BE32; deja r0 intacto = retorna el valor escrito) | save.c |
| 0x6bdaa | 0x7bdaa | `UTIL_ShortToByte` | PORTADA (u123: save.c save_util_short_to_byte; BE16 @0x6bdac/0x6bdb0; usada por save_append_send_gift 0x1f01c) | save.c |

### LIBC/COMPILADOR — 124 funciones (portadas 29, faltantes 0, entendidas sin port 0, otras 95)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x1b06c | 0x2b06c | `_FINI_0` | no aplica | — |
| 0x22fd4 | 0x32fd4 | `_INIT_0` | PORTADA | boot.c |
| 0x70a90 | 0x80a90 | `_Unwind_Backtrace` | no aplica | — |
| 0x70828 | 0x80828 | `_Unwind_Complete` | no aplica | — |
| 0x7082c | 0x8082c | `_Unwind_DeleteException` | no aplica | — |
| 0x70a6c | 0x80a6c | `_Unwind_ForcedUnwind` | no aplica | — |
| 0x706d4 | 0x806d4 | `_Unwind_GetCFA` | no aplica | — |
| 0x70f44 | 0x80f44 | `_Unwind_GetDataRelBase` | no aplica | — |
| 0x70f0c | 0x80f0c | `_Unwind_GetLanguageSpecificData` | no aplica | — |
| 0x70ee0 | 0x80ee0 | `_Unwind_GetRegionStart` | no aplica | — |
| 0x70f4c | 0x80f4c | `_Unwind_GetTextRelBase` | no aplica | — |
| 0x70a00 | 0x80a00 | `_Unwind_RaiseException` | no aplica | — |
| 0x70a24 | 0x80a24 | `_Unwind_Resume` | no aplica | — |
| 0x70a48 | 0x80a48 | `_Unwind_Resume_or_Rethrow` | no aplica | — |
| 0x6fef4 | 0x7fef4 | `_Unwind_VRS_Get` | no aplica | — |
| 0x7037c | 0x8037c | `_Unwind_VRS_Pop` | no aplica | — |
| 0x6ff60 | 0x7ff60 | `_Unwind_VRS_Set` | no aplica | — |
| 0x6f388 | 0x7f388 | `__addsf3` | no aplica | — |
| 0x6f948 | 0x7f948 | `__aeabi_cfcmple` | no aplica | — |
| 0x6f938 | 0x7f938 | `__aeabi_cfrcmple` | no aplica | — |
| 0x6eac0 | 0x7eac0 | `__aeabi_dadd` | no aplica | — |
| 0x6f0d8 | 0x7f0d8 | `__aeabi_ddiv` | no aplica | — |
| 0x6eab4 | 0x7eab4 | `__aeabi_drsub` | no aplica | — |
| 0x6eabc | 0x7eabc | `__aeabi_dsub` | no aplica | — |
| 0x6f95c | 0x7f95c | `__aeabi_fcmpeq` | no aplica | — |
| 0x6f998 | 0x7f998 | `__aeabi_fcmpge` | no aplica | — |
| 0x6f9ac | 0x7f9ac | `__aeabi_fcmpgt` | PORTADA | camera.c |
| 0x6f984 | 0x7f984 | `__aeabi_fcmple` | no aplica | — |
| 0x6f970 | 0x7f970 | `__aeabi_fcmplt` | no aplica | — |
| 0x6f37c | 0x7f37c | `__aeabi_frsub` | no aplica | — |
| 0x6ed90 | 0x7ed90 | `__aeabi_i2d` | no aplica | — |
| 0x6ea94 | 0x7ea94 | `__aeabi_idivmod` | PORTADA | rng.h, shop.c, shop.h |
| 0x6ee0c | 0x7ee0c | `__aeabi_l2d` | no aplica | — |
| 0x6f550 | 0x7f550 | `__aeabi_l2f` | no aplica | — |
| 0x6fa60 | 0x7fa60 | `__aeabi_ldiv0` | no aplica | — |
| 0x6fa1c | 0x7fa1c | `__aeabi_ldivmod` | no aplica | — |
| 0x6ed6c | 0x7ed6c | `__aeabi_ui2d` | no aplica | — |
| 0x718ac | 0x818ac | `__aeabi_uidivmod` | PORTADA | rayapp.c |
| 0x6edf8 | 0x7edf8 | `__aeabi_ul2d` | no aplica | — |
| 0x6f540 | 0x7f540 | `__aeabi_ul2f` | no aplica | — |
| 0x70374 | 0x80374 | `__aeabi_unwind_cpp_pr0` | no aplica | — |
| 0x7036c | 0x8036c | `__aeabi_unwind_cpp_pr1` | no aplica | — |
| 0x70364 | 0x80364 | `__aeabi_unwind_cpp_pr2` | no aplica | — |
| 0x1acc8 | 0x2acc8 | `__android_log_print` | no aplica | — |
| 0x203004 | 0x213004 | `__cxa_atexit` | no aplica | — |
| 0x1b040 | 0x2b040 | `__cxa_begin_cleanup` | no aplica | — |
| 0x203144 | 0x213144 | `__cxa_call_unexpected` | no aplica | — |
| 0x203000 | 0x213000 | `__cxa_finalize` | no aplica | — |
| 0x1b04c | 0x2b04c | `__cxa_type_match` | no aplica | — |
| 0x70f54 | 0x80f54 | `__divdi3` | no aplica | — |
| 0x6f764 | 0x7f764 | `__divsf3` | no aplica | — |
| 0x6e9b8 | 0x7e9b8 | `__divsi3` | PORTADA | cutscene.h, eventtime.c, eventtime.h … |
| 0x6f8d4 | 0x7f8d4 | `__eqsf2` | no aplica | — |
| 0x1afbc | 0x2afbc | `__errno` | no aplica | — |
| 0x6edb8 | 0x7edb8 | `__extendsfdf2` | no aplica | — |
| 0x6f9c0 | 0x7f9c0 | `__fixsfsi` | PORTADA | grp.h |
| 0x6f520 | 0x7f520 | `__floatsisf` | no aplica | — |
| 0x6f518 | 0x7f518 | `__floatunsisf` | no aplica | — |
| 0x6f8c4 | 0x7f8c4 | `__gesf2` | no aplica | — |
| 0x7084c | 0x8084c | `__gnu_Unwind_Backtrace` | no aplica | — |
| 0x1b028 | 0x2b028 | `__gnu_Unwind_Find_exidx` | no aplica | — |
| 0x70780 | 0x80780 | `__gnu_Unwind_ForcedUnwind` | no aplica | — |
| 0x706dc | 0x806dc | `__gnu_Unwind_RaiseException` | no aplica | — |
| 0x70920 | 0x80920 | `__gnu_Unwind_Restore_VFP` | no aplica | — |
| 0x70930 | 0x80930 | `__gnu_Unwind_Restore_VFP_D` | no aplica | — |
| 0x70940 | 0x80940 | `__gnu_Unwind_Restore_VFP_D_16_to_31` | no aplica | — |
| 0x709d8 | 0x809d8 | `__gnu_Unwind_Restore_WMMXC` | no aplica | — |
| 0x70950 | 0x80950 | `__gnu_Unwind_Restore_WMMXD` | no aplica | — |
| 0x7079c | 0x8079c | `__gnu_Unwind_Resume` | no aplica | — |
| 0x70808 | 0x80808 | `__gnu_Unwind_Resume_or_Rethrow` | no aplica | — |
| 0x70928 | 0x80928 | `__gnu_Unwind_Save_VFP` | no aplica | — |
| 0x70938 | 0x80938 | `__gnu_Unwind_Save_VFP_D` | no aplica | — |
| 0x70948 | 0x80948 | `__gnu_Unwind_Save_VFP_D_16_to_31` | no aplica | — |
| 0x709ec | 0x809ec | `__gnu_Unwind_Save_WMMXC` | no aplica | — |
| 0x70994 | 0x80994 | `__gnu_Unwind_Save_WMMXD` | no aplica | — |
| 0x6fab8 | 0x7fab8 | `__gnu_ldivmod_helper` | no aplica | — |
| 0x6e97c | 0x7e97c | `__gnu_thumb1_case_sqi` | no aplica | — |
| 0x6e9a4 | 0x7e9a4 | `__gnu_thumb1_case_uhi` | PORTADA | ingamemenu.h |
| 0x6e990 | 0x7e990 | `__gnu_thumb1_case_uqi` | PORTADA | item.c, mystat.c |
| 0x6faf4 | 0x7faf4 | `__gnu_uldivmod_helper` | no aplica | — |
| 0x70b0c | 0x80b0c | `__gnu_unwind_execute` | no aplica | — |
| 0x70ea0 | 0x80ea0 | `__gnu_unwind_frame` | no aplica | — |
| 0x6f8cc | 0x7f8cc | `__lesf2` | no aplica | — |
| 0x6ee6c | 0x7ee6c | `__muldf3` | no aplica | — |
| 0x6fa70 | 0x7fa70 | `__muldi3` | PORTADA | eventtime.c, eventtime.h |
| 0x6f5cc | 0x7f5cc | `__mulsf3` | no aplica | — |
| 0x1ad40 | 0x2ad40 | `__stack_chk_fail` | no aplica | — |
| 0x6f384 | 0x7f384 | `__subsf3` | no aplica | — |
| 0x6f2dc | 0x7f2dc | `__truncdfsf2` | no aplica | — |
| 0x713d8 | 0x813d8 | `__udivdi3` | no aplica | — |
| 0x71804 | 0x81804 | `__udivsi3` | no aplica | — |
| 0x1b034 | 0x2b034 | `abort` | PORTADA | datfile.c |
| 0x1ad70 | 0x2ad70 | `atoi` | PORTADA | boot.c, main.c, optionsmenu.c … |
| 0x1afe0 | 0x2afe0 | `close` | PORTADA | dialog.c, rayapp.c, stb_image_write.h |
| 0x1afb0 | 0x2afb0 | `connect` | no aplica | — |
| 0x1ad58 | 0x2ad58 | `exit` | PORTADA | rayapp.c, strtable_data.h |
| 0x1afa4 | 0x2afa4 | `fcntl` | no aplica | — |
| 0x1acec | 0x2acec | `free` | PORTADA | atlas.c, atlas.h, audio.c … |
| 0x1afd4 | 0x2afd4 | `getsockopt` | no aplica | — |
| 0x1adac | 0x2adac | `gettimeofday` | PORTADA | eventtime.c, eventtime.h |
| 0x1aff8 | 0x2aff8 | `inet_addr` | no aplica | — |
| 0x1ad64 | 0x2ad64 | `localtime` | no aplica | — |
| 0x1ad88 | 0x2ad88 | `lrand48` | PORTADA | rng.c, rng.h |
| 0x1acb0 | 0x2acb0 | `malloc` | PORTADA | atlas.c, atlas.h, cutscene.c … |
| 0x1ad04 | 0x2ad04 | `memcpy` | PORTADA | atlas.c, cutscene.c, datfile.c … |
| 0x1ad10 | 0x2ad10 | `memset` | PORTADA | dialog.c, event.c, kill.c … |
| 0x1ad7c | 0x2ad7c | `printf` | PORTADA | main.c, zone.h |
| 0x1b01c | 0x2b01c | `raise` | no aplica | — |
| 0x1b010 | 0x2b010 | `recv` | no aplica | — |
| 0x7090c | 0x8090c | `restore_core_regs` | no aplica | — |
| 0x1afc8 | 0x2afc8 | `select` | PORTADA | audio.h, rayapp.c |
| 0x1b004 | 0x2b004 | `send` | no aplica | — |
| 0x1afec | 0x2afec | `socket` | no aplica | — |
| 0x1ad34 | 0x2ad34 | `sprintf` | PORTADA | cutscene.c, cutscene.h, dialog.c … |
| 0x1ada0 | 0x2ada0 | `srand48` | PORTADA | rayapp.c, rng.c, rng.h |
| 0x1ad4c | 0x2ad4c | `strcat` | no aplica | — |
| 0x1ad1c | 0x2ad1c | `strcmp` | PORTADA | main.c, rayapp.c, stb_image.h |
| 0x6c02a | 0x7c02a | `strcmp2` | no aplica | — |
| 0x1ad28 | 0x2ad28 | `strcpy` | PORTADA | boot.c, drop.h, item.c … |
| 0x1acf8 | 0x2acf8 | `strlen` | PORTADA | drop.c, main.c, npcname.c … |
| 0x1acbc | 0x2acbc | `strncpy` | no aplica | — |
| 0x1adb8 | 0x2adb8 | `strtok` | PORTADA | main.c |
| 0x1ad94 | 0x2ad94 | `time` | PORTADA | eventtime.c, eventtime.h, rayapp.c … |
| 0x6bace | 0x7bace | `urand` | PORTADA | rng.c, rng.h |

### PLATAFORMA/PANTALLA — 12 funciones (portadas 5, faltantes 0, entendidas sin port 0, otras 7)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x4fa5c | 0x5fa5c | `calcScaledSize` | PORTADA | paperdoll.c, raster.c |
| 0x401b4 | 0x501b4 | `drawDarkBackground` | PORTADA | selecthero.c, selecthero.h |
| 0x6c0b0 | 0x7c0b0 | `getDeviceType` | no aplica | — |
| 0x1c95c | 0x2c95c | `getFPSEnvP` | no aplica | — |
| 0x691d8 | 0x791d8 | `getViewType` | no aplica | — |
| 0x1b1f4 | 0x2b1f4 | `initScreenSize` | PORTADA | camera.c, camera.h, main.c … |
| 0x6c090 | 0x7c090 | `isPad` | PORTADA | shop.c, shop.h |
| 0x691b4 | 0x791b4 | `isThisTouchPhone` | PORTADA | boot.c, mainmenu.h, selecthero.h |
| 0x691a0 | 0x791a0 | `isTouchScreenSupport` | no aplica | — |
| 0x6c0a0 | 0x7c0a0 | `setDeviceType` | no aplica | — |
| 0x691a4 | 0x791a4 | `setTouchPhone` | no aplica | — |
| 0x691c8 | 0x791c8 | `setViewType` | no aplica | — |

### UTIL/LOCALIZACION — 35 funciones (portadas 12, faltantes 0, entendidas sin port 0, otras 23)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x6be10 | 0x7be10 | `byteToInt` | no aplica | — |
| 0x6bdde | 0x7bdde | `byteToShort` | no aplica | — |
| 0x1cef0 | 0x2cef0 | `callWebBrowser` | no aplica | — |
| 0x1ce58 | 0x2ce58 | `callWebView` | no aplica | — |
| 0x6bb80 | 0x7bb80 | `decideRunByRandomRate` | PORTADA | blade.c, boss.c, combat.c … |
| 0x6cb1c | 0x7cb1c | `getColotInt` | no aplica | — |
| 0x1ce24 | 0x2ce24 | `getCountryCode` | no aplica | — |
| 0x6c050 | 0x7c050 | `getCurrentMilliseconds` | PORTADA | eventtime.c, eventtime.h, question.h |
| 0x47d28 | 0x57d28 | `getCurrentTime` | no aplica | — |
| 0x1ce42 | 0x2ce42 | `getDeviceID` | no aplica | — |
| 0x6be34 | 0x7be34 | `getFileSize` | no aplica | — |
| 0x1cdac | 0x2cdac | `getLanguageCode` | no aplica | — |
| 0x1cc60 | 0x2cc60 | `getLocaleType` | no aplica | — |
| 0x1d4ec | 0x2d4ec | `getNoticeIndex` | no aplica | — |
| 0x1d514 | 0x2d514 | `getNoticeTotalLineCount` | no aplica | — |
| 0x1ce4c | 0x2ce4c | `getPlatformVersion` | PORTADA | boot.c |
| 0x6baf4 | 0x7baf4 | `getRandom` | PORTADA | boss.c, boss.h, bossanim.h … |
| 0x6c1bc | 0x7c1bc | `getResFileExt` | no aplica | — |
| 0x6c178 | 0x7c178 | `getResFileName` | no aplica | — |
| 0x1bde0 | 0x2bde0 | `getUTFSTR` | no aplica | — |
| 0x6bbd4 | 0x7bbd4 | `getfluctuantNumber` | PORTADA | reward.h, rng.h |
| 0x6be78 | 0x7be78 | `initUtil_LIB` | no aplica | — |
| 0x6bdf6 | 0x7bdf6 | `intToByte` | no aplica | — |
| 0x6bc40 | 0x7bc40 | `mathCos` | PORTADA | skill.c, skill.h (u47) |
| 0x6bc24 | 0x7bc24 | `mathPow` | no aplica | — |
| 0x6bc68 | 0x7bc68 | `mathSin` | PORTADA | skill.c, skill.h (u47) |
| 0x6bbf2 | 0x7bbf2 | `mathSqrt` | no aplica | — |
| 0x6bdbe | 0x7bdbe | `readByte` | no aplica | — |
| 0x1cdb8 | 0x2cdb8 | `setLocaleType` | PORTADA | boot.c, boot.h |
| 0x1d4dc | 0x2d4dc | `setNoticeIndex` | PORTADA | popup.c, popup.h |
| 0x1d4fc | 0x2d4fc | `setNoticeTotalLineCount` | PORTADA | popup.c, popup.h |
| 0x6bdcc | 0x7bdcc | `shortToByte` | no aplica | — |
| 0x6bd4a | 0x7bd4a | `shuffle` | PORTADA | skill.c, skill.h (u48) |
| 0x6bcd6 | 0x7bcd6 | `sortArray` | PORTADA | quest.c, quest.h |
| 0x6bdb4 | 0x7bdb4 | `writeByte` | no aplica | — |

### RED/CASH-OMITIDA (decision Ansmoun) — 165 funciones (portadas 0, faltantes 0, entendidas sin port 0, otras 165)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x6e508 | 0x7e508 | `NET_CloseSocket` | OMITIDA (red) | — |
| 0x6b2a0 | 0x7b2a0 | `NET_CloseSocket1` | OMITIDA (red) | — |
| 0x6e3f4 | 0x7e3f4 | `NET_InitNetwork` | OMITIDA (red) | — |
| 0x6b054 | 0x7b054 | `NET_InitNetwork1` | OMITIDA (red) | — |
| 0x6e63c | 0x7e63c | `NET_ReadByteInfo` | OMITIDA (red) | — |
| 0x6e8ac | 0x7e8ac | `NET_ReadData2` | OMITIDA (red) | — |
| 0x6e704 | 0x7e704 | `NET_ReadDataInfo` | OMITIDA (red) | — |
| 0x6e6b4 | 0x7e6b4 | `NET_ReadIntInfo` | OMITIDA (red) | — |
| 0x6e678 | 0x7e678 | `NET_ReadShortInfo` | OMITIDA (red) | — |
| 0x6e774 | 0x7e774 | `NET_ReadStirngInfo` | OMITIDA (red) | — |
| 0x6b2dc | 0x7b2dc | `NET_RunNetwork` | OMITIDA (red) | — |
| 0x6e544 | 0x7e544 | `NET_TCPConnect` | OMITIDA (red) | — |
| 0x6b29c | 0x7b29c | `NET_TCPConnect1` | OMITIDA (red) | — |
| 0x6e61c | 0x7e61c | `NET_WriteByteInfo` | OMITIDA (red) | — |
| 0x6e7f0 | 0x7e7f0 | `NET_WriteData2` | OMITIDA (red) | — |
| 0x6e6d0 | 0x7e6d0 | `NET_WriteDataInfo` | OMITIDA (red) | — |
| 0x6e694 | 0x7e694 | `NET_WriteIntInfo` | OMITIDA (red) | — |
| 0x6e658 | 0x7e658 | `NET_WriteShortInfo` | OMITIDA (red) | — |
| 0x6e740 | 0x7e740 | `NET_WriteStringInfo` | OMITIDA (red) | — |
| 0x3f7cc | 0x4f7cc | `cashItemPayquestionPopupIphoneTouch` | OMITIDA (red) | — |
| 0x2042c | 0x3042c | `cashItemPayquestionPopupKey` | OMITIDA (red) | question.c, question.h |
| 0x203b4 | 0x303b4 | `cashItemPayquestionPopupTouch` | OMITIDA (red) | — |
| 0x3f284 | 0x4f284 | `cashShopTouch` | OMITIDA (red) | — |
| 0x25aa8 | 0x35aa8 | `checkCashDugeonMap` | OMITIDA (red) | — |
| 0x1f620 | 0x2f620 | `checkGetGiftItemInven` | OMITIDA (red) | — |
| 0x1c704 | 0x2c704 | `checkNetworkStatus` | OMITIDA (red) | — |
| 0x668ec | 0x768ec | `checkOpenPackageItem` | OMITIDA (red) | — |
| 0x666bc | 0x766bc | `checkPackageItem` | OMITIDA (red) | — |
| 0x1d8a0 | 0x2d8a0 | `communityListKey` | OMITIDA (red) | — |
| 0x1d830 | 0x2d830 | `communityListTouch` | OMITIDA (red) | — |
| 0x6b67a | 0x7b67a | `connectNetwork` | OMITIDA (red) | boot.c |
| 0x6e424 | 0x7e424 | `connect_nonb` | OMITIDA (red) | — |
| 0x6b1d0 | 0x7b1d0 | `copyReadBuffer` | OMITIDA (red) | — |
| 0x208e8 | 0x308e8 | `createCashDungeonStruct` | OMITIDA (red) | ingamemenu.c |
| 0x1f9fc | 0x2f9fc | `createCashItemListStruct` | OMITIDA (red) | — |
| 0x1fb48 | 0x2fb48 | `createPackageItemStruct` | OMITIDA (red) | — |
| 0x1ec10 | 0x2ec10 | `downloadSaveDataKey` | OMITIDA (red) | — |
| 0x1ebb0 | 0x2ebb0 | `downloadSaveDataTouch` | OMITIDA (red) | — |
| 0x1ff3c | 0x2ff3c | `drawCashItemPayQuestionPopup` | OMITIDA (red) | — |
| 0x3f3f0 | 0x4f3f0 | `drawCashItemPayQuestionPopupIphone` | OMITIDA (red) | — |
| 0x3f05c | 0x4f05c | `drawCashShop` | OMITIDA (red) | — |
| 0x1d71c | 0x2d71c | `drawCommunityList` | OMITIDA (red) | — |
| 0x1ea0c | 0x2ea0c | `drawDownloadSaveData` | OMITIDA (red) | — |
| 0x1fcf4 | 0x2fcf4 | `drawGameUICashItemBox` | OMITIDA (red) | — |
| 0x3ee78 | 0x4ee78 | `drawGameUICashItemBoxIphone` | OMITIDA (red) | — |
| 0x61c40 | 0x71c40 | `drawGetGiftBox` | OMITIDA (red) | — |
| 0x1df74 | 0x2df74 | `drawMyRankingInfo` | OMITIDA (red) | — |
| 0x3e830 | 0x4e830 | `drawNetInputPhoneNumberPopup` | OMITIDA (red) | — |
| 0x1d524 | 0x2d524 | `drawNetNoticePopup` | OMITIDA (red) | — |
| 0x1d1c8 | 0x2d1c8 | `drawNetProcessPopup` | OMITIDA (red) | — |
| 0x27dcc | 0x37dcc | `drawNetSendGiftSelectInvenPopup` | OMITIDA (red) | — |
| 0x204ac | 0x304ac | `drawNetworkCashShop` | OMITIDA (red) | — |
| 0x1f660 | 0x2f660 | `drawNetworkGetGift` | OMITIDA (red) | — |
| 0x1ecb8 | 0x2ecb8 | `drawNetworkGiftMenu` | OMITIDA (red) | — |
| 0x1d984 | 0x2d984 | `drawNetworkMenu` | OMITIDA (red) | — |
| 0x1f1a0 | 0x2f1a0 | `drawNetworkSendGift` | OMITIDA (red) | — |
| 0x29638 | 0x39638 | `drawRankingInfo` | OMITIDA (red) | — |
| 0x1e284 | 0x2e284 | `drawServerRankingInfo` | OMITIDA (red) | — |
| 0x1e760 | 0x2e760 | `drawUploadSaveData` | OMITIDA (red) | — |
| 0x261c8 | 0x361c8 | `endEvenPlayTime` | OMITIDA (red) | eventtime.c, eventtime.h, reward.h … |
| 0x2626c | 0x3626c | `freeCashDungeonInfo` | OMITIDA (red) | — |
| 0x208cc | 0x308cc | `freeCashDungeonStruct` | OMITIDA (red) | ingamemenu.c |
| 0x1f9e0 | 0x2f9e0 | `freeCashItemListStruct` | OMITIDA (red) | — |
| 0x1fb2c | 0x2fb2c | `freePackageItemStruct` | OMITIDA (red) | — |
| 0x25ad0 | 0x35ad0 | `getCashDungeonMapIndex` | OMITIDA (red) | kill.c, kill.h |
| 0x25b50 | 0x35b50 | `getCashDungeonMonsterTotalCount` | OMITIDA (red) | kill.c, kill.h |
| 0x50d90 | 0x60d90 | `getCashDungeonPlayStruct` | OMITIDA (red) | eventtime.c, eventtime.h, mystat.h … |
| 0x20904 | 0x30904 | `getCashDungeonTempStruct` | OMITIDA (red) | — |
| 0x1fb00 | 0x2fb00 | `getCashItemID` | OMITIDA (red) | — |
| 0x1fa18 | 0x2fa18 | `getCashItemListTempStruct` | OMITIDA (red) | — |
| 0x6b184 | 0x7b184 | `getDeadServerTime` | OMITIDA (red) | — |
| 0x601c4 | 0x701c4 | `getGameServiceType` | OMITIDA (red) | — |
| 0x1f614 | 0x2f614 | `getGetGiftListStruct` | OMITIDA (red) | — |
| 0x6b3ac | 0x7b3ac | `getMachineInfoP` | OMITIDA (red) | — |
| 0x6b08c | 0x7b08c | `getNetConnectPointType` | OMITIDA (red) | — |
| 0x6b0b8 | 0x7b0b8 | `getNetDelayTime` | OMITIDA (red) | — |
| 0x6b140 | 0x7b140 | `getNetEmptyPacketSendTime` | OMITIDA (red) | — |
| 0x6b1c0 | 0x7b1c0 | `getNetHandleResult` | OMITIDA (red) | — |
| 0x6b0fc | 0x7b0fc | `getNetNoTouchTime` | OMITIDA (red) | — |
| 0x1d370 | 0x2d370 | `getNetRankingStruct` | OMITIDA (red) | — |
| 0x6e3e8 | 0x7e3e8 | `getNetworkP` | OMITIDA (red) | — |
| 0x6b070 | 0x7b070 | `getNetworkStruct` | OMITIDA (red) | — |
| 0x64f9c | 0x74f9c | `getNewAccessoryOpenCashBox` | OMITIDA (red) | — |
| 0x64d9c | 0x74d9c | `getNewCrystalOpenCashBox` | OMITIDA (red) | — |
| 0x64f6c | 0x74f6c | `getNewDefenseItemOpenCashBox` | OMITIDA (red) | — |
| 0x64efc | 0x74efc | `getNewWeaponOpenCashBox` | OMITIDA (red) | — |
| 0x1d360 | 0x2d360 | `getNothingServerSaveData` | OMITIDA (red) | — |
| 0x667d4 | 0x767d4 | `getPackageInsideItemsCount` | OMITIDA (red) | — |
| 0x66808 | 0x76808 | `getPackageItemExplanation` | OMITIDA (red) | — |
| 0x666d0 | 0x766d0 | `getPackageItemIndex` | OMITIDA (red) | — |
| 0x66794 | 0x76794 | `getPackageItemInfo` | OMITIDA (red) | — |
| 0x1fb64 | 0x2fb64 | `getPackageItemTempStruct` | OMITIDA (red) | — |
| 0x6019c | 0x7019c | `getPhoneModel` | OMITIDA (red) | — |
| 0x1ce38 | 0x2ce38 | `getPhoneModel2` | OMITIDA (red) | — |
| 0x601a8 | 0x701a8 | `getPhoneNumber` | OMITIDA (red) | — |
| 0x1ce2e | 0x2ce2e | `getPhoneNumber2` | OMITIDA (red) | — |
| 0x1efd4 | 0x2efd4 | `getSendGiftInvenIndex` | OMITIDA (red) | — |
| 0x1efb0 | 0x2efb0 | `getSendGiftInvenType` | OMITIDA (red) | — |
| 0x1f010 | 0x2f010 | `getSendGiftItem` | OMITIDA (red) | — |
| 0x1ef80 | 0x2ef80 | `getSendGiftPhoneNumber` | OMITIDA (red) | — |
| 0x1ef8c | 0x2ef8c | `getSendGiftPhoneNumberIndex` | OMITIDA (red) | — |
| 0x1cf7c | 0x2cf7c | `gotoFaceBook` | OMITIDA (red) | mainmenu.c, mainmenu.h |
| 0x22590 | 0x32590 | `handleCashDungeonEntrance` | OMITIDA (red) | — |
| 0x2118c | 0x3118c | `handleCashDungeonQuestion` | OMITIDA (red) | — |
| 0x23288 | 0x33288 | `handlePurchaseResultOK` | OMITIDA (red) | — |
| 0x1dbcc | 0x2dbcc | `initAllRankingScore` | OMITIDA (red) | — |
| 0x25afc | 0x35afc | `initCashDungeonMonsterCount` | OMITIDA (red) | kill.c, kill.h |
| 0x50d68 | 0x60d68 | `initCashDungeonPlayStruct` | OMITIDA (red) | — |
| 0x6b498 | 0x7b498 | `initGameNetworkFile` | OMITIDA (red) | — |
| 0x6e41c | 0x7e41c | `initLIB_NetworkFile` | OMITIDA (red) | — |
| 0x6b3b8 | 0x7b3b8 | `initNetData` | OMITIDA (red) | — |
| 0x1dca8 | 0x2dca8 | `initNetworkUI` | OMITIDA (red) | — |
| 0x1dce8 | 0x2dce8 | `initRankingScore` | OMITIDA (red) | — |
| 0x1ef0c | 0x2ef0c | `initSendGiftPhoneNumber` | OMITIDA (red) | ingamemenu.c, ingamemenu.h |
| 0x210e4 | 0x310e4 | `myRankingInfoKey` | OMITIDA (red) | — |
| 0x1e21c | 0x2e21c | `myRankingInfoTouch` | OMITIDA (red) | — |
| 0x6b69a | 0x7b69a | `netCloseSocket` | OMITIDA (red) | — |
| 0x2b1a0 | 0x3b1a0 | `netInputPhoneNumberPopupKey` | OMITIDA (red) | — |
| 0x27d10 | 0x37d10 | `netInputPhoneNumberPopupTouch` | OMITIDA (red) | — |
| 0x1d690 | 0x2d690 | `netNoticePopupKey` | OMITIDA (red) | — |
| 0x1d60c | 0x2d60c | `netNoticePopupTouch` | OMITIDA (red) | — |
| 0x2b104 | 0x3b104 | `netSendGiftSelectInvenPopupKey` | OMITIDA (red) | — |
| 0x27eb0 | 0x37eb0 | `netSendGiftSelectInvenPopupTouch` | OMITIDA (red) | — |
| 0x207b8 | 0x307b8 | `networkCashShopKey` | OMITIDA (red) | — |
| 0x20684 | 0x30684 | `networkCashShopTouch` | OMITIDA (red) | — |
| 0x20f68 | 0x30f68 | `networkGetGiftKey` | OMITIDA (red) | — |
| 0x1f910 | 0x2f910 | `networkGetGiftTouch` | OMITIDA (red) | — |
| 0x1ee48 | 0x2ee48 | `networkGiftMenuKey` | OMITIDA (red) | — |
| 0x1edd8 | 0x2edd8 | `networkGiftMenuTouch` | OMITIDA (red) | — |
| 0x1db04 | 0x2db04 | `networkMenuKey` | OMITIDA (red) | — |
| 0x1da94 | 0x2da94 | `networkMenuTouch` | OMITIDA (red) | — |
| 0x1f484 | 0x2f484 | `networkSendGiftKey` | OMITIDA (red) | — |
| 0x1f3dc | 0x2f3dc | `networkSendGiftTouch` | OMITIDA (red) | — |
| 0x669dc | 0x769dc | `putPackageItemToInven` | OMITIDA (red) | — |
| 0x2a138 | 0x3a138 | `rankingInfoTouch` | OMITIDA (red) | — |
| 0x6b7d4 | 0x7b7d4 | `runNetwork` | OMITIDA (red) | — |
| 0x1e6ec | 0x2e6ec | `serverRankingInfoKey` | OMITIDA (red) | — |
| 0x1e670 | 0x2e670 | `serverRankingInfoTouch` | OMITIDA (red) | — |
| 0x6b16c | 0x7b16c | `setDeadServerTime` | OMITIDA (red) | popup.c, popup.h |
| 0x601b4 | 0x701b4 | `setGameServiceType` | OMITIDA (red) | — |
| 0x1dd34 | 0x2dd34 | `setMyRankingInfo` | OMITIDA (red) | — |
| 0x6b07c | 0x7b07c | `setNetConnectPointType` | OMITIDA (red) | — |
| 0x6b0a0 | 0x7b0a0 | `setNetDelayTime` | OMITIDA (red) | — |
| 0x6b128 | 0x7b128 | `setNetEmptyPacketSendTime` | OMITIDA (red) | — |
| 0x6b1b0 | 0x7b1b0 | `setNetHandleResult` | OMITIDA (red) | — |
| 0x6b0e4 | 0x7b0e4 | `setNetNoTouchTime` | OMITIDA (red) | question.c, question.h |
| 0x1d2e4 | 0x2d2e4 | `setNetPopupDisConnect` | OMITIDA (red) | — |
| 0x1d29c | 0x2d29c | `setNetPopupFailConnect` | OMITIDA (red) | — |
| 0x1d350 | 0x2d350 | `setNothingServerSaveData` | OMITIDA (red) | — |
| 0x666ec | 0x766ec | `setPackageItemInfo` | OMITIDA (red) | — |
| 0x66728 | 0x76728 | `setPackageItemInfoIphone` | OMITIDA (red) | — |
| 0x60198 | 0x70198 | `setPhoneInfo` | OMITIDA (red) | — |
| 0x1efc4 | 0x2efc4 | `setSendGiftInvenIndex` | OMITIDA (red) | ingamemenu.c, ingamemenu.h |
| 0x1efa0 | 0x2efa0 | `setSendGiftInvenType` | OMITIDA (red) | — |
| 0x1efe4 | 0x2efe4 | `setSendGiftItem` | OMITIDA (red) | — |
| 0x1ef28 | 0x2ef28 | `setSendGiftPhoneNumber` | OMITIDA (red) | — |
| 0x4d668 | 0x5d668 | `shareLoadData` | OMITIDA (red) | — |
| 0x4cf18 | 0x5cf18 | `shareSaveData` | OMITIDA (red) | — |
| 0x2113c | 0x3113c | `successConnectNetwork` | OMITIDA (red) | — |
| 0x6b65c | 0x7b65c | `successConnectNetwork1` | OMITIDA (red) | — |
| 0x1d4c8 | 0x2d4c8 | `successSaveFileDownload` | OMITIDA (red) | — |
| 0x1dc2c | 0x2dc2c | `successSaveFileUpload` | OMITIDA (red) | kill.h |
| 0x25b30 | 0x35b30 | `updateCashDungeonMonsterTotalCount` | OMITIDA (red) | combat.c, kill.c, kill.h |
| 0x1e964 | 0x2e964 | `uploadSaveDataKey` | OMITIDA (red) | — |
| 0x1e904 | 0x2e904 | `uploadSaveDataTouch` | OMITIDA (red) | — |

### OTROS — 5 funciones (portadas 3, faltantes 0, entendidas sin port 2)

| ELF | Ghidra | Función | Estado | Referencia en port |
|---|---|---|---|---|
| 0x22fac | 0x32fac | `closePointToRect` | PORTADA | ingamemenu.c, main.c, mainmenu.c … |
| 0x45fa8 | 0x55fa8 | `drawSmokeAnimation` | PORTADA | objdraw.h |
| 0x6bc90 | 0x7bc90 | `getNumberWidthCount` | ENTENDIDO | contract_events §29 (u265: dígitos decimales de n (división entre 10 mientras n>0) + bit de signo ((n-1)|n)>>>31 — n<=0 devuelve 1; corrobora fase0_boot_dungeons_otros) |
| 0x5b84c | 0x6b84c | `getWeaponStylePointIdx` | ENTENDIDO | contract_inventario §13.3 (u265: v=*(u8*)*(g_p7a9a4 .data init -1); (s8)v<0 → -1; return (s8)(u8)(g_11c5a2[(s8)v] + 5*v) — tabla junto a heroID + stride 5; corrobora fase0_boot_dungeons_otros) |
| 0x40ccc | 0x50ccc | `openPaint` | PORTADA | boot.c, boot.h, mainmenu.h … |

> REV. BRAVO 2026-12-15 (tarde, [C04], U-F0.8): de los helpers sin nombre
> sugeridos en [B05] SOLO son funciones reales drawEffectObject 0x6776c
> (0x198 B, sin símbolo dynsym) y 0x68f50 (hueco 0x68f50..0x691a0;
> callers GRP_DrawBox/GRP_FillBorderBox). 0x68c90/0x68c94/0x68cc0/0x68d68
> y 0x68a84 son etiquetas INTERNAS de updateAllParticleObject (0x67d14,
> 0x1060 B; long-branches GCC) — sin fila de matriz. Global nueva:
> 0x79dc4 flag "lista de partículas sucia" (Z-sort al expirar; ver
> docs/fase0_efectos_particulas.md §10).

> REV. BRAVO 2026-12-15 (tarde 2, [C04], U-F0.9): initEffectObject 0x67ad0
> resuelto completo (master-init, caller initFunction+0x18a). 5 funciones
> sin nombre REALES en hueco 0x68f50..0x691a0 (wrappers GL_FillRect 0x6d084;
> callers GRP_DrawBox/GRP_FillBox/GRP_FillBorderBox) — filas solicitadas.
> CORRECCIÓN: la "2ª GOT ancla 0x18eb4" de §8 no existe (escaneo global de
> anclas, 1442 fns); todo resuelve desde 0x79eb4. Ver
> docs/fase0_efectos_particulas.md §11.

> REV. BRAVO 2026-12-15 (tarde 3, [C04], U-F0.10): familia laser/beam
> 0x67158..0x6776c (7 fns dynsym-nombradas) trazada 1:1 — filas de matriz
> solicitadas (drawRedRushBeam, drawYellowFocusBeam, drawLaser,
> drawLaserEffect, drawBossSkillLaser, drawBossCanonBeam,
> drawBossMardukBeam). Callers: todas cuelgan de drawEffectObject 0x6776c.
> Quirks: tiles de láser con variante aleatoria (0x6bb80), drawLaser deja
> α=100 sin restaurar. Ver docs/fase0_efectos_particulas.md §12.

> REV. BRAVO 2026-12-15 (tarde 4, [C04], U-F0.11): updateAllEffectObject
> 0x67060 resuelto completo (caller updateGamePlaying+0x6d8; expiración →
> freeEffectImage 0x66d70 + flag 0x79d98 + Z-sort por rec[8];
> loadEffectImage/freeEffectImage con caller único cada una). Ver
> docs/fase0_efectos_particulas.md §13.

> REV. BRAVO 2026-12-15 (tarde 5, [C04], U-F0.12+U-F0.13): familia de
> gestión de imágenes de efecto 0x66b58..0x67060 completa con NOMBRES
> dynsym reales (getEffectTotalFrame, createEffectObject, freeEffectImage,
> load/freeAttackEffectImages, ...): slots nuevos 0x79da0
> (weaponEffectDataIndex) y 0x79448 (attackTable 41×s16 por fila);
> refcount de freeEffectImage por lista viva (quirks: skip por igualdad
> de rec[8], alta-anticipada de createEffectObject si count>0x20).
> CORRECCIÓN de método: el censo BL usaba base alineada — en Thumb BL la
> base es insn+4 SIN alinear; censos de §10–§13 re-verificados (callers
> clave confirmados; drawEffectObject 0x6776c tiene 2 callers:
> drawFrontAllEffect/drawBackAllEffect). Dibujo por capas confirmado:
> back (rec[4]==0 / rec[8]==0, con drawBackScreenEffect 0x679ac) vs
> front (!=0); drawParticleObject 0x68d74 amplía el layout de
> sub-registros stride 0x28. Detalle insn-a-insn:
> docs/fase0_efectos_particulas.md §14–§15.

> REV. BRAVO 2026-12-15 (tarde 6, [C04], U-F0.14): HALLAZGO de método —
> la dynsym del .so tiene 2387 símbolos con nombre (funciones y datos):
> st_value con bit Thumb + mapeo del PT_LOAD de datos (va−0x1000) para
> leer la .got. Todo el clúster EFECTOS/PARTÍCULAS resuelve a variables
> con NOMBRE ORIGINAL (m_stEffectObject, m_pstEffect, m_bCallSortEffect,
> m_anEffectImageGroupData 205×8, m_anEffectTotalFrameData 205,
> COMBO_EFFECT_TYPE 15×41, m_cEffectImage 398, m_nWeaponEffectDataIndex,
> g_nCameraX/Y, g_nFreeMemory, directionResult, SCRHEIGHT, ...).
> HIPÓTESIS retiradas: "struct de estado del laser" (§12) = SCRHEIGHT;
> "flag de texturas" (§14) = g_nFreeMemory. Corrección §15: tabla de
> partículas = *(0x79db4) m_cParticleEffectImage. IMPACTO pipeline: los
> FALTANTES "sin nombre" deben re-censarse con el lookup corregido.
> docs/fase0_efectos_particulas.md §16.
>
> REV. BRAVO 2026-12-15 (tarde 7-18, [C04], U-F0.15..U-F0.26): carril
> EFECTOS/PARTÍCULAS COMPLETO (fase 0, §1-§28 del documento-maestro):
> initParticleEffectObject + pool m_stParticleObject 39168 B (§17);
> familia vida de partículas CERRADA (§18); familia screen-effect con
> m_stScreenEffect 24 B (§19); dispatcher drawEffectObject 0x6776c
> insn-a-insn + getMiniDirectionOld LUT (§20); capa GRP_/GL_ de render
> (§21); GL_DrawSubImageEX/GRP_SetAlign (§22); datos SCREEN_EFFECT_* con
> volcados + createSkillScreenEffect (§23); GL_DrawTextureEX submit GPU
> (§24); struct imagen 28 B RESUELTO (§25); censo sin-nombre CERRADO +
> familia JNI de imágenes (§26); consumo stun de drawUnitEffect 0x5b464
> con censo de consumidores CERRADO (§27); verificación fina:
> directionResult[18] = 9 pares de dirección y TOTAL_FRAME_DATA = α
> inicial/fijo RESUELTAS (§28). Fase 0 del carril lista para el
> documento-maestro del PIPELINE (puerta del port, [C04]).
>
> REV. BRAVO 2026-12-15 (tarde 19-29, [C04], U-F0.27..U-F0.37): carril
> EFECTOS/PARTÍCULAS profundizado y SIN DEUDAS (§29-§35 del
> documento-maestro): censo SCREEN_EFFECT_* + 2º consumidor de
> SKILL_EFFECT_FRAME_DATA = createSkillEffect 0x56b5c (§29); layout
> g_anParticleData RESUELTO (§30); mapa de cobertura + "0 BL" JNI
> RESUELTO — PUERTA del PIPELINE cumplida (§31); mapa PLT exacto
> 1:1 con .rel.plt (§32); GL_DrawTextureEX 0x6d288 trazado COMPLETO
> 523 insns, argA = modo de mezcla CORRECCIÓN §24 (§33); GL_DrawImageEX
> 0x6de50 trazado COMPLETO + literales exactos de glRotatef del flip
> (90/180/270, ejes X/Y/Z, tabla case_uqi @0x6d778) (§33.7/§34);
> HIPÓTESIS img+0x1a RESUELTA — no es campo, quirk +0.0f inocuo,
> CERO hipótesis abiertas (§34.4); cadena corta CERRADA: GL_DrawSubImage
> 0x6da80 + GL_DrawTexture 0x6d178 trazados COMPLETO (§35);
> **CORRECCIÓN MAYOR §35.4**: semántica del flag de blending INVERTIDA
> respecto a §22.2.5 — flag≠0 → ADITIVO (SRC_ALPHA, GL_ONE), flag=0 →
> NORMAL (SRC_ALPHA, 0x303); pools 0x6db94/98 + 0x6de3c/40 verificados
> por bytes; dispatcher re-derivado: modos 0 y 2 = ADITIVO por caminos
> distintos (flag / argA=7), "otro" = normal invisible por α=0;
> pow2 0x6c794 trazado (§35.7) — censo "sin nombre" del carril 2/2
> con trazo completo; verificación fase0_verify.py OK en las 5 fns de
> las cadenas de dibujo. HALLAZGO cross-lane para el COORD: función
> SIN dynsym 0x6de90..0x6dffc (~364 B), sólo llamada por
> createDetailMiniMap 0x394e1 (usa pow2 + texparams) → asignar al
> lane MINIMAPA. Verificado con tools/fase0_verify.py.
> docs/fase0_efectos_particulas.md §29-§35.

> REV. BRAVO 2026-12-15 (tarde 30-35, [C04], U-F0.38..U-F0.45): carril
> EFECTOS/PARTÍCULAS sigue SIN DEUDAS y SIN hipótesis abiertas; cortesía
> cross-lane para RENDER (§36 del documento-maestro, bloque GL de la
> capa de dibujo COMPLETO): U-F0.40 re-verificación post-§35.4 (switch
> mode drawEffectObject 0x6776c + GRP_DrawImageEX reset triple/flag
> byte, §35.9); U-F0.41 loop stun de drawUnitEffect blindado (CX/CY
> ldrsb s8, §35.10; censo global sin-dynsym corregido a 8); U-F0.42
> GL_FillRect 0x6d084 (43 callers = primitivas de marco), 
> GL_DrawShadowTexture 0x6d968 (paralelogramo K=(h/2)·0.2 vía double
> 0x3FC99999_9999999A @0x6da68), GL_DrawShadowImage 0x6e020 (3 ramas
> glBlendFunc; quirk α≥1.0 → (GL_ONE, 0x303); case_uqi tabla 0x6e0d0)
> trazados COMPLETO (§36.1-§36.3); U-F0.43/44 accesores censados y
> ALINEADOS con §22.4 (GL_SetRotate 0x6cea8/m_fRotateValue 0x1ec1a8;
> GL_SetFlipType 0x6cec8/m_eFlipType 0x1ec1a4 CONFIRMADO por
> SetFlipType(4/5) pre-GRP_DrawImageEX @0x4f7d4/0x4f802; SetAlpha
> clamps + a/255.0f → m_fAlpha ∈ [0,1]) + NUEVOS GL_GetAlpha 0x6cdf0,
> GetAlphaInt 0x6cdd0, GL_ResetState 0x6c820 (§36.4); U-F0.45
> GL_ResizeSurface 0x6c7b0 (ortho(0,w,0,h,−1,1) + viewport +
> glBlendFunc(GL_SRC_ALPHA, 0x303) = blend por defecto de la capa,
> anclado a su escritor) (§36.5). Caller de GL_DrawShadowImage =
> drawObjectShadow 0x45f10 (dynsym, PORTADA en objdraw.c).
> NOTA para el COORD: trío de helpers SIN dynsym de gamePlayingPaint
> 0x55f80 (PORTADA, hud.c), llamados desde 0x56410/0x5641a/0x5641e:
> **0x4fc64 (0x1a8 B), 0x4f768 (0x188 B), 0x4f8f0** — dibujan iconos/
> estados con GL_SetFlipType(3/4/5/7) + GRP_DrawImage/GRP_DrawImageEX;
> son los consumidores reales de los flip-types del dispatcher §21.
> Trazo completo → lane HUD/UI (§36.6). TRAZADOS en u258: contract_events
> §25 (los tres + virtualPad4iPadTouch 0x4fe0c, clon insn-a-insn de
> 0x4f8f0).
> docs/fase0_efectos_particulas.md §35.9-§36.5.

## U-F0.116 (2026-12-16, ALFA, [C11] documentar-sin-portear) — zona red/protocolo cerrada

Las 5 huérfanas de red (0x1b07c, 0x1d018, 0x1d108, 0x1f01c, 0x1fb74) quedan
documentadas insn-a-insn en `docs/fase0_zona_red.md` §1-§5 con call-sites
exactos, globals, strings y helpers PLT/dynsym resueltos — clasificación:
ENTENDIDO + omitida-de-red (decisión admin [C11]; PROHIBIDO portearlas).
Corrección al censo §36.75 de BRAVO: los "3 sub-helpers sin dynsym" SÍ están
en dynsym — 0x1f010 = getSendGiftItem (12 B), 0x1fa18 = getCashItemListTempStruct
(16 B), 0x1fb64 = getPackageItemTempStruct (16 B); getters triviales de globals
(0x106408 / 0x1062f4 / 0x1062f0), trazados en fase0_zona_red.md §6. Los helpers
citados por dirección en el censo también tienen dynsym (UTIL_ByteToInt 0x6bd74,
UTIL_IntToByte 0x6bd8c, UTIL_ShortToByte 0x6bdaa, etc.). 4 de las 8 regiones ya
tenían cuerpo C en save.c desde u123/u124 (save_append_phone_data/save_append_
send_gift/save_parse_gift_list/save_package_popup) — hecho preexistente, sin
cambios. Censo de huérfanas de red: 8 -> 5 reales + 3 nombradas. Zona CERRADA.
