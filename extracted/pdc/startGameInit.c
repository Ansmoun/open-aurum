// startGameInit @ 00032934

void startGameInit(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int *piVar7;
  char *pcVar8;
  
  setLocaleType();
  cVar1 = getLocaleType();
  iVar6 = DAT_000329dc + 0x32946;
  pcVar8 = *(char **)(iVar6 + DAT_000329e0);
  *pcVar8 = cVar1;
  setDeviceType(3);
  **(undefined4 **)(iVar6 + DAT_000329e4) = 0;
  puVar5 = *(undefined4 **)(iVar6 + DAT_000329e8);
  *puVar5 = 0;
  puVar5[1] = 0;
  GRP_Init();
  uVar3 = getVibLevel();
  **(undefined4 **)(iVar6 + DAT_000329ec) = uVar3;
  **(undefined4 **)(iVar6 + DAT_000329f0) = 0x96;
  **(undefined1 **)(iVar6 + DAT_000329f4) = 1;
  setPhoneInfo();
  initGameNetworkFile();
  initFunction();
  initSound();
  loadOption();
  uVar2 = 1;
  if (*pcVar8 != '\x01') {
    uVar2 = 4;
  }
  setGameStatusGameMenu(uVar2);
  setGamePlayStatus(1);
  iVar4 = MC_fsIsExist(DAT_000329f8 + 0x329aa,1);
  piVar7 = *(int **)(iVar6 + DAT_000329fc);
  if (iVar4 == 0) {
    loadGemDataFromFile();
    iVar6 = loadTempGemFile();
    if (iVar6 != *piVar7) {
      *piVar7 = 0;
      saveGemData(0);
      showGemDataChangeWarning();
    }
  }
  else {
    *piVar7 = 0;
    saveGemData();
  }
  return;
}

