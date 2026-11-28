// dragGameTouchEvent @ 00032db8

void dragGameTouchEvent(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = getViewType();
  iVar2 = param_2;
  if (iVar1 == 2) {
    iVar2 = param_1;
  }
  piVar3 = *(int **)(DAT_00032de4 + 0x32dd0);
  *piVar3 = iVar2;
  if (iVar1 != 2) {
    param_2 = **(int **)(DAT_00032de8 + 0x32ddc) - param_1;
  }
  piVar3[1] = param_2;
  return;
}

