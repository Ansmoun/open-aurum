// PNG_WritePColoralette @ 0007bfac

void PNG_WritePColoralette(int param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = param_2 + 8 + param_3 * 3;
  *(char *)(param_1 + iVar1) = (char)((uint)param_4 >> 0x10);
  param_1 = param_1 + iVar1;
  *(char *)(param_1 + 1) = (char)((uint)param_4 >> 8);
  *(char *)(param_1 + 2) = (char)param_4;
  return;
}

