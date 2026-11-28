// setNoticeTotalLineCount @ 0002d4fc

void setNoticeTotalLineCount(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_0002d510 + 0x2d504);
  *piVar1 = param_1 + -5;
  if (param_1 + -5 < 0) {
    *piVar1 = 0;
  }
  return;
}

