// getNewAccessoryOpenCashBox @ 00074f9c

void getNewAccessoryOpenCashBox(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)(DAT_00074fbc + 0x74fa8);
  *puVar2 = 0xe;
  puVar2[1] = 0xf;
  iVar1 = getRandom(2);
  getNewItem(puVar2[iVar1]);
  return;
}

