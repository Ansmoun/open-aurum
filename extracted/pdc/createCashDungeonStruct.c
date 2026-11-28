// createCashDungeonStruct @ 000308e8

void createCashDungeonStruct(void)

{
  void *pvVar1;
  
  freeCashDungeonStruct();
  pvVar1 = malloc(0xc);
  **(undefined4 **)(DAT_00030900 + 0x308fa) = pvVar1;
  return;
}

