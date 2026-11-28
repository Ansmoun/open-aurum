// loadGemDataFromFile @ 0005d510

undefined8 loadGemDataFromFile(undefined4 param_1)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int *piVar7;
  int iVar8;
  
  iVar3 = DAT_0005d5c8;
  iVar8 = DAT_0005d5c4 + 0x5d51c;
  iVar1 = MC_fsIsExist(iVar8,1);
  piVar7 = *(int **)(iVar3 + 0x5d524);
  if (iVar1 == 0) {
    pvVar2 = malloc(1000);
    puVar5 = *(undefined4 **)(DAT_0005d5cc + 0x5d544);
    **(undefined4 **)(DAT_0005d5d0 + 0x5d546) = 8;
    *puVar5 = pvVar2;
    FILE_LoadNSData(iVar8,pvVar2);
    uVar6 = *puVar5;
    uVar4 = FILE_GetNSDataSize(iVar8);
    iVar3 = decapData(uVar6,uVar4);
    if (iVar3 != 0) {
      readDataByte();
      iVar3 = readDataInt();
      iVar3 = iVar3 + DAT_0005d5d4;
      readDataByte();
      iVar1 = readDataInt();
      readDataByte();
      iVar8 = readDataInt();
      readDataByte();
      if ((iVar3 == iVar8 + 0x1a9) && (iVar3 == iVar1 + -0xed)) {
        *piVar7 = iVar3;
        MC_knlFree(pvVar2);
        uVar4 = 1;
        goto LAB_0005d5be;
      }
    }
    uVar4 = 0;
    *piVar7 = 0;
    saveGemData(0);
    MC_knlFree(pvVar2);
    showGemDataChangeWarning();
  }
  else {
    saveGemData(*piVar7);
    uVar4 = 0;
  }
LAB_0005d5be:
  return CONCAT44(param_1,uVar4);
}

