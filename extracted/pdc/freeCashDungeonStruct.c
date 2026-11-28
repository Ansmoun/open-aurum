// freeCashDungeonStruct @ 000308cc

void freeCashDungeonStruct(void)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_000308e4 + 0x308d4);
  if (*piVar1 != 0) {
    MC_knlFree();
    *piVar1 = 0;
  }
  return;
}

