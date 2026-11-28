// shortToByte @ 0007bdcc

void shortToByte(undefined4 param_1,int param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = *param_3;
  *(char *)(param_2 + iVar1 + 1) = (char)((uint)param_1 >> 8);
  *(char *)(param_2 + iVar1) = (char)param_1;
  *param_3 = iVar1 + 2;
  return;
}

