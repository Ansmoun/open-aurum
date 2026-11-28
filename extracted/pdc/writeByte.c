// writeByte @ 0007bdb4

void writeByte(undefined1 param_1,int param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = *param_3;
  *(undefined1 *)(param_2 + iVar1) = param_1;
  *param_3 = iVar1 + 1;
  return;
}

