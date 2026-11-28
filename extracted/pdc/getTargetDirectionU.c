// getTargetDirectionU @ 00070d3c

undefined4 getTargetDirectionU(int param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = (int)*(short *)(param_2 + 0x92) - (int)*(short *)(param_1 + 0x92);
  iVar5 = (int)*(short *)(param_2 + 0x94) - (int)*(short *)(param_1 + 0x94);
  uVar3 = iVar4 + (iVar4 >> 0x1f) ^ iVar4 >> 0x1f;
  uVar2 = iVar5 + (iVar5 >> 0x1f) ^ iVar5 >> 0x1f;
  if (((((((int)uVar3 >> 0x1f) - ((int)uVar2 >> 0x1f)) + (uint)(uVar2 <= uVar3) & 0xff) == 0) ||
      ((uVar1 = 6, iVar4 < 1 && (uVar1 = 2, -1 < iVar4)))) &&
     ((((((int)uVar2 >> 0x1f) - ((int)uVar3 >> 0x1f)) + (uint)(uVar3 <= uVar2) & 0xff) == 0 ||
      (uVar1 = 0, iVar5 < 1)))) {
    uVar1 = 4;
  }
  return uVar1;
}

