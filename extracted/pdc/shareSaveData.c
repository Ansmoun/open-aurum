// shareSaveData @ 0005cf18

undefined8 shareSaveData(void)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  
  pvVar1 = malloc(DAT_0005cf94);
  iVar3 = DAT_0005cfa0;
  iVar4 = DAT_0005cf98 + 0x5cf2a;
  puVar5 = *(undefined4 **)(iVar4 + DAT_0005cf9c);
  iVar7 = 0;
  *puVar5 = pvVar1;
  puVar6 = *(undefined4 **)(iVar4 + iVar3);
  *puVar6 = 8;
  writeDataByte((int)**(char **)(iVar4 + DAT_0005cfa4));
  writeDataByte((int)**(char **)(iVar4 + DAT_0005cfa8));
  iVar3 = *(int *)(iVar4 + DAT_0005cfac);
  do {
    iVar2 = iVar7 * 0x6a;
    iVar7 = iVar7 + 1;
    writeDataItem(iVar2 + iVar3);
  } while (iVar7 != 0x40);
  writeDataByte((int)**(char **)(iVar4 + DAT_0005cfb0));
  encapData(*puVar5,*puVar6);
  FILE_SaveNSData(DAT_0005cfb4 + 0x5cf86,*puVar5,*puVar6);
  MC_knlFree(pvVar1);
  return CONCAT44(pvVar1,1);
}

