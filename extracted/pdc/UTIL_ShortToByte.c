// UTIL_ShortToByte @ 0007bdaa

void UTIL_ShortToByte(undefined4 param_1,int param_2,int param_3)

{
  *(char *)(param_2 + param_3) = (char)((uint)param_1 >> 8);
  *(char *)(param_2 + param_3 + 1) = (char)param_1;
  return;
}

