// releaseGameTouchEvent @ 00032dec

void releaseGameTouchEvent(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = getViewType();
  iVar2 = param_2;
  if (iVar1 == 2) {
    iVar2 = param_1;
  }
  piVar3 = *(int **)(DAT_00032e1c + 0x32e04);
  *piVar3 = iVar2;
  if (iVar1 != 2) {
    param_2 = **(int **)(DAT_00032e20 + 0x32e10) - param_1;
  }
  piVar3[1] = param_2;
  *(undefined1 *)((int)piVar3 + 0x11) = 0;
  return;
}

