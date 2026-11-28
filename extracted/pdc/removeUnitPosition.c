// removeUnitPosition @ 00033598

void removeUnitPosition(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if (((param_2 < *(char *)(param_1 + DAT_000335c4)) &&
      (param_3 < *(char *)(param_1 + DAT_000335c8))) &&
     (iVar1 = param_1 + param_2 * 0x33 + param_3 + DAT_000335cc, param_4 == *(char *)(iVar1 + 4))) {
    *(undefined1 *)(iVar1 + 4) = 0xff;
  }
  return;
}

