// shareLoadData @ 0005d668

undefined8 shareLoadData(undefined4 param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  void *__s;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  short *psVar9;
  
  iVar6 = DAT_0005d748;
  iVar5 = DAT_0005d744 + 0x5d674;
  iVar2 = MC_fsIsExist(iVar5,1);
  iVar6 = iVar6 + 0x5d67c;
  if (iVar2 == 0) {
    __s = malloc(DAT_0005d74c);
    memset(__s,0,DAT_0005d74c);
    iVar2 = DAT_0005d754;
    puVar7 = *(undefined4 **)(iVar6 + DAT_0005d750);
    *puVar7 = __s;
    **(undefined4 **)(iVar6 + iVar2) = 8;
    FILE_LoadNSData(iVar5,__s);
    uVar8 = *puVar7;
    uVar3 = FILE_GetNSDataSize(iVar5);
    iVar2 = decapData(uVar8,uVar3);
    if (iVar2 == 0) {
      setGamePlayStatus(1);
      setGameStatusGameMenu(0x18);
      MC_knlFree(__s);
      uVar3 = 0;
    }
    else {
      uVar1 = readDataByte();
      **(undefined1 **)(iVar6 + DAT_0005d758) = uVar1;
      uVar1 = readDataByte();
      **(undefined1 **)(iVar6 + DAT_0005d75c) = uVar1;
      puVar4 = *(undefined1 **)(iVar6 + DAT_0005d760);
      *puVar4 = 0x40;
      psVar9 = *(short **)(iVar6 + DAT_0005d764);
      iVar2 = 0;
      do {
        iVar5 = iVar2 + 1;
        readDataItem(psVar9 + iVar2 * 0x35);
        iVar2 = iVar5;
      } while (iVar5 != 0x40);
      iVar2 = 0;
      do {
        if (*psVar9 == -1) {
          *puVar4 = (char)iVar2;
          break;
        }
        iVar2 = iVar2 + 1;
        psVar9 = psVar9 + 0x35;
      } while (iVar2 != 0x40);
      iVar2 = readDataByte();
      puVar4 = *(undefined1 **)(iVar6 + DAT_0005d768);
      *puVar4 = (char)iVar2;
      if (iVar2 < 0x30) {
        *puVar4 = 0x30;
      }
      MC_knlFree(__s);
      uVar3 = 1;
    }
  }
  else {
    shareSaveData();
    uVar3 = 0;
  }
  return CONCAT44(param_1,uVar3);
}

