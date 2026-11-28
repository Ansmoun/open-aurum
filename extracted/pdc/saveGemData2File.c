// saveGemData2File @ 0005cdd0

undefined4 saveGemData2File(void)

{
  char cVar1;
  void *pvVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  pvVar2 = malloc(1000);
  puVar5 = *(undefined4 **)(DAT_0005ce6c + 0x5cde4);
  puVar6 = *(undefined4 **)(DAT_0005ce70 + 0x5cde6);
  *puVar5 = pvVar2;
  *puVar6 = 8;
  cVar1 = getRandom(100);
  puVar3 = (undefined4 *)(DAT_0005ce74 + 0x5cdfe);
  writeDataByte((int)cVar1);
  piVar4 = (int *)*puVar3;
  writeDataInt(*piVar4 + 0x2f4);
  cVar1 = getRandom(100);
  writeDataByte((int)cVar1);
  writeDataInt(*piVar4 + 0xed);
  cVar1 = getRandom(100);
  writeDataByte((int)cVar1);
  writeDataInt(*piVar4 + -0x1a9);
  cVar1 = getRandom(100);
  writeDataByte((int)cVar1);
  encapData(*puVar5,*puVar6);
  FILE_SaveNSData(DAT_0005ce78 + 0x5ce5c,*puVar5,*puVar6);
  MC_knlFree(pvVar2);
  fakeSaveGemData();
  return 1;
}

