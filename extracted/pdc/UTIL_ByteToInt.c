// UTIL_ByteToInt @ 0007bd74

uint UTIL_ByteToInt(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_1 + param_2;
  return (int)*(char *)(param_1 + param_2) << 0x18 | (uint)*(byte *)(iVar1 + 3) |
         (uint)*(byte *)(iVar1 + 1) << 0x10 | (uint)*(byte *)(iVar1 + 2) << 8;
}

