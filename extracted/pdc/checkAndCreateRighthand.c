// checkAndCreateRighthand @ 000541f4

void checkAndCreateRighthand(int param_1)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  void *__s;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  uint uVar11;
  int iVar12;
  char *local_a0;
  char acStack_9c [64];
  char acStack_5c [64];
  int local_1c;
  
  piVar10 = *(int **)(DAT_000543b0 + 0x54200);
  local_1c = *piVar10;
  local_a0 = (char *)0x0;
  memset(acStack_9c,0,0x40);
  memset(acStack_5c,0,0x40);
  iVar8 = *(int *)(DAT_000543b4 + 0x54226);
  if (*(int *)(param_1 * 4 + iVar8) == 0) {
    __s = malloc(0x164);
    *(void **)(param_1 * 4 + iVar8) = __s;
    memset(__s,0,0x164);
    FILE_GetResourceData(DAT_000543b8 + 0x5424c,&local_a0);
    iVar6 = 1;
    cVar2 = *local_a0;
    uVar11 = 0;
    if (cVar2 == '\x01') {
      iVar6 = 3;
      uVar11 = (uint)*(ushort *)(local_a0 + 1);
    }
    iVar12 = *(int *)(DAT_000543bc + 0x54276);
    iVar6 = iVar6 + 1;
    for (cVar3 = '\0'; iVar9 = iVar6 + 1, cVar3 < *(char *)(param_1 * 2 + iVar12);
        cVar3 = cVar3 + '\x01') {
      cVar7 = '\0';
      if (cVar2 == '\x01') {
        iVar9 = iVar9 + (int)(short)uVar11 * (int)local_a0[iVar6];
      }
      else {
        for (; (int)cVar7 < (int)local_a0[iVar6]; cVar7 = cVar7 + '\x01') {
          uVar11 = (int)local_a0[iVar9] & 0xffff;
          iVar9 = (int)local_a0[iVar9] + iVar9 + 1;
        }
      }
      iVar6 = iVar9;
    }
    cVar3 = local_a0[iVar6];
    **(char **)(iVar8 + param_1 * 4) = cVar3;
    for (iVar6 = 0; (char)iVar6 < cVar3; iVar6 = iVar6 + 1) {
      if (cVar2 != '\x01') {
        pcVar1 = local_a0 + iVar9;
        iVar9 = iVar9 + 1;
        uVar11 = (int)*pcVar1 & 0xffff;
      }
      for (iVar5 = 0; (short)iVar5 < (short)uVar11; iVar5 = iVar5 + 1) {
        *(char *)(*(int *)(iVar8 + param_1 * 4) + iVar6 * 3 + iVar5 + 0xcc) =
             local_a0[iVar5 + iVar9];
      }
      iVar9 = iVar9 + (uVar11 & ~(int)(short)uVar11 >> 0x1f);
    }
    MC_knlFree(local_a0);
    iVar6 = param_1 * 2;
    sprintf(acStack_5c,(char *)(DAT_000543c0 + 0x5436a),(int)*(char *)(iVar12 + iVar6));
    sprintf(acStack_9c,(char *)(DAT_000543c4 + 0x54378),(int)*(char *)(iVar12 + iVar6));
    uVar4 = createChangePaletteImage(acStack_5c,acStack_9c,(int)*(char *)(iVar12 + iVar6 + 1));
    createNewUnitImage(uVar4,acStack_5c,*(int *)(iVar8 + param_1 * 4) + 4);
    clearLocalBitmap(uVar4);
  }
  if (local_1c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

