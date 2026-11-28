// UTIL_IntToByte @ 0007bd8c

void UTIL_IntToByte(undefined4 param_1,int param_2,int param_3)

{
  *(char *)(param_2 + param_3) = (char)((uint)param_1 >> 0x18);
  param_2 = param_2 + param_3;
  *(char *)(param_2 + 1) = (char)((uint)param_1 >> 0x10);
  *(char *)(param_2 + 2) = (char)((uint)param_1 >> 8);
  *(char *)(param_2 + 3) = (char)param_1;
  return;
}

