// updateRighthandRotationMovingPos @ 00066e34

ulonglong updateRighthandRotationMovingPos(int param_1,int param_2,int param_3)

{
  byte bVar1;
  undefined1 uVar2;
  int extraout_r1;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  bVar1 = *(byte *)(param_1 + 0xc);
  uVar3 = *(int *)(param_1 + 4) - 0x14;
  iVar5 = *(int *)(param_1 + 0x28);
  iVar4 = 0;
  if (uVar3 < 0x17) {
    iVar4 = (int)*(char *)(DAT_00066eac + 0x66e57 + uVar3);
  }
  __aeabi_idivmod(iVar5 - param_2,iVar4);
  if ((extraout_r1 < 1) && (iVar5 < *(int *)(param_1 + 0x2c) - iVar4)) {
    if ((int)((uint)bVar1 << 0x1f) < 0) {
      param_3 = __divsi3(param_3 * 0x46,100);
    }
    iVar4 = (char)bVar1 * 2;
    iVar5 = *(int *)(DAT_00066eb0 + 0x66e88);
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x10) + param_3 * *(char *)(iVar4 + iVar5);
    *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x14) + *(char *)(iVar5 + iVar4 + 1) * param_3;
    uVar2 = getRotateDirection((int)(char)bVar1,1);
    *(undefined1 *)(param_1 + 0xc) = uVar2;
  }
  return (ulonglong)CONCAT14(bVar1,param_1);
}

