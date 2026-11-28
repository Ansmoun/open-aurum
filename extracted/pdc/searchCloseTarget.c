// searchCloseTarget @ 0005bb3c

int searchCloseTarget(char *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int local_24;
  int local_20;
  
  iVar3 = *(int *)(DAT_0005bbd8 + 0x5bb48);
  puVar4 = *(undefined4 **)(DAT_0005bbdc + 0x5bb62);
  if (*(short *)(iVar3 + *param_1 * 0x1e0 + 0xa6) == 1) {
    cVar1 = **(char **)(DAT_0005bbe0 + 0x5bb66);
  }
  else {
    cVar1 = (*(char **)(DAT_0005bbe0 + 0x5bb66))[1];
    puVar4 = puVar4 + 0x28;
  }
  local_24 = (int)cVar1;
  local_20 = DAT_0005bbe4;
  iVar5 = -1;
  for (iVar6 = 0; iVar6 < local_24; iVar6 = iVar6 + 1) {
    if (((*(char *)*puVar4 != -1) && (((char *)*puVar4)[0x96] != '\x04')) &&
       (iVar2 = closeUnitBetween(param_1), iVar2 < local_20)) {
      iVar5 = (int)*(char *)*puVar4;
      local_20 = iVar2;
    }
    puVar4 = puVar4 + 1;
  }
  iVar6 = 0;
  if (-1 < iVar5) {
    iVar6 = iVar3 + iVar5 * 0x1e0;
  }
  return iVar6;
}

