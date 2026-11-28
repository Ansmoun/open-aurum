// checkAndCreateBody @ 00053978

void checkAndCreateBody(int param_1)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  size_t __n;
  void *__s;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  uint uVar10;
  ushort uVar11;
  int iVar12;
  int iVar13;
  char *local_a0;
  char acStack_9c [64];
  char acStack_5c [64];
  int local_1c;
  
  piVar9 = *(int **)(DAT_00053b14 + 0x53984);
  local_1c = *piVar9;
  local_a0 = (char *)0x0;
  memset(acStack_9c,0,0x40);
  memset(acStack_5c,0,0x40);
  iVar6 = *(int *)(DAT_00053b18 + 0x539aa);
  if (*(int *)(param_1 * 4 + iVar6) == 0) {
    __s = malloc(DAT_00053b1c);
    __n = DAT_00053b1c;
    *(void **)(param_1 * 4 + iVar6) = __s;
    memset(__s,0,__n);
    FILE_GetResourceData(DAT_00053b20 + 0x539ce,&local_a0);
    iVar5 = 1;
    cVar3 = *local_a0;
    uVar10 = 0;
    if (cVar3 == '\x01') {
      iVar5 = 3;
      uVar10 = (uint)*(ushort *)(local_a0 + 1);
    }
    iVar7 = *(int *)(DAT_00053b24 + 0x539f6);
    iVar5 = iVar5 + 1;
    for (iVar12 = 0; iVar8 = iVar5 + 1, iVar12 < *(short *)(param_1 * 4 + iVar7);
        iVar12 = iVar12 + 1) {
      iVar13 = 0;
      if (cVar3 == '\x01') {
        iVar8 = iVar8 + (int)(short)uVar10 * (int)local_a0[iVar5];
      }
      else {
        for (; iVar13 < local_a0[iVar5]; iVar13 = iVar13 + 1) {
          uVar10 = (int)local_a0[iVar8] & 0xffff;
          iVar8 = (int)local_a0[iVar8] + iVar8 + 1;
        }
      }
      iVar5 = iVar8;
    }
    cVar2 = local_a0[iVar5];
    **(char **)(iVar6 + param_1 * 4) = cVar2;
    for (iVar5 = 0; iVar5 < cVar2; iVar5 = iVar5 + 1) {
      if (cVar3 != '\x01') {
        pcVar1 = local_a0 + iVar8;
        iVar8 = iVar8 + 1;
        uVar10 = (int)*pcVar1 & 0xffff;
      }
      uVar11 = (ushort)uVar10;
      for (iVar12 = 0; iVar12 < (short)uVar11; iVar12 = iVar12 + 1) {
        *(char *)(*(int *)(iVar6 + param_1 * 4) + iVar5 * 0x13 + iVar12 + 0x14c) =
             local_a0[iVar12 + iVar8];
      }
      iVar8 = iVar8 + (short)(uVar11 & (short)~((short)uVar11 >> 0xf) >> 0xf);
    }
    MC_knlFree(local_a0);
    param_1 = param_1 * 4;
    sprintf(acStack_5c,(char *)(DAT_00053b28 + 0x53ace),(int)*(short *)(iVar7 + param_1));
    sprintf(acStack_9c,(char *)(DAT_00053b2c + 0x53ade),(int)*(short *)(iVar7 + param_1));
    uVar4 = createChangePaletteImage(acStack_5c,acStack_9c,(int)*(short *)(iVar7 + param_1 + 2));
    createNewUnitImage(uVar4,acStack_5c,*(int *)(iVar6 + param_1) + 4);
    clearLocalBitmap(uVar4);
  }
  if (local_1c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

