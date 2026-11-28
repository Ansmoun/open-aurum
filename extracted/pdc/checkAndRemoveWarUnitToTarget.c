// checkAndRemoveWarUnitToTarget @ 00057088

void checkAndRemoveWarUnitToTarget(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(DAT_000570b8 + 0x57092);
  for (iVar2 = 0; iVar2 < *(char *)(iVar1 + 1); iVar2 = iVar2 + 1) {
    returnUnitToPool(*(undefined4 *)(iVar2 * 4 + *(int *)(DAT_000570bc + 0x5709e) + 0xa0));
  }
  *(undefined1 *)(iVar1 + 1) = 0;
  return;
}

