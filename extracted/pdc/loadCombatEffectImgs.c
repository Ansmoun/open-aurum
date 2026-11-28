// loadCombatEffectImgs @ 0007048c

void loadCombatEffectImgs(void)

{
  char *param0;
  int *piVar1;
  int param2;
  char *param1;
  
  param2 = 0;
  param1 = (char *)(DAT_000704c4 + 0x70496);
  do {
    piVar1 = (int *)(param2 * 4 + *(int *)(DAT_000704c8 + 0x7049c));
    if (*piVar1 == 0) {
      param0 = *(char **)(DAT_000704cc + 0x704ae);
      sprintf(param0,param1,param2);
      createImage(piVar1,param0);
    }
    param2 = param2 + 1;
  } while (param2 != 0x11);
  return;
}

