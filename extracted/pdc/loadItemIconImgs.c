// loadItemIconImgs @ 0007057c

void loadItemIconImgs(void)

{
  char *param0;
  int *piVar1;
  int param2;
  char *param1;
  
  param2 = 0;
  param1 = (char *)(DAT_000705b4 + 0x70586);
  do {
    piVar1 = (int *)(param2 * 4 + *(int *)(DAT_000705b8 + 0x7058c));
    if (*piVar1 == 0) {
      param0 = *(char **)(DAT_000705bc + 0x7059e);
      sprintf(param0,param1,param2);
      createImage(piVar1,param0);
    }
    param2 = param2 + 1;
  } while (param2 != 7);
  return;
}

