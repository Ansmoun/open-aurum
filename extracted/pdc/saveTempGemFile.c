// saveTempGemFile @ 0005ce7c

undefined8 saveTempGemFile(undefined4 param_1)

{
  void *__s;
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  __s = malloc(0x400);
  iVar4 = DAT_0005cefc;
  puVar2 = (undefined4 *)(DAT_0005cef4 + 0x5ce96);
  puVar3 = (undefined4 *)(DAT_0005cef8 + 0x5ce9a);
  memset(__s,0,0x400);
  puVar2 = (undefined4 *)*puVar2;
  puVar3 = (undefined4 *)*puVar3;
  piVar1 = *(int **)(iVar4 + 0x5cea6);
  *puVar2 = __s;
  *puVar3 = 8;
  iVar4 = 2;
  do {
    while (iVar4 == 0x3c) {
      writeDataInt((*piVar1 + DAT_0005cf00) * 2);
      iVar4 = 0x3d;
    }
    iVar4 = iVar4 + 1;
    getRandom(*piVar1 + DAT_0005cf04);
    writeDataInt();
  } while (iVar4 != 0x40);
  encapData(*puVar2,*puVar3);
  FILE_SaveNSData(DAT_0005cf08 + 0x5cee6,*puVar2,*puVar3);
  MC_knlFree(__s);
  return CONCAT44(param_1,1);
}

