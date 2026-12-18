# Matriz de verificación ASM por función — Fase 0

Metodología del admin (2026-12-12): comprobar que cada lógica portada
corresponde a su contraparte en ASM. Este doc cruza el inventario
(`ia-read/SUBSISTEMAS.md`, 1492 funciones) con el port (`port/src/`)
y los goldens (`tests/`). Generado por `tools/gen_matriz_asm.py`
(no editar a mano: regenerar).


Leyenda de verificación:
- `1:1+golden`: dirección (ELF/Ghidra) o símbolo C citado en tests/
  (goldens .py y drivers .c). 
  (golden espejo). La evidencia asm 1:1 de la unidad vive en el cuerpo
  del commit de la unidad y en docs/contract_*.md.
- `1:1`: portada y citada en port/src; sin golden directo detectado
  (auditoría pendiente, anotada como tal; no es deuda del port).
- `FALTANTE` / `OMITIDA (red)` / `no aplica`: sin contraparte portada;
  detalle fila a fila en SUBSISTEMAS.md. Lista cerrada de omitidas al final.


## Resumen por subsistema

| Subsistema | Portadas | Con golden | Sin golden | Faltantes | Omitidas (red) |
|---|---:|---:|---:|---:|---:|
| FORJA | 18 | 18 | 0 | 0 | 0 |
| TIENDA/ALQUIMIA/CRAFT | 46 | 45 | 1 | 0 | 0 |
| SAVE/LOAD/DATOS | 49 | 46 | 3 | 0 | 2 |
| COMBATE/SKILLS | 112 | 108 | 4 | 0 | 0 |
| BOSS | 14 | 14 | 0 | 0 | 0 |
| BUFFS | 17 | 17 | 0 | 0 | 0 |
| EFECTOS/PARTICULAS | 45 | 40 | 5 | 0 | 0 |
| UNIDADES/PROGRESION | 117 | 117 | 0 | 0 | 0 |
| ITEMS (DB/INTERFAZ) | 31 | 31 | 0 | 0 | 0 |
| INVENTARIO/EQUIPO | 42 | 40 | 2 | 0 | 0 |
| QUICKSLOTS | 3 | 3 | 0 | 0 | 0 |
| EVENTOS/CUTSCENE/DIALOGO/QUEST | 39 | 39 | 0 | 0 | 0 |
| MAPA/MOVIMIENTO/NPC/CAMARA | 27 | 26 | 1 | 0 | 0 |
| PAPERDOLL/OBJETOS ESCENA | 63 | 31 | 32 | 0 | 0 |
| HUD/UI COMUN | 38 | 38 | 0 | 0 | 0 |
| INPUT (TOUCH/KEY/PAD) | 8 | 8 | 0 | 0 | 0 |
| LOOP PRINCIPAL/JUEGO | 28 | 20 | 8 | 0 | 0 |
| BOOT/MENU/FLUJO | 11 | 5 | 6 | 0 | 0 |
| AUDIO/VIBRACION | 11 | 8 | 3 | 0 | 0 |
| TEXTO/FUENTE | 9 | 9 | 0 | 0 | 0 |
| EMOTICONES | 3 | 3 | 0 | 0 | 0 |
| MASCOTAS (PET) | 3 | 3 | 0 | 0 | 0 |
| CARGA/GESTION IMAGENES | 4 | 3 | 1 | 0 | 0 |
| RENDER GL/GRP (middleware) | 38 | 31 | 7 | 0 | 0 |
| PUENTE JNI/ANDROID | 2 | 0 | 2 | 0 | 0 |
| FORMATOS/MIDDLEWARE | 7 | 6 | 1 | 0 | 0 |
| LIBC/COMPILADOR | 29 | 25 | 4 | 0 | 0 |
| PLATAFORMA/PANTALLA | 5 | 5 | 0 | 0 | 0 |
| UTIL/LOCALIZACION | 12 | 12 | 0 | 0 | 0 |
| RED/CASH-OMITIDA (decision Ansmoun) | 0 | 0 | 0 | 0 | 165 |
| OTROS | 3 | 3 | 0 | 0 | 0 |
| **TOTAL** | **834** | **754** | **80** | | **167** |

## Detalle (funciones PORTADA, matriz completa)


### FORJA

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x382ec | 0x482ec | `drawForgeCrystalCraft` | main.c, shop.c, shop.h | 1:1+golden | shop_fcdraw_test.py |
| 0x389c8 | 0x489c8 | `drawForgeEquipCraft` | main.c, shop.c, shop.h | 1:1+golden | shop_fedraw_test.py |
| 0x41504 | 0x51504 | `drawForgeInchant` | main.c, shop.c (`shop_draw_forge_inchant`), shop.h | 1:1+golden | shop_dinchant_test.py |
| 0x411b8 | 0x511b8 | `drawForgeMelting` | main.c, shop.c (`shop_draw_forge_melting`), shop.h | 1:1+golden | shop_dmelting_test.py |
| 0x41a2c | 0x51a2c | `drawForgeSoketting` | main.c, shop.c (`shop_draw_forge_soketting`), shop.h | 1:1+golden | shop_dsketting_test.py |
| 0x38720 | 0x48720 | `forgeCrystalCraftKey` | main.c, shop.c, shop.h | 1:1+golden | shop_fckey_test.py |
| 0x3883c | 0x4883c | `forgeCrystalCraftTouch` | main.c, shop.c, shop.h | 1:1+golden | shop_fctouch_test.py |
| 0x37d68 | 0x47d68 | `forgeEnchantKey` | main.c, shop.c (`shop_forge_enchant_key`), shop.h | 1:1+golden | shop_enckey_test.py |
| 0x37f40 | 0x47f40 | `forgeEnchantTouch` | main.c, shop.c (`shop_forge_enchant_touch`), shop.h | 1:1+golden | shop_enctouch_test.py |
| 0x38e5c | 0x48e5c | `forgeEquipCraftKey` | main.c, shop.c, shop.h | 1:1+golden | shop_fekey_test.py |
| 0x38f90 | 0x48f90 | `forgeEquipCraftTouch` | main.c, shop.c, shop.h | 1:1+golden | shop_fetouch_test.py |
| 0x39130 | 0x49130 | `forgeMeltingKey` | main.c, shop.c (`shop_forge_melting_key`), shop.h | 1:1+golden | shop_mkey_test.py |
| 0x391fc | 0x491fc | `forgeMeltingTouch` | main.c, shop.c (`shop_forge_melting_touch`), shop.h | 1:1+golden | shop_mkey_test.py, shop_mtouch_test.py |
| 0x38138 | 0x48138 | `forgeSokettingKey` | main.c, shop.c (`shop_forge_soketting_key`), shop.h | 1:1+golden | shop_skey_test.py |
| 0x381fc | 0x481fc | `forgeSokettingTouch` | main.c, shop.c (`shop_forge_soketting_touch`), shop.h | 1:1+golden | shop_stouch_test.py |
| 0x65bf8 | 0x75bf8 | `getMeltingResultRate` | main.c, shop.c (`shop_get_melting_result_rate`), shop.h | 1:1+golden | shop_dmelting_test.py, shop_melrate_test.py |
| 0x65d04 | 0x75d04 | `getMeltingResutItemId` | main.c, shop.c (`shop_get_melting_result_item_id`), shop.h | 1:1+golden | shop_dmelting_test.py, shop_melrate_test.py |
| 0x41d30 | 0x51d30 | `handleForge` | main.c, shop.c (`shop_handle_forge`), shop.h | 1:1+golden | shop_hforge_test.py |

### TIENDA/ALQUIMIA/CRAFT

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x2c068 | 0x3c068 | `buyMultiItemPopupKey` | shop.c, shop.h | 1:1+golden | shop_bmkey_test.py |
| 0x2c2e8 | 0x3c2e8 | `buyMultiItemPopupTouch` | shop.c, shop.h | 1:1+golden | shop_bmkey_test.py, shop_bmtouch_test.py |
| 0x283b0 | 0x383b0 | `checkCraftAlchemy` | main.c, shop.c, shop.h | 1:1+golden | shop_alchemy_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py |
| 0x2834c | 0x3834c | `checkCraftCrystal` | main.c, shop.c, shop.h | 1:1+golden | ingamemenu_test.py, shop_crystal_test.py, shop_fcdraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py |
| 0x2b274 | 0x3b274 | `craftItemPopupKey` | main.c, shop.c, shop.h | 1:1+golden | shop_cikey_test.py, shop_hforge_test.py |
| 0x28344 | 0x38344 | `craftItemPopupTouch` | main.c, shop.c, shop.h | 1:1+golden | shop_cikey_test.py |
| 0x2b7d0 | 0x3b7d0 | `crystalEquipPopupSelect` | main.c, shop.c (`shop_crystal_equip_popup_select`), shop.h | 1:1+golden | shop_a2_test.py |
| 0x2ae4c | 0x3ae4c | `crystalEqupInvenQuestionPopupKey` | main.c, shop.c (`shop_crystal_equip_inven_question_popup_key`), shop.h | 1:1+golden | shop_a2_test.py |
| 0x2ad0c | 0x3ad0c | `crystalEqupInvenQuestionPopupTouch` | main.c, shop.c (`shop_crystal_equip_inven_question_popup_touch`), shop.h | 1:1+golden | shop_a2_test.py |
| 0x2b754 | 0x3b754 | `crystalExtractSelect` | main.c, shop.c (`shop_crystal_extract_select`), shop.h | 1:1+golden | shop_a2_test.py |
| 0x2884c | 0x3884c | `drawBuyMultiItemPopup` | shop.c (shop_draw_buy_multi, u104), shop.h, tests/shop_bmdraw_test.py | 1:1+golden | shop_bmdraw_test.py, shop_okdraw_test.py |
| 0x2f684 | 0x3f684 | `drawCraftCrystalPopup` | main.c, shop.c, shop.h | 1:1+golden | shop_ccpop_test.py, shop_cipop_test.py |
| 0x2f864 | 0x3f864 | `drawCraftItemPopup` | main.c, shop.c, shop.h | 1:1+golden | shop_cipop_test.py |
| 0x2f5bc | 0x3f5bc | `drawItemSimpleInfoUsingItemIdForCraft` | main.c, shop.c, shop.h | 1:1+golden | shop_ccpop_test.py, shop_cipop_test.py, shop_dic_test.py |
| 0x285dc | 0x385dc | `drawSellMultiItemPopup` | shop.c (`shop_draw_sell_multi`, u103), shop.h, tests/shop_seldraw_test.py | 1:1+golden | shop_bmdraw_test.py, shop_popup_test.py, shop_seldraw_test.py |
| 0x36928 | 0x46928 | `drawShop` | main.c, shop.c, shop.h | 1:1+golden | shop_draw_test.py, shop_inv_test.py |
| 0x36304 | 0x46304 | `drawShopInventory` | main.c, shop.c, shop.h | 1:1+golden | shop_draw_test.py, shop_inv_test.py |
| 0x3fe44 | 0x4fe44 | `gemShopTouch` | main.c, shop.c (`shop_gem_shop_touch`), shop.h | 1:1+golden | shop_a2_test.py |
| 0x284bc | 0x384bc | `getCheckCraftAlchemy` | main.c, shop.c, shop.h | 1:1+golden | shop_alchemy_test.py, shop_fedraw_test.py |
| 0x283a0 | 0x383a0 | `getCheckCraftCrystal` | main.c, shop.c, shop.h | 1:1+golden | shop_crystal_test.py, shop_fcdraw_test.py, shop_hforge_test.py |
| 0x6436c | 0x7436c | `getCrystalSocketCount` | main.c, shop.c (`shop_get_crystal_socket_count`), shop.h | 1:1+golden | inven_gil_test.py, shop_a2_test.py |
| 0x65dd0 | 0x75dd0 | `getItemIdInShop` | main.c, shop.c (`shop_get_item_id_in_shop`), shop.h | 1:1+golden | shop_a2_test.py, shop_sis_golden.c, shop_sis_test.py |
| 0x63b4c | 0x73b4c | `getItemSellPrice` | item.c, item.h, main.c … | 1:1+golden | item_test.py, shop_bmdraw_test.py, shop_draw_test.py, shop_popup_test.py, shop_seldraw_test.py, shop_smkey_test.py, shop_smtouch_test.py |
| 0x37b5c | 0x47b5c | `handleShopPopup` | main.c, shop.c, shop.h | 1:1+golden | shop_popup_test.py, shop_rmitem_test.py |
| 0x65004 | 0x75004 | `initUsingCrystalSlotInfo` | main.c, shop.c (`shop_init_using_crystal_slot_info`), shop.h | 1:1+golden | shop_a2_test.py |
| 0x64fc0 | 0x74fc0 | `isRecipeAll` | main.c, shop.c (`shop_is_recipe_all`), shop.h | 1:1+golden | event_test.py, shop_a2_test.py |
| 0x654dc | 0x754dc | `moveItemShopToInven` | shop.c (shop_move_item_shop_to_inven, u106), shop.h, inventory.c/h (inven_find_empty exportada), main.c (op shop mvitem + popup mvfail), tests/shop_mvitem_test.py | 1:1+golden | inven_mst_test.py, shop_mvitem_test.py, shop_popup_test.py |
| 0x62840 | 0x72840 | `removeShopItem` | shop.c (shop_remove_shop_item, u105), shop.h, tests/shop_rmitem_test.py | 1:1+golden | inven_stash_test.py, shop_rmitem_test.py |
| 0x2bd24 | 0x3bd24 | `sellMultiItemPopupKey` | shop.c, shop.h | 1:1+golden | shop_smkey_test.py, shop_smtouch_test.py |
| 0x2be84 | 0x3be84 | `sellMultiItemPopupTouch` | shop.c, shop.h | 1:1+golden | shop_smtouch_test.py |
| 0x65f00 | 0x75f00 | `shopItemReset` | main.c, shop.c (`shop_item_reset`), shop.h | 1:1+golden | shop_a2_test.py, shop_sis_golden.c |
| 0x65f80 | 0x75f80 | `shopItemSet` | hud.c, levelup.h, zone.c … | 1:1+golden | shop_sis_golden.c, shop_sis_test.py |
| 0x36f00 | 0x46f00 | `shopKey` | main.c, shop.c, shop.h | 1:1+golden | shop_popup_test.py, shop_test.py |
| 0x37510 | 0x47510 | `shopTouch` | main.c, shop.c, shop.h | 1:1+golden | shop_a2_test.py, shop_popup_test.py, shop_touch_test.py |
| 0x2cbb0 | 0x3cbb0 | `changeInGameMenu` | ingamemenu.c, ingamemenu.h, main.c … | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, inven_usi_test.py, opttouch_golden.c, opttouch_test.py, shop_enckey_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_skey_test.py, shop_stouch_test.py |
| 0x2fc08 | 0x3fc08 | `drawInGameMenuCharInfo` | levelup.h | 1:1 | - |
| 0x30738 | 0x40738 | `inGameMenuCharInfoKey` | ingamemenu.c, ingamemenu.h, main.c … | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x30918 | 0x40918 | `inGameMenuCharInfoTouch` | ingamemenu.c, ingamemenu.h, main.c | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x36194 | 0x46194 | `inGameMenuHelpKey` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x36218 | 0x46218 | `inGameMenuHelpTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x3d09c | 0x4d09c | `inGameMenuLostMemoryKey` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_test.py |
| 0x3d1b4 | 0x4d1b4 | `inGameMenuLostMemoryTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_test.py |
| 0x3b5c8 | 0x4b5c8 | `inGameMenuSelectKey` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x3b7dc | 0x4b7dc | `inGameMenuSelectTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x34648 | 0x44648 | `inGameMenuSetSystemKey` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_test.py |
| 0x3459c | 0x4459c | `inGameMenuSetSystemTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_test.py |

### SAVE/LOAD/DATOS

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x6b030 | 0x7b030 | `MyReadFile` | save.c save_my_read_file; si len!=0 @0x6b034-6: dst[i]=(base+off)[i] @0x6b03a-44, cursor+=len @0x6b046-4a, return len @0x6b04c; port usa intptr_t* (adaptación 32→64) | 1:1+golden | save_datakey_test.py, u121_datakey_golden.c |
| 0x34614 | 0x44614 | `canISave` | zone.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, save_golden.c, save_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_mkey_test.py, shop_skey_test.py, useslot_golden.c, useslot_test.py |
| 0x606d4 | 0x706d4 | `checkSaveFile` | save.c, save.h | 1:1+golden | save_checkfile_test.py, save_golden.c, save_test.py, u120_checkfile_golden.c |
| 0x4d4a0 | 0x5d4a0 | `decapData` | save.c, save.h | 1:1+golden | gemwrite_test.py, save_golden.c, save_test.py |
| 0x6e878 | 0x7e878 | `decodeDataWithKey` | save.c save_decode_data_with_key; par XOR: klen=strlen PLT 0x1acf8 @0x6e886, buf[i]^=key[k] @0x6e88e-a6, reset k=0 @0x6e88e-a4 (subs/sbcs/rsbs/ands); sin callers bl | 1:1+golden | save_datakey_test.py, u121_datakey_golden.c |
| 0x6b050 | 0x7b050 | `decodeLZMAImage` | save.c save_decode_lzma_image: en el binario es stub vacio, bx lr @0x6b050 (2 bytes) y SIN callers bl en .text 0x1ad00..0x6f000 (escaneo encodings BL); no-op 1:1; el binario gana sobre el nombre del catalogo | 1:1+golden | save_lzma_test.py, u122_lzma_golden.c |
| 0x2944c | 0x3944c | `drawOptionData` | grp.c, grp.h, optionsmenu.c … | 1:1 | - |
| 0x4cd5c | 0x5cd5c | `encapData` | save.c, save.h | 1:1+golden | save_golden.c, save_test.py |
| 0x6e7bc | 0x7e7bc | `encodeDataWithKey` | save.c save_encode_data_with_key; klen=strlen PLT 0x1acf8 @0x6e7ca, buf[i]^=key[k] @0x6e7d2-ea, reset k=0 solo si k==klen (subs/sbcs/rsbs/ands @0x6e7dc-e4); golden tests/u121_datakey_golden.c | 1:1+golden | save_datakey_test.py, u121_datakey_golden.c |
| 0x45d30 | 0x55d30 | `getArrayDataLength` | enemyai.h, paperdoll.c, rayapp.c | 1:1+golden | gadl_test.py |
| 0x6392c | 0x7392c | `getItemListFromData` | shop.c, shop.h, main.c (u115) | 1:1+golden | inven_ilist_test.py |
| 0x63124 | 0x73124 | `getItemUseDataIdx` | inventory.c, inventory.h, main.c | 1:1+golden | inven_udata_test.py, inven_usi_test.py |
| 0x22840 | 0x32840 | `getLoadType` | save.c, save.h | 1:1+golden | bootload_test.py, save_checkfile_test.py, u120_checkfile_golden.c |
| 0x6b3a0 | 0x7b3a0 | `getStartDataP` | save.c save_get_start_data_p: return *(void**)0x79e2c @0x6b3a4; callers bl 0x29f9e/0x29faa | 1:1+golden | save_datakey_test.py, u121_datakey_golden.c |
| 0x21360 | 0x31360 | `handleReadData` | save.c, save.h | 1:1+golden | save_readdata_test.py, u124_readdata_golden.c |
| 0x60288 | 0x70288 | `loadBaseImg` | boot.c | 1:1+golden | bootload_test.py, loadstatus_test.py |
| 0x4d9b0 | 0x5d9b0 | `loadData` | zone.c, zone.h | 1:1+golden | inven_rsum_test.py, save_golden.c, save_test.py, setnewunitanditem_test.py, u116_wlong_golden.c, u117_joypad_golden.c, u118_list_golden.c, u119_recovery_golden.c, u120_checkfile_golden.c, u121_datakey_golden.c, u122_lzma_golden.c, u123_packet_golden.c |
| 0x2b580 | 0x3b580 | `loadGameKey` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_test.py |
| 0x606a0 | 0x706a0 | `loadGamePlayingImgs` | zone.c, zone.h | 1:1+golden | lgpi_golden.c, lgpi_test.py, updategameplaying_jt_test.py |
| 0x2b39c | 0x3b39c | `loadGameTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_test.py |
| 0x49e30 | 0x59e30 | `loadJoypadFromFile` | save.c `save_load_joypad_from_file` (u117) | 1:1+golden | save_joypad_test.py, u117_joypad_golden.c, zonefree_golden.c, zonefree_test.py |
| 0x49acc | 0x59acc | `loadList` | save.c `save_load_list` (u118) | 1:1+golden | bootload_test.py, save_list_test.py, u118_list_golden.c |
| 0x5922c | 0x6922c | `loadMyBoots` | paperdoll.c `paperdoll_load_my_boots` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | REVISAR-CITA | - |
| 0x60354 | 0x70354 | `loadOpenImgs` | boot.c, openimgs.h | 1:1+golden | bootload_test.py |
| 0x4f0d4 | 0x5f0d4 | `loadOption` | settings.c, settings.h | 1:1+golden | bootload_test.py, save_golden.c, save_test.py |
| 0x603cc | 0x703cc | `loadPlayingImgs` | hud.h, objdraw.c | 1:1+golden | gpi_test.py, lgpi_golden.c, loadimgs_test.py, objdraw_test.py |
| 0x23358 | 0x33358 | `loadTile` | map.c, map.h, zone.c … | 1:1+golden | move_test.py, updategameplaying_jt_test.py |
| 0x20914 | 0x30914 | `makeDataPacket` | save.c, save.h | 1:1+golden | save_packet_test.py, save_readdata_test.py, u123_packet_golden.c, u124_readdata_golden.c |
| 0x1d42c | 0x2d42c | `makeRecoverySaveData` | save.c, save.h | 1:1+golden | save_readdata_test.py, save_recovery_test.py, u119_recovery_golden.c |
| 0x2d660 | 0x3d660 | `optionDataKey` | optionsmenu.c, optionsmenu.h, rayapp.c | 1:1 | - |
| 0x2d7e8 | 0x3d7e8 | `optionDataTouch` | optiontouch.c, optiontouch.h | 1:1+golden | opttouch_golden.c, opttouch_test.py |
| 0x49c38 | 0x59c38 | `readDataBoolean` | save.c `save_read_data_boolean` (entrada STALE: ya estaba portada, verificado u116) | 1:1+golden | save_test.py |
| 0x49a2c | 0x59a2c | `readDataByte` | dialog.c, dialog.h, map.h | 1:1+golden | save_test.py |
| 0x49a94 | 0x59a94 | `readDataInt` | save.c `save_read_data_int` (entrada STALE: ya estaba portada, verificado u116) | 1:1+golden | save_joypad_test.py, save_list_test.py, save_test.py |
| 0x637e4 | 0x737e4 | `readDataItem` | save.c `save_read_data_item` (entrada STALE: ya estaba portada, verificado u115) | 1:1+golden | save_golden.c, save_test.py |
| 0x49a50 | 0x59a50 | `readDataShort` | cutscene.c, cutscene.h, dialog.c … | 1:1+golden | cutscene_test.py, save_test.py |
| 0x4cfb8 | 0x5cfb8 | `saveData` | zone.h | 1:1+golden | save_golden.c, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, u119_recovery_golden.c |
| 0x49d3c | 0x59d3c | `saveJoypad2File` | save.c `save_save_joypad_2_file` (u117) | 1:1+golden | save_joypad_test.py, u117_joypad_golden.c, zone_dmenu_test.py, zonefree_test.py |
| 0x494b4 | 0x594b4 | `saveList` | zone.h | 1:1+golden | save_list_test.py, save_readdata_test.py, u118_list_golden.c |
| 0x49914 | 0x59914 | `saveOption` | optionsmenu.c, optionsmenu.h, rayapp.c … | 1:1+golden | save_golden.c, save_test.py |
| 0x22884 | 0x32884 | `setLoadType` | boot.c, rayapp.c, selecthero.c … | 1:1+golden | bootconfirm_test.py, bootload_test.py, bootlogo_test.py, ingamemenu_test.py, selecthero_test.py |
| 0x1d37c | 0x2d37c | `setSendSaveData` | save.c, save.h | 1:1+golden | save_packet_test.py, save_recovery_test.py, u119_recovery_golden.c |
| 0x22b90 | 0x32b90 | `updateLoad` | boot.c, boot.h | 1:1+golden | bootconfirm_test.py, bootload_test.py, bootlogo_test.py |
| 0x498ec | 0x598ec | `writeDataBoolean` | save.c `save_write_data_boolean` (entrada STALE: ya estaba portada, verificado u116) | 1:1+golden | save_golden.c, save_test.py |
| 0x49404 | 0x59404 | `writeDataByte` | save.c `save_write_data_byte` (entrada STALE: ya estaba portada, verificado u116) | 1:1+golden | save_golden.c, save_test.py |
| 0x49470 | 0x59470 | `writeDataInt` | settings.h | 1:1+golden | save_golden.c, save_joypad_test.py, save_test.py |
| 0x6370c | 0x7370c | `writeDataItem` | save.c `save_write_data_item` (entrada STALE: ya estaba portada, verificado u115) | 1:1+golden | save_golden.c, save_test.py |
| 0x496b8 | 0x596b8 | `writeDataLong` | save.c `save_write_data_long` (u116) | 1:1+golden | save_wlong_test.py, u116_wlong_golden.c |
| 0x49428 | 0x59428 | `writeDataShort` | save.c `save_write_data_short` (entrada STALE: ya estaba portada, verificado u116) | 1:1+golden | save_golden.c, save_test.py |

### COMBATE/SKILLS

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x54070 | 0x64070 | `ACTION_ATTACK_commonAct` | combat.c, combat.h, enemyai.h … | 1:1+golden | attack_test.py, combo_test.py |
| 0x5afa4 | 0x6afa4 | `addHit` | combat.c, combat.h, main.c | 1:1+golden | attack_test.py |
| 0x531bc | 0x631bc | `attackEnemyInCircle` | combat.c (walk + skillHit/normalHit + fly), combat.h, main.c (op aec) | 1:1+golden | combo_test.py, inven_usi_test.py |
| 0x532e0 | 0x632e0 | `attackEnemyInRect` | combat.c (walk + skillHit/normalHit + fly), combat.h, main.c (op aer) | 1:1+golden | combo_test.py |
| 0x57418 | 0x67418 | `attackEnemyUsingSkill` | combat.c (req + mult dir_tbl + setHitNewPos + search/skillHit + fly; area via rect/circle), combat.h, main.c (op aeu) | 1:1+golden | attack_test.py, combo_test.py |
| 0x32d48 | 0x42d48 | `bladeSimpleInfoTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py |
| 0x47734 | 0x57734 | `canBossDamage` | combat.c, combat.h | 1:1+golden | attack_test.py |
| 0x4f440 | 0x5f440 | `checkCanUseSkillMap` | skill.c, skill.h | 1:1+golden | skill_test.py, so_cu, useslot_golden.c, useslot_test.py |
| 0x29974 | 0x39974 | `checkRegistQuickSlotSkill` | inventory.c, inventory.h (u543, §2.1) | 1:1+golden | bladeinfo_test.py, quickslot_test.py |
| 0x4b87c | 0x5b87c | `checkSpecialComboKey` | combat.c, combat.h, main.c | 1:1+golden | combo_test.py |
| 0x4b494 | 0x5b494 | `clearMissile` | skill.c, skill.h | 1:1+golden | clrui_test.py, skill_test.py |
| 0x22fec | 0x32fec | `createAttackEffect` | combat.c (tablas 0x89444/0x89448/0x8944c + hooks effect), combat.h, main.c (op cae) | 1:1+golden | combo_test.py |
| 0x6b8b8 | 0x7b8b8 | `createSkillObject` | skill.c, skill.h, main.c | 1:1+golden-ind | skeff_case("boom"* |
| 0x48c50 | 0x58c50 | `drawCriticalPrint` | combat.c, combat.h (u544, §5.2 con 4 correcciones) | 1:1+golden | critprint_golden.c, critprint_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x467c8 | 0x567c8 | `drawDamagePrint` | combat.c, combat.h (u545, §5.1 con 6 correcciones) | 1:1+golden | dmgprint_golden.c, dmgprint_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x475e0 | 0x575e0 | `elementDamage` | combat.c, combat.h | 1:1+golden | attack_test.py, combatimgs_golden.c, combatimgs_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x604d0 | 0x704d0 | `freeCombatEffectImgs` | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py | 1:1+golden | combatimgs_test.py, freeimgs_golden.c |
| 0x60638 | 0x70638 | `freeSkillIconImgs` | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py | 1:1+golden | combatimgs_test.py, freeimgs_golden.c |
| 0x32c9c | 0x42c9c | `bladeSimpleInfoKey` | blade.c (blade_info_blade_simple_info_key, u-BM5.83; golden tests/bladeinfo_test.py; stride 4 del bladePoints (idx*4) y gate lvl > 1 verificados) | 1:1+golden | bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py |
| 0x32d48 | 0x42d48 | `bladeSimpleInfoTouch` | blade.c (blade_info_blade_simple_info_touch, u-BM5.83; golden tests/bladeinfo_test.py; rect (0x136, SCRHEIGHT-0x41, 0x64, 0x23) confirmado) | 1:1+golden | bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py |
| 0x5caa0 | 0x6caa0 | `callBossReadyAttackEffect` | boss.c (boss_call_ready_attack_effect, u-BM5.88; golden tests/bossready_test.py; getBossDataValue vía port real boss_data_value con fase *(0x79c80); ramas 0x23/0x24 con flags 0/1 y offsets +0x3c/-0x3c/-0x73; total pedido ANTES de ajustar y) | 1:1+golden | bossready_boss_golden.c, bossready_boss_test.py, bossready_golden.c, bossready_test.py |
| 0x47734 | 0x57734 | `canBossDamage` | combat.c, combat.h | 1:1+golden | attack_test.py |
| 0x4f440 | 0x5f440 | `checkCanUseSkillMap` | skill.c, skill.h | 1:1+golden | skill_test.py, so_cu, useslot_golden.c, useslot_test.py |
| 0x29974 | 0x39974 | `checkRegistQuickSlotSkill` | blade.c (blade_info_check_regist_quickslot_skill, u-BM5.83; golden tests/bladeinfo_test.py; tabla *(0x795c4) filas 0xa, tipo s8 + id s16 @2) | 1:1+golden | bladeinfo_test.py, quickslot_test.py |
| 0x4b87c | 0x5b87c | `checkSpecialComboKey` | combat.c, combat.h, main.c | 1:1+golden | combo_test.py |
| 0x4b494 | 0x5b494 | `clearMissile` | skill.c, skill.h | 1:1+golden | clrui_test.py, skill_test.py |
| 0x22fec | 0x32fec | `createAttackEffect` | combat.c (tablas 0x89444/0x89448/0x8944c + hooks effect), combat.h, main.c (op cae) | 1:1+golden | combo_test.py |
| 0x56b5c | 0x66b5c | `createSkillEffect` | combat.c (combat_create_skill_effect, u-BM5.87; golden tests/skillfx_test.py; gates 0x7b/0x7c con bit0 de unit[0xc] en condiciones OPUESTAS; dur = (s16)hit_data[skill*9] - f si (s8)moving <= 1, si no effectTotalFrame; skipMakeEffect port real; contador unit[0x30] con wrap 9->1, store en unit+(cnt+0xc)*4+4) | 1:1+golden | alert_test.py, attack_test.py, blade_test.py, bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, boss_test.py, bossevt_golden.c, bossevt_test.py, bossready_boss_test.py, bossready_golden.c, bossready_test.py, bosstgt_golden.c, bosstgt_test.py, buffs_golden.c, buffs_test.py, camera_test.py, change_test.py, cluster12_test.py, combatimgs_test.py, combo_test.py, costume_golden.c, costume_test.py, createnewunitimage_golden.c, createnewunitimage_test.py, critprint_golden.c, critprint_test.py, cutscene_run_test.py, defmode_test.py, dlgkey_golden.c, dlgkey_test.py, dmgprint_test.py, drop_golden.c, drop_test.py, dropaloot_golden.c, dropaloot_test.py, dropdrawitem_test.py, droplot_golden.c, effectimg_test.py, effectobj_golden.c, effectobj_test.py, effectstate_test.py, equipgrp_test.py, event_test.py, eventtime_golden.c, eventtime_test.py, fieldunits_test.py, frame_test.py, frametint_test.py, freemy_test.py, gemwrite_test.py, grenadedraw_golden.c, grenadedraw_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_golden.c, grenadewtype_test.py, herochs_golden.c, herochs_test.py, hud_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_golden.c, ingamemenu_test.py, inven_cqin_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, item_set_test.py, itemlevel_golden.c, itemlevel_test.py, itemselectpopup_test.py, keyevt_golden.c, keyevt_test.py, keyinfo_golden.c, kill_golden.c, kill_test.py, loadmy_test.py, loadstatus_test.py, misc283_test.py, missiledraw_golden.c, missiledraw_test.py, mystat_test.py, npc_test.py, objanchor_test.py, opttouch_test.py, particle_update_test.py, plusability_golden.c, plusability_test.py, popup_golden.c, popup_test.py, popupdraw_test.py, quest_golden.c, quest_test.py, questbook_golden.c, questbook_test.py, questbookui_golden.c, questbookui_test.py, questemoti_golden.c, questemoti_test.py, question_test.py, questionpopup_test.py, questmenu_test.py, quickslot_test.py, raydlgcsi_test.py, raydlgdlg_test.py, removeunitfromgroup_test.py, resetmapboard_test.py, resetstat_test.py, reward_golden.c, reward_test.py, rourstat_test.py, runeol_golden.c, runeol_test.py, save_golden.c, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, scaled_test.py, sceneinput_test.py, screenfx_golden.c, screenfx_test.py, searchunit_test.py, setallunitposition_test.py, setnewunitanditem_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cikey_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_popup_test.py, shop_rmitem_test.py, shop_seldraw_test.py, shop_sis_golden.c, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, skillexec_golden.c, skillexec_test.py, skillfx_golden.c, skillfx_test.py, sortall_golden.c, sortall_test.py, sortinv_golden.c, sortinv_test.py, soundq_golden.c, soundq_test.py, spawnmyunit_test.py, statupgradetouch_test.py, strip_test.py, touchevent_test.py, u118_list_golden.c, u124_readdata_golden.c, unitdraw_test.py, unitpool_test.py, unitstat_test.py, unitstatus_test.py, updateallskill_golden.c, useslot_golden.c, useslot_test.py, war_test.py, zone_dmenu_test.py, zone_test.py |
| 0x6b8b8 | 0x7b8b8 | `createSkillObject` | skill.c, skill.h, main.c | 1:1+golden-ind | skeff_case("boom"* |
| 0x56ad8 | 0x66ad8 | `createSkillScreenEffect` | combat.c (combat_create_skill_screen_effect, u-BM5.87; golden tests/skillfx_test.py; ERRATA §7.1: setScreenEffect con 2 primeros args a 0 (r0/r1); color = colorSet[(s8)COLOR_DATA[fila*5+f]]; start < 0 aborta TODO) | 1:1+golden | alert_test.py, attack_test.py, blade_test.py, bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, boss_test.py, bossevt_test.py, bossready_boss_test.py, bossready_golden.c, bossready_test.py, bosstgt_golden.c, bosstgt_test.py, buffs_golden.c, buffs_test.py, change_test.py, cluster12_test.py, combatimgs_test.py, combo_test.py, costume_test.py, critprint_test.py, defmode_test.py, dlgkey_golden.c, dlgkey_test.py, dmgprint_test.py, drop_golden.c, dropaloot_golden.c, dropaloot_test.py, dropdrawitem_test.py, effectobj_golden.c, effectobj_test.py, equipgrp_test.py, event_test.py, eventtime_golden.c, eventtime_test.py, fieldunits_test.py, frame_test.py, frametint_test.py, freemy_test.py, gemwrite_test.py, grenadedraw_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_test.py, herochs_golden.c, herochs_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_golden.c, ingamemenu_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, itemlevel_test.py, itemselectpopup_test.py, keyevt_golden.c, keyevt_test.py, keyinfo_golden.c, kill_golden.c, kill_test.py, loadmy_test.py, loadstatus_test.py, misc283_test.py, npc_test.py, objanchor_test.py, opttouch_test.py, particle_update_test.py, plusability_golden.c, plusability_test.py, popup_test.py, popupdraw_test.py, quest_golden.c, quest_test.py, questbook_test.py, questbookui_test.py, questemoti_golden.c, questemoti_test.py, question_test.py, questionpopup_test.py, questmenu_test.py, quickslot_test.py, raydlgdlg_test.py, removeunitfromgroup_test.py, resetmapboard_test.py, resetstat_test.py, reward_golden.c, reward_test.py, rourstat_test.py, save_golden.c, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, scaled_test.py, sceneinput_test.py, screenfx_test.py, setallunitposition_test.py, setnewunitanditem_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cikey_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_popup_test.py, shop_rmitem_test.py, shop_seldraw_test.py, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, skillexec_golden.c, skillexec_test.py, skillfx_golden.c, skillfx_test.py, sortall_golden.c, sortall_test.py, sortinv_golden.c, sortinv_test.py, soundq_golden.c, soundq_test.py, spawnmyunit_test.py, strip_test.py, touchevent_test.py, u124_readdata_golden.c, unitdraw_test.py, unitpool_test.py, unitstatus_test.py, useslot_test.py, war_test.py, zone_dmenu_test.py, zone_test.py |
| 0x32810 | 0x42810 | `drawBladeSimpleInfo` | blade.c (blade_info_draw_blade_simple_info, u-BM5.83; golden tests/bladeinfo_test.py; erratas §2.2: solo v0/KEY_160 se divide por 10, color 0xfee86d en ambas ramas y=0x9a, skillId2>5 dibuja tmp SIN limpiar (no fila vacia), fila peso [sp]=3/[sp+4]=2 con 7o arg 0x4348b; icono id fija SKILL_DATA+0x1a y srcoff 0x276+idx*0x12) | 1:1+golden | bladeinfo_test.py |
| 0x67628 | 0x77628 | `drawBossCanonBeam` | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) | REVISAR-CITA | - |
| 0x676bc | 0x776bc | `drawBossMardukBeam` | effectobj.c (B-M5.6; errata §1.11 — sin tabla de tipos; fila duplicada de EFECTOS, corregida u-BM5.87) | REVISAR-CITA | - |
| 0x67568 | 0x77568 | `drawBossSkillLaser` | effectobj.c (B-M5.8; erratas §1.9 corregidas; fila duplicada de EFECTOS, corregida u-BM5.87) | 1:1+golden | effectobj_golden.c, effectobj_test.py |
| 0x48c50 | 0x58c50 | `drawCriticalPrint` | hud.c (hud_draw_critical_print, u-BM5.81; golden tests/hudcombat_test.py; erratas §5.2: solo dibuja tipo==0; y-0x2d y -6*scale van sobre la Y; icono = *(combat_imgs) SIN indice) | 1:1+golden | critprint_golden.c, critprint_test.py, hudcombat_golden.c, hudcombat_test.py, unitdraw_golden.c, unitdraw_test.py |
| 0x467c8 | 0x567c8 | `drawDamagePrint` | hud.c (hud_draw_damage_print, u-BM5.81; golden tests/hudcombat_test.py; erratas §5.0/§5.1: pool *(0x7996c); 0x69240 = GRP_SetScale; casos 12/13 = SetColor+comun (no bloque numero+recorte, que son 14/15); casos 2/4 identicos; caso 0 muta rec[4] -6 persistente y dibuja con la y ORIGINAL; caso 9 cruz DIAGONAL) | 1:1+golden | dmgprint_golden.c, dmgprint_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x4b5a8 | 0x5b5a8 | `drawGrenade` | hud.c (hud_draw_grenade, u-BM5.81; golden tests/hudcombat_test.py; errata §5.0/§5.3: grenadeSlot = *(0x799ac), no 0x79eac) | 1:1+golden | grenadedraw_golden.c, grenadedraw_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x67260 | 0x77260 | `drawLaser` | effectobj.c (effectobj_draw_laser, B-M5.7; errata §1.7 corregida; fila duplicada de EFECTOS, corregida u-BM5.87) | 1:1+golden | effectobj_golden.c, effectobj_test.py |
| 0x673dc | 0x773dc | `drawLaserEffect` | effectobj.c (B-M5.8; erratas §1.8 corregidas; fila duplicada de EFECTOS, corregida u-BM5.87) | 1:1+golden | effectobj_golden.c, effectobj_test.py |
| 0x4b620 | 0x5b620 | `drawMissile` | hud.c (hud_draw_missile, u-BM5.81; golden tests/hudcombat_test.py; erratas §5.0/§5.4: pool en *(0x79a38) (no 0x79a34 = toast timer quest); directPoint = *(0x7935c) (no 0x79358 = gate u8); srcx 0x10 si ctype==0, si no 0, con [sp+0x10]=1 en ambas ramas) | 1:1+golden | hudcombat_golden.c, hudcombat_test.py, missiledraw_golden.c, missiledraw_test.py |
| 0x67158 | 0x77158 | `drawRedRushBeam` | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) | REVISAR-CITA | - |
| 0x32da4 | 0x42da4 | `drawSkillSimpleInfo` | blade.c (blade_info_draw_skill_simple_info, u-BM5.84; golden tests/bladeinfo_test.py; erratas §3: titulo y fila nivel con nivel CRUDO (no lvlEff); selector de formula ACTIVA de ambas explicaciones = (s16)rec[+4] (no det[+4]); checks de locale via *(0x79de8) (no game_locale 0x793e8); [sp+8]=0xffffff en el titulo; sprintf de la explicacion con 2 args en activa sel!=0 y pasiva 0x58..0x60) | 1:1+golden | attack_test.py, blade_test.py, bladeinfo_test.py, bossevt_golden.c, bossevt_test.py, bossready_boss_test.py, bossready_golden.c, bossready_test.py, bosstgt_golden.c, bosstgt_test.py, buffs_golden.c, buffs_test.py, camera_test.py, change_test.py, combo_test.py, costume_golden.c, costume_test.py, createnewunitimage_golden.c, createnewunitimage_test.py, critprint_golden.c, critprint_test.py, cutscene_run_test.py, defmode_test.py, dmgprint_test.py, drop_test.py, dropaloot_test.py, dropdrawitem_test.py, droplot_golden.c, effectimg_test.py, effectstate_test.py, equipgrp_test.py, event_test.py, freemy_test.py, grenadedraw_golden.c, grenadedraw_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_golden.c, grenadewtype_test.py, herochs_golden.c, herochs_test.py, hud_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_golden.c, ingamemenu_test.py, inven_cqin_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, item_set_test.py, itemlevel_golden.c, itemlevel_test.py, kill_test.py, loadmy_test.py, missiledraw_golden.c, missiledraw_test.py, mystat_test.py, npc_test.py, popup_golden.c, popup_test.py, popupdraw_test.py, quest_golden.c, quest_test.py, questbook_golden.c, questbook_test.py, questbookui_golden.c, questbookui_test.py, questemoti_golden.c, questemoti_test.py, questmenu_test.py, quickslot_test.py, raydlgcsi_test.py, resetstat_test.py, reward_test.py, rourstat_test.py, runeol_golden.c, runeol_test.py, save_golden.c, save_packet_test.py, save_readdata_test.py, save_test.py, screenfx_golden.c, screenfx_test.py, searchunit_test.py, setallunitposition_test.py, setnewunitanditem_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_popup_test.py, shop_seldraw_test.py, shop_sis_golden.c, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, skillexec_test.py, skillfx_test.py, sortall_test.py, sortinv_golden.c, sortinv_test.py, soundq_golden.c, soundq_test.py, spawnmyunit_test.py, statupgradetouch_test.py, strip_test.py, u118_list_golden.c, unitdraw_test.py, unitpool_test.py, unitstat_test.py, unitstatus_test.py, useslot_golden.c, useslot_test.py, war_test.py, zone_test.py |
| 0x67190 | 0x77190 | `drawYellowFocusBeam` | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) | REVISAR-CITA | - |
| 0x475e0 | 0x575e0 | `elementDamage` | combat.c, combat.h | 1:1+golden | attack_test.py, combatimgs_golden.c, combatimgs_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x67038 | 0x77038 | `freeAttackEffectImages` | effectimg.c (effectimg_free_for_weapon; fila duplicada de EFECTOS, corregida u-BM5.89) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x604d0 | 0x704d0 | `freeCombatEffectImgs` | zone.c (zone_free_combat_effect_imgs; fila duplicada de CARGA IMAGENES, corregida u-BM5.89) | 1:1+golden | combatimgs_test.py, freeimgs_golden.c |
| 0x60638 | 0x70638 | `freeSkillIconImgs` | zone.c (zone_free_skill_icon_imgs; fila duplicada, corregida u-BM5.89) | 1:1+golden | combatimgs_test.py, freeimgs_golden.c |
| 0x569b8 | 0x669b8 | `getActiveSkillDetailDataIndex` | blade.c, blade.h | 1:1+golden | blade_test.py |
| 0x5772c | 0x6772c | `getActiveSkillDetailDataTotalCounter` | blade.c, blade.h | 1:1+golden | blade_test.py |
| 0x575f0 | 0x675f0 | `getActiveSkillRequireMp` | blade.c, blade.h | 1:1+golden | attack_test.py, blade_test.py |
| 0x5809c | 0x6809c | `getBladeDataValue` | blade.c, blade.h | 1:1+golden | attack_test.py, blade_test.py |
| 0x58608 | 0x68608 | `getBladeSkill` | blade.c, blade.h | 1:1+golden | attack_test.py, blade_test.py, buffs_golden.c, buffs_test.py |
| 0x584cc | 0x684cc | `getBladeSkillValue` | blade.c, blade.h | 1:1+golden | attack_test.py, blade_test.py |
| 0x5c184 | 0x6c184 | `getBossSkillMotionAnimNumber` | bossanim.h, bossanim_tables.h, main.c | 1:1+golden | bossanim_test.py |
| 0x5c0bc | 0x6c0bc | `getBossSkillReadyMotionAnimNumber` | bossanim.h, bossanim_tables.h, main.c | 1:1+golden | bossanim_test.py |
| 0x6b974 | 0x7b974 | `getCurrentSkillCount` | skill.c, skill.h | 1:1+golden | so_cnt |
| 0x47698 | 0x57698 | `getElementDamageType` | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py | 1:1+golden | combatimgs_golden.c, combatimgs_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x47698 | 0x57698 | `getElementDamageType` | combat.c (combat_get_element_damage_type, u-BM5.81; golden tests/hudcombat_test.py; ERRATA §6.4: signo INVERTIDO, el asm prueba dX > 0 estricto (d1>0→3, d3>0→1, d2>0→4, d4>0→2; d==0→0), no dX < 0) | 1:1+golden | combatimgs_golden.c, combatimgs_test.py, hudcombat_golden.c, hudcombat_test.py |
| 0x58d68 | 0x68d68 | `getHeroSkillMotionAnimNumber` | bossanim.h, bossanim_tables.h, main.c … | 1:1+golden | bossanim_test.py |
| 0x56a04 | 0x66a04 | `getMovingSkillIndex` | skill.c, skill.h, blade.c | 1:1+golden | blade_test.py |
| 0x4b6f0 | 0x5b6f0 | `getNextComboType` | combat.c, combat.h | 1:1+golden | combo_test.py |
| 0x569e0 | 0x669e0 | `getPassiveSkillDetailDataIndex` | blade.c, blade.h | 1:1+golden | blade_test.py, inven_usi_test.py |
| 0x6b984 | 0x7b984 | `getPstSkillObject` | skill.c, skill.h | 1:1+golden | so_pst |
| 0x5757c | 0x6757c | `getSkillDetailDataValue` | blade.c, blade.h, combat.c | 1:1+golden | attack_test.py, blade_test.py, plusability_golden.c |
| 0x6b88c | 0x7b88c | `getSkillObject` | skill.c, skill.h | 1:1+golden | skill_test.py, so_get |
| 0x47664 | 0x57664 | `hitElementDamage` | combat.c, combat.h | 1:1+golden | attack_test.py |
| 0x53f04 | 0x63f04 | `hitSwordAttack` | combat.c, combat.h, main.c … | 1:1+golden | attack_test.py |
| 0x52560 | 0x62560 | `hitTargetByLauncher` | skill.c, skill.h, combat.h | 1:1+golden | skill_test.py |
| 0x5340c | 0x6340c | `hitWeaponAttack` | combat.c, combat.h, main.c … | 1:1+golden | combo_test.py |
| 0x35ab0 | 0x45ab0 | `inGameMenuSkillTreeTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x46b68 | 0x56b68 | `initCriticalPrint` | hud.c, hud.h | 1:1+golden | hud_test.py |
| 0x46b80 | 0x56b80 | `initDamagePrint` | hud.c, hud.h | 1:1+golden | clrui_test.py, hud_test.py |
| 0x6b838 | 0x7b838 | `initSkillObject` | skill.c, skill.h | 1:1+golden | skill_test.py, so_init |
| 0x66ebc | 0x76ebc | `loadAttackEffectImages` | effectimg.c (effectimg_load_for_weapon; fila duplicada de EFECTOS, corregida u-BM5.89) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x6048c | 0x7048c | `loadCombatEffectImgs` | objdraw.c | 1:1+golden | gpi_test.py, lgpi_golden.c, objdraw_test.py |
| 0x605f4 | 0x705f4 | `loadSkillIconImgs` | combat.c, combat.h, tests/combatimgs_golden.c, tests/combatimgs_test.py | 1:1+golden | combatimgs_test.py, gpi_test.py, lgpi_golden.c |
| 0x605f4 | 0x705f4 | `loadSkillIconImgs` | zone.c (zone_load_skill_icon_imgs; fila duplicada, corregida u-BM5.89) | 1:1+golden | combatimgs_test.py, gpi_test.py, lgpi_golden.c |
| 0x56cd0 | 0x66cd0 | `makeSkillEffect` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x51634 | 0x61634 | `normalHitUnit` | combat.c, combat.h, main.c … | 1:1+golden | attack_test.py, combo_test.py, skill_test.py |
| 0x4b4f8 | 0x5b4f8 | `putMissile` | combat.c, combat.h, rayapp.c … | 1:1+golden | skill_test.py |
| 0x6b928 | 0x7b928 | `releaseAllSkillObjects` | skill.c, skill.h | 1:1+golden | clrui_test.py, skill_test.py, so_rel |
| 0x4b980 | 0x5b980 | `resetCombo` | combat.c, combat.h, main.c … | 1:1+golden | combo_test.py |
| 0x4b9d8 | 0x5b9d8 | `resetGrenade` | zone.c (zone_reset_grenade; slots 0x799ac/0x79364/0x79318; bl 0x58df0) | 1:1+golden | zone_golden.c, zone_test.py |
| 0x4bb3c | 0x5bb3c | `searchCloseTarget` | combat.c, combat.h | 1:1+golden | attack_test.py, combo_test.py |
| 0x4bbe8 | 0x5bbe8 | `searchCloseTargetInsideRange` | combat.c, combat.h | 1:1+golden | attack_test.py |
| 0x4b4d0 | 0x5b4d0 | `searchMissileSlot` | skill.c, skill.h | 1:1+golden | skill_test.py |
| 0x4bef0 | 0x5bef0 | `searchSwordUnitAttack` | combat.c, combat.h, move.c … | 1:1+golden | combo_test.py |
| 0x58518 | 0x68518 | `setBladeSkillEffect` | blade.c, blade.h, rayapp.c | 1:1+golden | blade_test.py |
| 0x56c94 | 0x66c94 | `setBoomerangInitPos` | skill.c, skill.h | 1:1+golden-ind | skeff_case("boom"* |
| 0x4f3e0 | 0x5f3e0 | `setCanUseSkillMap` | zone.c (zone_set_can_use_skill_map; slots 0x79afc/0x79508) | 1:1+golden | zone_golden.c, zone_test.py |
| 0x4b76c | 0x5b76c | `setCombo` | combat.c, combat.h, main.c | 1:1+golden | combo_test.py |
| 0x46ba0 | 0x56ba0 | `setCriticalPrint` | hud.c, hud.h | 1:1+golden | hud_test.py |
| 0x466c0 | 0x566c0 | `setDamagePrint` | blade.c, enemyai.h, rayapp.c, hud.c | 1:1+golden | hud_test.py, spawnmyunit_test.py |
| 0x573e8 | 0x673e8 | `setHitNewPos` | combat.c, combat.h | 1:1+golden | combo_test.py |
| 0x4bd34 | 0x5bd34 | `setUnitAttackDirection` | combat.c, combat.h, main.c | 1:1+golden | combo_test.py |
| 0x48d38 | 0x58d38 | `setWeaponDamageEffect` | combat.c, combat.h, main.c | 1:1+golden | attack_test.py |
| 0x4ba0c | 0x5ba0c | `shootGrenade` | combat.h | 1:1+golden | combo_test.py |
| 0x52818 | 0x62818 | `skillHitUnit` | combat.c, combat.h, main.c | 1:1+golden | attack_test.py, combo_test.py |
| 0x6b990 | 0x7b990 | `updateAllSkillObject` | skill.c `skill_update_all_objects`, skill.h (u-BM5.89) | 1:1+golden | updateallskill_golden.c, updateallskill_test.py |
| 0x56eb4 | 0x66eb4 | `updateBoomerangPos` | skill.c, skill.h, main.c | 1:1+golden | skeff_case("boom", skm_case("boom" |
| 0x4be14 | 0x5be14 | `updateCombo` | combat.c, combat.h, main.c … | 1:1+golden | combo_test.py |
| 0x46bd4 | 0x56bd4 | `updateCriticalPrint` | hud.c, hud.h | 1:1+golden | hud_test.py |
| 0x46734 | 0x56734 | `updateDamagePrint` | hud.c, hud.h | 1:1+golden | hud_test.py |
| 0x57268 | 0x67268 | `updateGolemCanonPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x525ec | 0x625ec | `updateGrenade` | combat.c (combat_update_grenade, u-BM5.82; golden tests/grenadewtype_test.py; erratas §14.0/§14.1: equipItemInven = *(0x795c0), currentWeaponType = *(0x799a4); 1er arg de closeUnitBetweenPoint es la x; avance con signo s8; re-target con fallback sub[2]/sub[4] si target==0; slots +0x18/+0x1c modelados u32 1-based) | 1:1+golden | grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_golden.c, grenadewtype_test.py |
| 0x57170 | 0x67170 | `updateMeteorPos` | skill.c, skill.h, main.c | 1:1+golden | skm_case("met |
| 0x53bb8 | 0x63bb8 | `updateMissile` | rayapp.c, skill.c, skill.h | 1:1+golden | skill_test.py |
| 0x57354 | 0x67354 | `updateShurikenAttakPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x57bc4 | 0x67bc4 | `updateSkill` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py, skill_test.py, updateallskill_golden.c, updateallskill_test.py |
| 0x5cd00 | 0x6cd00 | `useBossSkill` | boss.c, boss.h, bossanim.h … | 1:1+golden | boss_test.py, bossanim_test.py |
| 0x57674 | 0x67674 | `useSkill` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py, skill_test.py, useslot_golden.c, useslot_test.py, zone_test.py |
| 0x47ad8 | 0x57ad8 | `withinRange` | combat.c, combat.h, npcname.c … | 1:1+golden | combo_test.py, dropdrawitem_test.py, droplot_golden.c, droplot_test.py, grenadewtype_test.py, skill_test.py |

### BOSS

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x23810 | 0x33810 | `checkPositionMoveBoss` | boss.c, boss.h (u295a; tail corregido u542, §15.2) | 1:1+golden | bosstgt_golden.c, bosstgt_test.py |
| 0x23810 | 0x33810 | `checkPositionMoveBoss` | boss.c `boss_check_position_move_boss` (u295; golden tests/bosstgt_test.py) | 1:1+golden | bosstgt_golden.c, bosstgt_test.py |
| 0x5bf4c | 0x6bf4c | `createEventBoss` | camera.h | 1:1+golden | bossevt_golden.c, bossevt_test.py |
| 0x5becc | 0x6becc | `getBossDataValue` | bossanim.h, bossanim_tables.h, main.c | 1:1+golden | boss_test.py, bossanim_test.py, bossready_boss_golden.c, bossready_boss_test.py, bossready_golden.c, bossready_test.py |
| 0x5c068 | 0x6c068 | `getBossStatusGuardOff` | boss.c, boss.h | 1:1+golden | boss_test.py |
| 0x5bd5c | 0x6bd5c | `initEventBoss` | boss.c `boss_init_event` (u296; golden tests/bossevt_test.py) | 1:1+golden | bossevt_golden.c, bossevt_test.py |
| 0x47778 | 0x57778 | `isBoss` | blade.c, combat.c, combat.h | 1:1+golden | blade_test.py |
| 0x5cc30 | 0x6cc30 | `moveBoss2Target` | boss.h | 1:1+golden | bosstgt_golden.c, bosstgt_test.py |
| 0x5c078 | 0x6c078 | `setBossDifficultiy` | boss.c, boss.h, bossanim.h … | 1:1+golden | boss_test.py |
| 0x5bf3c | 0x6bf3c | `setBossGuardOff` | boss.c, boss.h | 1:1+golden | boss_test.py, bossevt_test.py, pngcrc_golden.c, pngcrc_test.py |
| 0x5cb88 | 0x6cb88 | `setBossNextPattern` | boss.c, bossanim.c, bossanim.h … | 1:1+golden | boss_test.py |
| 0x5cb34 | 0x6cb34 | `setBossTargetArea` | boss.h | 1:1+golden | bosstgt_golden.c, bosstgt_test.py |
| 0x5ccb4 | 0x6ccb4 | `spawnBossMonster` | boss.h, bossanim.h, bossanim_tables.h … | 1:1+golden | unitstat_test.py |
| 0x5cd68 | 0x6cd68 | `updateBossUnit` | boss.c, boss.h, main.c … | 1:1+golden | boss_test.py |

### BUFFS

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x577ec | 0x677ec | `checkActivatedSkillBuff` | combat.c, combat.h, move.c | 1:1+golden | attack_test.py, plusability_golden.c |
| 0x4a71c | 0x5a71c | `clearDialogBuffer` | dialog.c, dialog.h, rayapp.c | 1:1+golden | dlgkey_golden.c, dlgkey_test.py |
| 0x6e33c | 0x7e33c | `createBackBuffer` | contract_render §1 (u242: FBO helper — glCheckFramebufferStatusOES(GL_FRAMEBUFFER_OES)==0x8cd5 o __android_log_print(4, "AurumBladeEX", msg, ...) + exit(0x41000); glViewport(0, 0, w, h) + GL_SetCurrentBuffer 0x6e1f0(2, w, h); SIN callers BL — patrón vtable render como u192/u239, no reclasificar OMITIDA red unilateralmente) | 1:1+golden | buffs_golden.c, buffs_test.py |
| 0x6e280 | 0x7e280 | `createTempBuffer` | boot.c | 1:1+golden | bootload_test.py |
| 0x6e180 | 0x7e180 | `deleteBackBuffer` | contract_render §1 (u242: if(arg!=0): GL_DestroyTexture 0x6cc84(*(0x79e84)=buf 0x1ec178), glDeleteRenderbuffersOES(1,&buf)+buf=0, glDeleteFramebuffersOES(1,&fbo 0x1ec17c)+fbo=0; SIN callers BL) | 1:1+golden | buffs_golden.c, buffs_test.py |
| 0x6e1b8 | 0x7e1b8 | `deleteTempBuffer` | contract_render §1 (u242: clon byte a byte de deleteBackBuffer con los buffers TEMP: temp_render 0x1ec170 (slot 0x79e8c) y temp_frame 0x1ec174 (slot 0x79e90); SIN callers BL) | 1:1+golden | buffs_golden.c, buffs_test.py |
| 0x56a84 | 0x66a84 | `getUnitAffectedBuffIndex` | combat.c, combat.h | 1:1+golden | attack_test.py, skillbuff_golden.c |
| 0x56a54 | 0x66a54 | `getUnitUseBuffIndex` | combat.c, combat.h | 1:1+golden | combo_test.py |
| 0x6ba6c | 0x7ba6c | `initBuffStruct` | mystat.c, skill.c, skill.h | 1:1+golden | skill_test.py |
| 0x569a0 | 0x669a0 | `initUnitAllBuffInfo` | mystat.c, mystat.h | 1:1+golden | bootload_test.py, setnewunitanditem_test.py |
| 0x4a77c | 0x5a77c | `loadDialogBuffer` | dialog.c, dialog.h, main.c … | 1:1+golden | dialog_test.py, dialogs_es_test.py, dlgkey_test.py |
| 0x6b24c | 0x7b24c | `makeTempDataBuffer` | save.c (save_make_temp_data_buffer, u124), save.h | 1:1+golden | save_readdata_test.py, u124_readdata_golden.c |
| 0x6b200 | 0x7b200 | `makeWriteDataBuffer` | save.c, save.h | 1:1+golden | save_packet_test.py, u123_packet_golden.c |
| 0x6ba7a | 0x7ba7a | `updateBuffStruct` | skill.c, skill.h | 1:1+golden | skill_test.py |
| 0x57dd8 | 0x67dd8 | `updateSkillBuff` | skill.c, skill.h | 1:1+golden | skill_test.py |
| 0x6ba7a | 0x7ba7a | `updateBuffStruct` | skill.c, skill.h | 1:1+golden | skill_test.py |
| 0x57dd8 | 0x67dd8 | `updateSkillBuff` | skill.c, skill.h | 1:1+golden | skill_test.py |

### EFECTOS/PARTICULAS

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x4b4b4 | 0x5b4b4 | `clearAllUiEffects` | zone.h | 1:1+golden | clrui_golden.c, clrui_test.py, updategameplaying_jt_test.py |
| 0x68ed8 | 0x78ed8 | `drawBackAllEffect` | effectobj.c (effectobj_draw_back_all, B-M5.9; golden tests/effectobj_test.py) | 1:1+golden | effectobj_test.py |
| 0x679ac | 0x779ac | `drawBackScreenEffect` | screenfx.c (screenfx_draw_back, u83; auditoria u-BM5.29 CONFORME; golden tests/screenfx_test.py) | 1:1+golden | screenfx_golden.c, screenfx_test.py |
| 0x68e64 | 0x78e64 | `drawFrontAllEffect` | effectobj.c (effectobj_draw_front_all, B-M5.9; golden tests/effectobj_test.py) | 1:1+golden | effectobj_test.py |
| 0x67a04 | 0x77a04 | `drawFrontScreenEffect` | screenfx.c (screenfx_draw_front, u83; auditoria u-BM5.29 CONFORME; golden tests/screenfx_test.py) | 1:1+golden | combo_test.py, screenfx_golden.c, screenfx_test.py |
| 0x22e6c | 0x32e6c | `drawTouchEffect` | hud.c (hud_draw_touch_effect, u-BM5.80; golden tests/hudtouch_test.py; 5 erratas del contrato hud §14 — ver ESTADO-BRAVO §u-BM5.80). Origen: contract_hud §14 (u244) con 5 erratas corregidas por trazado capstone fresco: gate 1 = game status **(0x793d0)=0x106758 == 4 (no nextFieldMap); gate 2 = contador de press *(0x7932c → 0x1066d0) +0x14 en [1,4] (no load_type); switch uqi 0x6e990 sobre contador-1, tabla @0x22e92 = 02 04 09 06 (SetAlpha 0x7d en caso 3, no caso 2); obj = *(0x792bc) (no 0x792b8/0x10ee04); GRP_DrawImageEX 0x69736 (r3=4, [sp]=7, [sp+4]=1); caller ÚNICO paintGame2 0x22ec4 bl @0x22f5e) | 1:1+golden | hudtouch_golden.c, hudtouch_test.py |
| 0x5b464 | 0x6b464 | `drawUnitEffect` | rayapp.c | 1:1 | - |
| 0x66e84 | 0x76e84 | `freeAllEffectImages` | effectimg.c (effectimg_free_all, B-M5.4) | 1:1+golden | bootload_test.py, effectimg_golden.c, effectimg_test.py |
| 0x67ce0 | 0x77ce0 | `freeAllParticleImages` | particle.c (particle_free_images) | 1:1+golden | particle_golden.c, particle_test.py |
| 0x66d70 | 0x76d70 | `freeEffectImage` | effectimg.c (release por tipo en effectimg_release_tipo, B-M5.4) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x66f60 | 0x76f60 | `freeEffectImagesByEffectType` | effectimg.c (B-M5.4) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x66b58 | 0x76b58 | `getEffectTotalFrame` | effectstate.c (effectstate_total_frame, u84; hook combat.h effect_total_frame) | 1:1+golden | bossready_boss_golden.c, buffs_golden.c, buffs_test.py, combo_test.py, effectstate_golden.c, effectstate_test.py, skillfx_golden.c |
| 0x23b2c | 0x33b2c | `getMapParticleIndex` | effectstate.c (effectstate_map_particle_index, u84) | 1:1+golden | effectstate_golden.c, effectstate_test.py |
| 0x67924 | 0x77924 | `getScreenEffect` | screenfx.c (screenfx_state, u83; auditoria u-BM5.29 CONFORME) | 1:1+golden | screenfx_golden.c, screenfx_test.py |
| 0x66d60 | 0x76d60 | `getWeaponEffectDataIndex` | combat.c, combat.h | 1:1+golden | attack_test.py, effectimg_golden.c, effectimg_test.py, effectstate_golden.c, effectstate_test.py |
| 0x66ce8 | 0x76ce8 | `loadAllEffectImages` | effectimg.c (effectimg_preload_all, B-M5.4) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x67c7c | 0x77c7c | `loadAllParticleImages` | particle.c (particle_load_images) | 1:1+golden | particle_golden.c, particle_test.py |
| 0x66be0 | 0x76be0 | `loadEffectImage` | effectimg.c (loader dentro de effectimg_make, B-M5.4) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x66b80 | 0x76b80 | `releaseAllEffectObjects` | effectimg.c (familia 0x66b80-0x66ea8: effectimg_init/effectimg_free_all, B-M5.4; liberacion en zone.c) | 1:1+golden | clrui_golden.c, clrui_test.py, effectimg_golden.c, effectimg_test.py |
| 0x67c28 | 0x77c28 | `releaseAllParticleObjects` | particle.c (particle_release_all) | 1:1+golden | particle_golden.c, particle_test.py |
| 0x476de | 0x576de | `resetCardEffect` | enemyai.c | 1:1+golden | combo_test.py |
| 0x466a4 | 0x566a4 | `resetCutSceneAlphaEffect` | effectstate.c (effectstate_reset_cutscene_alpha, u84) | 1:1+golden | bootload_test.py, effectstate_golden.c, effectstate_test.py |
| 0x47712 | 0x57712 | `setBaseWeaponEffect` | blade.c, combat.c, rayapp.c | 1:1+golden | attack_test.py, unitstatus_test.py |
| 0x23b1c | 0x33b1c | `setMapParticleIndex` | effectstate.c (effectstate_set_map_particle_index, u84) | 1:1+golden | effectstate_golden.c, effectstate_test.py |
| 0x67904 | 0x77904 | `setScreenEffect` | screenfx.c (screenfx_set, u83; auditoria u-BM5.29 CONFORME) | 1:1+golden | screenfx_golden.c, screenfx_test.py, skillfx_golden.c, skillfx_test.py |
| 0x48124 | 0x58124 | `setShake` | combat.c, combat.h | 1:1+golden | attack_test.py, clrui_test.py, combo_test.py, critprint_test.py |
| 0x66d50 | 0x76d50 | `setWeaponEffectDataIndex` | combat.c, combat.h | 1:1+golden | attack_test.py, effectimg_golden.c, effectimg_test.py, effectstate_golden.c, effectstate_test.py |
| 0x56a9c | 0x66a9c | `skipMakeEffect` | effectstate.c (effectstate_skip_make_effect, u84) | 1:1+golden | effectstate_golden.c, effectstate_test.py, skillfx_golden.c, skillfx_test.py |
| 0x67930 | 0x77930 | `updateScreenEffect` | screenfx.c (screenfx_update, u83; auditoria u-BM5.29 CONFORME) | 1:1+golden | popupdraw_test.py, screenfx_golden.c, screenfx_test.py |
| 0x48fa8 | 0x58fa8 | `updateShake` | screenfx.c (screenfx_update_shake, u83; auditoria u-BM5.29 CONFORME) | 1:1+golden | screenfx_golden.c, screenfx_test.py |
| 0x66b68 | 0x76b68 | `freeEffectObjectUsingIndex` | skill.c (skill_free_effect_object; rec[8]=-1 por índice + lista 0x79d90 a 0) | 1:1+golden | attack_test.py |
| 0x66bcc | 0x76bcc | `getEffectObjectUsingIndex` | skill.c (skill_get_effect_object) | 1:1+golden | attack_test.py |
| 0x66c64 | 0x76c64 | `createEffectObject` | effectimg.c (effectimg_make; golden tests/effectimg_test.py) | 1:1+golden | bossready_boss_golden.c, bossready_boss_test.py, buffs_golden.c, buffs_test.py, effectimg_golden.c, effectimg_test.py, skillexec_golden.c, skillfx_golden.c |
| 0x66ebc | 0x76ebc | `loadAttackEffectImages` | effectimg.c (effectimg_load_for_weapon; golden loadw) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x67038 | 0x77038 | `freeAttackEffectImages` | effectimg.c (effectimg_free_for_weapon; golden freew) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x67060 | 0x77060 | `updateAllEffectObject` | effectimg.c (effectimg_tick_all; golden tick_expiry) | 1:1+golden | effectimg_golden.c, effectimg_test.py, updategameplaying_jt_test.py |
| 0x67ad0 | 0x77ad0 | `initEffectObject` | effectimg.c (effectimg_init_master; golden initm) | 1:1+golden | effectimg_golden.c, effectimg_test.py |
| 0x67158 | 0x77158 | `drawRedRushBeam` | effectobj.c (B-M5.6; golden tests/effectobj_test.py) | REVISAR-CITA | - |
| 0x67190 | 0x77190 | `drawYellowFocusBeam` | effectobj.c (B-M5.6; golden tests/effectobj_test.py) | REVISAR-CITA | - |
| 0x67260 | 0x77260 | `drawLaser` | effectobj.c (effectobj_draw_laser, B-M5.7; errata §1.7 corregida) | 1:1+golden | effectobj_golden.c, effectobj_test.py |
| 0x673dc | 0x773dc | `drawLaserEffect` | effectobj.c (B-M5.8; erratas §1.8 corregidas) | 1:1+golden | effectobj_golden.c, effectobj_test.py |
| 0x67568 | 0x77568 | `drawBossSkillLaser` | effectobj.c (B-M5.8; erratas §1.9 corregidas) | 1:1+golden | effectobj_golden.c, effectobj_test.py |
| 0x67628 | 0x77628 | `drawBossCanonBeam` | effectobj.c (B-M5.6) | REVISAR-CITA | - |
| 0x676bc | 0x776bc | `drawBossMardukBeam` | effectobj.c (B-M5.6; errata §1.11 — sin tabla de tipos) | REVISAR-CITA | - |
| 0x6776c | 0x7776c | `drawEffectObject` | effectobj.c (effectobj_draw; SIN dynsym — nombre por evidencia; 1:1 contract_combate §19.1 + fase0_efectos_particulas §8; golden tests/effectobj_test.py) | 1:1+golden | effectobj_golden.c, effectobj_test.py |

### UNIDADES/PROGRESION

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x5af28 | 0x6af28 | `addKill` | combat.c, combat.h, kill.c … | 1:1+golden | attack_test.py, kill_golden.c, kill_test.py, reward_test.py |
| 0x46df8 | 0x56df8 | `addNewUnit` | cutscene.c, cutscene.h, event.c … | 1:1+golden | bossevt_golden.c, bossevt_test.py, combo_test.py, fieldunits_test.py, scaled_test.py, selecthero_test.py, setnewunitanditem_test.py, spawnmyunit_test.py, unitpool_test.py |
| 0x47088 | 0x57088 | `checkAndRemoveWarUnitToTarget` | unitpool.c, unitpool.h, tests/cluster12_golden.c, tests/cluster12_test.py | 1:1+golden | bootload_test.py, cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x47088 | 0x57088 | `checkAndRemoveWarUnitToTarget` | unitpool.c (unitpool_check_and_remove_war_unit_to_target, u-BM5.85; golden tests/fieldunits_test.py; returnUnitToPool 0x46d64 como hook; slots unit_index = indices en host) | 1:1+golden | bootload_test.py, cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x4e078 | 0x5e078 | `checkDropObjOk` | drop.c, drop.h | 1:1+golden | drop_test.py |
| 0x1d34c | 0x2d34c | `checkExperienceNotRegist` | save.c, save.h, tests/initdropitem_golden.c, tests/initdropitem_test.py | 1:1+golden | initdropitem_golden.c, initdropitem_test.py |
| 0x5fd48 | 0x6fd48 | `checkLevelUp` | levelup.c, levelup.h | 1:1+golden | levelup_golden.c, levelup_test.py |
| 0x635b4 | 0x735b4 | `checkUseStatInit` | inventory.c (u145, inven_check_use_stat_init), inventory.h | 1:1+golden | inven_cui_test.py, inventory_golden.c |
| 0x4e038 | 0x5e038 | `clearDropItem` | drop.c, drop.h | 1:1+golden | drop_golden.c, drop_test.py |
| 0x47a54 | 0x57a54 | `clearFieldAllUnit` | unitpool.c, unitpool.h, tests/clearfieldallunit_golden.c, tests/clearfieldallunit_test.py | 1:1+golden | clearfieldallunit_golden.c, clearfieldallunit_test.py |
| 0x23624 | 0x33624 | `clearUnitPosition` | move.c, move.h, tests/resetmapboard_golden.c, tests/resetmapboard_test.py | 1:1+golden | fieldunits_golden.c, fieldunits_test.py, resetmapboard_golden.c, resetmapboard_test.py |
| 0x47b52 | 0x57b52 | `closeUnitBetween` | combat.c, combat.h | 1:1+golden | cluster12_golden.c, cluster12_test.py, combo_test.py, fieldunits_golden.c, fieldunits_test.py, grenadewtype_test.py |
| 0x47b22 | 0x57b22 | `closeUnitBetweenO` | combat.c, combat.h, tests/cluster12_golden.c, tests/cluster12_test.py | 1:1+golden | cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x47ae8 | 0x57ae8 | `closeUnitBetweenP` | enemyai.c, rayapp.c | 1:1+golden | combo_test.py, grenadewtype_test.py |
| 0x47cfc | 0x57cfc | `closeUnitBetweenPoint` | combat.c, combat.h | 1:1+golden | combo_test.py, grenadewtype_test.py |
| 0x47cd0 | 0x57cd0 | `closeUnitBetweenUP` | combat.c, combat.h, tests/cluster12_golden.c, tests/cluster12_test.py | 1:1+golden | cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x434e4 | 0x534e4 | `createNewUnitImage` | atlas.c, atlas.h, tests/createnewunitimage_golden.c, tests/createnewunitimage_test.py | 1:1+golden | createnewunitimage_golden.c, createnewunitimage_test.py |
| 0x49088 | 0x59088 | `deleteGroupUnit` | cutscene.c, cutscene.h, enemyai.h … | 1:1+golden | unitpool_test.py |
| 0x4911c | 0x5911c | `deleteUnit` | boss.c, combat.h, enemyai.h … | 1:1+golden | selecthero_test.py, spawnmyunit_test.py, unitpool_test.py |
| 0x49338 | 0x59338 | `destroyMonster` | unitpool.c, unitpool.h, tests/cluster12_golden.c, tests/cluster12_test.py | 1:1+golden | cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x4eb48 | 0x5eb48 | `drawDropItem` | drop.c, drop.h, tests/dropdrawitem_golden.c, tests/dropdrawitem_test.py | 1:1+golden | dropdrawitem_golden.c, dropdrawitem_test.py |
| 0x23624 | 0x33624 | `clearUnitPosition` | unitpool.c (unitpool_clear_unit_position, u-BM5.85; golden tests/fieldunits_test.py; QUIRK §12.2 CONFIRMADO: bucle exterior DOS pasadas identicas, filas una vez +0x5155, cols por fila +0x5156, buffer +0x472c, 0x33/fila) | 1:1+golden | fieldunits_golden.c, fieldunits_test.py, resetmapboard_golden.c, resetmapboard_test.py |
| 0x47b52 | 0x57b52 | `closeUnitBetween` | combat.c, combat.h | 1:1+golden | cluster12_golden.c, cluster12_test.py, combo_test.py, fieldunits_golden.c, fieldunits_test.py, grenadewtype_test.py |
| 0x47b22 | 0x57b22 | `closeUnitBetweenO` | unitpool.c (unitpool_close_unit_between_o, u-BM5.85; golden tests/fieldunits_test.py; truco adcs: 1 si radio^2 >= dist^2) | 1:1+golden | cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x47ae8 | 0x57ae8 | `closeUnitBetweenP` | enemyai.c, rayapp.c | 1:1+golden | combo_test.py, grenadewtype_test.py |
| 0x47cfc | 0x57cfc | `closeUnitBetweenPoint` | combat.c, combat.h | 1:1+golden | combo_test.py, grenadewtype_test.py |
| 0x47cd0 | 0x57cd0 | `closeUnitBetweenUP` | unitpool.c (unitpool_close_unit_between_up, u-BM5.85; golden tests/fieldunits_test.py; duplicado byte a byte de closeUnitBetweenO — una impl, dos simbolos) | 1:1+golden | cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x49088 | 0x59088 | `deleteGroupUnit` | cutscene.c, cutscene.h, enemyai.h … | 1:1+golden | unitpool_test.py |
| 0x4911c | 0x5911c | `deleteUnit` | boss.c, combat.h, enemyai.h … | 1:1+golden | selecthero_test.py, spawnmyunit_test.py, unitpool_test.py |
| 0x49338 | 0x59338 | `destroyMonster` | unitpool.c (unitpool_destroy_monster, u-BM5.85; golden tests/fieldunits_test.py; arg1 sin uso CONFIRMADO; entradas 1..n-1 de la lista tipo 1 con setUnitStatus(u,4) port real) | 1:1+golden | cluster12_golden.c, cluster12_test.py, fieldunits_golden.c, fieldunits_test.py |
| 0x5ca54 | 0x6ca54 | `drawAlphaUnit` | combat.c (combat_draw_alpha_unit, u-BM5.86; golden tests/unitdraw_test.py; u[0xc9]=3, *(int*)(u+0xcc)=0x64, drawUnit(u, u[0x92]-scrollX, u[0x94]-scrollY, -1) 4 args (CONFIRMADO u-BM5.53), u[0xc9]=0 al final) | 1:1+golden | unitdraw_golden.c, unitdraw_test.py |
| 0x5b11c | 0x6b11c | `drawKill` | kill.c, kill.h | 1:1+golden | kill_golden.c, kill_test.py |
| 0x22a00 | 0x32a00 | `drawLoadStatus` | boot.c, boot.h | 1:1+golden | loadstatus_test.py |
| 0x47eb0 | 0x57eb0 | `drawNPCName` | main.c, npcname.c, npcname.h … | 1:1+golden | ui_test.py |
| 0x44d50 | 0x54d50 | `drawNormalSizeUnit` | paperdoll.c, paperdoll.h | 1:1+golden | frame_test.py, frametint_test.py, scaled_test.py |
| 0x454b8 | 0x554b8 | `drawScalingUnit` | main.c, paperdoll.c, paperdoll.h … | 1:1+golden | frametint_test.py, scaled_test.py |
| 0x5c83c | 0x6c83c | `drawUnit` | camera.h, main.c, paperdoll.c … | 1:1+golden | blittint_test.py, frametint_test.py, scaled_test.py, unitdraw_golden.c, unitdraw_test.py |
| 0x46eb8 | 0x56eb8 | `drawUnitHalo` | combat.c (combat_draw_unit_halo, u-BM5.86; golden tests/unitdraw_test.py; tabla halos ELF 0x77840 = {0,4,2,3,-1,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,4,0}; ERRATAS §13.2: img = combat_imgs[tipo+6] no idx+6; SetAlpha de 1 arg, no (alpha,200); DrawImageEX (img,x,y,4,7,1) no (x,y,img); tipo 0x68 SÍ dibuja — tabla[0x15]=0) | 1:1+golden | unitdraw_golden.c, unitdraw_test.py |
| 0x60730 | 0x70730 | `drawUnitImg` | boss.h, paperdoll.c, paperdoll.h | 1:1+golden | blittint_test.py, frametint_test.py, scaled_test.py |
| 0x4bfd4 | 0x5bfd4 | `drawWarStat` | hud.c, hud.h, levelup.c … | 1:1+golden | ui_test.py |
| 0x238cc | 0x338cc | `dropUnit` | cutscene.c, cutscene.h, event.c … | 1:1+golden | attack_test.py, setallunitposition_golden.c, setallunitposition_test.py, spawnmyunit_test.py, unitpool_test.py, zone_test.py |
| 0x4e0f4 | 0x5e0f4 | `dropValidCheck` | drop.c, drop.h | 1:1+golden | drop_test.py |
| 0x4ee08 | 0x5ee08 | `getAutoLootState` | drop.c, drop.h | 1:1+golden | droptick_golden.c, droptick_test.py |
| 0x5b338 | 0x6b338 | `getCurrentWeaponType` | combat.c (combat_get_current_weapon_type, u-BM5.82; golden tests/grenadewtype_test.py; errata §14.2: s1==2 devuelve 2 SIN mirar style2 y style2==3 devuelve 0 — el contrato inventaba style2 in {2,3} -> 4) | 1:1+golden | grenadewtype_golden.c, grenadewtype_test.py |
| 0x4e7f8 | 0x5e7f8 | `getDropItem` | drop.c, drop.h | 1:1+golden | dropget_golden.c, dropget_test.py, droplot_golden.c, droplot_test.py, droptick_test.py |
| 0x5b44c | 0x6b44c | `getEnemyType` | blade.c, rayapp.c, reward.c … | 1:1+golden | attack_test.py, blade_test.py, combo_test.py, reward_golden.c |
| 0x5fd74 | 0x6fd74 | `getExp` | event.c, levelup.c, levelup.h … | 1:1+golden | levelup_golden.c, levelup_test.py, reward_golden.c |
| 0x479f0 | 0x579f0 | `getGameReadyStatus` | zone.h | 1:1+golden | zone_test.py |
| 0x28da0 | 0x38da0 | `getLogoStatus` | boot.c, shop.c | 1:1+golden | bootlogo_test.py, combo_test.py |
| 0x1d33c | 0x2d33c | `getRegistExperience` | save.c, save.h | 1:1+golden | initdropitem_golden.c |
| 0x50d9c | 0x60d9c | `getRewardFromTarget` | enemyai.h, levelup.h, reward.c … | 1:1+golden | levelup_golden.c, reward_golden.c, reward_test.py |
| 0x5c258 | 0x6c258 | `getSetNameDefineIdx` | paperdoll.c, paperdoll.h, rayapp.c | 1:1+golden | gsdi_golden.c, gsdi_test.py |
| 0x2471c | 0x3471c | `getStatusValue` | event.c, event.h, main.c … | 1:1+golden | event_test.py |
| 0x60da2 | 0x70da2 | `getTargetDirection` | skill.c, skill.h | 1:1+golden | attack_test.py, combo_test.py, grenadewtype_test.py, skill_test.py |
| 0x60dd2 | 0x70dd2 | `getTargetDirection1` | enemyai.c | 1:1+golden | combo_test.py |
| 0x60d3c | 0x70d3c | `getTargetDirectionU` | combat.c, combat.h | 1:1+golden | attack_test.py, combo_test.py |
| 0x46dc0 | 0x56dc0 | `getUnitFromPool` | rayapp.c, unitpool.c, unitpool.h | 1:1+golden | save_test.py, unitpool_test.py |
| 0x4e9b0 | 0x5e9b0 | `handleLootDropItem` | drop.c, drop.h | 1:1+golden | droplot_golden.c, droplot_test.py |
| 0x4ee18 | 0x5ee18 | `handleRemoveDropItem` | drop.c, drop.h | 1:1+golden | droptick_golden.c, droptick_test.py |
| 0x4eddc | 0x5eddc | `initDropItem` | drop.c, drop.h, tests/initdropitem_golden.c, tests/initdropitem_test.py | 1:1+golden | initdropitem_golden.c, initdropitem_test.py |
| 0x4b30c | 0x5b30c | `isAlert` | alert.c, alert.h | 1:1+golden | alert_golden.c, alert_test.py, updategameplaying_jt_test.py |
| 0x58d48 | 0x68d48 | `isHeroUnit` | combat.c, combat.h, cutscene.h … | 1:1+golden | buffs_test.py, levelup_golden.c, plusability_golden.c, skillbuff_golden.c, unitstatus_golden.c |
| 0x5b804 | 0x6b804 | `isThisPortalUnit` | minimap.c, minimap.h | 1:1+golden | combo_test.py |
| 0x5fca4 | 0x6fca4 | `levelUp` | levelup.c, levelup.h | 1:1+golden | levelup_golden.c, levelup_test.py, reward_golden.c |
| 0x47ab8 | 0x57ab8 | `loadFieldEnemy` | unitpool.c, unitpool.h, tests/setallunitposition_golden.c, tests/setallunitposition_test.py | 1:1+golden | setallunitposition_golden.c, setallunitposition_test.py, updategameplaying_jt_test.py |
| 0x5a2b4 | 0x6a2b4 | `moveFieldUnitToTarget` | enemyai.c, enemyai.h | 1:1+golden | bosstgt_test.py, combo_test.py |
| 0x58c80 | 0x68c80 | `newGameUnit` | unitpool.c, unitpool.h, tests/newgameunit_test.py | 1:1+golden | bootload_test.py, newgameunit_golden.c, newgameunit_test.py |
| 0x4b3f0 | 0x5b3f0 | `nextAlert` | alert.c, alert.h, popup.c … | 1:1+golden | alert_golden.c, alert_test.py, popup_golden.c, popup_test.py |
| 0x4b350 | 0x5b350 | `putNewAlert` | alert.c, alert.h, event.c … | 1:1+golden | alert_golden.c, alert_test.py |
| 0x5aace | 0x6aace | `readDataUnit` | save.c, save.h | 1:1+golden | save_golden.c, save_test.py |
| 0x47d78 | 0x57d78 | `removeUnitFromGroup` | unitpool.c, unitpool.h, tests/removeunitfromgroup_golden.c, tests/removeunitfromgroup_test.py | 1:1+golden | removeunitfromgroup_golden.c, removeunitfromgroup_test.py |
| 0x23598 | 0x33598 | `removeUnitPosition` | camera.c, camera.h, combat.c … | 1:1+golden | combo_test.py |
| 0x4fa8c | 0x5fa8c | `resetJoyPad4iPad` | ingamemenu.c, ingamemenu.h, tests/resetjoypad_golden.c, tests/resetjoypad_test.py | 1:1+golden | resetjoypad_golden.c, resetjoypad_test.py |
| 0x4fb5c | 0x5fb5c | `resetJoyPadTouchdata4iPad` | ingamemenu.c, ingamemenu.h, tests/resetjoypad_golden.c, tests/resetjoypad_test.py | 1:1+golden | loadimgs_test.py, resetjoypad_golden.c, resetjoypad_test.py |
| 0x5aeb4 | 0x6aeb4 | `resetKill` | kill.c, kill.h, zone.c … | 1:1+golden | kill_golden.c, kill_test.py |
| 0x2366c | 0x3366c | `resetMapBoard` | move.c, move.h, tests/resetmapboard_golden.c, tests/resetmapboard_test.py | 1:1+golden | resetmapboard_golden.c, resetmapboard_test.py |
| 0x60e54 | 0x70e54 | `resetMyMoney` | shop.c, shop.h | 1:1+golden | combo_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_smkey_test.py, shop_smtouch_test.py |
| 0x5d174 | 0x6d174 | `resetMyStat` | ingamemenu.c, ingamemenu.h, levelup.c … | 1:1+golden | ingamemenu_test.py, inven_usi_test.py, levelup_golden.c, levelup_test.py, mystat_test.py, resetstat_test.py, save_test.py, setnewunitanditem_test.py, statupgradetouch_golden.c, statupgradetouch_test.py |
| 0x5ad1a | 0x6ad1a | `resetOurUnitStat` | unitpool.c, unitpool.h | 1:1+golden | rourstat_test.py, spawnmyunit_test.py |
| 0x284cc | 0x384cc | `resetSlotSum` | inventory.c, inventory.h, save.c | 1:1+golden | inven_rsum_test.py, save_golden.c, save_test.py, u116_wlong_golden.c, u117_joypad_golden.c, u118_list_golden.c, u119_recovery_golden.c, u120_checkfile_golden.c, u121_datakey_golden.c, u122_lzma_golden.c, u123_packet_golden.c, useslot_golden.c, useslot_test.py |
| 0x28548 | 0x38548 | `resetSlotSumItemId` | inventory.c, inventory.h, main.c | 1:1+golden | inven_rsum_test.py |
| 0x46d64 | 0x56d64 | `returnUnitToPool` | paperdoll.c `paperdoll_return_unit_to_pool` (u559, cadena 11 freeMy + clearMyField como hook u209 + *g_nFreeMemory=0; golden tests/freemy_golden.c `r` + tests/freemy_test.py 29/29); anterior: ENTENDIDO (PENDIENTE de portar, bloqueada por freeMy<Slot> §3.2, todos porteados en u558) | 1:1+golden | bootload_test.py, clearfieldallunit_test.py, fieldunits_golden.c, removeunitfromgroup_test.py |
| 0x47b80 | 0x57b80 | `searchAndSetEnemyTarget` | combat.c, enemyai.c, enemyai.h | 1:1+golden | attack_test.py, combo_test.py |
| 0x491e4 | 0x591e4 | `searchUnit` | unitpool.c, unitpool.h, tests/searchunit_golden.c, tests/searchunit_test.py | 1:1+golden | searchunit_golden.c, searchunit_test.py |
| 0x49220 | 0x59220 | `searchUnitByPos` | unitpool.c, unitpool.h, tests/searchunit_golden.c, tests/searchunit_test.py | 1:1+golden | searchunit_golden.c, searchunit_test.py |
| 0x474a0 | 0x574a0 | `setAllUnitPosition` | unitpool.c, unitpool.h, tests/setallunitposition_golden.c, tests/setallunitposition_test.py | 1:1+golden | bossevt_test.py, setallunitposition_golden.c, setallunitposition_test.py, updategameplaying_jt_test.py |
| 0x4edcc | 0x5edcc | `setAutoLootState` | drop.c, drop.h | 1:1+golden | dropaloot_golden.c, dropaloot_test.py, initdropitem_golden.c, initdropitem_test.py, inven_rmitem_test.py |
| 0x4e6ec | 0x5e6ec | `setDropItem` | drop.c, drop.h, reward.h | 1:1+golden | drop_test.py |
| 0x596f4 | 0x696f4 | `setEnemyUnitType` | unitpool.c, unitpool.h | 1:1+golden | unitpool_test.py |
| 0x22850 | 0x32850 | `setGamePlayStatus` | boot.c, boot.h, ingamemenu.c … | 1:1+golden | bootconfirm_test.py, bootinit_test.py, bootload_test.py, bootlogo_test.py, gemwrite_golden.c, ingamemenu_test.py, inven_usi_test.py, save_list_test.py, save_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_skey_test.py, shop_stouch_test.py, zone_dmenu_test.py |
| 0x479e0 | 0x579e0 | `setGameReadyStatus` | unitpool.c, unitpool.h, tests/searchunit_golden.c, tests/searchunit_test.py | 1:1+golden | searchunit_golden.c, searchunit_test.py |
| 0x29eac | 0x39eac | `setGameStatusGameMenu` | boot.c, boot.h, ingamemenu.c … | 1:1+golden | bootconfirm_test.py, bootinit_test.py, bootload_test.py, bootlogo_test.py, gemwrite_golden.c, ingamemenu_test.py, save_list_test.py, save_test.py, selecthero_test.py, zone_dmenu_test.py |
| 0x4a8c4 | 0x5a8c4 | `setGameStatusGamePlaying` | audio.h, cutscene.c, cutscene.h … | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, inven_usi_test.py, sceneinput_test.py, zone_dmenu_test.py, zone_golden.c, zone_test.py |
| 0x58db4 | 0x68db4 | `setHeroStartPos` | unitpool.c, unitpool.h, tests/setnewunitanditem_golden.c, tests/setnewunitanditem_test.py | 1:1+golden | setnewunitanditem_test.py |
| 0x28d90 | 0x38d90 | `setLogoStatus` | boot.c | 1:1+golden | bootinit_test.py, bootlogo_test.py, combo_test.py |
| 0x5fda8 | 0x6fda8 | `setMyStat` | levelup.h, main.c, move.c … | 1:1+golden | attack_test.py, bossevt_golden.c, combo_test.py, hud_test.py, inven_usi_test.py, levelup_golden.c, levelup_test.py, move_test.py, mystat_test.py, resetstat_test.py, save_test.py, setnewunitanditem_test.py, spawnmyunit_test.py, statupgradetouch_golden.c, statupgradetouch_test.py |
| 0x5a870 | 0x6a870 | `setNewTarget` | enemyai.c, enemyai.h | 1:1+golden | bosstgt_test.py, combo_test.py |
| 0x4d76c | 0x5d76c | `setNewUnitAndItem` | unitpool.c, unitpool.h, tests/setnewunitanditem_test.py | 1:1+golden | setnewunitanditem_golden.c, setnewunitanditem_test.py |
| 0x59724 | 0x69724 | `setNpcUnitType` | npc.h, unitpool.c, unitpool.h | 1:1+golden | unitpool_test.py |
| 0x5975c | 0x6975c | `setOurUnitType` | npc.h, unitpool.c, unitpool.h | 1:1+golden | setnewunitanditem_test.py, spawnmyunit_test.py, unitpool_test.py |
| 0x1d32c | 0x2d32c | `setRegistExperience` | save.c, save.h | 1:1+golden | initdropitem_golden.c, save_test.py |
| 0x58de8 | 0x68de8 | `setUnitDirection` | boss.h, combat.c, combat.h … | 1:1+golden | combo_test.py |
| 0x59290 | 0x69290 | `setUnitImageNumber` | main.c, paperdoll.c, paperdoll.h … | 1:1+golden | bosstgt_golden.c, npc_test.py, unitpool_test.py |
| 0x235d0 | 0x335d0 | `setUnitMapObjPosition` | camera.c, camera.h, main.c … | 1:1+golden | combo_test.py, frame_test.py, setallunitposition_golden.c, setallunitposition_test.py, unitpool_test.py |
| 0x58d94 | 0x68d94 | `setUnitObjPosition` | npc.h, unitpool.c, unitpool.h | 1:1+golden | bossevt_test.py, unitpool_test.py |
| 0x58df0 | 0x68df0 | `setUnitStatus` | blade.c, boss.c, boss.h … | 1:1+golden | bosstgt_golden.c, cluster12_test.py, combo_test.py, event_test.py, fieldunits_golden.c, fieldunits_test.py, scaled_test.py, spawnmyunit_test.py, unitstat_test.py, unitstatus_golden.c, unitstatus_test.py, zone_dmenu_test.py, zone_test.py |
| 0x4926c | 0x5926c | `spawnMonster` | main.c, unitpool.c, unitpool.h … | 1:1+golden | unitpool_test.py, unitstat_test.py |
| 0x5b898 | 0x6b898 | `spawnMyUnit` | unitpool.c, unitpool.h | 1:1+golden | spawnmyunit_test.py |
| 0x30cb0 | 0x40cb0 | `statUpgradeTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | statupgradetouch_golden.c, statupgradetouch_test.py |
| 0x54808 | 0x64808 | `unitWarMove` | main.c, move.c, move.h … | 1:1+golden | move_test.py |
| 0x570b0 | 0x670b0 | `updateChaseEnemyPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x54260 | 0x64260 | `updateEnemyUnitCommon` | enemyai.c, enemyai.h, rayapp.c | 1:1+golden | combo_test.py |
| 0x5b078 | 0x6b078 | `updateKill` | kill.c, kill.h | 1:1+golden | kill_golden.c, kill_test.py |
| 0x56f28 | 0x66f28 | `updateMovingToEnemyPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x58ecc | 0x68ecc | `updateUnitActionCount` | main.c, rayapp.c, selecthero.c … | 1:1+golden | boss_test.py, unitstat_test.py, updategameplaying_jt_test.py |
| 0x56f88 | 0x66f88 | `updateUnitMovingForward` | skill.c, skill.h, main.c, unitpool.c | 1:1+golden | attack_test.py |
| 0x5a8f6 | 0x6a8f6 | `writeDataUnit` | save.c, save.h | 1:1+golden | save_golden.c, save_test.py |

### ITEMS (DB/INTERFAZ)

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x4f070 | 0x5f070 | `checkAutoLootItem` | zone.c, zone.h | 1:1+golden | dropaloot_golden.c, dropaloot_test.py, updategameplaying_jt_test.py |
| 0x2c5e0 | 0x3c5e0 | `deleteMultiItemPopupKey` | shop.c, shop.h (u100) | 1:1+golden | ingamemenu_test.py, shop_bmdraw_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_seldraw_test.py |
| 0x2c770 | 0x3c770 | `deleteMultiItemPopupTouch` | shop.c, shop.h (u100) | 1:1+golden | shop_bmdraw_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_seldraw_test.py |
| 0x28ad8 | 0x38ad8 | `drawDeleteMultiItemPopup` | shop.c, shop.h (u101) | 1:1+golden | shop_bmdraw_test.py, shop_deldraw_test.py, shop_okdraw_test.py, shop_seldraw_test.py |
| 0x30ed8 | 0x40ed8 | `drawGold` | shop.c, shop.h | 1:1+golden | shop_inv_test.py |
| 0x2e9e8 | 0x3e9e8 | `drawItemSimpleInfo2` | shop.c, shop.h | 1:1+golden | shop_draw_test.py |
| 0x2f318 | 0x3f318 | `drawItemSimpleInfoUsingItemId` | main.c, shop.c, shop.h | 1:1+golden | shop_ccpop_test.py, shop_cipop_test.py, shop_dic_test.py, shop_draw_test.py |
| 0x65964 | 0x75964 | `gatherOverlapItem` | inventory.c, inventory.h, tests/inven_gov_test.py | 1:1+golden | inven_gov_test.py, inventory_golden.c, sortall_golden.c, sortinv_golden.c |
| 0x63a44 | 0x73a44 | `getFoodGroupItemId` | inventory.c, inventory.h | 1:1+golden | inven_fgi_test.py, inventory_golden.c |
| 0x643b4 | 0x743b4 | `getItemList` | shop.c, shop.h, main.c (CLI shop gil), tests/inven_gil_test.py | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, inven_gil_test.py, inven_ilist_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_skey_test.py, shop_stouch_test.py |
| 0x28324 | 0x38324 | `getItemSelectIndex` | shop.c | 1:1+golden | combo_test.py |
| 0x29b40 | 0x39b40 | `getItemStrColor` | main.c, shop.c, shop.h | 1:1+golden | dropdrawitem_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_inv_test.py |
| 0x65018 | 0x75018 | `getItemTotalCount` | inventory.c, inventory.h, main.c … | 1:1+golden | dropaloot_golden.c, dropaloot_test.py, inven_rsum_test.py, inven_stash_test.py, inventory_test.py, shop_alchemy_test.py, shop_bmkey_test.py, shop_ccpop_test.py, shop_cipop_test.py, shop_crystal_test.py |
| 0x65046 | 0x75046 | `getItemTotalNum` | inventory.c, inventory.h | 1:1+golden | inventory_test.py, shop_bmkey_test.py |
| 0x638c0 | 0x738c0 | `getItemWeaponStyle` | resetstat.h | 1:1+golden | combo_test.py |
| 0x28d80 | 0x38d80 | `getSelectIndex` | shop.c | 1:1+golden | combo_test.py, ingamemenu_golden.c |
| 0x630d4 | 0x730d4 | `getSortIndex` | question.c, question.h | 1:1+golden | combo_test.py, inven_usi_test.py, questionpopup_golden.c, questionpopup_test.py, shop_delkey_test.py, shop_deltouch_test.py |
| 0x63894 | 0x73894 | `getWeaponItemType` | inventory.c, item.c, item.h | 1:1+golden | dropget_golden.c, dropget_test.py, inven_gil_test.py, inven_mst_test.py, inven_mvs_test.py, item_set_golden.c, item_set_test.py, shop_mvitem_test.py |
| 0x65144 | 0x75144 | `itemCountPlusIdx` | inventory.c, inventory.h | 1:1+golden | combo_test.py, inven_mvs_test.py |
| 0x2db30 | 0x3db30 | `itemSelectPopupKey` | ingamemenu.c, ingamemenu.h | 1:1+golden | itemselectpopup_golden.c, itemselectpopup_test.py |
| 0x2dc50 | 0x3dc50 | `itemSelectPopupTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | itemselectpopup_golden.c, itemselectpopup_test.py |
| 0x2deb4 | 0x3deb4 | `itemSelectPopupTouch2` | ingamemenu.c, ingamemenu.h, tests/itemselectpopup_test.py | 1:1+golden | itemselectpopup_test.py |
| 0x65344 | 0x75344 | `itemUseFirstIdx` | inventory.c, inventory.h, tests/inven_ufi_test.py | 1:1+golden | inven_ufi_test.py, inventory_golden.c, useslot_golden.c, useslot_test.py |
| 0x627ae | 0x727ae | `searchEmptyIdx` | inventory.c, inventory.h | 1:1+golden | inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, shop_enckey_test.py, shop_mvitem_test.py, shop_popup_test.py |
| 0x62784 | 0x72784 | `searchItemIdx` | inventory.c, inventory.h | 1:1+golden | inven_rmitem_test.py, setnewunitanditem_golden.c, setnewunitanditem_test.py |
| 0x29e04 | 0x39e04 | `setDrawItemInfoStartY` | popup.c, popup.h, shop.c … | 1:1+golden | combo_test.py, ingamemenu_test.py |
| 0x2cba0 | 0x3cba0 | `setDrawItemInfoStartY2` | ingamemenu.c, ingamemenu.h, shop.c … | 1:1+golden | combo_test.py, ingamemenu_test.py |
| 0x64230 | 0x74230 | `setItem` | inventory.c, inventory.h, item.c … | 1:1+golden | inven_mst_test.py, inven_mvs_test.py, invenhelper_golden.c, invenhelper_test.py, inventory_test.py, item_set_golden.c, item_set_test.py, itemlevel_golden.c, itemlevel_test.py, itemselectpopup_golden.c, itemselectpopup_test.py, shop_enckey_test.py, shop_mvitem_test.py, shop_sis_golden.c, strip_test.py |
| 0x28d70 | 0x38d70 | `setSelectIndex` | ingamemenu.c, ingamemenu.h | 1:1+golden | combo_test.py, ingamemenu_test.py |
| 0x4bf24 | 0x5bf24 | `setSimpleInfo` | reward.h, unitstatus.c, unitstatus.h … | 1:1+golden | bossanim_test.py, unitstatus_golden.c, unitstatus_test.py |
| 0x63150 | 0x73150 | `useItem` | inventory.c, inventory.h, tests/inventory_golden.c, main.c | 1:1+golden | inven_udata_test.py, inven_usi_test.py, inventory_golden.c, save_readdata_test.py, useslot_golden.c, useslot_test.py |

### INVENTARIO/EQUIPO

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x49cd0 | 0x59cd0 | `addGem` | save.c, save.h | 1:1+golden | gemwrite_golden.c, gemwrite_test.py |
| 0x642d0 | 0x742d0 | `checkBlockSocketItem` | item.c, item.h, tests/inven_sck_test.py | 1:1+golden | inven_gil_test.py, inven_sck_test.py, inventory_golden.c |
| 0x64320 | 0x74320 | `checkEmptySocketItem` | item.c, item.h, tests/inven_sck_test.py | 1:1+golden | inven_gil_test.py, inven_sck_test.py, inventory_golden.c, shop_a2_test.py |
| 0x5d0c0 | 0x6d0c0 | `checkEquipGroupTypeItem` | inventory.c, inventory.h | 1:1+golden | equipgrp_golden.c |
| 0x63b3c | 0x73b3c | `checkEquipItem` | drop.h, item.c, item.h … | 1:1+golden | dropget_test.py, inven_gil_test.py, inven_sck_test.py, item_test.py, shop_a2_test.py, shop_fedraw_test.py, shop_mvitem_test.py |
| 0x65074 | 0x75074 | `checkFullInven` | inventory.c, inventory.h, main.c … | 1:1+golden | inven_mst_test.py, inventory_test.py, shop_bmkey_test.py, shop_hforge_test.py, shop_mvitem_test.py, shop_popup_test.py |
| 0x65644 | 0x75644 | `checkFullStashInven` | inventory.c, inventory.h, tests/inven_stash_test.py | 1:1+golden | inven_mvs_test.py, inven_stash_test.py |
| 0x5d144 | 0x6d144 | `checkLefthandEquipGroupTypeItem` | inventory.c, inventory.h | 1:1+golden | equipgrp_golden.c |
| 0x5d114 | 0x6d114 | `checkRighthandEquipGroupTypeItem` | inventory.c, inventory.h | 1:1+golden | equipgrp_golden.c |
| 0x281a0 | 0x381a0 | `checkWearItemInven` | shop.c, shop.h | 1:1+golden | shop_inv_test.py |
| 0x31ca4 | 0x41ca4 | `drawMyInventoryOnMenu` | shop.c, shop.h | 1:1+golden | shop_draw_test.py |
| 0x66afc | 0x76afc | `equiplimitvalue` | inventory.c, inventory.h | 1:1+golden | equipgrp_golden.c, equipgrp_test.py |
| 0x49cec | 0x59cec | `fakeSaveGemData` | save.c, save.h | 1:1+golden | gemwrite_golden.c, gemwrite_test.py |
| 0x638dc | 0x738dc | `freeTmpItemInven` | shop.c, shop.h, main.c (u115; hook legacy free_tmp_item_inven conservado) | 1:1+golden | inven_gil_test.py, inven_ilist_test.py, itemselectpopup_golden.c, itemselectpopup_test.py |
| 0x64cec | 0x74cec | `getEquipGroupItemId` | inventory.c, inventory.h | 1:1+golden | equipgrp_golden.c |
| 0x4f214 | 0x5f214 | `getInvenCooltimeCounter` | inventory.c, inventory.h | 1:1+golden | invenhelper_golden.c, invenhelper_test.py |
| 0x62930 | 0x72930 | `getItemInvenType` | inventory.c, inventory.h, main.c … | 1:1+golden | inven_gov_test.py, inven_mst_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_usi_test.py, inventory_test.py, shop_alchemy_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_mvitem_test.py |
| 0x3571c | 0x4571c | `inGameMenuEquipItemKey` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x36034 | 0x46034 | `inGameMenuEquipItemTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x35d14 | 0x45d14 | `inGameMenuItemInvenTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x3c808 | 0x4c808 | `inGameMenuStashTouch` | ingamemenu.c, ingamemenu.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x4d510 | 0x5d510 | `loadGemDataFromFile` | save.c, save.h | 1:1+golden | save_test.py, setnewunitanditem_test.py |
| 0x4d5d8 | 0x5d5d8 | `loadTempGemFile` | save.c, save.h | 1:1 | - |
| 0x65750 | 0x75750 | `moveItemInvenToStash` | inventory.c, inventory.h, tests/inven_mvs_test.py | 1:1+golden | inven_mvs_test.py, inven_stash_test.py, inventory_golden.c |
| 0x6537c | 0x7537c | `moveItemStashToInven` | inventory.c, inventory.h, tests/inven_mst_test.py | 1:1+golden | inven_mst_test.py, inventory_golden.c |
| 0x65178 | 0x75178 | `putItemToInven` | event.c, inventory.c, inventory.h … | 1:1+golden | dropget_golden.c, dropget_test.py, inven_gov_test.py, inven_mst_test.py, inventory_test.py, setnewunitanditem_golden.c, setnewunitanditem_test.py, shop_bmkey_test.py, shop_bmtouch_test.py |
| 0x6301c | 0x7301c | `removeItemFromInven` | inventory.c, inventory.h, shop.c (era stale: solo cita en event.c, sin cuerpo) | 1:1+golden | inven_gov_test.py, inven_rmitem_test.py, save_readdata_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_popup_test.py, shop_smkey_test.py, shop_smtouch_test.py |
| 0x62f88 | 0x72f88 | `removeItemFromInvenUseIdx` | inventory.c, inventory.h, shop.c, shop.h, main.c | 1:1+golden | inven_gov_test.py, inven_usi_test.py, save_readdata_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_popup_test.py, shop_smkey_test.py, shop_smtouch_test.py |
| 0x627d8 | 0x727d8 | `removeStashItem` | inventory.c, inventory.h, tests/inven_stash_test.py | 1:1+golden | inven_mvs_test.py, inven_stash_test.py |
| 0x4cf0c | 0x5cf0c | `saveGemData` | save.c, save.h | 1:1+golden | gemwrite_golden.c, gemwrite_test.py, save_test.py |
| 0x4cdd0 | 0x5cdd0 | `saveGemData2File` | save.c, save.h | 1:1+golden | gemwrite_golden.c, gemwrite_test.py |
| 0x4ce7c | 0x5ce7c | `saveTempGemFile` | save.c, save.h | 1:1+golden | gemwrite_golden.c, gemwrite_test.py |
| 0x6295c | 0x7295c | `searchItemFromInven` | ingamemenu.h, inventory.c, inventory.h … | 1:1+golden | ingamemenu_golden.c, inven_stash_test.py, inventory_test.py, questbook_golden.c, shop_bmkey_test.py, shop_bmtouch_test.py, updategameplaying_jt_test.py |
| 0x65708 | 0x75708 | `searchItemFromStash` | inventory.c, inventory.h, tests/inven_stash_test.py | 1:1+golden | inven_mvs_test.py, inven_stash_test.py |
| 0x4e284 | 0x5e284 | `setDropItemForEquip` | drop.h, reward.h | 1:1 | - |
| 0x4f204 | 0x5f204 | `setInvenCooltimeCounter` | inventory.c, inventory.h | 1:1+golden | invenhelper_golden.c, invenhelper_test.py |
| 0x4f294 | 0x5f294 | `setInvenSameGroupTypeCooltime` | inventory.c, inventory.h | 1:1+golden | invenhelper_golden.c, invenhelper_test.py |
| 0x6c0c4 | 0x7c0c4 | `showGemDataChangeWarning` | save.c, save.h | 1:1+golden | gemwarn_golden.c, gemwarn_test.py, gemwrite_golden.c |
| 0x65b78 | 0x75b78 | `sortAllItemInven` | shop.c, shop.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, shop_touch_test.py, sortall_golden.c, sortall_test.py, sortinv_golden.c |
| 0x629d8 | 0x729d8 | `sortInventory` | inventory.c, inventory.h, shop.c (u111; 6 casos via tabla uhi @0x629ea, caso 4 no-op; callers reales solo arg 0) | 1:1+golden | inven_rmitem_test.py, inven_sort_test.py, shop_delkey_test.py, shop_deltouch_test.py |
| 0x65a40 | 0x75a40 | `sortItemInven` | shop.c, shop.h | 1:1+golden | sortall_test.py, sortinv_golden.c, sortinv_test.py |
| 0x5fa70 | 0x6fa70 | `wearItem` | question.h | 1:1+golden | questionpopup_test.py, save_test.py, setnewunitanditem_test.py, shop_inv_test.py |

### QUICKSLOTS

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x49a7c | 0x59a7c | `readDataQuickSlot` | save.c, save.h | 1:1+golden | save_golden.c, save_test.py |
| 0x4f450 | 0x5f450 | `useSlot` | inventory.c, inventory.h | 1:1+golden | useslot_golden.c, useslot_test.py |
| 0x49458 | 0x59458 | `writeDataQuickSlot` | save.c, save.h | 1:1+golden | save_golden.c, save_test.py |

### EVENTOS/CUTSCENE/DIALOGO/QUEST

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x24890 | 0x34890 | `checkEvent` | event.c, event.h, main.c … | 1:1+golden | event_test.py, questemoti_golden.c, questemoti_test.py, runeol_golden.c, runeol_test.py |
| 0x24640 | 0x34640 | `checkHaveEvent` | event.c, event.h, questmenu.c … | 1:1+golden | questmenu_test.py |
| 0x63634 | 0x73634 | `checkQuestItemNum` | inventory.c, inventory.h, main.c | 1:1+golden | inven_cqin_test.py |
| 0x25274 | 0x35274 | `checkRunCutScene` | cutscene.c, cutscene.h, rayapp.c | 1:1+golden | cutscene_run_test.py |
| 0x33db0 | 0x43db0 | `checkShowQuest` | questbook.c, questbook.h | 1:1+golden | questbook_golden.c, questbook_test.py |
| 0x4a008 | 0x5a008 | `clearDialogVariable` | dialog.c, dialog.h, rayapp.c | 1:1+golden | dlgkey_golden.c, dlgkey_test.py |
| 0x4abac | 0x5abac | `dialogKeyPressed` | dialog.c, dialog.h, rayapp.c | 1:1+golden | dlgkey_golden.c, dlgkey_test.py |
| 0x48154 | 0x58154 | `drawCutScene` | cutscene.h, main.c, rayapp.c | 1:1+golden | cutscene_run_test.py |
| 0x4ac54 | 0x5ac54 | `drawDialog` | rayapp.c | 1:1+golden | raydlgdlg_golden.c, raydlgdlg_test.py |
| 0x4b388 | 0x5b388 | `drawEventPopup` | popupdraw.h, question.c, question.h | 1:1+golden | question_golden.c, question_test.py |
| 0x618ac | 0x718ac | `drawGameUIDialogueBox` | rayapp.c | 1:1+golden | raydlgbox_golden.c, raydlgbox_test.py, raydlgdlg_golden.c, raydlgdlg_test.py |
| 0x27ab0 | 0x37ab0 | `drawQuestionPopup` | popupdraw.c, popupdraw.h, shop.c … | 1:1+golden | popupdraw_test.py |
| 0x24658 | 0x34658 | `eventGateCheck` | event.c, event.h, main.c … | 1:1+golden | gate_golden.c, gate_test.py |
| 0x4b440 | 0x5b440 | `eventPopupKey` | popup.c, popup.h | 1:1+golden | popup_golden.c, popup_test.py |
| 0x4b3ba | 0x5b3ba | `eventPopupTouch` | popup.h | 1:1+golden | popup_test.py |
| 0x471d8 | 0x571d8 | `freeCutSceneImage` | cutscene.c, cutscene.h | 1:1+golden | csi_golden.c, csi_test.py |
| 0x2778c | 0x3778c | `getDrawEventTime` | eventtime.c, eventtime.h | 1:1+golden | eventtime_golden.c, eventtime_test.py |
| 0x2779c | 0x3779c | `getEventPlayTime` | eventtime.c, eventtime.h, shop.c | 1:1+golden | eventtime_golden.c, eventtime_test.py |
| 0x277ac | 0x377ac | `getEventTotalPlayTime` | eventtime.c, eventtime.h | 1:1+golden | eventtime_golden.c, eventtime_test.py |
| 0x29910 | 0x39910 | `getQuestList` | quest.h, questbook.c, questbook.h | 1:1+golden | questbook_golden.c, questbook_test.py |
| 0x22e24 | 0x32e24 | `getTouchEvent` | ingamemenu.c, ingamemenu.h, popup.h … | 1:1+golden | blsimpleinfo_test.py, opttouch_golden.c, opttouch_test.py, popup_test.py, ptouch_test.py, shop_bmtouch_test.py, shop_deltouch_test.py, shop_enctouch_test.py, shop_fctouch_test.py, shop_fetouch_test.py, shop_mtouch_test.py, shop_smtouch_test.py, shop_stouch_test.py, statupgradetouch_test.py, zone_dmenu_test.py |
| 0x2b050 | 0x3b050 | `leftRightQuestionPopupKey` | question.c, question.h | 1:1+golden | question_test.py |
| 0x470c0 | 0x570c0 | `loadCutSceneImage` | cutscene.c, cutscene.h, rayapp.c | 1:1+golden | raydlgcsi_golden.c, raydlgcsi_test.py |
| 0x24584 | 0x34584 | `loadEvent` | event.c, event.h, main.c … | 1:1+golden | event_test.py, mapsweep_golden.c, mapsweep_test.py |
| 0x4a6b8 | 0x5a6b8 | `nextDialogSetting` | cutscene.h, dialog.c, dialog.h … | 1:1+golden | dlgkey_golden.c, sceneinput_golden.c, updategameplaying_jt_test.py |
| 0x22f88 | 0x32f88 | `pressTouchKeyEvent` | popup.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, opttouch_golden.c, opttouch_test.py, popup_test.py, popupdraw_test.py, ptouch_test.py |
| 0x245dc | 0x345dc | `putEvent` | boss.h, cutscene.c, cutscene.h … | 1:1+golden | cutscene_run_test.py, event_test.py, eventtime_test.py, ingamemenu_test.py, move_test.py, questmenu_test.py, setallunitposition_test.py, war_test.py, zone_test.py |
| 0x46c58 | 0x56c58 | `putQuestReceiveData` | event.c, quest.c, quest.h … | 1:1+golden | quest_golden.c, quest_test.py |
| 0x2b1f8 | 0x3b1f8 | `questionPopupKey` | main.c, popupdraw.h, question.c … | 1:1+golden | question_golden.c, question_test.py, shop_a2_test.py, shop_cikey_test.py |
| 0x27b84 | 0x37b84 | `questionPopupTouch` | main.c, shop.c, shop.h | 1:1+golden | questionpopup_golden.c, questionpopup_test.py, shop_a2_test.py, shop_cikey_test.py |
| 0x46ca4 | 0x56ca4 | `removeQuestReceiveData` | event.c, quest.c, quest.h | 1:1+golden | quest_golden.c, quest_test.py, zone_dmenu_test.py |
| 0x252c8 | 0x352c8 | `runCutScene` | camera.h, cutscene.c, cutscene.h … | 1:1+golden | cutscene_run_test.py, quest_golden.c, quest_test.py |
| 0x276e0 | 0x376e0 | `runEvent` | event.c, event.h, main.c … | 1:1+golden | event_test.py, runeol_golden.c, runeol_test.py |
| 0x275b8 | 0x375b8 | `runEventOneLine` | event.c, event.h | 1:1+golden | runeol_golden.c, runeol_test.py |
| 0x24d40 | 0x34d40 | `searchDialogCheck` | event.c, event.h, questemoti.h | 1:1+golden | questemoti_test.py |
| 0x2516c | 0x3516c | `setCutScene` | cutscene.c, cutscene.h, event.c … | 1:1+golden | cutscene_test.py, effectstate_golden.c, effectstate_test.py, event_test.py |
| 0x4af8c | 0x5af8c | `setEventPopup` | alert.h | 1:1+golden | alert_golden.c |
| 0x261a8 | 0x361a8 | `startEventPlayTime` | eventtime.c, eventtime.h, rayapp.c … | 1:1+golden | eventtime_golden.c, eventtime_test.py |
| 0x2771c | 0x3771c | `updateEventPlayTime` | eventtime.c, eventtime.h | 1:1+golden | eventtime_golden.c, eventtime_test.py |

### MAPA/MOVIMIENTO/NPC/CAMARA

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x60d04 | 0x70d04 | `cOtP` | camera.c, camera.h, drop.c … | 1:1+golden | bossevt_test.py, camera_test.py, drop_test.py, inven_usi_test.py, questmenu_test.py, save_readdata_test.py, u124_readdata_golden.c, unitpool_test.py, zone_golden.c, zone_test.py |
| 0x60d10 | 0x70d10 | `cPtO` | camera.c, camera.h, combat.c … | 1:1+golden | bosstgt_test.py, combo_test.py, drop_test.py, searchunit_test.py, spawnmyunit_test.py, unitpool_test.py, zone_golden.c, zone_test.py |
| 0x2452c | 0x3452c | `checkNextFieldMovePos` | move.c, move.h | 1:1+golden | move_test.py |
| 0x2447c | 0x3447c | `checkNpcBox` | event.c, event.h, questmenu.c | 1:1+golden | questmenu_test.py |
| 0x2369c | 0x3369c | `checkPositionMove` | map.c, move.c, move.h | 1:1+golden | bosstgt_golden.c, bosstgt_test.py, combo_test.py, unitpool_test.py |
| 0x23728 | 0x33728 | `checkPositionMoveO` | boss.c, combat.c, combat.h … | 1:1+golden | combo_test.py, unitpool_test.py |
| 0x58cd8 | 0x68cd8 | `clearMyField` | paperdoll.c `paperdoll_clear_my_field` (u560, hook freeParticleObjectUsingIndex 0x67c10; golden tests/freemy_golden.c `c`/`h` + tests/freemy_test.py 34/34); anterior: contract_map §7.14 (u209) | REVISAR-CITA | - |
| 0x394e0 | 0x494e0 | `createDetailMiniMap` | main.c, minimap.c, minimap.h … | 1:1+golden | ui_test.py |
| 0x39aa4 | 0x49aa4 | `createFullMap` | main.c, map.c, map.h … | 1:1+golden | frame_test.py |
| 0x3d30c | 0x4d30c | `drawDetailMiniMap` | main.c, minimap.h, rayapp.c | 1:1+golden | mm2_golden.c, mm2_test.py, ui_test.py |
| 0x3d4f8 | 0x4d4f8 | `drawDetailMiniMap2` | minimap.c, minimap.h, rayapp.c | 1:1+golden | mm2_golden.c, mm2_test.py |
| 0x23b3c | 0x33b3c | `drawMap` | camera.h, main.c, map.c … | 1:1+golden | frame_test.py, objdraw_test.py, uibox_test.py |
| 0x41098 | 0x51098 | `drawMiniMap` | main.c, minimap.c, minimap.h … | 1:1+golden | ui_test.py |
| 0x60e16 | 0x70e16 | `getDivideDirection` | skill.c, skill.h | 1:1+golden | attack_test.py |
| 0x60d20 | 0x70d20 | `getMiniDirectionOld` | enemyai.h, paperdoll.c, paperdoll.h | 1:1+golden | combo_test.py, effectobj_golden.c |
| 0x60dfe | 0x70dfe | `getRotateDirection` | move.c, move.h, rayapp.c | 1:1+golden | combo_test.py, skill_test.py |
| 0x59a74 | 0x69a74 | `getWallDirection` | enemyai.c, enemyai.h | 1:1+golden | combo_test.py |
| 0x25b6c | 0x35b6c | `loadMap` | main.c, map.c, map.h … | 1:1+golden | mapsweep_golden.c, mapsweep_test.py, move_test.py, npc_test.py, updategameplaying_jt_test.py |
| 0x59cc8 | 0x69cc8 | `moveMap` | main.c, move.c, move.h … | 1:1+golden | combo_test.py, move_test.py |
| 0x5a12c | 0x6a12c | `moveMapP` | combat.c, combat.h, cutscene.c … | 1:1+golden | combo_test.py |
| 0x62d60 | 0x72d60 | `removeCopyItem` | inventory.c, inventory.h, shop.c (u110; wrapper u26_remove_copy_item firma 1:1 (id, idx), hook solo op legacy a2) | 1:1+golden | inven_gov_test.py, inven_rmitem_test.py, inven_sort_test.py, shop_popup_test.py |
| 0x23fe4 | 0x33fe4 | `setCamera` | camera.c, camera.h, cutscene.c … | 1:1+golden | bossevt_test.py, camera_test.py, frame_test.py, questmenu_test.py |
| 0x49370 | 0x59370 | `setNewFreeMove` | enemyai.c, enemyai.h | 1:1+golden | combo_test.py |
| 0x56d80 | 0x66d80 | `updateBaseMovingPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x24098 | 0x34098 | `updateCamera` | camera.c, camera.h, cutscene.c … | 1:1+golden | bossevt_test.py, camera_test.py, frame_test.py, questmenu_test.py |
| 0x571d0 | 0x671d0 | `updateRandomRotationMovingPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x56ddc | 0x66ddc | `updateStraightPauseMovingPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |

### PAPERDOLL/OBJETOS ESCENA

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x59884 | 0x69884 | `changeArmor` | paperdoll.c `paperdoll_change_armor` (u562, u8 @0xc, free gate <= 0x7f (bhi), load gate >= 0 SIGNED (blt); loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | 1:1+golden | change_test.py, combo_test.py, costume_test.py, dlgkey_test.py, effectimg_test.py, effectobj_test.py, grpbox_test.py, ingamemenu_test.py, inven_cqin_test.py, inven_fgi_test.py, inven_mvs_test.py, inven_sck_test.py, inven_stash_test.py, inven_usi_test.py, rourstat_test.py, shop_a2_test.py, shop_bmkey_test.py, shop_cipop_test.py, shop_delkey_test.py, shop_dinchant_test.py, shop_fckey_test.py, shop_gemdraw_test.py, shop_mkey_test.py, shop_skey_test.py, shop_smkey_test.py, sortinv_golden.c, sortinv_test.py |
| 0x597e4 | 0x697e4 | `changeBody` | paperdoll.c `paperdoll_change_body` (u562, s16 @8, free 0x58fd8 / load 0x59020, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x598fc | 0x698fc | `changeEtclayer` | paperdoll.c `paperdoll_change_etclayer` (u562, u8 @0x10, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x59864 | 0x69864 | `changeHead` | paperdoll.c `paperdoll_change_head` (u562, s8 @7, free 0x58f80 / load 0x58fc8, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x59844 | 0x69844 | `changeHelmet` | paperdoll.c `paperdoll_change_helmet` (u562, s8 @6, free 0x58f28 / load 0x58f70, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x598c0 | 0x698c0 | `changeLefthand` | paperdoll.c `paperdoll_change_lefthand` (u562, u8 @0xe, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x598a2 | 0x698a2 | `changeRighthand` | paperdoll.c `paperdoll_change_righthand` (u562, u8 @0xd, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x59804 | 0x69804 | `changeSetAnim` | paperdoll.c `paperdoll_change_setanim` (u562, s16 @4, free 0x590d8 / load 0x59120, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | 1:1+golden | freemy_golden.c, freemy_test.py |
| 0x597c4 | 0x697c4 | `changeShield` | paperdoll.c `paperdoll_change_shield` (u562, s8 @0xb, free 0x59084 / load 0x590c8, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | 1:1+golden | change_golden.c, change_test.py |
| 0x59824 | 0x69824 | `changeSword` | paperdoll.c `paperdoll_change_sword` (u562, s8 @0xa, free 0x59030 / load 0x59074, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x441ac | 0x541ac | `checkAndFreeArmor` | paperdoll.c `paperdoll_check_and_free_armor` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x43b30 | 0x53b30 | `checkAndFreeBody` | paperdoll.c `paperdoll_check_and_free_body` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x44a54 | 0x54a54 | `checkAndFreeEtclayer` | paperdoll.c `paperdoll_check_and_free_etclayer` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x43930 | 0x53930 | `checkAndFreeHead` | paperdoll.c `paperdoll_check_and_free_head` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x43730 | 0x53730 | `checkAndFreeHelmet` | paperdoll.c `paperdoll_check_and_free_helmet` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | 1:1+golden | checkfree_golden.c, checkfree_test.py |
| 0x44610 | 0x54610 | `checkAndFreeLefthand` | paperdoll.c `paperdoll_check_and_free_lefthand` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x443c8 | 0x543c8 | `checkAndFreeRighthand` | paperdoll.c `paperdoll_check_and_free_righthand` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x44d30 | 0x54d30 | `checkAndFreeSetAndAnim` | paperdoll.c `paperdoll_check_and_free_setanim` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x43f94 | 0x53f94 | `checkAndFreeShield` | paperdoll.c `paperdoll_check_and_free_shield` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x43d4c | 0x53d4c | `checkAndFreeSword` | paperdoll.c `paperdoll_check_and_free_sword` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x58d1c | 0x68d1c | `checkMonsterCostumeStatus` | paperdoll.c, paperdoll.h | 1:1+golden | npc_test.py |
| 0x57074 | 0x67074 | `deleteMovingEffectObject` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x46094 | 0x56094 | `drawMapObject` | camera.h, main.c, map.c … | 1:1+golden | frame_test.py, objdraw_test.py |
| 0x45f58 | 0x55f58 | `drawObjectAnimation` | objdraw.h | 1:1+golden | objdraw_test.py |
| 0x466a0 | 0x566a0 | `drawObjectEffect` | map.c `map_draw_object_effect` (u563, STUB original: bx lr verificado en ASM — no-op; port 1:1 vacío; golden tests/objscene_test.py); anterior: — — entendido en docs/contract_paperdoll.md §7 (u149, sin port) | 1:1+golden | objscene_golden.c, objscene_test.py |
| 0x45f10 | 0x55f10 | `drawObjectShadow` | objdraw.c, objdraw.h | 1:1+golden | objdraw_test.py |
| 0x4a09c | 0x5a09c | `freeDialogHeadImg` | dialog.c, dialog.h, rayapp.c … | 1:1+golden | selecthero_test.py |
| 0x66b68 | 0x76b68 | `freeEffectObjectUsingIndex` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x45e14 | 0x55e14 | `freeImageGameObject` | map.c `map_free_image_game_object` (u563, if (obj[1]) GL_DestroyTexture 0x6cc84 + null (u201 confirmada); golden tests/objscene_test.py); anterior: contract_paperdoll §7 (u201 verificada: if (obj[+4]) GL_DestroyTexture 0x6cc84 + null; 12 B; callers loadObject 0x472d0 / freeObject 0x47344) | 1:1+golden | objscene_golden.c, objscene_test.py |
| 0x590d8 | 0x690d8 | `freeMyAnim` | paperdoll.c `paperdoll_free_my_anim` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x59140 | 0x69140 | `freeMyArmor` | paperdoll.c `paperdoll_free_my_armor` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x58fd8 | 0x68fd8 | `freeMyBody` | paperdoll.c `paperdoll_free_my_body` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x59780 | 0x69780 | `freeMyEtclayer` | paperdoll.c `paperdoll_free_my_etclayer` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x58f80 | 0x68f80 | `freeMyHead` | paperdoll.c `paperdoll_free_my_head` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x58f28 | 0x68f28 | `freeMyHelmet` | paperdoll.c `paperdoll_free_my_helmet` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | 1:1+golden | freemy_golden.c, freemy_test.py |
| 0x591e8 | 0x691e8 | `freeMyLefthand` | paperdoll.c `paperdoll_free_my_lefthand` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x59194 | 0x69194 | `freeMyRighthand` | paperdoll.c `paperdoll_free_my_righthand` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x59084 | 0x69084 | `freeMyShield` | paperdoll.c `paperdoll_free_my_shield` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | 1:1+golden | setnewunitanditem_test.py |
| 0x59030 | 0x69030 | `freeMySword` | paperdoll.c `paperdoll_free_my_sword` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x5993c | 0x6993c | `getBodyCostumeImgIdx` | paperdoll.c `paperdoll_get_body_costume_img_idx` (u561, 172 pares (s16,s16) en *(GOT 0x798f4)=0x7c912, cota 0xac iter; no-match -> -1 literal @0x59978; golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) | 1:1+golden | costume_test.py, herochs_test.py |
| 0x5999c | 0x6999c | `getBootsCostumeImgNo` | paperdoll.c `paperdoll_get_boots_costume_img_no` (u561, fold id<=0xe -> (s8)id, si no (s8)(u8)(id-0x25); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) | 1:1+golden | alert_golden.c, alert_test.py, attack_test.py, blade_test.py, bladeinfo_test.py, blittint_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, bootconfirm_test.py, bootlogo_test.py, boss_test.py, bossevt_test.py, bossready_boss_test.py, bossready_golden.c, bossready_test.py, bosstgt_golden.c, bosstgt_test.py, buffs_golden.c, buffs_test.py, change_test.py, cluster12_test.py, combatimgs_test.py, combo_test.py, costume_golden.c, costume_test.py, critprint_test.py, cutscene_test.py, databuff_golden.c, defmode_test.py, dialog_test.py, dlgkey_golden.c, dlgkey_test.py, dmgprint_test.py, drop_golden.c, dropaloot_golden.c, dropaloot_test.py, dropdrawitem_test.py, droplot_golden.c, droplot_test.py, effectobj_golden.c, effectobj_test.py, equipgrp_test.py, event_test.py, eventtime_golden.c, eventtime_test.py, fieldunits_test.py, frame_test.py, frametint_test.py, freemy_test.py, gate_golden.c, gemwrite_test.py, grenadedraw_golden.c, grenadedraw_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_test.py, herochs_golden.c, herochs_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_golden.c, ingamemenu_test.py, inven_cqin_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, itemlevel_test.py, itemselectpopup_test.py, keyevt_golden.c, keyevt_test.py, keyinfo_golden.c, kill_golden.c, kill_test.py, loadmy_test.py, loadstatus_test.py, mapsweep_golden.c, mapsweep_test.py, misc283_test.py, mmenu_test.py, npc_test.py, objanchor_test.py, opttouch_test.py, particle_golden.c, particle_update_test.py, plusability_golden.c, plusability_test.py, popup_test.py, popupdraw_test.py, purchase_test.py, quest_golden.c, quest_test.py, questbook_test.py, questbookui_golden.c, questbookui_test.py, questemoti_golden.c, questemoti_test.py, question_test.py, questionpopup_test.py, questmenu_test.py, quickslot_test.py, raydlgdlg_test.py, removeunitfromgroup_test.py, resetmapboard_test.py, resetstat_test.py, reward_golden.c, reward_test.py, rourstat_test.py, save_golden.c, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, save_wlong_test.py, scaled_test.py, sceneinput_test.py, screenfx_golden.c, screenfx_test.py, selecthero_test.py, setallunitposition_test.py, setnewunitanditem_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cikey_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_popup_test.py, shop_rmitem_test.py, shop_seldraw_test.py, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, skillexec_test.py, skillfx_test.py, sortall_golden.c, sortall_test.py, sortinv_golden.c, sortinv_test.py, soundq_golden.c, soundq_test.py, spawnmyunit_test.py, strip_test.py, texex_test.py, touchevent_test.py, u118_list_golden.c, u124_readdata_golden.c, uibox_test.py, unitdraw_test.py, unitpool_test.py, unitstatus_golden.c, unitstatus_test.py, useslot_test.py, war_test.py, zone_dmenu_test.py, zone_test.py |
| 0x5991c | 0x6991c | `getCostumeImgNo` | paperdoll.c `paperdoll_get_costume_img_no` (u561, tabla *(GOT 0x795f0)=0xe7bc2 stride 0x1a, byte +4; id<0 -> 0; golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) | 1:1+golden | costume_golden.c, costume_test.py |
| 0x66bcc | 0x76bcc | `getEffectObjectUsingIndex` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |
| 0x599ac | 0x699ac | `getEtclayerCostumeImgNo` | paperdoll.c `paperdoll_get_etclayer_costume_img_no` (u561, fold id<=0xe -> (s8)id, si no (s8)(u8)(id-0x27); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) | 1:1+golden | alert_golden.c, alert_test.py, attack_test.py, blade_test.py, bladeinfo_test.py, blittint_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, bootconfirm_test.py, bootlogo_test.py, boss_test.py, bossevt_test.py, bossready_boss_test.py, bossready_golden.c, bossready_test.py, bosstgt_golden.c, bosstgt_test.py, buffs_golden.c, buffs_test.py, change_test.py, cluster12_test.py, combatimgs_test.py, combo_test.py, costume_golden.c, costume_test.py, critprint_test.py, cutscene_test.py, databuff_golden.c, defmode_test.py, dialog_test.py, dlgkey_golden.c, dlgkey_test.py, dmgprint_test.py, drop_golden.c, dropaloot_golden.c, dropaloot_test.py, dropdrawitem_test.py, droplot_golden.c, droplot_test.py, effectobj_golden.c, effectobj_test.py, equipgrp_test.py, event_test.py, eventtime_golden.c, eventtime_test.py, fieldunits_test.py, frame_test.py, frametint_test.py, freemy_test.py, gate_golden.c, gemwrite_test.py, grenadedraw_golden.c, grenadedraw_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_test.py, herochs_golden.c, herochs_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_golden.c, ingamemenu_test.py, inven_cqin_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, itemlevel_test.py, itemselectpopup_test.py, keyevt_golden.c, keyevt_test.py, keyinfo_golden.c, kill_golden.c, kill_test.py, loadmy_test.py, loadstatus_test.py, mapsweep_golden.c, mapsweep_test.py, misc283_test.py, mmenu_test.py, npc_test.py, objanchor_test.py, opttouch_test.py, particle_golden.c, particle_update_test.py, plusability_golden.c, plusability_test.py, popup_test.py, popupdraw_test.py, purchase_test.py, quest_golden.c, quest_test.py, questbook_test.py, questbookui_golden.c, questbookui_test.py, questemoti_golden.c, questemoti_test.py, question_test.py, questionpopup_test.py, questmenu_test.py, quickslot_test.py, raydlgdlg_test.py, removeunitfromgroup_test.py, resetmapboard_test.py, resetstat_test.py, reward_golden.c, reward_test.py, rourstat_test.py, save_golden.c, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, save_wlong_test.py, scaled_test.py, sceneinput_test.py, screenfx_golden.c, screenfx_test.py, selecthero_test.py, setallunitposition_test.py, setnewunitanditem_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cikey_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_popup_test.py, shop_rmitem_test.py, shop_seldraw_test.py, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, skillexec_test.py, skillfx_test.py, sortall_golden.c, sortall_test.py, sortinv_golden.c, sortinv_test.py, soundq_golden.c, soundq_test.py, spawnmyunit_test.py, strip_test.py, texex_test.py, touchevent_test.py, u118_list_golden.c, u124_readdata_golden.c, uibox_test.py, unitdraw_test.py, unitpool_test.py, unitstatus_golden.c, unitstatus_test.py, useslot_test.py, war_test.py, zone_dmenu_test.py, zone_test.py |
| 0x5998c | 0x6998c | `getLefthandCostumeImgNo` | paperdoll.c `paperdoll_get_lefthand_costume_img_no` (u561, fold id<=0xe -> (s8)id, si no (s8)(u8)(id-0x23); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) | 1:1+golden | alert_golden.c, alert_test.py, attack_test.py, blade_test.py, bladeinfo_test.py, blittint_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, bootconfirm_test.py, bootlogo_test.py, boss_test.py, bossevt_test.py, bossready_boss_test.py, bossready_golden.c, bossready_test.py, bosstgt_golden.c, bosstgt_test.py, buffs_golden.c, buffs_test.py, change_test.py, cluster12_test.py, combatimgs_test.py, combo_test.py, costume_golden.c, costume_test.py, critprint_test.py, cutscene_test.py, databuff_golden.c, defmode_test.py, dialog_test.py, dlgkey_golden.c, dlgkey_test.py, dmgprint_test.py, drop_golden.c, dropaloot_golden.c, dropaloot_test.py, dropdrawitem_test.py, droplot_golden.c, droplot_test.py, effectobj_golden.c, effectobj_test.py, equipgrp_test.py, event_test.py, eventtime_golden.c, eventtime_test.py, fieldunits_test.py, frame_test.py, frametint_test.py, freemy_test.py, gate_golden.c, gemwrite_test.py, grenadedraw_golden.c, grenadedraw_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_test.py, herochs_golden.c, herochs_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_golden.c, ingamemenu_test.py, inven_cqin_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, itemlevel_test.py, itemselectpopup_test.py, keyevt_golden.c, keyevt_test.py, keyinfo_golden.c, kill_golden.c, kill_test.py, loadmy_test.py, loadstatus_test.py, mapsweep_golden.c, mapsweep_test.py, misc283_test.py, mmenu_test.py, npc_test.py, objanchor_test.py, opttouch_test.py, particle_golden.c, particle_update_test.py, plusability_golden.c, plusability_test.py, popup_test.py, popupdraw_test.py, purchase_test.py, quest_golden.c, quest_test.py, questbook_test.py, questbookui_golden.c, questbookui_test.py, questemoti_golden.c, questemoti_test.py, question_test.py, questionpopup_test.py, questmenu_test.py, quickslot_test.py, raydlgdlg_test.py, removeunitfromgroup_test.py, resetmapboard_test.py, resetstat_test.py, reward_golden.c, reward_test.py, rourstat_test.py, save_golden.c, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, save_wlong_test.py, scaled_test.py, sceneinput_test.py, screenfx_golden.c, screenfx_test.py, selecthero_test.py, setallunitposition_test.py, setnewunitanditem_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cikey_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_popup_test.py, shop_rmitem_test.py, shop_seldraw_test.py, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, skillexec_test.py, skillfx_test.py, sortall_golden.c, sortall_test.py, sortinv_golden.c, sortinv_test.py, soundq_golden.c, soundq_test.py, spawnmyunit_test.py, strip_test.py, texex_test.py, touchevent_test.py, u118_list_golden.c, u124_readdata_golden.c, uibox_test.py, unitdraw_test.py, unitpool_test.py, unitstatus_golden.c, unitstatus_test.py, useslot_test.py, war_test.py, zone_dmenu_test.py, zone_test.py |
| 0x56a28 | 0x66a28 | `getMultiObjectCount` | skill.c, skill.h | 1:1+golden | attack_test.py |
| 0x5997c | 0x6997c | `getRighthandCostumeImgNo` | paperdoll.c `paperdoll_get_righthand_costume_img_no` (u561, fold id<=0xe SIGNED (errata §4) -> (s8)id, si no (s8)(u8)(id-0x14); golden tests/costume_golden.c + tests/costume_test.py 114/114); anterior: — — entendido en docs/contract_paperdoll.md §4 (u147, sin port) | 1:1+golden | alert_golden.c, alert_test.py, attack_test.py, blade_test.py, bladeinfo_test.py, blittint_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, bootconfirm_test.py, bootlogo_test.py, boss_test.py, bossevt_test.py, bossready_boss_test.py, bossready_golden.c, bossready_test.py, bosstgt_golden.c, bosstgt_test.py, buffs_golden.c, buffs_test.py, change_test.py, cluster12_test.py, combatimgs_test.py, combo_test.py, costume_golden.c, costume_test.py, critprint_test.py, cutscene_test.py, databuff_golden.c, defmode_test.py, dialog_test.py, dlgkey_golden.c, dlgkey_test.py, dmgprint_test.py, drop_golden.c, dropaloot_golden.c, dropaloot_test.py, dropdrawitem_test.py, droplot_golden.c, droplot_test.py, effectobj_golden.c, effectobj_test.py, equipgrp_test.py, event_test.py, eventtime_golden.c, eventtime_test.py, fieldunits_test.py, frame_test.py, frametint_test.py, freemy_test.py, gate_golden.c, gemwrite_test.py, grenadedraw_golden.c, grenadedraw_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_test.py, herochs_golden.c, herochs_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_golden.c, ingamemenu_test.py, inven_cqin_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, itemlevel_test.py, itemselectpopup_test.py, keyevt_golden.c, keyevt_test.py, keyinfo_golden.c, kill_golden.c, kill_test.py, loadmy_test.py, loadstatus_test.py, mapsweep_golden.c, mapsweep_test.py, misc283_test.py, mmenu_test.py, npc_test.py, objanchor_test.py, opttouch_test.py, particle_golden.c, particle_update_test.py, plusability_golden.c, plusability_test.py, popup_test.py, popupdraw_test.py, purchase_test.py, quest_golden.c, quest_test.py, questbook_test.py, questbookui_golden.c, questbookui_test.py, questemoti_golden.c, questemoti_test.py, question_test.py, questionpopup_test.py, questmenu_test.py, quickslot_test.py, raydlgdlg_test.py, removeunitfromgroup_test.py, resetmapboard_test.py, resetstat_test.py, reward_golden.c, reward_test.py, rourstat_test.py, save_golden.c, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, save_wlong_test.py, scaled_test.py, sceneinput_test.py, screenfx_golden.c, screenfx_test.py, selecthero_test.py, setallunitposition_test.py, setnewunitanditem_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cikey_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_popup_test.py, shop_rmitem_test.py, shop_seldraw_test.py, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, skillexec_test.py, skillfx_test.py, sortall_golden.c, sortall_test.py, sortinv_golden.c, sortinv_test.py, soundq_golden.c, soundq_test.py, spawnmyunit_test.py, strip_test.py, texex_test.py, touchevent_test.py, u118_list_golden.c, u124_readdata_golden.c, uibox_test.py, unitdraw_test.py, unitpool_test.py, unitstatus_golden.c, unitstatus_test.py, useslot_test.py, war_test.py, zone_dmenu_test.py, zone_test.py |
| 0x4a0b8 | 0x5a0b8 | `loadDialogHeadImg` | rayapp.c, selecthero.c, selecthero.h | 1:1 | - |
| 0x45d4c | 0x55d4c | `loadImageGameObject` | map.c, map.h | 1:1+golden | objanchor_test.py |
| 0x59120 | 0x69120 | `loadMyAnim` | paperdoll.c `paperdoll_load_my_anim` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (hook s->load_my, bl 0x59120 @0x5ab24); cuerpo sin port (hook sin wiring); entendido en docs/contract_paperdoll.md §3.1 (u147) | 1:1+golden | loadmy_golden.c, loadmy_test.py |
| 0x59130 | 0x69130 | `loadMyArmor` | paperdoll.c `paperdoll_load_my_armor` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | 1:1+golden | change_test.py |
| 0x59020 | 0x69020 | `loadMyBody` | paperdoll.c `paperdoll_load_my_body` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | REVISAR-CITA | - |
| 0x59280 | 0x69280 | `loadMyEtclayer` | paperdoll.c `paperdoll_load_my_etclayer` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | REVISAR-CITA | - |
| 0x58fc8 | 0x68fc8 | `loadMyHead` | paperdoll.c `paperdoll_load_my_head` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (bl 0x58fc8 @0x5ab40); cuerpo sin port; entendido en docs/contract_paperdoll.md §3.1 (u147) | REVISAR-CITA | - |
| 0x58f70 | 0x68f70 | `loadMyHelmet` | paperdoll.c `paperdoll_load_my_helmet` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | REVISAR-CITA | - |
| 0x591d8 | 0x691d8 | `loadMyLefthand` | paperdoll.c `paperdoll_load_my_lefthand` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | REVISAR-CITA | - |
| 0x59184 | 0x69184 | `loadMyRighthand` | paperdoll.c `paperdoll_load_my_righthand` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | REVISAR-CITA | - |
| 0x590c8 | 0x690c8 | `loadMyShield` | paperdoll.c `paperdoll_load_my_shield` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) | 1:1+golden | grpbox_golden.c, grpbox_test.py |
| 0x59074 | 0x69074 | `loadMySword` | paperdoll.c `paperdoll_load_my_sword` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (SAVE_LMY_SWORD, bl 0x59074); estela del arma adaptada en rayapp.c; cuerpo sin port; entendido en docs/contract_paperdoll.md §3.1 (u147) | REVISAR-CITA | - |
| 0x5a1c0 | 0x6a1c0 | `moveMapSword` | combat.c, combat.h, main.c … | 1:1+golden | combo_test.py |
| 0x45d46 | 0x55d46 | `newGameObject` | map.c `map_new_game_object` (u563, obj[0] = id (1 word); golden tests/objscene_golden.c + tests/objscene_test.py 26/26); anterior: — — entendido en docs/contract_paperdoll.md §7 (u149, sin port) | 1:1+golden | objscene_golden.c, objscene_test.py |
| 0x46cf4 | 0x56cf4 | `setHeroCharSetNumber` | u564 port/src/paperdoll.c/h + golden tests/herochs_*; errata §7 (arg0 via tabla 0x14) | 1:1+golden | herochs_golden.c, herochs_test.py |
| 0x56e34 | 0x66e34 | `updateRighthandRotationMovingPos` | skill.c, skill.h, main.c | 1:1+golden | attack_test.py |

### HUD/UI COMUN

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x350f4 | 0x450f4 | `buttonInfoWindowKey` | shop.c, shop.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py |
| 0x35924 | 0x45924 | `buttonInfoWindowTouch2` | main.c, shop.c, shop.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, shop_touch_test.py |
| 0x2b2d8 | 0x3b2d8 | `drawBasePopup` | popupdraw.c, popupdraw.h, shop.c … | 1:1+golden | popupdraw_test.py, ptouch_test.py, shop_hforge_test.py, shop_popup_test.py |
| 0x60bdc | 0x70bdc | `drawCancelButton` | mainmenu.h, optionsmenu.h, selecthero.c … | 1:1+golden | ingamemenu_draw_test.py, mmenu_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, shop_hforge_test.py, zone_dmenu_test.py |
| 0x617a4 | 0x717a4 | `drawGameUIActiveBox` | shop.c, shop.h | 1:1+golden | shop_gemdraw_test.py, shop_inv_test.py |
| 0x60ea8 | 0x70ea8 | `drawGameUIBase4EdgeBox` | grp.c, grp.h | 1:1+golden | ebox_golden.c, ebox_test.py |
| 0x61208 | 0x71208 | `drawGameUIBaseWidthBox` | grp.c, grp.h, mainmenu.c | 1:1+golden | wbox_golden.c, wbox_test.py |
| 0x61670 | 0x71670 | `drawGameUIBox` | grp.c, grp.h, minimap.c … | 1:1+golden | ingamemenu_draw_test.py, shop_bmdraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_fcdraw_test.py, shop_gemdraw_test.py, shop_okdraw_test.py, shop_seldraw_test.py, ui_test.py, zone_dmenu_test.py |
| 0x61964 | 0x71964 | `drawGameUIWidthBox` | grp.c, grp.h, mainmenu.h … | 1:1+golden | ingamemenu_draw_test.py, mmenu_test.py, shop_bmdraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, shop_okdraw_test.py, shop_seldraw_test.py, zone_dmenu_test.py |
| 0x6084c | 0x7084c | `drawImageNumber` | kill.h | 1:1+golden | critprint_test.py, killnum_golden.c, killnum_test.py |
| 0x2797c | 0x3797c | `drawImagePopup` | popupdraw.c, popupdraw.h, question.c … | 1:1+golden | popupdraw_test.py |
| 0x3d2bc | 0x4d2bc | `drawKeyInfo` | minimap.h | 1:1+golden | keyinfo_golden.c, keyinfo_test.py |
| 0x27910 | 0x37910 | `drawMutiBoxPopup` | popupdraw.c, popupdraw.h, question.c … | 1:1+golden | popupdraw_golden.c, popupdraw_test.py |
| 0x28580 | 0x38580 | `drawOkPopupBox` | shop.c, shop.h (u102) | 1:1+golden | shop_bmdraw_test.py, shop_deldraw_test.py, shop_okdraw_test.py, shop_seldraw_test.py |
| 0x27c34 | 0x37c34 | `drawProcessingPopup` | popupdraw.c, popupdraw.h | 1:1+golden | popupdraw_test.py |
| 0x27868 | 0x37868 | `drawSimpleBaseBGPopup` | popupdraw.c, popupdraw.h | 1:1+golden | popupdraw_test.py |
| 0x278b8 | 0x378b8 | `drawSimplePopup` | popupdraw.c, popupdraw.h, question.c … | 1:1+golden | popupdraw_golden.c, popupdraw_test.py |
| 0x28cf4 | 0x38cf4 | `getBoxUIInfo` | ingamemenu.c, ingamemenu.h, shop.c | 1:1+golden | combo_test.py |
| 0x28d64 | 0x38d64 | `getButtonUIInfo` | shop.c | 1:1+golden | combo_test.py, ingamemenu_golden.c |
| 0x277bc | 0x377bc | `getPopupArea` | main.c, popup.c, popup.h … | 1:1+golden | popup_golden.c, popup_test.py, ptouch_test.py, shop_ccpop_test.py |
| 0x2785c | 0x3785c | `getPopupInfo` | popup.c, popup.h, popupdraw.c … | 1:1+golden | popup_golden.c, popup_test.py |
| 0x277e8 | 0x377e8 | `getPopupNextStepType` | popup.c, popup.h | 1:1+golden | popup_test.py |
| 0x277c8 | 0x377c8 | `getPopupType` | popup.c, popup.h, popupdraw.c … | 1:1+golden | popup_test.py |
| 0x29b8c | 0x39b8c | `getSelectedButtonType` | ingamemenu.c, ingamemenu.h, tests/ingamemenu_golden.c | 1:1+golden | ingamemenu_golden.c, ingamemenu_sbt_test.py |
| 0x2cb30 | 0x3cb30 | `initPopupInfo` | popup.c, popup.h | 1:1+golden | popup_test.py |
| 0x28cd0 | 0x38cd0 | `setBoxUIInfo` | ingamemenu.c, ingamemenu.h | 1:1+golden | combo_test.py |
| 0x29b5c | 0x39b5c | `setButtonInfoIndex` | ingamemenu.c, ingamemenu.h, popup.c … | 1:1+golden | combo_test.py, ingamemenu_test.py |
| 0x28d00 | 0x38d00 | `setButtonUIBaseInfo` | ingamemenu.c, ingamemenu.h | 1:1+golden | combo_test.py |
| 0x28d2c | 0x38d2c | `setButtonUIInfoByBoxInfo` | ingamemenu.c, ingamemenu.h | 1:1+golden | combo_test.py |
| 0x2b334 | 0x3b334 | `setPopupInfo` | combat.c, ingamemenu.c, ingamemenu.h … | 1:1+golden | ingamemenu_test.py, inven_usi_test.py, popup_golden.c, popup_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_mkey_test.py, shop_popup_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, zone_dmenu_test.py |
| 0x277d8 | 0x377d8 | `setPopupNextStepType` | popup.c, popup.h | 1:1+golden | ingamemenu_test.py, popup_golden.c, popup_test.py |
| 0x277fc | 0x377fc | `setPopupPos` | popup.c, popup.h | 1:1+golden | popup_test.py, popupdraw_test.py |
| 0x29e14 | 0x39e14 | `setPopupType` | boot.c, ingamemenu.c, ingamemenu.h … | 1:1+golden | blsimpleinfo_test.py, ingamemenu_test.py, itemselectpopup_test.py, popup_golden.c, popup_test.py, question_test.py, questionpopup_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, statupgradetouch_test.py, zone_dmenu_test.py |
| 0x29b7c | 0x39b7c | `setSelectedButtonType` | ingamemenu.c, ingamemenu.h, tests/ingamemenu_golden.c | 1:1+golden | ingamemenu_golden.c, ingamemenu_sbt_test.py, itemselectpopup_test.py |
| 0x48ff8 | 0x58ff8 | `settingDisplayTxt` | zone.h | 1:1+golden | settxt_golden.c, settxt_test.py |
| 0x2b294 | 0x3b294 | `totalPopupKey` | popupdraw.c, popupdraw.h | 1:1+golden | popupdraw_test.py |
| 0x27a78 | 0x37a78 | `totalPopupTouch` | popupdraw.c, popupdraw.h, shop.c | 1:1+golden | popupdraw_test.py, ptouch_test.py |
| 0x4eec4 | 0x5eec4 | `updateDrawWar` | war.c, war.h | 1:1+golden | war_golden.c, war_test.py |

### INPUT (TOUCH/KEY/PAD)

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x2a4ac | 0x3a4ac | `gameTitleKey` | boot.c, boot.h, rayapp.c | 1:1+golden | bootconfirm_test.py |
| 0x2a4d0 | 0x3a4d0 | `gameTitleTouch` | boot.c, boot.h, rayapp.c | 1:1+golden | bootconfirm_test.py |
| 0x22b20 | 0x32b20 | `keyPressed2` | keyevt.c, keyevt.h | 1:1+golden | keyevt_golden.c, keyevt_test.py |
| 0x22b58 | 0x32b58 | `keyReleased2` | keyevt.c, keyevt.h | 1:1+golden | keyevt_golden.c, keyevt_test.py |
| 0x2a324 | 0x3a324 | `mainMenuKey` | boot.h, mainmenu.c, mainmenu.h … | 1:1+golden | mmenu_golden.c, mmenu_test.py |
| 0x2a3d0 | 0x3a3d0 | `mainMenuTouch` | boot.h, mainmenu.c, mainmenu.h … | 1:1+golden | mmenu_golden.c, mmenu_test.py |
| 0x22d60 | 0x32d60 | `readyTouchPress` | ingamemenu.c, ingamemenu.h, mainmenu.h … | 1:1+golden | blsimpleinfo_golden.c, blsimpleinfo_test.py, bootconfirm_test.py, ingamemenu_test.py, itemselectpopup_golden.c, itemselectpopup_test.py, opttouch_golden.c, opttouch_test.py, popup_test.py, popupdraw_test.py, ptouch_test.py, questionpopup_test.py, sceneinput_test.py, shop_bmtouch_test.py, shop_deltouch_test.py, shop_enctouch_test.py, shop_fctouch_test.py, shop_fetouch_test.py, shop_mtouch_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_touch_test.py, statupgradetouch_golden.c, statupgradetouch_test.py, touchevent_golden.c, touchevent_test.py, zone_dmenu_test.py |
| 0x3a938 | 0x4a938 | `selectWeaponKey` | selecthero.c, selecthero.h, zone.c | 1:1+golden | selecthero_golden.c, selecthero_test.py |

### LOOP PRINCIPAL/JUEGO

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x23098 | 0x33098 | `GameMainInit` | boot.h | 1:1 | - |
| 0x54f6a | 0x64f6a | `caseD_4` | move.c | 1:1 | - |
| 0x4ea18 | 0x5ea18 | `checkAndDo` | rayapp.c | 1:1 | - |
| 0x53bb4 | 0x63bb4 | `checkDefenseMode` | combat.c | 1:1 | - |
| 0x39d50 | 0x49d50 | `drawGage` | hud.h | 1:1+golden | hudgage_golden.c, hudgage_test.py |
| 0x47de0 | 0x57de0 | `drawHPMPGage` | hud.h, main.c, rayapp.c | 1:1+golden | hud_test.py |
| 0x61c98 | 0x71c98 | `drawProcessingAni` | popupdraw.c, popupdraw.h | 1:1+golden | popupdraw_test.py |
| 0x2a7f0 | 0x3a7f0 | `drawViolence` | boot.c | 1:1+golden | bootlogo_test.py |
| 0x4778c | 0x5778c | `flyMeToTheMoon` | combat.h, rayapp.c | 1:1+golden | combo_test.py, skill_test.py |
| 0x606b8 | 0x706b8 | `freeGamePlayingImgs` | zone.c, zone.h | 1:1+golden | bootload_test.py, gpi_golden.c, gpi_test.py, lgpi_golden.c, lgpi_test.py |
| 0x4f75c | 0x5f75c | `gamePlayingKeyPressed` | keyevt.c, keyevt.h | 1:1+golden | keyevt_test.py |
| 0x47274 | 0x57274 | `gamePlayingKeyReleased` | keyevt.c, keyevt.h | 1:1+golden | keyevt_test.py |
| 0x55f80 | 0x65f80 | `gamePlayingPaint` | hud.c, hud.h, levelup.h … | 1:1+golden | levelup_golden.c, shop_sis_golden.c, shop_sis_test.py |
| 0x61db4 | 0x71db4 | `getProcessTime` | boot.c, boot.h | 1:1+golden | bootlogo_test.py, combo_test.py |
| 0x225b0 | 0x325b0 | `initFunction` | mystat.h | 1:1 | - |
| 0x536c8 | 0x636c8 | `initGamePlaying` | boot.c, quest.c, quest.h … | 1:1+golden | bootload_test.py, inven_stash_test.py, quest_golden.c |
| 0x230e4 | 0x330e4 | `paintGame` | boot.h | 1:1 | - |
| 0x22ec4 | 0x32ec4 | `paintGame2` | audio.h, boot.c, boot.h … | 1:1 | - |
| 0x262ec | 0x362ec | `runResult` | event.c, event.h, levelup.h … | 1:1+golden | event_test.py, inven_ilist_test.py, inven_stash_test.py, levelup_golden.c, mapsweep_golden.c, quest_test.py, runeol_golden.c, runeol_test.py |
| 0x23e78 | 0x33e78 | `setDrawLimit` | camera.c, camera.h, main.c … | 1:1+golden | camera_test.py, questmenu_test.py |
| 0x61d9c | 0x71d9c | `setProcessTime` | boot.c | 1:1+golden | bootlogo_test.py, combo_test.py |
| 0x27c10 | 0x37c10 | `setProcessingType` | popup.c, popup.h | 1:1+golden | ingamemenu_test.py, popup_golden.c, popup_test.py |
| 0x22934 | 0x32934 | `startGameInit` | boot.c, boot.h | 1:1+golden | bootinit_test.py |
| 0x230d8 | 0x330d8 | `updateGame` | boot.h, rayapp.c | 1:1+golden | dlgkey_test.py, kill_golden.c, updategameplaying_jt_test.py, zone_golden.c, zone_test.py |
| 0x22d0c | 0x32d0c | `updateGame2` | boot.c, boot.h, kill.c … | 1:1+golden | blsimpleinfo_test.py, kill_golden.c |
| 0x55718 | 0x65718 | `updateGamePlaying` | cutscene.h, dialog.c, dialog.h … | 1:1+golden | dlgkey_test.py, updategameplaying_jt_test.py, zone_golden.c, zone_test.py |
| 0x54f78 | 0x64f78 | `updateOurLeader` | rayapp.c | 1:1 | - |
| 0x22d40 | 0x32d40 | `updateTimeCount` | kill.c, kill.h | 1:1+golden | kill_golden.c |

### BOOT/MENU/FLUJO

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x598de | 0x698de | `changeBoots` | paperdoll.c `paperdoll_change_boots` (u562, u8 @0xf, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) | REVISAR-CITA | - |
| 0x4482c | 0x5482c | `checkAndFreeBoots` | paperdoll.c `paperdoll_check_and_free_boots` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) | REVISAR-CITA | - |
| 0x28ee0 | 0x38ee0 | `drawGameTitle` | boot.c, openimgs.h, optionsmenu.c … | 1:1+golden | shop_fekey_test.py |
| 0x29338 | 0x39338 | `drawMainMenu` | mainmenu.c, mainmenu.h, openimgs.h … | 1:1+golden | mmenu_test.py |
| 0x292b4 | 0x392b4 | `drawMainMenuBG` | boot.c, mainmenu.c, mainmenu.h … | 1:1+golden | shop_mtouch_test.py |
| 0x2d8bc | 0x3d8bc | `drawMainMenuOption` | grp.c, optionsmenu.c, optionsmenu.h … | 1:1 | - |
| 0x3af70 | 0x4af70 | `drawNewGame` | mainmenu.h, rayapp.c, selecthero.h | 1:1 | - |
| 0x28e3c | 0x38e3c | `drawOddyArtsLogo` | boot.c | 1:1+golden | bootlogo_test.py |
| 0x2a4e8 | 0x3a4e8 | `drawPublishLogo` | boot.c | 1:1 | - |
| 0x5923c | 0x6923c | `freeMyBoots` | paperdoll.c `paperdoll_free_my_boots` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) | REVISAR-CITA | - |
| 0x28db4 | 0x38db4 | `handleLogo` | boot.c, boot.h | 1:1+golden | bootlogo_test.py |

### AUDIO/VIBRACION

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x6c168 | 0x7c168 | `BGM_GetSoundNumber` | audio.c, audio.h, rayapp.c | 1:1+golden | soundq_golden.c, soundq_test.py |
| 0x6c134 | 0x7c134 | `BGM_LoadResource` | audio.h | 1:1+golden | soundq_test.py |
| 0x6c106 | 0x7c106 | `BGM_PauseMusic` | audio.h | 1:1 | - |
| 0x6c0fe | 0x7c0fe | `BGM_PlayMusic` | audio.h | 1:1 | - |
| 0x6c114 | 0x7c114 | `BGM_SetSoundNumber` | audio.h | 1:1+golden | soundq_golden.c, soundq_test.py |
| 0x6c124 | 0x7c124 | `BGM_StopMusic` | audio.c, audio.h, boot.c … | 1:1 | - |
| 0x58a20 | 0x68a20 | `play` | audio.h, boot.c, boot.h … | 1:1+golden | attack_test.py, bladeinfo_golden.c, bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, bootconfirm_test.py, bootinit_test.py, bootload_test.py, bootlogo_test.py, bossready_boss_golden.c, buffs_golden.c, dlgkey_test.py, dmgprint_golden.c, dropdrawitem_golden.c, dropget_golden.c, droplot_golden.c, droplot_test.py, eventtime_golden.c, eventtime_test.py, fieldunits_golden.c, freeimgs_golden.c, gemwrite_golden.c, gpi_golden.c, gpi_test.py, grenadewtype_golden.c, hud_test.py, hudcombat_golden.c, hudcombat_test.py, ingamemenu_draw_golden.c, ingamemenu_golden.c, ingamemenu_test.py, inven_stash_test.py, inven_usi_test.py, itemselectpopup_golden.c, itemselectpopup_test.py, keyevt_golden.c, keyevt_test.py, levelup_golden.c, lgpi_golden.c, lgpi_test.py, loadimgs_golden.c, loadimgs_test.py, missiledraw_golden.c, missiledraw_test.py, mmenu_golden.c, objdraw_test.py, popup_golden.c, popup_test.py, quest_golden.c, questbookui_golden.c, questbookui_test.py, questionpopup_golden.c, questionpopup_test.py, resetjoypad_golden.c, resetjoypad_test.py, reward_golden.c, save_golden.c, save_list_test.py, save_readdata_test.py, save_test.py, sceneinput_golden.c, sceneinput_test.py, searchunit_golden.c, selecthero_golden.c, selecthero_test.py, settxt_golden.c, settxt_test.py, shop_a2_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_hforge_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skillfx_golden.c, soundq_golden.c, soundq_test.py, statupgradetouch_golden.c, statupgradetouch_test.py, touchevent_golden.c, u118_list_golden.c, u124_readdata_golden.c, ui_test.py, unitdraw_golden.c, unitstatus_golden.c, unitstatus_test.py, updateallskill_golden.c, updategameplaying_jt_test.py, zone_dmenu_golden.c, zone_dmenu_test.py, zone_golden.c, zone_test.py |
| 0x58b64 | 0x68b64 | `play2` | audio.h, rayapp.c | 1:1+golden | soundq_golden.c, soundq_test.py |
| 0x58ad0 | 0x68ad0 | `runSound` | audio.h | 1:1+golden | soundq_golden.c, soundq_test.py |
| 0x58b48 | 0x68b48 | `stop` | cutscene.c, rayapp.c, stb_image.h … | 1:1+golden | soundq_golden.c, soundq_test.py, zone_golden.c |
| 0x60c40 | 0x70c40 | `vib` | optionsmenu.c, settings.h | 1:1+golden | settings_fix_test.c |

### TEXTO/FUENTE

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x62608 | 0x72608 | `checkStringLineNum` | popup.h | 1:1+golden | popup_test.py |
| 0x60998 | 0x70998 | `drawImageAlphabet` | optionsmenu.h, popupdraw.c, popupdraw.h … | 1:1+golden | shop_bmdraw_test.py, shop_ccpop_test.py, shop_okdraw_test.py, shop_seldraw_test.py |
| 0x622ac | 0x722ac | `drawSimpleText` | boot.c, popupdraw.c, popupdraw.h … | 1:1+golden | bladeinfo_test.py, ingamemenu_draw_test.py, shop_fcdraw_test.py, shop_fedraw_test.py, shop_gemdraw_test.py, zone_dmenu_test.py |
| 0x622cc | 0x722cc | `drawTextImage` | rayapp.c | 1:1+golden | raydlgdlg_test.py |
| 0x61e82 | 0x71e82 | `drawThickString` | selecthero.c, selecthero.h, shop.c … | 1:1+golden | ingamemenu_draw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_fcdraw_test.py, shop_gemdraw_test.py |
| 0x61e64 | 0x71e64 | `getImageStringLength` | main.c, npcname.c, npcname.h … | 1:1+golden | shop_dic_test.py |
| 0x1cc74 | 0x2cc74 | `getLocalizedString` | alert.h, gamedata.h, item.h … | 1:1+golden | gemwarn_golden.c, gemwarn_test.py, ingamemenu_draw_golden.c, inven_usi_test.py, questbookui_golden.c, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_golden.c, shop_gemdraw_test.py, ui_test.py |
| 0x62622 | 0x72622 | `getStrHalfHeight` | popupdraw.c, popupdraw.h, strhalf.c … | 1:1+golden | popupdraw_golden.c, shop_gemdraw_golden.c, shop_gemdraw_test.py, strhalf_golden.c, strhalf_test.py |
| 0x49c60 | 0x59c60 | `readDataString` | dialog.c, dialog.h | 1:1+golden | rdstr_test.py |

### EMOTICONES

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x4a68c | 0x5a68c | `clearAllDialogEmoticon` | dialog.c, dialog.h, rayapp.c | 1:1+golden | dlgkey_golden.c, dlgkey_test.py |
| 0x24e74 | 0x34e74 | `questEmoticonCheck` | event.c, quest.c, quest.h … | 1:1+golden | inven_cqin_test.py, questemoti_golden.c, questemoti_test.py |
| 0x5aeac | 0x6aeac | `setEmoticionType` | questemoti.c, questemoti.h | 1:1+golden | rourstat_test.py |

### MASCOTAS (PET)

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x5b87c | 0x6b87c | `initAllPet` | combat.c, combat.h, main.c | 1:1+golden | combo_test.py |
| 0x49fbc | 0x59fbc | `checkFreePowerDungeon` | ingamemenu.h | 1:1+golden | ingamemenu_golden.c |
| 0x49f5c | 0x59f5c | `checkNewFreePowerDungeon` | zone.h | 1:1+golden | zonefree_golden.c, zonefree_test.py |

### CARGA/GESTION IMAGENES

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x601d4 | 0x701d4 | `createChangePaletteImage` | atlas.c, rayapp.c | 1:1 | - |
| 0x60280 | 0x70280 | `createImage` | boot.c, rayapp.c, selecthero.c … | 1:1+golden | bootinit_test.py, combatimgs_test.py, loadimgs_test.py, particle_test.py, raydlgcsi_golden.c, raydlgcsi_test.py |
| 0x60454 | 0x70454 | `freePlayingImgs` | zone.c, zone.h | 1:1+golden | freeimgs_golden.c |
| 0x6066c | 0x7066c | `freeTmpImgs` | boot.c | 1:1+golden | bootlogo_test.py, freeimgs_golden.c |

### RENDER GL/GRP (middleware)

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x6cb9c | 0x7cb9c | `GL_CreateMultiTextTexture` | selecthero.h | 1:1 | - |
| 0x6cab4 | 0x7cab4 | `GL_CreateSubTextureByImage` | raster.h | 1:1+golden | createnewunitimage_test.py |
| 0x6cb58 | 0x7cb58 | `GL_CreateTextTexture` | mainmenu.h | 1:1 | - |
| 0x6c6b4 | 0x7c6b4 | `GL_DrawDataMultiString` | tables.h | 1:1+golden | npc_test.py, unitpool_test.py |
| 0x6de50 | 0x7de50 | `GL_DrawImageEX` | grp.h | 1:1+golden | loadstatus_test.py |
| 0x6c4f4 | 0x7c4f4 | `GL_DrawMultiString` | selecthero.c, selecthero.h | 1:1 | - |
| 0x6e020 | 0x7e020 | `GL_DrawShadowImage` | objdraw.c, rayapp.c | 1:1 | - |
| 0x6c414 | 0x7c414 | `GL_DrawString` | boot.c, mainmenu.c, mainmenu.h … | 1:1+golden | ingamemenu_draw_test.py, mmenu_test.py, raydlgdlg_test.py, shop_bmdraw_test.py, shop_ccpop_test.py, shop_cipop_test.py, shop_deldraw_test.py, shop_dic_test.py, shop_draw_test.py, shop_fcdraw_test.py, shop_fedraw_test.py, shop_gemdraw_test.py, shop_inv_test.py, shop_seldraw_test.py, zone_dmenu_test.py |
| 0x6da80 | 0x7da80 | `GL_DrawSubImage` | boot.c, grp.c, grp.h … | 1:1+golden | frame_test.py, killnum_golden.c, killnum_test.py, loadstatus_test.py, scaled_test.py, shop_bmdraw_test.py, shop_deldraw_test.py, shop_seldraw_test.py, texex_test.py |
| 0x6dd00 | 0x7dd00 | `GL_DrawSubImageEX` | boot.c, grp.c, grp.h … | 1:1+golden | blittint_test.py, killnum_golden.c, killnum_test.py, loadstatus_test.py, scaled_test.py, shop_bmdraw_test.py, shop_deldraw_test.py, shop_seldraw_test.py, texex_test.py |
| 0x6dbe0 | 0x7dbe0 | `GL_DrawSubImageFull` | map.c | 1:1 | - |
| 0x6d084 | 0x7d084 | `GL_FillRect` | hud.h | 1:1+golden | grpbox_test.py, hudgage_test.py |
| 0x6c288 | 0x7c288 | `GL_GetFontType` | strhalf.c, strhalf.h | 1:1+golden | strhalf_golden.c |
| 0x6c3de | 0x7c3de | `GL_GetMultilineStringHeight` | strhalf.c, strhalf.h | 1:1+golden | strhalf_golden.c |
| 0x6cda0 | 0x7cda0 | `GL_SetAlpha` | boot.c, grp.c, grp.h … | 1:1+golden | combo_test.py |
| 0x6ce00 | 0x7ce00 | `GL_SetColor` | rayapp.c | 1:1 | - |
| 0x6c278 | 0x7c278 | `GL_SetFontType` | mainmenu.h, selecthero.h, shop.c … | 1:1+golden | ingamemenu_draw_test.py, mmenu_test.py, shop_dinchant_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, zone_dmenu_test.py |
| 0x6ce88 | 0x7ce88 | `GL_SetScale` | grp.c, paperdoll.c | 1:1+golden | glscale_golden.c, glscale_test.py |
| 0x69468 | 0x79468 | `GRP_DrawBox` | grp.c, grp.h, npcname.h | 1:1+golden | grpbox_golden.c, grpbox_test.py, ingamemenu_draw_test.py, loadstatus_test.py, shop_gemdraw_test.py, zone_dmenu_test.py |
| 0x6964a | 0x7964a | `GRP_DrawImage` | kill.h, mainmenu.c, mainmenu.h … | 1:1+golden | hudtouch_test.py, ingamemenu_draw_test.py, mmenu_test.py, popupdraw_test.py, raydlgdlg_test.py, shop_bmdraw_test.py, shop_ccpop_test.py, shop_deldraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, shop_seldraw_test.py, unitdraw_golden.c |
| 0x69736 | 0x79736 | `GRP_DrawImageEX` | grp.h, objdraw.c, shop.h | 1:1+golden | hudtouch_test.py, raydlgdlg_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, unitdraw_golden.c |
| 0x69368 | 0x79368 | `GRP_DrawLine` | zone.h | 1:1+golden | keyevt_test.py |
| 0x69618 | 0x79618 | `GRP_DrawSubImage` | boot.c, grp.h, hud.c … | 1:1+golden | buffs_golden.c, buffs_test.py, combo_test.py, effectobj_test.py, hud_test.py, ingamemenu_draw_test.py, keyinfo_golden.c, keyinfo_test.py, killnum_golden.c, killnum_test.py, popupdraw_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_ccpop_test.py, shop_cipop_test.py, shop_deldraw_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_fedraw_test.py, shop_seldraw_test.py |
| 0x69668 | 0x79668 | `GRP_DrawSubImageEX` | minimap.c, objdraw.c, shop.c … | 1:1+golden | blittint_test.py, killnum_golden.c, killnum_test.py, shop_bmdraw_test.py, shop_deldraw_test.py, shop_seldraw_test.py |
| 0x694ea | 0x794ea | `GRP_FillBorderBox` | hud.h | 1:1+golden | grpbox_test.py |
| 0x69370 | 0x79370 | `GRP_FillBox` | boot.c, grp.c, grp.h … | 1:1+golden | grpbox_golden.c, grpbox_test.py, ingamemenu_draw_test.py, loadstatus_test.py, shop_bmdraw_test.py, shop_deldraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, shop_seldraw_test.py |
| 0x695f0 | 0x795f0 | `GRP_FillMapRect` | drop.h, item.c, item.h | 1:1+golden | inven_sck_test.py |
| 0x69238 | 0x79238 | `GRP_GetAlpha` | main.c, question.h, shop.h | 1:1+golden | shop_cikey_test.py |
| 0x691f8 | 0x791f8 | `GRP_GetTransparentColor` | ingamemenu.c, main.c, shop.c … | 1:1+golden | effectobj_golden.c, mmenu_test.py, shop_enctouch_test.py, shop_mtouch_test.py, shop_stouch_test.py |
| 0x697b4 | 0x797b4 | `GRP_Init` | mystat.h | 1:1+golden | grpinit_golden.c, grpinit_test.py |
| 0x6ccaa | 0x7ccaa | `GRP_SetAlign` | boot.c, grp.c, grp.h … | 1:1+golden | grpbox_test.py, killnum_test.py, raydlgbox_golden.c, raydlgbox_test.py, raydlgdlg_test.py |
| 0x69230 | 0x79230 | `GRP_SetAlpha` | grp.c, objdraw.c, rayapp.c … | 1:1+golden | critprint_test.py, grpbox_test.py, hudtouch_test.py, ingamemenu_draw_test.py, killnum_test.py, popupdraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, unitdraw_golden.c |
| 0x69228 | 0x79228 | `GRP_SetColor` | boot.c, grp.h, map.c … | 1:1+golden | blittint_test.py, ingamemenu_draw_test.py, missiledraw_test.py, mmenu_test.py, popupdraw_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_deldraw_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, shop_seldraw_test.py, zone_dmenu_test.py |
| 0x692a0 | 0x792a0 | `GRP_SetFlipType` | paperdoll.c | 1:1 | - |
| 0x69240 | 0x79240 | `GRP_SetScale` | boot.c, grp.c, grp.h … | 1:1+golden | combo_test.py, critprint_test.py, dmgprint_test.py, killnum_test.py, loadstatus_test.py, scaled_test.py, shop_bmdraw_test.py, shop_deldraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, shop_okdraw_test.py, shop_seldraw_test.py |
| 0x6927c | 0x7927c | `GRP_SetScaleType` | boot.c, kill.h | 1:1+golden | combo_test.py, ingamemenu_test.py, save_packet_test.py, save_readdata_test.py |
| 0x6928c | 0x7928c | `GRP_getScaleType` | boot.c | 1:1+golden | combo_test.py |
| 0x1adf4 | 0x2adf4 | `glBlendFunc` | grp.c, grp.h, map.c | 1:1+golden | blittint_test.py |

### PUENTE JNI/ANDROID

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x1b398 | 0x2b398 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLDraw` | boot.h | 1:1 | - |
| 0x1b2f0 | 0x2b2f0 | `Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLInit` | popupdraw.c, popupdraw.h | 1:1 | - |

### FORMATOS/MIDDLEWARE

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x6c20c | 0x7c20c | `FILE_GetResourceData` | cutscene.h | 1:1 | - |
| 0x6c214 | 0x7c214 | `FILE_SaveNSData` | settings.h | 1:1+golden | gemwrite_golden.c, gemwrite_test.py, save_golden.c, save_joypad_test.py, save_recovery_test.py, save_test.py |
| 0x6bff2 | 0x7bff2 | `MC_grpGetImageProperty` | objdraw.h | 1:1+golden | raydlgdlg_test.py |
| 0x6bfc4 | 0x7bfc4 | `MC_knlFree` | dialog.c | 1:1+golden | createnewunitimage_test.py, inven_gov_test.py, inven_ilist_test.py, save_test.py, sortinv_test.py |
| 0x6bf3c | 0x7bf3c | `PNG_Write_CRC` | atlas.c | 1:1+golden | pngcrc_golden.c, pngcrc_test.py |
| 0x6bd8c | 0x7bd8c | `UTIL_IntToByte` | save.c | 1:1+golden | save_packet_test.py, save_recovery_test.py |
| 0x6bdaa | 0x7bdaa | `UTIL_ShortToByte` | save.c | 1:1+golden | save_packet_test.py |

### LIBC/COMPILADOR

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x22fd4 | 0x32fd4 | `_INIT_0` | boot.c | 1:1 | - |
| 0x6f9ac | 0x7f9ac | `__aeabi_fcmpgt` | camera.c | 1:1 | - |
| 0x6ea94 | 0x7ea94 | `__aeabi_idivmod` | rng.h, shop.c, shop.h | 1:1+golden | inven_mvs_test.py, inven_stash_test.py, killnum_golden.c, killnum_test.py, popupdraw_test.py, shop_fcdraw_test.py, shop_fedraw_test.py |
| 0x718ac | 0x818ac | `__aeabi_uidivmod` | rayapp.c | 1:1 | - |
| 0x6e9b8 | 0x7e9b8 | `__divsi3` | cutscene.h, eventtime.c, eventtime.h … | 1:1+golden | blade_test.py, cutscene_test.py, grpinit_test.py, ingamemenu_test.py, inven_mvs_test.py, inven_stash_test.py, inven_usi_test.py, killnum_test.py, mystat_test.py, particle_update_test.py, raydlgbox_test.py, reward_test.py, rourstat_test.py, scaled_test.py, shop_bmkey_test.py, shop_dmelting_test.py, shop_fcdraw_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fetouch_test.py, uibox_test.py |
| 0x6f9c0 | 0x7f9c0 | `__fixsfsi` | grp.h | 1:1+golden | combo_test.py |
| 0x6e9a4 | 0x7e9a4 | `__gnu_thumb1_case_uhi` | ingamemenu.h | 1:1+golden | inven_sort_test.py, inven_usi_test.py, shop_hforge_test.py, updategameplaying_jt_test.py |
| 0x6e990 | 0x7e990 | `__gnu_thumb1_case_uqi` | item.c, mystat.c | 1:1+golden | bossevt_test.py, grpbox_test.py, ingamemenu_test.py, rourstat_test.py, sortinv_test.py, updategameplaying_jt_test.py |
| 0x6fa70 | 0x7fa70 | `__muldi3` | eventtime.c, eventtime.h | 1:1 | - |
| 0x1b034 | 0x2b034 | `abort` | datfile.c | 1:1+golden | effectimg_test.py, skillfx_test.py |
| 0x1ad70 | 0x2ad70 | `atoi` | boot.c, main.c, optionsmenu.c … | 1:1+golden | alert_golden.c, blsimpleinfo_golden.c, buffs_golden.c, clearfieldallunit_golden.c, clrui_golden.c, dropaloot_golden.c, effectstate_golden.c, equipgrp_golden.c, eventtime_golden.c, grenadewtype_golden.c, grpbox_golden.c, hudcombat_golden.c, hudgage_golden.c, hudtouch_golden.c, ingamemenu_draw_golden.c, invenhelper_golden.c, inventory_golden.c, item_set_golden.c, itemlevel_golden.c, killnum_golden.c, opttouch_golden.c, popup_golden.c, popupdraw_golden.c, purchase_golden.c, questbook_golden.c, questbookui_golden.c, questemoti_golden.c, questionpopup_golden.c, removeunitfromgroup_golden.c, resetjoypad_golden.c, rng_golden.c, sceneinput_golden.c, screenfx_golden.c, selecthero_golden.c, setallunitposition_golden.c, setnewunitanditem_golden.c, shop_gemdraw_golden.c, sortall_golden.c, sortinv_golden.c, uibox_golden.c, useslot_golden.c, zone_dmenu_golden.c, zone_golden.c |
| 0x1afe0 | 0x2afe0 | `close` | dialog.c, rayapp.c, stb_image_write.h | 1:1+golden | attack_test.py, bladeinfo_golden.c, bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, buffs_test.py, cluster12_golden.c, cluster12_test.py, combo_test.py, dlgkey_golden.c, dlgkey_test.py, fieldunits_golden.c, fieldunits_test.py, grenadeupd_test.py, grenadewtype_test.py, ingamemenu_test.py, itemselectpopup_golden.c, mmenu_test.py, opttouch_golden.c, opttouch_test.py, popup_test.py, questbookui_golden.c, questbookui_test.py, questionpopup_golden.c, save_golden.c, save_readdata_test.py, sceneinput_golden.c, selecthero_golden.c, selecthero_test.py, settings_fix_test.c, shop_a2_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_enctouch_test.py, shop_fctouch_test.py, shop_fetouch_test.py, shop_mtouch_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_touch_test.py, statupgradetouch_golden.c, statupgradetouch_test.py, u124_readdata_golden.c |
| 0x1ad58 | 0x2ad58 | `exit` | rayapp.c, strtable_data.h | 1:1+golden | alert_test.py, attack_test.py, blade_test.py, bladeinfo_test.py, blittint_test.py, blsimpleinfo_test.py, bootconfirm_test.py, bootinit_test.py, bootload_test.py, bootlogo_test.py, boss_test.py, bossanim_test.py, bossevt_test.py, bossready_boss_test.py, bossready_test.py, bosstgt_test.py, buffs_test.py, camera_test.py, change_test.py, checkfree_test.py, clearfieldallunit_test.py, clrui_test.py, cluster12_test.py, combatimgs_test.py, combo_test.py, costume_test.py, createnewunitimage_test.py, critprint_test.py, csi_test.py, cutscene_run_test.py, cutscene_test.py, databuff_test.py, defmode_test.py, dialog_test.py, dialogs_es_test.py, dlgkey_test.py, dmgprint_test.py, drop_test.py, dropaloot_test.py, dropdrawitem_test.py, dropget_test.py, droplot_test.py, droptick_test.py, ebox_test.py, effectimg_test.py, effectobj_test.py, effectstate_test.py, equipgrp_test.py, event_test.py, eventtime_test.py, fieldunits_test.py, frame_test.py, frametint_test.py, freeimgs_test.py, freemy_test.py, gadl_test.py, gamedata_test.py, gate_test.py, gemwarn_test.py, gemwrite_test.py, golden_test.py, gpi_test.py, grenadedraw_test.py, grenadeupd_test.py, grenadewtype_test.py, grpbox_test.py, gsdi_test.py, herochs_test.py, hud_test.py, hudcombat_test.py, hudgage_test.py, hudtouch_test.py, ingamemenu_draw_test.py, ingamemenu_sbt_test.py, ingamemenu_test.py, initdropitem_test.py, inven_cqin_test.py, inven_cui_test.py, inven_fgi_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_rsum_test.py, inven_sck_test.py, inven_sort_test.py, inven_stash_test.py, inven_udata_test.py, inven_ufi_test.py, inven_usi_test.py, invenhelper_test.py, inventory_test.py, item_set_test.py, item_test.py, itemlevel_test.py, itemselectpopup_test.py, keyevt_test.py, keyinfo_test.py, kill_test.py, killnum_test.py, levelup_test.py, lgpi_test.py, loadimgs_test.py, loadmy_test.py, loadstatus_test.py, mapsweep_test.py, misc283_test.py, missiledraw_test.py, mm2_test.py, mmenu_test.py, move_test.py, mystat_test.py, newgameunit_test.py, npc_test.py, objanchor_test.py, objdraw_test.py, objscene_test.py, opttouch_test.py, particle_test.py, particle_update_test.py, plusability_test.py, pngcrc_test.py, popup_test.py, popupdraw_test.py, ptouch_test.py, purchase_test.py, quest_test.py, questbook_test.py, questbookui_test.py, questemoti_test.py, question_test.py, questionpopup_test.py, questmenu_test.py, quickslot_test.py, rdstr_test.py, removeunitfromgroup_test.py, resetjoypad_test.py, resetmapboard_test.py, resetstat_test.py, reward_test.py, rng_test.py, save_checkfile_test.py, save_datakey_test.py, save_joypad_test.py, save_list_test.py, save_lzma_test.py, save_packet_test.py, save_readdata_test.py, save_recovery_test.py, save_test.py, save_wlong_test.py, scaled_test.py, sceneinput_test.py, screenfx_test.py, searchunit_test.py, selecthero_test.py, setallunitposition_test.py, setnewunitanditem_test.py, settings_test.py, settxt_test.py, shop_a2_test.py, shop_alchemy_test.py, shop_bmdraw_test.py, shop_bmkey_test.py, shop_bmtouch_test.py, shop_ccpop_test.py, shop_cikey_test.py, shop_cipop_test.py, shop_crystal_test.py, shop_deldraw_test.py, shop_delkey_test.py, shop_deltouch_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_enckey_test.py, shop_enctouch_test.py, shop_fcdraw_test.py, shop_fckey_test.py, shop_fctouch_test.py, shop_fedraw_test.py, shop_fekey_test.py, shop_fetouch_test.py, shop_gemdraw_test.py, shop_hforge_test.py, shop_inv_test.py, shop_melrate_test.py, shop_mkey_test.py, shop_mtouch_test.py, shop_mvitem_test.py, shop_okdraw_test.py, shop_popup_test.py, shop_rmitem_test.py, shop_seldraw_test.py, shop_sis_test.py, shop_skey_test.py, shop_smkey_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_test.py, shop_touch_test.py, skill_test.py, skillbuff_test.py, skillexec_test.py, skillfx_test.py, sortall_test.py, sortinv_test.py, soundq_test.py, statupgradetouch_test.py, strhalf_test.py, strip_test.py, texex_test.py, touchevent_test.py, ui_test.py, uibox_test.py, unitdraw_test.py, unitpool_test.py, unitstat_test.py, unitstatus_test.py, updateallskill_test.py, updategameplaying_jt_test.py, useslot_test.py, war_test.py, wbox_test.py, zone_dmenu_test.py, zone_test.py |
| 0x1acec | 0x2acec | `free` | atlas.c, atlas.h, audio.c … | 1:1+golden | attack_test.py, blade_test.py, blsimpleinfo_golden.c, bootlogo_test.py, bosstgt_test.py, change_golden.c, change_test.py, checkfree_golden.c, checkfree_test.py, combatimgs_golden.c, combatimgs_test.py, combo_test.py, createnewunitimage_golden.c, createnewunitimage_test.py, csi_golden.c, csi_test.py, cutscene_run_test.py, dlgkey_golden.c, dlgkey_test.py, drop_golden.c, drop_test.py, dropget_golden.c, dropget_test.py, droptick_golden.c, droptick_test.py, effectimg_golden.c, effectimg_test.py, freeimgs_golden.c, freeimgs_test.py, freemy_golden.c, freemy_test.py, gemwrite_golden.c, gemwrite_test.py, gpi_golden.c, gpi_test.py, grenadewtype_golden.c, grenadewtype_test.py, grpbox_golden.c, hudgage_golden.c, ingamemenu_golden.c, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, itemselectpopup_golden.c, itemselectpopup_test.py, killnum_golden.c, lgpi_golden.c, lgpi_test.py, loadmy_stubs.c, mapsweep_golden.c, mm2_golden.c, mmenu_golden.c, move_test.py, objscene_golden.c, objscene_test.py, particle_golden.c, particle_test.py, particle_update_test.py, pngcrc_golden.c, questemoti_golden.c, save_golden.c, save_joypad_test.py, save_list_test.py, save_test.py, selecthero_golden.c, selecthero_test.py, setnewunitanditem_golden.c, setnewunitanditem_test.py, shop_sis_golden.c, sortall_test.py, sortinv_test.py, statupgradetouch_golden.c, strip_golden.c, texex_golden.c, u117_joypad_golden.c, u118_list_golden.c, u124_readdata_golden.c, zone_dmenu_golden.c, zone_dmenu_test.py, zone_golden.c, zonefree_golden.c, zonefree_test.py |
| 0x1adac | 0x2adac | `gettimeofday` | eventtime.c, eventtime.h | 1:1+golden | eventtime_test.py |
| 0x1ad88 | 0x2ad88 | `lrand48` | rng.c, rng.h | 1:1+golden | equipgrp_test.py, itemlevel_test.py, rng_golden.c, rng_test.py |
| 0x1acb0 | 0x2acb0 | `malloc` | atlas.c, atlas.h, cutscene.c … | 1:1+golden | cutscene_test.py, gemwrite_golden.c, gemwrite_test.py, inven_gil_test.py, inven_gov_test.py, inven_ilist_test.py, mm2_golden.c, save_golden.c, save_joypad_test.py, save_list_test.py, save_test.py, texex_golden.c, u117_joypad_golden.c, u118_list_golden.c, zone_dmenu_golden.c |
| 0x1ad04 | 0x2ad04 | `memcpy` | atlas.c, cutscene.c, datfile.c … | 1:1+golden | change_golden.c, checkfree_golden.c, dropget_golden.c, effectimg_golden.c, effectobj_golden.c, freemy_golden.c, gemwrite_golden.c, inven_mst_test.py, inven_mvs_test.py, inven_rmitem_test.py, inven_stash_test.py, inventory_golden.c, keyinfo_golden.c, particle_golden.c, pngcrc_golden.c, popup_golden.c, popupdraw_golden.c, questionpopup_golden.c, reward_golden.c, save_golden.c, save_joypad_test.py, shop_enckey_test.py, shop_fcdraw_test.py, shop_mvitem_test.py, shop_rmitem_test.py, strip_test.py, u117_joypad_golden.c, u118_list_golden.c, u119_recovery_golden.c, u121_datakey_golden.c, u123_packet_golden.c, u124_readdata_golden.c, unitstatus_golden.c |
| 0x1ad10 | 0x2ad10 | `memset` | dialog.c, event.c, kill.c … | 1:1+golden | alert_golden.c, bladeinfo_golden.c, blsimpleinfo_golden.c, bossevt_golden.c, bossready_boss_golden.c, bossready_golden.c, bosstgt_golden.c, buffs_golden.c, change_golden.c, checkfree_golden.c, clearfieldallunit_golden.c, clrui_golden.c, cluster12_golden.c, combatimgs_golden.c, createnewunitimage_golden.c, critprint_golden.c, csi_golden.c, databuff_golden.c, defmode_golden.c, dmgprint_golden.c, drop_golden.c, dropaloot_golden.c, dropdrawitem_golden.c, dropget_golden.c, droplot_golden.c, droptick_golden.c, ebox_golden.c, effectimg_golden.c, effectimg_test.py, effectobj_golden.c, effectstate_golden.c, eventtime_golden.c, fieldunits_golden.c, freeimgs_golden.c, freemy_golden.c, gate_golden.c, gemwarn_golden.c, gemwrite_golden.c, gemwrite_test.py, gpi_golden.c, grenadedraw_golden.c, grenadeupd_golden.c, grenadewtype_golden.c, gsdi_golden.c, herochs_golden.c, hudcombat_golden.c, hudtouch_golden.c, ingamemenu_draw_golden.c, ingamemenu_golden.c, initdropitem_test.py, inven_gov_test.py, invenhelper_golden.c, inventory_golden.c, item_set_golden.c, itemlevel_golden.c, itemselectpopup_golden.c, keyinfo_golden.c, kill_golden.c, killnum_golden.c, levelup_golden.c, lgpi_golden.c, loadimgs_golden.c, loadmy_golden.c, missiledraw_golden.c, mm2_golden.c, newgameunit_golden.c, particle_golden.c, plusability_golden.c, pngcrc_golden.c, pngcrc_test.py, popup_golden.c, popupdraw_golden.c, purchase_golden.c, questbook_golden.c, questbookui_golden.c, questemoti_golden.c, questionpopup_golden.c, questmenu_golden.c, quickslot_golden.c, raydlgbox_golden.c, raydlgcsi_golden.c, raydlgdlg_golden.c, removeunitfromgroup_golden.c, resetjoypad_golden.c, resetmapboard_golden.c, reward_golden.c, runeol_golden.c, save_checkfile_test.py, save_golden.c, save_test.py, sceneinput_golden.c, screenfx_golden.c, searchunit_golden.c, selecthero_golden.c, setallunitposition_golden.c, setnewunitanditem_golden.c, settxt_golden.c, shop_fcdraw_test.py, shop_mvitem_test.py, shop_rmitem_test.py, shop_sis_golden.c, skill_test.py, skillbuff_golden.c, skillexec_golden.c, skillfx_golden.c, sortall_golden.c, sortinv_golden.c, soundq_golden.c, statupgradetouch_golden.c, strip_golden.c, touchevent_golden.c, u116_wlong_golden.c, u117_joypad_golden.c, u118_list_golden.c, u119_recovery_golden.c, u120_checkfile_golden.c, u121_datakey_golden.c, u123_packet_golden.c, u124_readdata_golden.c, uibox_golden.c, unitdraw_golden.c, unitstatus_golden.c, updateallskill_golden.c, useslot_golden.c, war_golden.c, wbox_golden.c, zone_dmenu_golden.c, zone_golden.c, zonefree_golden.c |
| 0x1ad7c | 0x2ad7c | `printf` | main.c, zone.h | 1:1+golden | alert_golden.c, bladeinfo_golden.c, bladeinfo_test.py, blsimpleinfo_golden.c, bossevt_golden.c, bossready_boss_golden.c, bossready_golden.c, bosstgt_golden.c, buffs_golden.c, change_golden.c, checkfree_golden.c, clearfieldallunit_golden.c, clrui_golden.c, cluster12_golden.c, combatimgs_golden.c, combatimgs_test.py, costume_golden.c, createnewunitimage_golden.c, critprint_golden.c, csi_golden.c, databuff_golden.c, defmode_golden.c, dlgkey_golden.c, dmgprint_golden.c, drop_golden.c, dropaloot_golden.c, dropdrawitem_golden.c, dropdrawitem_test.py, dropget_golden.c, droplot_golden.c, droptick_golden.c, ebox_golden.c, effectimg_golden.c, effectobj_golden.c, effectstate_golden.c, equipgrp_golden.c, eventtime_golden.c, fieldunits_golden.c, freeimgs_golden.c, freemy_golden.c, gate_golden.c, gemwarn_golden.c, gemwrite_golden.c, glscale_golden.c, gpi_golden.c, grenadedraw_golden.c, grenadeupd_golden.c, grenadewtype_golden.c, grpbox_golden.c, grpinit_golden.c, gsdi_golden.c, herochs_golden.c, hudcombat_golden.c, hudgage_golden.c, hudtouch_golden.c, ingamemenu_draw_golden.c, ingamemenu_golden.c, initdropitem_golden.c, inven_usi_test.py, invenhelper_golden.c, inventory_golden.c, item_set_golden.c, itemlevel_golden.c, itemselectpopup_golden.c, keyevt_golden.c, keyinfo_golden.c, kill_golden.c, killnum_golden.c, levelup_golden.c, lgpi_golden.c, loadimgs_golden.c, loadimgs_test.py, loadmy_golden.c, mapsweep_golden.c, misc283_golden.c, missiledraw_golden.c, mm2_golden.c, mmenu_golden.c, newgameunit_golden.c, objscene_golden.c, opttouch_golden.c, particle_golden.c, plusability_golden.c, pngcrc_golden.c, popup_golden.c, popupdraw_golden.c, purchase_golden.c, quest_golden.c, questbook_golden.c, questbookui_golden.c, questemoti_golden.c, question_golden.c, questionpopup_golden.c, questmenu_golden.c, quickslot_golden.c, raydlgbox_golden.c, raydlgcsi_golden.c, raydlgdlg_golden.c, removeunitfromgroup_golden.c, resetjoypad_golden.c, resetmapboard_golden.c, reward_golden.c, rng_golden.c, runeol_golden.c, save_checkfile_test.py, save_golden.c, save_readdata_test.py, save_test.py, sceneinput_golden.c, screenfx_golden.c, searchunit_golden.c, selecthero_golden.c, setallunitposition_golden.c, setnewunitanditem_golden.c, settings_fix_test.c, settxt_golden.c, shop_bmdraw_test.py, shop_ccpop_test.py, shop_cipop_test.py, shop_deldraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_gemdraw_golden.c, shop_gemdraw_test.py, shop_seldraw_test.py, shop_sis_golden.c, skillbuff_golden.c, skillexec_golden.c, skillfx_golden.c, sortall_golden.c, sortinv_golden.c, soundq_golden.c, statupgradetouch_golden.c, strhalf_golden.c, strip_golden.c, texex_golden.c, touchevent_golden.c, u116_wlong_golden.c, u117_joypad_golden.c, u118_list_golden.c, u119_recovery_golden.c, u120_checkfile_golden.c, u121_datakey_golden.c, u122_lzma_golden.c, u123_packet_golden.c, u124_readdata_golden.c, uibox_golden.c, unitdraw_golden.c, unitstatus_golden.c, updateallskill_golden.c, useslot_golden.c, war_golden.c, wbox_golden.c, zone_dmenu_golden.c, zone_golden.c, zonefree_golden.c |
| 0x1afc8 | 0x2afc8 | `select` | audio.h, rayapp.c | 1:1+golden | bladeinfo_golden.c, bladeinfo_test.py, blsimpleinfo_golden.c, blsimpleinfo_test.py, combo_test.py, effectobj_test.py, hudtouch_test.py, ingamemenu_draw_golden.c, ingamemenu_draw_test.py, ingamemenu_golden.c, ingamemenu_sbt_test.py, ingamemenu_test.py, inven_gil_test.py, inventory_golden.c, itemselectpopup_golden.c, itemselectpopup_test.py, quest_golden.c, quest_test.py, save_packet_test.py, save_readdata_test.py, selecthero_golden.c, selecthero_test.py, setnewunitanditem_golden.c, setnewunitanditem_test.py, shop_a2_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, shop_gemdraw_golden.c, shop_hforge_test.py, shop_rmitem_test.py, sortall_test.py, sortinv_test.py, spawnmyunit_test.py, u123_packet_golden.c, u124_readdata_golden.c |
| 0x1ad34 | 0x2ad34 | `sprintf` | cutscene.c, cutscene.h, dialog.c … | 1:1+golden | bladeinfo_golden.c, bladeinfo_test.py, combatimgs_test.py, dropdrawitem_test.py, ingamemenu_draw_golden.c, inven_usi_test.py, loadimgs_test.py, save_checkfile_test.py, save_readdata_test.py, save_test.py, shop_bmdraw_test.py, shop_ccpop_test.py, shop_cipop_test.py, shop_deldraw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_draw_test.py, shop_dsketting_test.py, shop_gemdraw_test.py, shop_seldraw_test.py, unitstatus_golden.c |
| 0x1ada0 | 0x2ada0 | `srand48` | rayapp.c, rng.c, rng.h | 1:1+golden | item_set_golden.c, itemlevel_golden.c, itemlevel_test.py, reward_golden.c, rng_golden.c, rng_test.py |
| 0x1ad1c | 0x2ad1c | `strcmp` | main.c, rayapp.c, stb_image.h | 1:1+golden | alert_golden.c, bladeinfo_golden.c, blsimpleinfo_golden.c, bootinit_test.py, bossready_boss_golden.c, buffs_golden.c, change_golden.c, checkfree_golden.c, cluster12_golden.c, combatimgs_golden.c, combo_test.py, createnewunitimage_golden.c, drop_golden.c, dropdrawitem_golden.c, effectimg_golden.c, effectobj_golden.c, effectstate_golden.c, equipgrp_golden.c, eventtime_golden.c, fieldunits_golden.c, freemy_golden.c, gemwarn_golden.c, gemwrite_golden.c, grenadewtype_golden.c, grpbox_golden.c, hudcombat_golden.c, hudgage_golden.c, hudtouch_golden.c, ingamemenu_draw_golden.c, ingamemenu_golden.c, invenhelper_golden.c, inventory_golden.c, item_set_golden.c, itemlevel_golden.c, itemselectpopup_golden.c, keyevt_golden.c, kill_golden.c, killnum_golden.c, loadmy_golden.c, misc283_golden.c, particle_golden.c, pngcrc_golden.c, popup_golden.c, popupdraw_golden.c, purchase_golden.c, questbook_golden.c, questbookui_golden.c, questemoti_golden.c, question_golden.c, questionpopup_golden.c, questmenu_golden.c, resetmapboard_golden.c, reward_golden.c, rng_golden.c, runeol_golden.c, save_golden.c, sceneinput_golden.c, screenfx_golden.c, selecthero_golden.c, settxt_golden.c, shop_gemdraw_golden.c, skillfx_golden.c, strhalf_golden.c, strip_golden.c, touchevent_golden.c, u116_wlong_golden.c, u117_joypad_golden.c, u118_list_golden.c, u119_recovery_golden.c, u120_checkfile_golden.c, u121_datakey_golden.c, u122_lzma_golden.c, u123_packet_golden.c, u124_readdata_golden.c, uibox_golden.c, unitdraw_golden.c, unitstatus_golden.c, updateallskill_golden.c, useslot_golden.c, zone_dmenu_golden.c, zone_golden.c |
| 0x1ad28 | 0x2ad28 | `strcpy` | boot.c, drop.h, item.c … | 1:1+golden | dropdrawitem_golden.c, shop_bmdraw_test.py, shop_ccpop_test.py, shop_cipop_test.py, shop_deldraw_test.py, shop_dic_test.py, shop_dinchant_test.py, shop_fcdraw_test.py, shop_fedraw_test.py, shop_gemdraw_golden.c, shop_inv_test.py, shop_seldraw_test.py, u119_recovery_golden.c, unitstatus_golden.c |
| 0x1acf8 | 0x2acf8 | `strlen` | drop.c, main.c, npcname.c … | 1:1+golden | blsimpleinfo_golden.c, dropdrawitem_golden.c, gemwarn_golden.c, popup_golden.c, popup_test.py, questionpopup_golden.c, save_datakey_test.py, useslot_golden.c |
| 0x1adb8 | 0x2adb8 | `strtok` | main.c | 1:1+golden | alert_golden.c, bladeinfo_golden.c, bossready_boss_golden.c, effectimg_golden.c, effectobj_golden.c, effectstate_golden.c, fieldunits_golden.c, grenadewtype_golden.c, grpbox_golden.c, hudcombat_golden.c, hudgage_golden.c, hudtouch_golden.c, keyevt_golden.c, killnum_golden.c, particle_golden.c, pngcrc_golden.c, popup_golden.c, popupdraw_golden.c, purchase_golden.c, questbook_golden.c, questbookui_golden.c, questemoti_golden.c, question_golden.c, questionpopup_golden.c, sceneinput_golden.c, screenfx_golden.c, skillfx_golden.c, strhalf_golden.c, touchevent_golden.c, uibox_golden.c, unitdraw_golden.c, updateallskill_golden.c, useslot_golden.c, zone_golden.c |
| 0x1ad94 | 0x2ad94 | `time` | eventtime.c, eventtime.h, rayapp.c … | 1:1+golden | attack_test.py, blade_test.py, bootlogo_test.py, boss_test.py, bossanim_test.py, change_test.py, checkfree_test.py, combo_test.py, costume_test.py, dialog_test.py, dlgkey_golden.c, dlgkey_test.py, droptick_test.py, effectimg_test.py, effectobj_test.py, equipgrp_golden.c, equipgrp_test.py, event_test.py, eventtime_golden.c, eventtime_test.py, freemy_test.py, grenadeupd_golden.c, grenadeupd_test.py, grenadewtype_test.py, grpbox_test.py, herochs_test.py, hud_test.py, hudgage_test.py, inven_fgi_test.py, invenhelper_golden.c, invenhelper_test.py, item_set_golden.c, item_set_test.py, itemlevel_golden.c, itemlevel_test.py, kill_test.py, loadmy_test.py, mapsweep_test.py, misc283_test.py, objscene_test.py, particle_golden.c, particle_update_test.py, pngcrc_golden.c, popup_golden.c, popup_test.py, quest_golden.c, question_golden.c, resetstat_test.py, reward_golden.c, reward_test.py, rng_golden.c, rng_test.py, save_joypad_test.py, settxt_golden.c, settxt_test.py, skill_test.py, skillbuff_golden.c, skillbuff_test.py, strip_golden.c, texex_test.py, u117_joypad_golden.c, u123_packet_golden.c, u124_readdata_golden.c, unitstat_test.py, unitstatus_golden.c, unitstatus_test.py, updateallskill_test.py, useslot_golden.c, useslot_test.py, war_golden.c, war_test.py, zone_dmenu_golden.c, zone_dmenu_test.py, zone_golden.c, zone_test.py, zonefree_golden.c, zonefree_test.py |
| 0x6bace | 0x7bace | `urand` | rng.c, rng.h | 1:1+golden | inven_usi_test.py, itemlevel_test.py, rng_test.py |

### PLATAFORMA/PANTALLA

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x4fa5c | 0x5fa5c | `calcScaledSize` | paperdoll.c, raster.c | 1:1+golden | combo_test.py, resetjoypad_test.py |
| 0x401b4 | 0x501b4 | `drawDarkBackground` | selecthero.c, selecthero.h | 1:1+golden | ingamemenu_draw_test.py, shop_dinchant_test.py, shop_dmelting_test.py, shop_dsketting_test.py, zone_dmenu_test.py |
| 0x1b1f4 | 0x2b1f4 | `initScreenSize` | camera.c, camera.h, main.c … | 1:1+golden | camera_test.py, frame_test.py, questmenu_test.py |
| 0x6c090 | 0x7c090 | `isPad` | shop.c, shop.h | 1:1+golden | ingamemenu_golden.c, ingamemenu_test.py, opttouch_golden.c, opttouch_test.py, shop_dmelting_test.py, shop_dsketting_test.py, touchevent_golden.c |
| 0x691b4 | 0x791b4 | `isThisTouchPhone` | boot.c, mainmenu.h, selecthero.h | 1:1+golden | combo_test.py, keyinfo_golden.c, mmenu_test.py |

### UTIL/LOCALIZACION

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x6bb80 | 0x7bb80 | `decideRunByRandomRate` | blade.c, boss.c, combat.c … | 1:1+golden | attack_test.py, blade_test.py, combo_test.py, rng_test.py, shop_sis_test.py |
| 0x6c050 | 0x7c050 | `getCurrentMilliseconds` | eventtime.c, eventtime.h, question.h | 1:1+golden | eventtime_golden.c, eventtime_test.py |
| 0x1ce4c | 0x2ce4c | `getPlatformVersion` | boot.c | 1:1+golden | combo_test.py |
| 0x6baf4 | 0x7baf4 | `getRandom` | boss.c, boss.h, bossanim.h … | 1:1+golden | attack_test.py, boss_test.py, bosstgt_golden.c, bosstgt_test.py, combo_test.py, equipgrp_golden.c, event_test.py, gemwrite_golden.c, gemwrite_test.py, grenadeupd_golden.c, inven_fgi_test.py, inven_usi_test.py, inventory_test.py, item_set_golden.c, itemlevel_golden.c, particle_golden.c, reward_golden.c, rng_test.py, save_golden.c, shop_sis_test.py, unitstatus_golden.c, zone_test.py |
| 0x6bbd4 | 0x7bbd4 | `getfluctuantNumber` | reward.h, rng.h | 1:1+golden | attack_test.py, particle_update_test.py, rng_test.py, shop_sis_test.py |
| 0x6bc40 | 0x7bc40 | `mathCos` | skill.c, skill.h (u47) | 1:1+golden | attack_test.py |
| 0x6bc68 | 0x7bc68 | `mathSin` | skill.c, skill.h (u47) | 1:1+golden | attack_test.py |
| 0x1cdb8 | 0x2cdb8 | `setLocaleType` | boot.c, boot.h | 1:1+golden | bootinit_test.py, combo_test.py |
| 0x1d4dc | 0x2d4dc | `setNoticeIndex` | popup.c, popup.h | 1:1+golden | combo_test.py |
| 0x1d4fc | 0x2d4fc | `setNoticeTotalLineCount` | popup.c, popup.h | 1:1+golden | combo_test.py |
| 0x6bd4a | 0x7bd4a | `shuffle` | skill.c, skill.h (u48) | 1:1+golden | attack_test.py |
| 0x6bcd6 | 0x7bcd6 | `sortArray` | quest.c, quest.h | 1:1+golden | quest_golden.c, quest_test.py |

### OTROS

| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |
|---|---|---|---|---|---|
| 0x22fac | 0x32fac | `closePointToRect` | ingamemenu.c, main.c, mainmenu.c … | 1:1+golden | blsimpleinfo_golden.c, blsimpleinfo_test.py, ingamemenu_test.py, opttouch_golden.c, opttouch_test.py, popup_test.py, popupdraw_test.py, ptouch_test.py, selecthero_golden.c, selecthero_test.py, shop_a2_test.py, shop_bmtouch_test.py, shop_deltouch_test.py, shop_enctouch_test.py, shop_fctouch_test.py, shop_fetouch_test.py, shop_mtouch_test.py, shop_smtouch_test.py, shop_stouch_test.py, shop_touch_test.py, statupgradetouch_golden.c, statupgradetouch_test.py |
| 0x45fa8 | 0x55fa8 | `drawSmokeAnimation` | objdraw.h | 1:1+golden | objdraw_test.py |
| 0x40ccc | 0x50ccc | `openPaint` | boot.c, boot.h, mainmenu.h … | 1:1+golden | bootconfirm_test.py, bootlogo_test.py |

## Validación contra extracted/pdc/INDEX.txt

Cruce del par nombre<->dirección de TODAS las filas del inventario
contra el índice de descompilación (fuente de verdad). Tipos:
ADDR-OTRO-NOMBRE = la dirección corresponde a otra función;
ADDR-NO-EN-INDEX = dirección inexistente en el índice.


| Subsistema | ELF | Ghidra | Función (inventario) | Tipo | INDEX.txt dice |
|---|---|---|---|---|---|
| EFECTOS/PARTICULAS | 0x6776c | 0x7776c | `drawEffectObject` | ADDR-NO-EN-INDEX | - |

## Citas a revisar (REVISAR-CITA)

La columna de referencia no resuelve en port/src: el simbolo no
aparece en los archivos citados y la direccion tampoco. O la
referencia esta desactualizada (renombre/movimiento de archivo) o
la funcion no esta realmente portada. Revisar fila a fila.


| Subsistema | ELF | Ghidra | Función | Referencia declarada |
|---|---|---|---|---|
| SAVE/LOAD/DATOS | 0x5922c | 0x6922c | `loadMyBoots` | paperdoll.c `paperdoll_load_my_boots` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| COMBATE/SKILLS | 0x67628 | 0x77628 | `drawBossCanonBeam` | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) |
| COMBATE/SKILLS | 0x676bc | 0x776bc | `drawBossMardukBeam` | effectobj.c (B-M5.6; errata §1.11 — sin tabla de tipos; fila duplicada de EFECTOS, corregida u-BM5.87) |
| COMBATE/SKILLS | 0x67158 | 0x77158 | `drawRedRushBeam` | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) |
| COMBATE/SKILLS | 0x67190 | 0x77190 | `drawYellowFocusBeam` | effectobj.c (B-M5.6; fila duplicada de EFECTOS, corregida u-BM5.87) |
| EFECTOS/PARTICULAS | 0x67158 | 0x77158 | `drawRedRushBeam` | effectobj.c (B-M5.6; golden tests/effectobj_test.py) |
| EFECTOS/PARTICULAS | 0x67190 | 0x77190 | `drawYellowFocusBeam` | effectobj.c (B-M5.6; golden tests/effectobj_test.py) |
| EFECTOS/PARTICULAS | 0x67628 | 0x77628 | `drawBossCanonBeam` | effectobj.c (B-M5.6) |
| EFECTOS/PARTICULAS | 0x676bc | 0x776bc | `drawBossMardukBeam` | effectobj.c (B-M5.6; errata §1.11 — sin tabla de tipos) |
| MAPA/MOVIMIENTO/NPC/CAMARA | 0x58cd8 | 0x68cd8 | `clearMyField` | paperdoll.c `paperdoll_clear_my_field` (u560, hook freeParticleObjectUsingIndex 0x67c10; golden tests/freemy_golden.c `c`/`h` + tests/freemy_test.py 34/34); anterior: contract_map §7.14 (u209) |
| PAPERDOLL/OBJETOS ESCENA | 0x597e4 | 0x697e4 | `changeBody` | paperdoll.c `paperdoll_change_body` (u562, s16 @8, free 0x58fd8 / load 0x59020, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x598fc | 0x698fc | `changeEtclayer` | paperdoll.c `paperdoll_change_etclayer` (u562, u8 @0x10, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59864 | 0x69864 | `changeHead` | paperdoll.c `paperdoll_change_head` (u562, s8 @7, free 0x58f80 / load 0x58fc8, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59844 | 0x69844 | `changeHelmet` | paperdoll.c `paperdoll_change_helmet` (u562, s8 @6, free 0x58f28 / load 0x58f70, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x598c0 | 0x698c0 | `changeLefthand` | paperdoll.c `paperdoll_change_lefthand` (u562, u8 @0xe, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x598a2 | 0x698a2 | `changeRighthand` | paperdoll.c `paperdoll_change_righthand` (u562, u8 @0xd, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59824 | 0x69824 | `changeSword` | paperdoll.c `paperdoll_change_sword` (u562, s8 @0xa, free 0x59030 / load 0x59074, gates != -1; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x441ac | 0x541ac | `checkAndFreeArmor` | paperdoll.c `paperdoll_check_and_free_armor` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x43b30 | 0x53b30 | `checkAndFreeBody` | paperdoll.c `paperdoll_check_and_free_body` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x44a54 | 0x54a54 | `checkAndFreeEtclayer` | paperdoll.c `paperdoll_check_and_free_etclayer` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x43930 | 0x53930 | `checkAndFreeHead` | paperdoll.c `paperdoll_check_and_free_head` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x44610 | 0x54610 | `checkAndFreeLefthand` | paperdoll.c `paperdoll_check_and_free_lefthand` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x443c8 | 0x543c8 | `checkAndFreeRighthand` | paperdoll.c `paperdoll_check_and_free_righthand` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x44d30 | 0x54d30 | `checkAndFreeSetAndAnim` | paperdoll.c `paperdoll_check_and_free_setanim` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x43f94 | 0x53f94 | `checkAndFreeShield` | paperdoll.c `paperdoll_check_and_free_shield` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x43d4c | 0x53d4c | `checkAndFreeSword` | paperdoll.c `paperdoll_check_and_free_sword` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x590d8 | 0x690d8 | `freeMyAnim` | paperdoll.c `paperdoll_free_my_anim` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59140 | 0x69140 | `freeMyArmor` | paperdoll.c `paperdoll_free_my_armor` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x58fd8 | 0x68fd8 | `freeMyBody` | paperdoll.c `paperdoll_free_my_body` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59780 | 0x69780 | `freeMyEtclayer` | paperdoll.c `paperdoll_free_my_etclayer` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x58f80 | 0x68f80 | `freeMyHead` | paperdoll.c `paperdoll_free_my_head` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x591e8 | 0x691e8 | `freeMyLefthand` | paperdoll.c `paperdoll_free_my_lefthand` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59194 | 0x69194 | `freeMyRighthand` | paperdoll.c `paperdoll_free_my_righthand` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59030 | 0x69030 | `freeMySword` | paperdoll.c `paperdoll_free_my_sword` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59020 | 0x69020 | `loadMyBody` | paperdoll.c `paperdoll_load_my_body` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59280 | 0x69280 | `loadMyEtclayer` | paperdoll.c `paperdoll_load_my_etclayer` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x58fc8 | 0x68fc8 | `loadMyHead` | paperdoll.c `paperdoll_load_my_head` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (bl 0x58fc8 @0x5ab40); cuerpo sin port; entendido en docs/contract_paperdoll.md §3.1 (u147) |
| PAPERDOLL/OBJETOS ESCENA | 0x58f70 | 0x68f70 | `loadMyHelmet` | paperdoll.c `paperdoll_load_my_helmet` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x591d8 | 0x691d8 | `loadMyLefthand` | paperdoll.c `paperdoll_load_my_lefthand` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59184 | 0x69184 | `loadMyRighthand` | paperdoll.c `paperdoll_load_my_righthand` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: — — entendido en docs/contract_paperdoll.md §3.1 (u147, sin port) |
| PAPERDOLL/OBJETOS ESCENA | 0x59074 | 0x69074 | `loadMySword` | paperdoll.c `paperdoll_load_my_sword` (u556, golden tests/loadmy_golden.c + tests/loadmy_test.py 40/40); anterior: call-site save.c (SAVE_LMY_SWORD, bl 0x59074); estela del arma adaptada en rayapp.c; cuerpo sin port; entendido en docs/contract_paperdoll.md §3.1 (u147) |
| BOOT/MENU/FLUJO | 0x598de | 0x698de | `changeBoots` | paperdoll.c `paperdoll_change_boots` (u562, u8 @0xf, free gate <= 0x7f, load gate >= 0 SIGNED; loadMy relee el slot con signo — newId 0x80 en u8 NO dispara CC; golden tests/change_golden.c + tests/change_test.py 712/712); anterior: — — entendido en docs/contract_paperdoll.md §2 (u147, sin port) |
| BOOT/MENU/FLUJO | 0x4482c | 0x5482c | `checkAndFreeBoots` | paperdoll.c `paperdoll_check_and_free_boots` (u557, golden tests/checkfree_golden.c + tests/checkfree_test.py 418/418); anterior: — — entendido en docs/contract_paperdoll.md §6 (u148, sin port) |
| BOOT/MENU/FLUJO | 0x5923c | 0x6923c | `freeMyBoots` | paperdoll.c `paperdoll_free_my_boots` (u558, golden tests/freemy_golden.c + tests/freemy_test.py 23/23); anterior: — — entendido en docs/contract_paperdoll.md §3.2 (u147, sin port) |

## Funciones OMITIDAS — lista cerrada

Justificación: decisión Ansmoun (2026-12-01) — los servidores se omiten;
todo el bloque de red/cash-shop/ranking/gifts/packages no se porteará
(ORDENES.md regla 19: network/cash shop fuera de alcance).


| Subsistema | ELF | Ghidra | Función |
|---|---|---|---|
| SAVE/LOAD/DATOS | 0x6b6bc | 0x7b6bc | `handleReadData1` |
| SAVE/LOAD/DATOS | 0x6b4a8 | 0x7b4a8 | `makeDataPacket1` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e508 | 0x7e508 | `NET_CloseSocket` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b2a0 | 0x7b2a0 | `NET_CloseSocket1` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e3f4 | 0x7e3f4 | `NET_InitNetwork` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b054 | 0x7b054 | `NET_InitNetwork1` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e63c | 0x7e63c | `NET_ReadByteInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e8ac | 0x7e8ac | `NET_ReadData2` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e704 | 0x7e704 | `NET_ReadDataInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e6b4 | 0x7e6b4 | `NET_ReadIntInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e678 | 0x7e678 | `NET_ReadShortInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e774 | 0x7e774 | `NET_ReadStirngInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b2dc | 0x7b2dc | `NET_RunNetwork` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e544 | 0x7e544 | `NET_TCPConnect` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b29c | 0x7b29c | `NET_TCPConnect1` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e61c | 0x7e61c | `NET_WriteByteInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e7f0 | 0x7e7f0 | `NET_WriteData2` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e6d0 | 0x7e6d0 | `NET_WriteDataInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e694 | 0x7e694 | `NET_WriteIntInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e658 | 0x7e658 | `NET_WriteShortInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e740 | 0x7e740 | `NET_WriteStringInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x3f7cc | 0x4f7cc | `cashItemPayquestionPopupIphoneTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x2042c | 0x3042c | `cashItemPayquestionPopupKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x203b4 | 0x303b4 | `cashItemPayquestionPopupTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x3f284 | 0x4f284 | `cashShopTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x25aa8 | 0x35aa8 | `checkCashDugeonMap` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f620 | 0x2f620 | `checkGetGiftItemInven` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1c704 | 0x2c704 | `checkNetworkStatus` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x668ec | 0x768ec | `checkOpenPackageItem` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x666bc | 0x766bc | `checkPackageItem` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d8a0 | 0x2d8a0 | `communityListKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d830 | 0x2d830 | `communityListTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b67a | 0x7b67a | `connectNetwork` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e424 | 0x7e424 | `connect_nonb` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b1d0 | 0x7b1d0 | `copyReadBuffer` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x208e8 | 0x308e8 | `createCashDungeonStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f9fc | 0x2f9fc | `createCashItemListStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1fb48 | 0x2fb48 | `createPackageItemStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ec10 | 0x2ec10 | `downloadSaveDataKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ebb0 | 0x2ebb0 | `downloadSaveDataTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ff3c | 0x2ff3c | `drawCashItemPayQuestionPopup` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x3f3f0 | 0x4f3f0 | `drawCashItemPayQuestionPopupIphone` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x3f05c | 0x4f05c | `drawCashShop` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d71c | 0x2d71c | `drawCommunityList` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ea0c | 0x2ea0c | `drawDownloadSaveData` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1fcf4 | 0x2fcf4 | `drawGameUICashItemBox` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x3ee78 | 0x4ee78 | `drawGameUICashItemBoxIphone` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x61c40 | 0x71c40 | `drawGetGiftBox` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1df74 | 0x2df74 | `drawMyRankingInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x3e830 | 0x4e830 | `drawNetInputPhoneNumberPopup` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d524 | 0x2d524 | `drawNetNoticePopup` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d1c8 | 0x2d1c8 | `drawNetProcessPopup` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x27dcc | 0x37dcc | `drawNetSendGiftSelectInvenPopup` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x204ac | 0x304ac | `drawNetworkCashShop` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f660 | 0x2f660 | `drawNetworkGetGift` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ecb8 | 0x2ecb8 | `drawNetworkGiftMenu` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d984 | 0x2d984 | `drawNetworkMenu` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f1a0 | 0x2f1a0 | `drawNetworkSendGift` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x29638 | 0x39638 | `drawRankingInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1e284 | 0x2e284 | `drawServerRankingInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1e760 | 0x2e760 | `drawUploadSaveData` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x261c8 | 0x361c8 | `endEvenPlayTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x2626c | 0x3626c | `freeCashDungeonInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x208cc | 0x308cc | `freeCashDungeonStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f9e0 | 0x2f9e0 | `freeCashItemListStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1fb2c | 0x2fb2c | `freePackageItemStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x25ad0 | 0x35ad0 | `getCashDungeonMapIndex` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x25b50 | 0x35b50 | `getCashDungeonMonsterTotalCount` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x50d90 | 0x60d90 | `getCashDungeonPlayStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x20904 | 0x30904 | `getCashDungeonTempStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1fb00 | 0x2fb00 | `getCashItemID` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1fa18 | 0x2fa18 | `getCashItemListTempStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b184 | 0x7b184 | `getDeadServerTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x601c4 | 0x701c4 | `getGameServiceType` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f614 | 0x2f614 | `getGetGiftListStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b3ac | 0x7b3ac | `getMachineInfoP` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b08c | 0x7b08c | `getNetConnectPointType` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b0b8 | 0x7b0b8 | `getNetDelayTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b140 | 0x7b140 | `getNetEmptyPacketSendTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b1c0 | 0x7b1c0 | `getNetHandleResult` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b0fc | 0x7b0fc | `getNetNoTouchTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d370 | 0x2d370 | `getNetRankingStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e3e8 | 0x7e3e8 | `getNetworkP` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b070 | 0x7b070 | `getNetworkStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x64f9c | 0x74f9c | `getNewAccessoryOpenCashBox` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x64d9c | 0x74d9c | `getNewCrystalOpenCashBox` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x64f6c | 0x74f6c | `getNewDefenseItemOpenCashBox` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x64efc | 0x74efc | `getNewWeaponOpenCashBox` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d360 | 0x2d360 | `getNothingServerSaveData` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x667d4 | 0x767d4 | `getPackageInsideItemsCount` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x66808 | 0x76808 | `getPackageItemExplanation` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x666d0 | 0x766d0 | `getPackageItemIndex` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x66794 | 0x76794 | `getPackageItemInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1fb64 | 0x2fb64 | `getPackageItemTempStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6019c | 0x7019c | `getPhoneModel` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ce38 | 0x2ce38 | `getPhoneModel2` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x601a8 | 0x701a8 | `getPhoneNumber` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ce2e | 0x2ce2e | `getPhoneNumber2` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1efd4 | 0x2efd4 | `getSendGiftInvenIndex` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1efb0 | 0x2efb0 | `getSendGiftInvenType` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f010 | 0x2f010 | `getSendGiftItem` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ef80 | 0x2ef80 | `getSendGiftPhoneNumber` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ef8c | 0x2ef8c | `getSendGiftPhoneNumberIndex` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1cf7c | 0x2cf7c | `gotoFaceBook` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x22590 | 0x32590 | `handleCashDungeonEntrance` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x2118c | 0x3118c | `handleCashDungeonQuestion` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x23288 | 0x33288 | `handlePurchaseResultOK` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1dbcc | 0x2dbcc | `initAllRankingScore` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x25afc | 0x35afc | `initCashDungeonMonsterCount` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x50d68 | 0x60d68 | `initCashDungeonPlayStruct` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b498 | 0x7b498 | `initGameNetworkFile` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6e41c | 0x7e41c | `initLIB_NetworkFile` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b3b8 | 0x7b3b8 | `initNetData` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1dca8 | 0x2dca8 | `initNetworkUI` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1dce8 | 0x2dce8 | `initRankingScore` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ef0c | 0x2ef0c | `initSendGiftPhoneNumber` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x210e4 | 0x310e4 | `myRankingInfoKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1e21c | 0x2e21c | `myRankingInfoTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b69a | 0x7b69a | `netCloseSocket` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x2b1a0 | 0x3b1a0 | `netInputPhoneNumberPopupKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x27d10 | 0x37d10 | `netInputPhoneNumberPopupTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d690 | 0x2d690 | `netNoticePopupKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d60c | 0x2d60c | `netNoticePopupTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x2b104 | 0x3b104 | `netSendGiftSelectInvenPopupKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x27eb0 | 0x37eb0 | `netSendGiftSelectInvenPopupTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x207b8 | 0x307b8 | `networkCashShopKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x20684 | 0x30684 | `networkCashShopTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x20f68 | 0x30f68 | `networkGetGiftKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f910 | 0x2f910 | `networkGetGiftTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ee48 | 0x2ee48 | `networkGiftMenuKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1edd8 | 0x2edd8 | `networkGiftMenuTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1db04 | 0x2db04 | `networkMenuKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1da94 | 0x2da94 | `networkMenuTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f484 | 0x2f484 | `networkSendGiftKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1f3dc | 0x2f3dc | `networkSendGiftTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x669dc | 0x769dc | `putPackageItemToInven` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x2a138 | 0x3a138 | `rankingInfoTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b7d4 | 0x7b7d4 | `runNetwork` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1e6ec | 0x2e6ec | `serverRankingInfoKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1e670 | 0x2e670 | `serverRankingInfoTouch` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b16c | 0x7b16c | `setDeadServerTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x601b4 | 0x701b4 | `setGameServiceType` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1dd34 | 0x2dd34 | `setMyRankingInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b07c | 0x7b07c | `setNetConnectPointType` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b0a0 | 0x7b0a0 | `setNetDelayTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b128 | 0x7b128 | `setNetEmptyPacketSendTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b1b0 | 0x7b1b0 | `setNetHandleResult` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b0e4 | 0x7b0e4 | `setNetNoTouchTime` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d2e4 | 0x2d2e4 | `setNetPopupDisConnect` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d29c | 0x2d29c | `setNetPopupFailConnect` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d350 | 0x2d350 | `setNothingServerSaveData` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x666ec | 0x766ec | `setPackageItemInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x66728 | 0x76728 | `setPackageItemInfoIphone` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x60198 | 0x70198 | `setPhoneInfo` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1efc4 | 0x2efc4 | `setSendGiftInvenIndex` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1efa0 | 0x2efa0 | `setSendGiftInvenType` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1efe4 | 0x2efe4 | `setSendGiftItem` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1ef28 | 0x2ef28 | `setSendGiftPhoneNumber` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x4d668 | 0x5d668 | `shareLoadData` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x4cf18 | 0x5cf18 | `shareSaveData` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x2113c | 0x3113c | `successConnectNetwork` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x6b65c | 0x7b65c | `successConnectNetwork1` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1d4c8 | 0x2d4c8 | `successSaveFileDownload` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1dc2c | 0x2dc2c | `successSaveFileUpload` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x25b30 | 0x35b30 | `updateCashDungeonMonsterTotalCount` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1e964 | 0x2e964 | `uploadSaveDataKey` |
| RED/CASH-OMITIDA (decision Ansmoun) | 0x1e904 | 0x2e904 | `uploadSaveDataTouch` |

Total omitidas: 167 (lista cerrada).

