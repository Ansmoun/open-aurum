// PNG_WriteInt @ 0007be94

int PNG_WriteInt(int param_1,int param_2,undefined4 param_3)

{
  *(char *)(param_1 + param_2) = (char)((uint)param_3 >> 0x18);
  param_1 = param_1 + param_2;
  *(char *)(param_1 + 1) = (char)((uint)param_3 >> 0x10);
  *(char *)(param_1 + 2) = (char)((uint)param_3 >> 8);
  *(char *)(param_1 + 3) = (char)param_3;
  return param_2 + 4;
}

