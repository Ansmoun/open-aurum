// crystalEquipPopupSelect @ 0003b7d0

undefined8 crystalEquipPopupSelect(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  
  iVar2 = getMainInvenItemIndex();
  iVar5 = DAT_0003b864 + 0x3b7e0;
  pcVar6 = *(char **)(iVar5 + DAT_0003b868);
  if (*pcVar6 == '\x01') {
    iVar3 = DAT_0003b86c;
  }
  else {
    iVar3 = DAT_0003b870;
  }
  iVar4 = iVar2 * 0x6a + *(int *)(iVar5 + iVar3);
  iVar3 = 0;
  iVar2 = iVar4;
  do {
    if (*(char *)(iVar4 + 4) <= iVar3) {
LAB_0003b848:
      if (*pcVar6 == '\x01') {
        resetMyStat(**(undefined4 **)(iVar5 + DAT_0003b884));
      }
      play(0x1b,0);
      return CONCAT44(param_2,param_1);
    }
    if (*(short *)(iVar2 + 6) < 0) {
      sVar1 = *(short *)(**(char **)(iVar5 + DAT_0003b874) * 0x6a + *(int *)(iVar5 + DAT_0003b878));
      *(short *)(iVar4 + iVar3 * 2 + 6) = sVar1;
      removeCopyItem((int)sVar1);
      param_2 = 1;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,DAT_0003b87c + 0x3b838,DAT_0003b880,0xffffffff,1,param_3);
      goto LAB_0003b848;
    }
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 2;
  } while( true );
}

