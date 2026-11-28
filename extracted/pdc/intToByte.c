// intToByte @ 0007bdf6

void intToByte(undefined4 param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *param_3;
  iVar2 = param_2 + iVar1;
  *(char *)(iVar2 + 3) = (char)((uint)param_1 >> 0x18);
  *(char *)(iVar2 + 2) = (char)((uint)param_1 >> 0x10);
  *(char *)(iVar2 + 1) = (char)((uint)param_1 >> 8);
  *(char *)(param_2 + iVar1) = (char)param_1;
  *param_3 = iVar1 + 4;
  return;
}

