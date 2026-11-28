// saveData @ 0005cfb8

void saveData(int param_1)

{
  char *pcVar1;
  short sVar2;
  void *pvVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  char *pcVar8;
  undefined4 *puVar9;
  int iVar10;
  int iVar11;
  char *pcVar12;
  short *psVar13;
  undefined4 *puVar14;
  char acStack_2c [16];
  int local_1c;
  
  iVar10 = DAT_0005d214 + 0x5cfc4;
  local_1c = **(int **)(iVar10 + DAT_0005d218);
  pvVar3 = malloc(DAT_0005d21c);
  **(undefined4 **)(iVar10 + DAT_0005d220) = pvVar3;
  **(undefined4 **)(iVar10 + DAT_0005d224) = 8;
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d228));
  writeDataUnit(**(undefined4 **)(iVar10 + DAT_0005d22c));
  writeDataByte((int)**(char **)(iVar10 + DAT_0005d230));
  writeDataByte((int)**(char **)(iVar10 + DAT_0005d234));
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d238) + 0x7b) * 0x10000) >> 0x10);
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d23c) + 0x141) * 0x10000) >> 0x10);
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d240) + 0xde) * 0x10000) >> 0x10);
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d244) + 0x6f) * 0x10000) >> 0x10);
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d248) + 0x14d) * 0x10000) >> 0x10);
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d24c) + 0xd3) * 0x10000) >> 0x10);
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d250) + 0x138) * 0x10000) >> 0x10);
  writeDataShort((int)((**(ushort **)(iVar10 + DAT_0005d254) + 0x70) * 0x10000) >> 0x10);
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d258));
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d25c));
  iVar6 = DAT_0005d264;
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d260));
  iVar11 = DAT_0005d26c;
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d268));
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d270));
  writeDataInt(**(int **)(iVar10 + DAT_0005d274) + DAT_0005d278);
  writeDataInt(**(int **)(iVar10 + DAT_0005d27c) + iVar6);
  iVar6 = 0;
  writeDataInt(**(int **)(iVar10 + DAT_0005d280) + iVar11);
  iVar11 = *(int *)(iVar10 + DAT_0005d284);
  do {
    puVar7 = (undefined1 *)(iVar11 + iVar6);
    iVar6 = iVar6 + 1;
    writeDataBoolean(*puVar7);
  } while (iVar6 != 0x11);
  puVar7 = *(undefined1 **)(iVar10 + DAT_0005d288);
  writeDataBoolean(*puVar7);
  writeDataBoolean(puVar7[1]);
  iVar6 = 0;
  iVar11 = *(int *)(iVar10 + DAT_0005d28c);
  do {
    iVar4 = iVar6 * 0x6a;
    iVar6 = iVar6 + 1;
    writeDataItem(iVar4 + iVar11);
  } while (iVar6 != 0x70);
  iVar6 = 0;
  iVar11 = *(int *)(iVar10 + DAT_0005d290);
  do {
    iVar4 = iVar6 * 0x6a;
    iVar6 = iVar6 + 1;
    writeDataItem(iVar4 + iVar11);
  } while (iVar6 != 0x20);
  iVar11 = 0;
  iVar6 = *(int *)(iVar10 + DAT_0005d294);
  do {
    iVar4 = iVar11 * 0x6a;
    iVar11 = iVar11 + 1;
    writeDataItem(iVar4 + iVar6);
  } while (iVar11 != 0x30);
  iVar4 = 0;
  iVar11 = *(int *)(iVar10 + DAT_0005d298);
  do {
    iVar5 = iVar4 * 0x6a;
    iVar4 = iVar4 + 1;
    writeDataItem(iVar5 + iVar11);
  } while (iVar4 != 8);
  iVar11 = 0;
  iVar4 = *(int *)(iVar10 + DAT_0005d29c);
  do {
    pcVar8 = (char *)(iVar4 + iVar11);
    iVar11 = iVar11 + 1;
    writeDataByte((int)*pcVar8);
  } while (iVar11 != 0x62);
  iVar11 = 0;
  iVar4 = *(int *)(iVar10 + DAT_0005d2a0);
  do {
    pcVar8 = (char *)(iVar4 + iVar11);
    iVar11 = iVar11 + 1;
    writeDataByte((int)*pcVar8);
  } while (iVar11 != 6);
  pcVar8 = *(char **)(iVar10 + DAT_0005d2a4);
  pcVar12 = pcVar8 + 0x12;
  do {
    writeDataByte((int)*pcVar8);
    writeDataByte((int)pcVar8[1]);
    pcVar1 = pcVar8 + 2;
    pcVar8 = pcVar8 + 3;
    writeDataByte((int)*pcVar1);
  } while (pcVar8 != pcVar12);
  iVar11 = 0;
  writeDataByte((int)**(char **)(iVar10 + DAT_0005d2a8));
  iVar4 = *(int *)(iVar10 + DAT_0005d2ac);
  do {
    puVar7 = (undefined1 *)(iVar4 + iVar11);
    iVar11 = iVar11 + 1;
    writeDataBoolean(*puVar7);
  } while (iVar11 != 0x22);
  iVar4 = 0;
  iVar11 = *(int *)(iVar10 + DAT_0005d2b0);
  do {
    psVar13 = (short *)(iVar11 + iVar4);
    iVar4 = iVar4 + 2;
    writeDataShort((int)*psVar13);
  } while (iVar4 != 0x14e);
  psVar13 = *(short **)(iVar10 + DAT_0005d2b4);
  writeDataShort((int)*psVar13);
  for (iVar11 = 0; iVar11 < *psVar13; iVar11 = iVar11 + 1) {
    writeDataShort((int)*(short *)(*(int *)(iVar10 + DAT_0005d438) + iVar11 * 2));
  }
  iVar4 = 0;
  iVar11 = *(int *)(iVar10 + DAT_0005d43c);
  do {
    iVar5 = iVar4 * 10;
    iVar4 = iVar4 + 1;
    writeDataQuickSlot(iVar5 + iVar11);
  } while (iVar4 != 8);
  iVar4 = 0;
  iVar11 = *(int *)(iVar10 + DAT_0005d440);
  do {
    psVar13 = (short *)(iVar11 + iVar4);
    iVar4 = iVar4 + 2;
    writeDataShort((int)*psVar13);
  } while (iVar4 != 0x140);
  iVar11 = 0;
  iVar4 = *(int *)(iVar10 + DAT_0005d444);
  do {
    puVar7 = (undefined1 *)(iVar4 + iVar11);
    iVar11 = iVar11 + 1;
    writeDataBoolean(*puVar7);
  } while (iVar11 != 0x1e);
  iVar11 = 0;
  writeDataByte((int)**(char **)(iVar10 + DAT_0005d448));
  iVar4 = *(int *)(iVar10 + DAT_0005d44c);
  do {
    puVar7 = (undefined1 *)(iVar4 + iVar11);
    iVar11 = iVar11 + 1;
    writeDataBoolean(*puVar7);
  } while (iVar11 != 9);
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d450));
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d454));
  writeDataShort((int)**(short **)(iVar10 + DAT_0005d458));
  writeDataBoolean(**(undefined1 **)(iVar10 + DAT_0005d45c));
  writeDataByte((int)**(char **)(iVar10 + DAT_0005d460));
  writeDataByte((int)**(char **)(iVar10 + DAT_0005d464));
  writeDataBoolean(**(undefined1 **)(iVar10 + DAT_0005d468));
  writeDataByte(1);
  iVar11 = 0x30;
  do {
    iVar4 = iVar11 * 0x6a;
    iVar11 = iVar11 + 1;
    writeDataItem(iVar6 + iVar4);
  } while (iVar11 != 0x60);
  iVar6 = **(int **)(iVar10 + DAT_0005d46c);
  sVar2 = *(short *)(iVar6 + 0x90);
  *(short *)(param_1 * 2 + *(int *)(iVar10 + DAT_0005d470)) = sVar2;
  *(int *)(param_1 * 4 + *(int *)(iVar10 + DAT_0005d474)) = (int)sVar2;
  *(undefined4 *)(param_1 * 4 + *(int *)(iVar10 + DAT_0005d478)) = *(undefined4 *)(iVar6 + 0x88);
  *(undefined1 *)(*(int *)(iVar10 + DAT_0005d480) + param_1) =
       **(undefined1 **)(iVar10 + DAT_0005d47c);
  *(undefined2 *)(param_1 * 2 + *(int *)(iVar10 + DAT_0005d488)) =
       **(undefined2 **)(iVar10 + DAT_0005d484);
  sprintf(acStack_2c,(char *)(DAT_0005d48c + 0x5d3ee),param_1);
  puVar9 = *(undefined4 **)(iVar10 + DAT_0005d490);
  puVar14 = *(undefined4 **)(iVar10 + DAT_0005d494);
  encapData(*puVar9,*puVar14);
  FILE_SaveNSData(acStack_2c,*puVar9,*puVar14);
  MC_knlFree(pvVar3);
  saveGemData(**(undefined4 **)(iVar10 + DAT_0005d498));
  iVar6 = shareSaveData();
  if (local_1c != **(int **)(iVar10 + DAT_0005d49c)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar6 != 0);
  }
  return;
}

