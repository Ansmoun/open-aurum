// checkAndCreateHelmet @ 0005357c

void checkAndCreateHelmet(int param_1)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  ushort uVar4;
  void *__s;
  int iVar5;
  undefined4 uVar6;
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
  
  piVar11 = *(int **)(DAT_00053718 + 0x53588);
  local_1c = *piVar11;
  local_a0 = (char *)0x0;
  memset(acStack_9c,0,0x40);
  memset(acStack_5c,0,0x40);
  iVar8 = *(int *)(DAT_0005371c + 0x535ae);
  if (*(int *)(param_1 * 4 + iVar8) == 0) {
    __s = malloc(0x58);
    *(void **)(param_1 * 4 + iVar8) = __s;
    memset(__s,0,0x58);
    FILE_GetResourceData(DAT_00053720 + 0x535d0,&local_a0);
    iVar7 = 1;
    cVar3 = *local_a0;
    uVar12 = 0;
    if (cVar3 == '\x01') {
      iVar7 = 3;
      uVar12 = (uint)*(ushort *)(local_a0 + 1);
    }
    iVar9 = *(int *)(DAT_00053724 + 0x535fa);
    iVar7 = iVar7 + 1;
    for (iVar5 = 0; iVar10 = iVar7 + 1, iVar5 < *(char *)(param_1 * 2 + iVar9); iVar5 = iVar5 + 1) {
      iVar13 = 0;
      if (cVar3 == '\x01') {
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
    cVar2 = local_a0[iVar7];
    **(char **)(iVar8 + param_1 * 4) = cVar2;
    for (iVar7 = 0; iVar7 < cVar2; iVar7 = iVar7 + 1) {
      if (cVar3 != '\x01') {
        pcVar1 = local_a0 + iVar10;
        iVar10 = iVar10 + 1;
        uVar12 = (int)*pcVar1 & 0xffff;
      }
      uVar4 = (ushort)uVar12;
      for (iVar5 = 0; iVar5 < (short)uVar4; iVar5 = iVar5 + 1) {
        *(char *)(*(int *)(iVar8 + param_1 * 4) + iVar7 * 3 + iVar5 + 0x34) =
             local_a0[iVar5 + iVar10];
      }
      iVar10 = iVar10 + (short)(uVar4 & (short)~((short)uVar4 >> 0xf) >> 0xf);
    }
    MC_knlFree(local_a0);
    iVar7 = param_1 * 2;
    sprintf(acStack_5c,(char *)(DAT_00053728 + 0x536ce),(int)*(char *)(iVar9 + iVar7));
    sprintf(acStack_9c,(char *)(DAT_0005372c + 0x536de),(int)*(char *)(iVar9 + iVar7));
    uVar6 = createChangePaletteImage(acStack_5c,acStack_9c,(int)*(char *)(iVar9 + iVar7 + 1));
    createNewUnitImage(uVar6,acStack_5c,*(int *)(iVar8 + param_1 * 4) + 4);
    clearLocalBitmap(uVar6);
  }
  if (local_1c != *piVar11) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

