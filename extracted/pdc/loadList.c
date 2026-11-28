// loadList @ 00059acc

undefined8 loadList(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  short sVar2;
  undefined2 uVar3;
  int iVar4;
  void *pvVar5;
  ushort *puVar6;
  int iVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  int iVar10;
  int *piVar11;
  int local_1c;
  
  iVar7 = DAT_00059bf4 + 0x59ad8;
  uVar8 = *(undefined4 *)(iVar7 + DAT_00059bf8);
  iVar4 = MC_fsIsExist(uVar8,1);
  if (iVar4 == 0) {
    pvVar5 = malloc(1000);
    **(undefined4 **)(iVar7 + DAT_00059bfc) = pvVar5;
    **(undefined4 **)(iVar7 + DAT_00059c00) = 0;
    FILE_LoadNSData(uVar8,pvVar5);
    puVar9 = *(undefined1 **)(iVar7 + DAT_00059c04);
    iVar4 = 0;
    do {
      sVar2 = readDataShort();
      puVar6 = (ushort *)(iVar4 + *(int *)(iVar7 + DAT_00059c08));
      *puVar6 = sVar2 - 0xdU;
      if (200 < (ushort)(sVar2 - 0xdU)) {
        *puVar6 = 1;
      }
      uVar1 = readDataByte();
      *puVar9 = uVar1;
      uVar3 = readDataShort();
      puVar9 = puVar9 + 1;
      *(undefined2 *)(*(int *)(iVar7 + DAT_00059c0c) + iVar4) = uVar3;
      iVar4 = iVar4 + 2;
    } while (iVar4 != 6);
    iVar4 = *(int *)(iVar7 + DAT_00059c10);
    local_1c = iVar4 + 0x3c;
    do {
      iVar10 = 0;
      do {
        uVar8 = readDataInt();
        *(undefined4 *)(iVar4 + iVar10) = uVar8;
        iVar10 = iVar10 + 4;
      } while (iVar10 != 0x14);
      iVar4 = iVar4 + 0x14;
    } while (iVar4 != local_1c);
    iVar4 = 0;
    do {
      uVar8 = readDataInt();
      *(undefined4 *)(*(int *)(iVar7 + DAT_00059c14) + iVar4) = uVar8;
      uVar8 = readDataInt();
      *(undefined4 *)(*(int *)(iVar7 + DAT_00059c18) + iVar4) = uVar8;
      iVar4 = iVar4 + 4;
    } while (iVar4 != 0xc);
    iVar4 = 0;
    do {
      iVar10 = readDataInt();
      iVar10 = iVar10 + DAT_00059c1c;
      *(int *)(*(int *)(iVar7 + DAT_00059c20) + iVar4) = iVar10;
      if (iVar10 < 0) {
LAB_00059bc6:
        setGamePlayStatus(1);
        setGameStatusGameMenu(0x18);
        goto LAB_00059be4;
      }
      iVar10 = readDataInt();
      *(int *)(*(int *)(iVar7 + DAT_00059c24) + iVar4) = iVar10 + -0x1b0;
      piVar11 = (int *)(iVar4 + *(int *)(iVar7 + DAT_00059c28));
      if (*piVar11 < 0) goto LAB_00059bc6;
      iVar10 = readDataInt();
      *piVar11 = iVar10 + -0x144;
      if (iVar10 + -0x144 < 0) goto LAB_00059bc6;
      iVar10 = readDataInt();
      iVar10 = iVar10 + DAT_00059c30;
      *(int *)(*(int *)(iVar7 + DAT_00059c2c) + iVar4) = iVar10;
      if (iVar10 < 0) goto LAB_00059bc6;
      iVar4 = iVar4 + 4;
    } while (iVar4 != 0xc);
    uVar1 = readDataByte();
    **(undefined1 **)(iVar7 + DAT_00059c34) = uVar1;
LAB_00059be4:
    MC_knlFree(pvVar5);
  }
  else {
    saveList();
    local_1c = param_2;
  }
  return CONCAT44(local_1c,param_1);
}

