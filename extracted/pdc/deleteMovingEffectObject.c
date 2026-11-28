// deleteMovingEffectObject @ 00067074

void deleteMovingEffectObject(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = *(int *)(param_1 + 4) - 0x15;
  if ((((uVar2 < 0x15) && (iVar3 = (int)*(char *)(DAT_000670ac + 0x670a4 + uVar2), iVar3 != 0)) &&
      (*(int *)(param_1 + 0x28) == iVar3)) && (iVar3 = *(int *)(param_1 + 0x34), -1 < iVar3)) {
    iVar1 = getEffectObjectUsingIndex(iVar3);
    if (-1 < *(int *)(iVar1 + 8)) {
      freeEffectObjectUsingIndex(iVar3);
    }
  }
  return;
}

