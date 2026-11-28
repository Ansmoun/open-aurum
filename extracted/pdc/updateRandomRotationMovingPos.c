// updateRandomRotationMovingPos @ 000671d0

void updateRandomRotationMovingPos(int param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  iVar1 = DAT_00067254;
  uVar4 = *(uint *)(param_1 + 0x28);
  if (uVar4 == 0) {
    puVar2 = (undefined4 *)(DAT_00067250 + 0x671e8);
    *puVar2 = 0;
    shuffle(iVar1 + 0x671ec,8,param_3,puVar2,param_4);
  }
  if (-1 < (int)(uVar4 - param_2)) {
    uVar3 = DAT_00067258 & uVar4;
    if ((int)uVar3 < 0) {
      uVar3 = (uVar3 - 1 | 0xfffffffe) + 1;
    }
    if ((uVar3 == 0) && ((int)uVar4 < 0x10)) {
      iVar1 = *(int *)(DAT_0006725c + 0x67212);
      uVar4 = (uint)*(byte *)(iVar1 * 4 + DAT_00067260 + 0x67216);
      *(int *)(DAT_0006725c + 0x67212) = iVar1 + 1;
      if ((int)(uVar4 << 0x1f) < 0) {
        param_3 = __divsi3(param_3 * 0x46,100);
      }
      iVar5 = (int)(uVar4 << 0x18) >> 0x17;
      iVar1 = *(int *)(DAT_00067264 + 0x67236);
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x10) + param_3 * *(char *)(iVar5 + iVar1);
      *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x14) + *(char *)(iVar1 + iVar5 + 1) * param_3;
    }
  }
  return;
}

