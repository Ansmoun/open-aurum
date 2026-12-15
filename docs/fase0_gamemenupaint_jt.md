# Fase 0 — Decodificacion manual: jumptable de gameMenuPaint (@0x520d6 INDEX)

Pieza critica 2 de la lane BRAVO (ver `docs/fase0_handlepressbutton_jt.md`
para la tecnica). Ghidra: "Could not recover jumptable at 0x520d6";

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Metodo: capstone Thumb sobre `libGameNDKLIB.so` + INDEX.txt.

## 1. Mecanismo del switch

- `gameMenuPaint @ELF 0x420b8` (0x142c B). Primero `bl getPopupType`
  (0x277c8); estado = `(u8)*g_menu_estado`; `if (estado > 0x25)
  bl 0x4349c` (default).
- `bl 0x6e9a4` (`__gnu_thumb1_case_uhi`) en `0x420d6`; lr = `0x420da` =
  TABLA u16 de exactamente 38 entradas (0x4c bytes, `0x420da..0x42125`;
  en `0x42126` reaparece codigo real — verificado). Target =
  `0x420da + tabla[i] * 2`.
- Default: `0x4349c` (FUN_0005349c INDEX), destino de casos 3, 6, 8,
  25, 26 (estados sin pantalla propia: transiciones).

## 2. Tabla decodificada (38 estados del menu in-game)

| Case | Target ELF | Llamadas (fingerprint ASM) | Semantica |
|---:|---|---|---|
| 0 | 0x421c0 | drawInGameMenuCharInfo(+Touch/Key), drawStatUpgrade | PANTALLA PERSONAJE |
| 1 | 0x421ea | drawInGameMenuEquipItem(+T/K), drawItemSelectPopup2(+T/K), getItemSelectIndex | EQUIPO |
| 2 | 0x42268 | drawInGameMenuInventory, drawInGameBagButton, handleItemInvenPopup | INVENTARIO |
| 3 | 0x4349c | (default) | transicion |
| 4 | 0x42286 | drawInGameMenuSkillTree(+T/K) | ARBOL DE SKILLS |
| 5 | 0x422ca | drawInGameMenuQuestBook(+T/K) (u36) | LIBRO DE QUEST |
| 6 | 0x4349c | (default) | transicion |
| 7 | 0x422ea | drawInGameMenuSetSystem(+T/K) | AJUSTES/SET SYSTEM |
| 8 | 0x4349c | (default) | transicion |
| 9 | 0x426dc | drawOptionData(+T/K), drawControlCustom | OPCIONES |
| 10 | 0x427d8 | drawInGameMenuHelp(+T/K) | AYUDA |
| 11 | 0x427ec | drawNetworkGiftMenu(+T/K), getGetGiftListStruct | RED: regalos (OMITIDA) |
| 12 | 0x4285e | drawNetworkSendGift(+T/K) + case_uqi propio | RED: enviar regalo (OMITIDA) |
| 13 | 0x4294c | drawNetworkGetGift(+T/K) | RED: recibir regalo (OMITIDA) |
| 14 | 0x42a56 | drawNetworkCashShop(+T/K), drawCashItemPayQuestionPopup | RED: cash shop (OMITIDA) |
| 15 | 0x42bca | setNetConnectPointType, NET_TCPConnect1 | RED: conectar (OMITIDA) |
| 16 | 0x42c44 | = caso 14 | RED: cash shop (OMITIDA) |
| 17 | 0x42d4a | = caso 15 | RED: conectar (OMITIDA) |
| 18 | 0x42db2 | handleCashDungeonEntrance, NET_CloseSocket1 | RED: dungeon cash (OMITIDA) |
| 19 | 0x42eea | drawNetNoticePopup(+T/K), startEventPlayTime, putEvent | RED: aviso (OMITIDA) |
| 20 | 0x4238a | canISave, saveData, saveList, play | GUARDAR |
| 21 | 0x432ea | drawShop(+T/K), handleShopPopup, handleForge | TIENDA |
| 22 | 0x432f6 | handleForge, drawMiniMap | FORJA |
| 23 | 0x432fe | drawMiniMap(+T/K), portalVisitCheck | MINIMAPA |
| 24 | 0x433d4 | drawWarpGate(+T/K), cOtP | PORTAL/WARP |
| 25 | 0x4349c | (default) | transicion |
| 26 | 0x4349c | (default) | transicion |
| 27 | 0x4346a | drawInGameMenuStash(+T/K), drawInGameMenuLostMemory(+T/K) | ALMACEN |
| 28 | 0x42126 | drawInGameMenuSelect(+T/K), checkExperienceNotRegist | PANTALLA RAIZ del menu |
| 29 | 0x43482 | drawInGameMenuLostMemory(+T/K) | MEMORIA PERDIDA |
| 30 | 0x42442 | drawQuestionPopup(+T/K), setGamePlayStatus, setGameStatusGamePlaying | pregunta/salir al juego |
| 31 | 0x424f0 | drawQuestionPopup(+T/K), setPopupType | pregunta generica |
| 32 | 0x4330c | drawQuestionPopup(+T/K), portalVisitCheck, putEvent | pregunta portal |
| 33 | 0x4327a | drawCashShop(+T/K), drawCashItemPayQuestionPopupIphone | CASH SHOP (OMITIDA) |
| 34 | 0x432d2 | drawGemShop(+T/K) | GEM SHOP |
| 35 | 0x42f84 | drawPowerDungeonMenu, powerDungeonMenuTouch, saveUseFreePowerDungeon, removeItemFromInven (u41) | DUNGEON PODER |
| 36 | 0x4309e | drawSetDungeonMenu, setDungeonMenuTouch (u41) | DUNGEON SET |
| 37 | 0x4270c | drawControlCustom(+T/K), saveJoypad2File, loadJoypadFromFile | CONTROL CUSTOM |

Los bloques comparten regiones en layout lineal (caso 0 cae dentro de
una region que tambien sirve a 1, 2...); cada case salta al inicio de
su secuencia propia. Los triples (+T/K) son los pares touch/key que
el dispatcher llama tras el draw, ya verificados en matrices previas.

## 3. Decision para el port

1. Tabla 1:1 portable: `switch (menu_estado)` con 38 casos; los casos
   RED (11-19, 33 y los NET_* de 15/17/18) -> stubs por RED/CASH-OMITIDA
   (decision Ansmoun); el resto conecta con subsistemas ya verificados.
2. El estado vive en un byte global y `getPopupType()` se consulta al
   entrar (gate de popup encima del menu).
3. Con esta y handlePressButton @0x447a8, las DOS jumptables criticas
   de la lane BRAVO estan decodificadas. Restan solo sub-switches
   pequenos ya cubiertos (drawEmoticon, setGameSpeed,
   networkSendGift[OMITIDA], getItemUseDataType — decodificado en u42).
