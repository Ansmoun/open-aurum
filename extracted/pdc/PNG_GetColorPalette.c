// PNG_GetColorPalette @ 0007bf92

uint PNG_GetColorPalette(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_2 + 8 + param_3 * 3;
  iVar2 = param_1 + iVar1;
  return (uint)*(byte *)(param_1 + iVar1) << 0x10 | (uint)*(byte *)(iVar2 + 2) |
         (uint)*(byte *)(iVar2 + 1) << 8;
}

