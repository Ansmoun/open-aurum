// checkAndCreateShield @ 00053d94

void checkAndCreateShield(int param_1)

{
  char cVar1;
  char cVar2;
  void *__s;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  char *local_a0;
  char acStack_9c [64];
  char acStack_5c [64];
  int local_1c;
  
  piVar9 = *(int **)(DAT_00053f74 + 0x53da0);
  local_1c = *piVar9;
  local_a0 = (char *)0x0;
  memset(acStack_9c,0,0x40);
  memset(acStack_5c,0,0x40);
  iVar7 = *(int *)(DAT_00053f78 + 0x53dc6);
  if (*(int *)(param_1 * 4 + iVar7) == 0) {
    __s = malloc(0x154);
    *(void **)(param_1 * 4 + iVar7) = __s;
    memset(__s,0,0x154);
    FILE_GetResourceData(DAT_00053f7c + 0x53dec,&local_a0);
    iVar8 = 1;
    cVar1 = *local_a0;
    uVar10 = 0;
    if (cVar1 == '\x01') {
      uVar10 = (uint)*(ushort *)(local_a0 + 1);
      iVar8 = 3;
    }
    iVar11 = *(int *)(DAT_00053f80 + 0x53e16);
    iVar8 = iVar8 + 1;
    for (cVar4 = '\0'; iVar12 = iVar8 + 1, cVar4 < *(char *)(param_1 * 2 + iVar11);
        cVar4 = cVar4 + '\x01') {
      cVar2 = '\0';
      if (cVar1 == '\x01') {
        iVar12 = iVar12 + (int)(short)uVar10 * (int)local_a0[iVar8];
      }
      else {
        for (; (int)cVar2 < (int)local_a0[iVar8]; cVar2 = cVar2 + '\x01') {
          uVar10 = (int)local_a0[iVar12] & 0xffff;
          iVar12 = (int)local_a0[iVar12] + iVar12 + 1;
        }
      }
      iVar8 = iVar12;
    }
    cVar4 = local_a0[iVar8];
    **(char **)(iVar7 + param_1 * 4) = cVar4;
    for (iVar8 = 0; (char)iVar8 < cVar4; iVar8 = iVar8 + 1) {
      if (cVar1 != '\x01') {
        pcVar6 = local_a0 + iVar12;
        iVar12 = iVar12 + 1;
        uVar10 = (int)*pcVar6 & 0xffff;
      }
      for (iVar5 = 0; (short)iVar5 < (short)uVar10; iVar5 = iVar5 + 1) {
        *(char *)(*(int *)(iVar7 + param_1 * 4) + iVar8 * 3 + iVar5 + 0xc4) =
             local_a0[iVar5 + iVar12];
      }
      iVar12 = iVar12 + (uVar10 & ~(int)(short)uVar10 >> 0x1f);
    }
    MC_knlFree(local_a0);
    iVar12 = param_1 * 2;
    iVar8 = (int)*(char *)(iVar11 + iVar12);
    if (iVar8 < 0x21) {
      sprintf(acStack_5c,(char *)(DAT_00053f84 + 0x53f16),iVar8);
      pcVar6 = (char *)(DAT_00053f88 + 0x53f20);
      cVar1 = *(char *)(iVar11 + iVar12);
    }
    else {
      sprintf(acStack_5c,(char *)(DAT_00053f8c + 0x53f2a),iVar8);
      cVar1 = *(char *)(iVar11 + iVar12);
      pcVar6 = (char *)(DAT_00053f90 + 0x53f36);
    }
    sprintf(acStack_9c,pcVar6,(int)cVar1);
    uVar3 = createChangePaletteImage(acStack_5c,acStack_9c,(int)*(char *)(iVar11 + param_1 * 2 + 1))
    ;
    createNewUnitImage(uVar3,acStack_5c,*(int *)(iVar7 + param_1 * 4) + 4);
    clearLocalBitmap(uVar3);
  }
  if (local_1c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

