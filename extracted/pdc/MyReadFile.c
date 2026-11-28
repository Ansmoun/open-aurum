// MyReadFile @ 0007b030

int MyReadFile(int param_1,int *param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_2;
  if (param_4 != 0) {
    iVar1 = 0;
    do {
      *(undefined1 *)(param_3 + iVar1) = *(undefined1 *)(iVar2 + param_1 + iVar1);
      iVar1 = iVar1 + 1;
    } while (iVar1 != param_4);
    *param_2 = *param_2 + param_4;
  }
  return param_4;
}

