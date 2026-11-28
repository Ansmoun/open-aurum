// getNewDefenseItemOpenCashBox @ 00074f6c

void getNewDefenseItemOpenCashBox(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)(DAT_00074f98 + 0x74f78);
  *puVar2 = 9;
  puVar2[1] = 10;
  puVar2[2] = 0xb;
  puVar2[3] = 0xc;
  puVar2[4] = 0xd;
  iVar1 = getRandom(5);
  getNewItem(puVar2[iVar1]);
  return;
}

