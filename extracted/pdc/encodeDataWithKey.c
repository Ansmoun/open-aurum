// encodeDataWithKey @ 0007e7bc

void encodeDataWithKey(int param_1,int param_2,int param_3,char *param_4)

{
  size_t sVar1;
  uint uVar2;
  
  param_3 = param_2 + param_3;
  sVar1 = strlen(param_4);
  uVar2 = 0;
  for (; param_2 < param_3; param_2 = param_2 + 1) {
    *(byte *)(param_1 + param_2) = *(byte *)(param_1 + param_2) ^ param_4[uVar2];
    uVar2 = uVar2 + 1 & -(uint)(uVar2 + 1 != sVar1);
  }
  return;
}

