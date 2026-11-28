// PNG_Calculate_CRC @ 0007bf0c

uint PNG_Calculate_CRC(int param_1,int param_2,int param_3)

{
  uint uVar1;
  
  param_3 = param_2 + param_3;
  uVar1 = 0xffffffff;
  for (; param_2 != param_3; param_2 = param_2 + 1) {
    uVar1 = uVar1 >> 8 ^
            *(uint *)((((int)*(char *)(param_1 + param_2) ^ uVar1) & 0xff) * 4 +
                     *(int *)(DAT_0007bf38 + 0x7bf22));
  }
  return ~uVar1;
}

