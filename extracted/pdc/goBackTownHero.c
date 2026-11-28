// goBackTownHero @ 00065e24

undefined8 goBackTownHero(void)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  short *psVar9;
  int *piVar10;
  int iVar11;
  
  iVar7 = DAT_00065f50 + 0x65e30;
  piVar10 = *(int **)(iVar7 + DAT_00065f54);
  iVar6 = *piVar10;
  puVar2 = (undefined1 *)getCashDungeonPlayStruct();
  *puVar2 = 0;
  endEvenPlayTime();
  **(undefined2 **)(iVar7 + DAT_00065f58) = 0;
  uVar1 = cOtP(0x1b);
  *(undefined2 *)(iVar6 + 0x92) = uVar1;
  uVar1 = cOtP(0x23);
  *(undefined2 *)(iVar6 + 0x94) = uVar1;
  setUnitStatus(iVar6,0);
  **(undefined1 **)(iVar7 + DAT_00065f5c) = 0xff;
  *(undefined4 *)(iVar6 + 0x1c) = *(undefined4 *)(iVar6 + 0x20);
  *(undefined4 *)(iVar6 + 0x24) = *(undefined4 *)(iVar6 + 0x28);
  iVar4 = *(int *)(iVar7 + DAT_00065f60);
  psVar9 = *(short **)(iVar7 + DAT_00065f64);
  sVar8 = *(short *)(iVar4 + *psVar9 * 0x24);
  if (((sVar8 == 5) || (sVar8 == 2)) || (sVar8 == 6)) {
    **(undefined2 **)(iVar7 + DAT_00065f68) = 0;
    *(undefined2 *)(*(int *)(iVar7 + DAT_00065f6c) + 0x14a) = 0;
    **(undefined2 **)(iVar7 + DAT_00065f70) = 0xa5;
    removeQuestReceiveData();
    if (*(short *)(iVar4 + *psVar9 * 0x24) == 6) {
      checkDefenseMode();
    }
  }
  else {
    uVar3 = __divsi3(**(undefined4 **)(iVar7 + DAT_00065f7c),5);
    resetMyMoney(uVar3,1);
    iVar11 = *(int *)(iVar6 + 0x88);
    iVar4 = __divsi3(iVar11,0xfffffff6);
    *(int *)(iVar6 + 0x88) = iVar11 + iVar4;
  }
  pcVar5 = *(char **)(iVar7 + DAT_00065f74);
  sVar8 = 1;
  while( true ) {
    piVar10 = piVar10 + 1;
    if ((int)*pcVar5 <= (int)sVar8) break;
    iVar4 = *piVar10;
    *(undefined1 *)(iVar4 + 0xc9) = *(undefined1 *)(iVar6 + 0xca);
    *(undefined4 *)(iVar4 + 0xcc) = *(undefined4 *)(iVar6 + 0xd0);
    setUnitStatus(iVar4,0);
    sVar8 = sVar8 + 1;
  }
  setGamePlayStatus(2);
  setGameStatusGamePlaying(0);
  play(0x1b,0);
  **(undefined1 **)(iVar7 + DAT_00065f78) = 1;
  return CONCAT44((undefined1 *)(iVar6 + 0xca),pcVar5);
}

