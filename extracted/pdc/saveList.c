// saveList @ 000594b4

void saveList(void)

{
  undefined4 *puVar1;
  int *piVar2;
  void *pvVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  char *pcVar12;
  
  iVar8 = DAT_000595d4;
  getCurrentTime();
  iVar8 = iVar8 + 0x594c4;
  pcVar12 = *(char **)(iVar8 + DAT_000595d8);
  iVar10 = *(int *)(iVar8 + DAT_000595dc);
  iVar4 = *pcVar12 * 0x14;
  iVar9 = 0;
  puVar5 = *(undefined4 **)(iVar8 + DAT_000595e0);
  *(undefined4 *)(iVar4 + iVar10) = *puVar5;
  iVar4 = iVar10 + iVar4;
  *(undefined4 *)(iVar4 + 4) = puVar5[1];
  *(undefined4 *)(iVar4 + 8) = puVar5[2];
  uVar6 = puVar5[4];
  *(undefined4 *)(iVar4 + 0xc) = puVar5[3];
  *(undefined4 *)(iVar4 + 0x10) = uVar6;
  pvVar3 = malloc(1000);
  iVar4 = DAT_000595e8;
  puVar5 = *(undefined4 **)(iVar8 + DAT_000595e4);
  *puVar5 = pvVar3;
  puVar7 = *(undefined4 **)(iVar8 + iVar4);
  *puVar7 = 0;
  iVar4 = *(int *)(iVar8 + DAT_000595ec);
  do {
    iVar11 = iVar9 * 2;
    writeDataShort((int)((*(ushort *)(iVar4 + iVar11) + 0xd) * 0x10000) >> 0x10);
    writeDataByte((int)*(char *)(*(int *)(iVar8 + DAT_000595f0) + iVar9));
    iVar9 = iVar9 + 1;
    writeDataShort((int)*(short *)(*(int *)(iVar8 + DAT_000595f4) + iVar11));
  } while (iVar9 != 3);
  iVar4 = iVar10 + 0x3c;
  do {
    iVar9 = 0;
    do {
      puVar1 = (undefined4 *)(iVar10 + iVar9);
      iVar9 = iVar9 + 4;
      writeDataInt(*puVar1);
    } while (iVar9 != 0x14);
    iVar10 = iVar10 + 0x14;
  } while (iVar10 != iVar4);
  iVar4 = 0;
  iVar9 = *(int *)(iVar8 + DAT_000595f8);
  do {
    writeDataInt(*(undefined4 *)(iVar9 + iVar4));
    puVar1 = (undefined4 *)(*(int *)(iVar8 + DAT_000595fc) + iVar4);
    iVar4 = iVar4 + 4;
    writeDataInt(*puVar1);
  } while (iVar4 != 0xc);
  iVar4 = 0;
  iVar9 = *(int *)(iVar8 + DAT_00059600);
  do {
    writeDataInt(*(int *)(iVar9 + iVar4) + DAT_00059604);
    writeDataInt(*(int *)(*(int *)(iVar8 + DAT_00059608) + iVar4) + 0x1b0);
    writeDataInt(*(int *)(*(int *)(iVar8 + DAT_0005960c) + iVar4) + 0x144);
    piVar2 = (int *)(*(int *)(iVar8 + DAT_00059610) + iVar4);
    iVar4 = iVar4 + 4;
    writeDataInt(*piVar2 + DAT_00059614);
  } while (iVar4 != 0xc);
  writeDataByte((int)*pcVar12);
  FILE_SaveNSData(*(undefined4 *)(iVar8 + DAT_00059618),*puVar5,*puVar7);
  MC_knlFree(pvVar3);
  return;
}

