// saveJoypad2File @ 00059d3c

undefined4 saveJoypad2File(void)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *piVar6;
  
  pvVar2 = malloc(1000);
  puVar4 = *(undefined4 **)(DAT_00059e24 + 0x59d54);
  piVar5 = *(int **)(DAT_00059e20 + 0x59d52);
  piVar6 = *(int **)(DAT_00059e1c + 0x59d50);
  *piVar5 = 4;
  *piVar6 = (int)pvVar2;
  writeDataInt(*puVar4);
  writeDataInt(puVar4[1]);
  writeDataInt(puVar4[2]);
  writeDataInt(puVar4[3]);
  writeDataInt(puVar4[4]);
  writeDataInt(puVar4[5]);
  writeDataInt(puVar4[6]);
  writeDataInt(puVar4[7]);
  writeDataInt(puVar4[8]);
  writeDataInt(puVar4[9]);
  writeDataInt(puVar4[10]);
  writeDataInt(puVar4[0xb]);
  writeDataInt(puVar4[0xc]);
  writeDataInt(puVar4[0xd]);
  writeDataInt(puVar4[0xe]);
  writeDataInt(puVar4[0xf]);
  writeDataInt(puVar4[0x10]);
  writeDataInt(puVar4[0x11]);
  writeDataInt(puVar4[0x12]);
  writeDataInt(puVar4[0x13]);
  writeDataInt(puVar4[0x14]);
  writeDataInt(puVar4[0x15]);
  writeDataInt(puVar4[0x16]);
  writeDataInt(puVar4[0x17]);
  memcpy((void *)(*piVar6 + *piVar5),*(void **)(DAT_00059e28 + 0x59dfa),0x10);
  iVar1 = DAT_00059e2c;
  iVar3 = *piVar6;
  *piVar5 = *piVar5 + 0x10;
  FILE_SaveNSData(iVar1 + 0x59e10,iVar3);
  MC_knlFree(pvVar2);
  return 1;
}

