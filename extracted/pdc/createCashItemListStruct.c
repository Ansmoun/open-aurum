// createCashItemListStruct @ 0002f9fc

void createCashItemListStruct(void)

{
  void *pvVar1;
  
  freeCashItemListStruct();
  pvVar1 = malloc(0x5a0);
  **(undefined4 **)(DAT_0002fa14 + 0x2fa10) = pvVar1;
  return;
}

