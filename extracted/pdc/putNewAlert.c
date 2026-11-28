// putNewAlert @ 0005b350

void putNewAlert(undefined4 param_1,undefined1 param_2)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = *(int **)(DAT_0005b37c + 0x5b35a);
  iVar2 = *piVar1;
  *(undefined4 *)(iVar2 * 4 + *(int *)(DAT_0005b380 + 0x5b35e)) = param_1;
  *(undefined1 *)(*(int *)(DAT_0005b384 + 0x5b36a) + iVar2) = param_2;
  *piVar1 = iVar2 + 1;
  if (0x10 < iVar2 + 1) {
    *piVar1 = 0;
  }
  return;
}

