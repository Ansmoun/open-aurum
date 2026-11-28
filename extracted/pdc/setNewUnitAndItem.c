// setNewUnitAndItem @ 0005d76c

undefined8
setNewUnitAndItem(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  char *pcVar10;
  int iVar11;
  char *pcVar12;
  
  iVar3 = addNewUnit(0,0,param_3,param_4,param_1,param_2,param_3);
  iVar4 = DAT_0005d970;
  iVar11 = DAT_0005d964 + 0x5d780;
  pcVar12 = *(char **)(iVar11 + DAT_0005d96c);
  cVar1 = **(char **)(iVar11 + DAT_0005d968);
  *pcVar12 = cVar1;
  iVar8 = (int)cVar1;
  iVar7 = *(int *)(iVar11 + DAT_0005d974) + cVar1 * 0xc;
  **(undefined2 **)(iVar11 + iVar4) = *(undefined2 *)(cVar1 * 0xc + *(int *)(iVar11 + DAT_0005d974))
  ;
  **(undefined2 **)(iVar11 + DAT_0005d978) = *(undefined2 *)(iVar7 + 6);
  **(undefined2 **)(iVar11 + DAT_0005d97c) = *(undefined2 *)(iVar7 + 4);
  iVar4 = DAT_0005d984;
  **(undefined2 **)(iVar11 + DAT_0005d980) = *(undefined2 *)(iVar7 + 2);
  iVar4 = *(int *)(iVar11 + iVar4);
  puVar6 = *(undefined1 **)(iVar11 + DAT_0005d988);
  iVar7 = 0;
  do {
    cVar1 = *(char *)(iVar8 + iVar4 + iVar7);
    if (cVar1 == '\0') {
      *puVar6 = 1;
    }
    else if (cVar1 == '\x01') {
      *puVar6 = 0;
    }
    iVar7 = iVar7 + 3;
    puVar6 = puVar6 + 1;
  } while (iVar7 != 0x33);
  iVar4 = *(int *)(iVar11 + DAT_0005d98c);
  cVar1 = *(char *)(iVar4 + iVar8);
  if (cVar1 == '\0') {
    uVar2 = 1;
    puVar6 = *(undefined1 **)(iVar11 + DAT_0005d990);
LAB_0005d802:
    *puVar6 = uVar2;
  }
  else if (cVar1 == '\x01') {
    uVar2 = 0;
    puVar6 = *(undefined1 **)(iVar11 + DAT_0005d990);
    goto LAB_0005d802;
  }
  cVar1 = *(char *)(iVar4 + iVar8 + 3);
  if (cVar1 == '\0') {
    uVar2 = 1;
    iVar4 = *(int *)(iVar11 + DAT_0005d990);
  }
  else {
    if (cVar1 != '\x01') goto LAB_0005d820;
    uVar2 = 0;
    iVar4 = *(int *)(iVar11 + DAT_0005d990);
  }
  *(undefined1 *)(iVar4 + 1) = uVar2;
LAB_0005d820:
  iVar7 = *(int *)(iVar11 + DAT_0005d994);
  putItemToInven((int)*(short *)(iVar8 * 0xe + iVar7),1,0);
  uVar9 = *(undefined4 *)(iVar11 + DAT_0005d998);
  pcVar10 = *(char **)(iVar11 + DAT_0005d99c);
  uVar5 = searchItemIdx(uVar9,(int)*pcVar10,(int)*(short *)(*pcVar12 * 0xe + iVar7));
  wearItem(iVar3,uVar5,3);
  iVar4 = (int)*(short *)(iVar7 + *pcVar12 * 0xe + 4);
  if (-1 < iVar4) {
    putItemToInven(iVar4,1,0);
    uVar5 = searchItemIdx(uVar9,(int)*pcVar10,(int)*(short *)(iVar7 + *pcVar12 * 0xe + 4));
    wearItem(iVar3,uVar5,6);
  }
  freeMyShield(iVar3);
  iVar4 = (int)*(short *)(iVar7 + *pcVar12 * 0xe + 2);
  if (-1 < iVar4) {
    putItemToInven(iVar4,1,0);
    uVar5 = searchItemIdx(uVar9,(int)*pcVar10,(int)*(short *)(iVar7 + *pcVar12 * 0xe + 2));
    wearItem(iVar3,uVar5,4);
  }
  iVar4 = (int)*(short *)(iVar7 + *pcVar12 * 0xe + 6);
  if (-1 < iVar4) {
    putItemToInven(iVar4,1,0);
    uVar5 = searchItemIdx(uVar9,(int)*pcVar10,(int)*(short *)(iVar7 + *pcVar12 * 0xe + 6));
    wearItem(iVar3,uVar5,1);
  }
  resetMyStat(iVar3);
  *(undefined4 *)(iVar3 + 0x1c) = *(undefined4 *)(iVar3 + 0x20);
  *(undefined4 *)(iVar3 + 0x24) = *(undefined4 *)(iVar3 + 0x28);
  setHeroStartPos();
  initRankingScore((int)**(char **)(iVar11 + DAT_0005d9a0));
  loadGemDataFromFile();
  shareLoadData();
  initUnitAllBuffInfo(iVar3);
  **(undefined1 **)(iVar11 + DAT_0005d9a4) = 1;
  **(undefined4 **)(iVar11 + DAT_0005d9a8) = 0;
  **(undefined2 **)(iVar11 + DAT_0005d9ac) = 0xff;
  return CONCAT44(pcVar10,uVar9);
}

