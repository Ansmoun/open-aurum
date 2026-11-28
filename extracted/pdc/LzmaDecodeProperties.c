// LzmaDecodeProperties @ 0007a926

undefined4 LzmaDecodeProperties(uint *param_1,byte *param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = 1;
  if ((4 < param_3) && (uVar2 = (uint)*param_2, uVar2 < 0xe1)) {
    param_1[2] = 0;
    for (; 0x2c < uVar2; uVar2 = uVar2 - 0x2d & 0xff) {
      param_1[2] = param_1[2] + 1;
    }
    param_1[1] = 0;
    for (; 8 < uVar2; uVar2 = uVar2 - 9 & 0xff) {
      param_1[1] = param_1[1] + 1;
    }
    *param_1 = uVar2;
    uVar1 = 0;
  }
  return uVar1;
}

