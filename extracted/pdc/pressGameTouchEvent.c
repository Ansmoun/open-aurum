// pressGameTouchEvent @ 00032d74

void pressGameTouchEvent(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = getViewType();
  piVar3 = *(int **)(DAT_00032db0 + 0x32d88);
  *(undefined1 *)(piVar3 + 4) = 0;
  iVar2 = param_2;
  if (iVar1 == 2) {
    iVar2 = param_1;
  }
  *piVar3 = iVar2;
  if (iVar1 != 2) {
    param_2 = **(int **)(DAT_00032db4 + 0x32d9c) - param_1;
  }
  *(undefined1 *)((int)piVar3 + 0x11) = 1;
  piVar3[1] = param_2;
  piVar3[2] = iVar2;
  piVar3[3] = param_2;
  piVar3[5] = 0;
  return;
}

