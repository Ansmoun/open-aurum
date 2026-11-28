// checkAndCreateEtclayer @ 00054874

void checkAndCreateEtclayer(int param_1)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  void *__s;
  int iVar4;
  undefined4 uVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  uint uVar12;
  int iVar13;
  char *local_a0;
  char acStack_9c [64];
  char acStack_5c [64];
  int local_1c;
  
  piVar11 = *(int **)(DAT_00054a34 + 0x54880);
  local_1c = *piVar11;
  local_a0 = (char *)0x0;
  memset(acStack_9c,0,0x40);
  memset(acStack_5c,0,0x40);
  iVar8 = *(int *)(DAT_00054a38 + 0x548a6);
  if (*(int *)(param_1 * 4 + iVar8) == 0) {
    __s = malloc(0x1f0);
    *(void **)(param_1 * 4 + iVar8) = __s;
    memset(__s,0,0x1f0);
    FILE_GetResourceData(DAT_00054a3c + 0x548cc,&local_a0);
    iVar7 = 1;
    cVar2 = *local_a0;
    uVar12 = 0;
    if (cVar2 == '\x01') {
      iVar7 = 3;
      uVar12 = (uint)*(ushort *)(local_a0 + 1);
    }
    iVar9 = *(int *)(DAT_00054a40 + 0x548f6);
    iVar7 = iVar7 + 1;
    for (iVar4 = 0; iVar10 = iVar7 + 1, iVar4 < *(char *)(param_1 * 2 + iVar9); iVar4 = iVar4 + 1) {
      iVar13 = 0;
      if (cVar2 == '\x01') {
        iVar10 = iVar10 + (int)(short)uVar12 * (int)local_a0[iVar7];
      }
      else {
        for (; iVar13 < local_a0[iVar7]; iVar13 = iVar13 + 1) {
          uVar12 = (int)local_a0[iVar10] & 0xffff;
          iVar10 = (int)local_a0[iVar10] + iVar10 + 1;
        }
      }
      iVar7 = iVar10;
    }
    cVar1 = local_a0[iVar7];
    **(char **)(iVar8 + param_1 * 4) = cVar1;
    for (iVar7 = 0; iVar7 < cVar1; iVar7 = iVar7 + 1) {
      if (cVar2 != '\x01') {
        pcVar6 = local_a0 + iVar10;
        iVar10 = iVar10 + 1;
        uVar12 = (int)*pcVar6 & 0xffff;
      }
      uVar3 = (ushort)uVar12;
      for (iVar4 = 0; iVar4 < (short)uVar3; iVar4 = iVar4 + 1) {
        *(char *)(*(int *)(iVar8 + param_1 * 4) + iVar7 * 3 + iVar4 + 0x11c) =
             local_a0[iVar4 + iVar10];
      }
      iVar10 = iVar10 + (short)(uVar3 & (short)~((short)uVar3 >> 0xf) >> 0xf);
    }
    MC_knlFree(local_a0);
    iVar4 = param_1 * 2;
    iVar7 = (int)*(char *)(iVar9 + iVar4);
    if (iVar7 < 0xe) {
      sprintf(acStack_5c,(char *)(DAT_00054a44 + 0x549d6),iVar7);
      pcVar6 = (char *)(DAT_00054a48 + 0x549e0);
      cVar2 = *(char *)(iVar9 + iVar4);
    }
    else {
      sprintf(acStack_5c,(char *)(DAT_00054a4c + 0x549ea),iVar7);
      cVar2 = *(char *)(iVar9 + iVar4);
      pcVar6 = (char *)(DAT_00054a50 + 0x549f6);
    }
    sprintf(acStack_9c,pcVar6,(int)cVar2);
    uVar5 = createChangePaletteImage(acStack_5c,acStack_9c,(int)*(char *)(iVar9 + param_1 * 2 + 1));
    createNewUnitImage(uVar5,acStack_5c,*(int *)(iVar8 + param_1 * 4) + 4);
    clearLocalBitmap(uVar5);
  }
  if (local_1c != *piVar11) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

