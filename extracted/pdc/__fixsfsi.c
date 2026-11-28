// __fixsfsi @ 0007f9c0

uint __fixsfsi(uint param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_1 << 1 < 0x7f000000) {
    return 0;
  }
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  iVar1 = -uVar2;
  uVar3 = iVar1 + 0x9e;
  if (uVar2 < 0x9f && uVar3 != 0) {
    uVar2 = (param_1 << 8 | 0x80000000) >> (uVar3 & 0xff);
    if ((param_1 & 0x80000000) != 0) {
      uVar2 = -uVar2;
    }
    return uVar2;
  }
  if ((iVar1 == -0xff) && ((param_1 & 0x7fffff) != 0)) {
    return 0;
  }
  param_1 = param_1 & 0x80000000;
  if (param_1 == 0) {
    param_1 = 0x7fffffff;
  }
  return param_1;
}

