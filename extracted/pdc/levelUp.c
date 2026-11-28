// levelUp @ 0006fca4

void levelUp(int param_1)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  iVar2 = isHeroUnit();
  if (iVar2 == 0) {
    return;
  }
  if (199 < *(short *)(param_1 + 0x90)) {
    return;
  }
  piVar3 = (int *)(param_1 + 0x88);
  iVar2 = *piVar3 - *(int *)(param_1 + 0x8c);
  *piVar3 = iVar2;
  if (iVar2 < 0) {
    *piVar3 = 0;
  }
  sVar1 = *(short *)(param_1 + 0x90) + 1;
  *(short *)(param_1 + 0x90) = sVar1;
  iVar2 = (int)sVar1;
  if (iVar2 < 0x15) {
    iVar2 = ((iVar2 + 1) * 9 + 0xb) * iVar2;
  }
  else {
    iVar4 = iVar2 * (iVar2 + 1);
    if (iVar2 < 0x1e) {
      *(int *)(param_1 + 0x8c) = (iVar2 >> 1) * iVar4;
      goto LAB_0006fd1a;
    }
    sVar1 = __divsi3(iVar2,3);
    iVar2 = iVar4 * sVar1 + 4000;
  }
  *(int *)(param_1 + 0x8c) = iVar2;
LAB_0006fd1a:
  *(int *)(param_1 + 0xc0) = *(int *)(param_1 + 0xc0) + 2;
  *(int *)(param_1 + 0xc4) = *(int *)(param_1 + 0xc4) + 1;
  resetMyStat(param_1);
  *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(param_1 + 0x20);
  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x28);
  **(undefined2 **)(DAT_0006fd44 + 0x6fd40) = 0x12;
  return;
}

