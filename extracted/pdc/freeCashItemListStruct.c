// freeCashItemListStruct @ 0002f9e0

void freeCashItemListStruct(void)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_0002f9f8 + 0x2f9e8);
  if (*piVar1 != 0) {
    MC_knlFree();
    *piVar1 = 0;
  }
  return;
}

