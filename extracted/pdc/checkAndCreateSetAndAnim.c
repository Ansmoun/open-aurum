// checkAndCreateSetAndAnim @ 00054a9c

void checkAndCreateSetAndAnim(int param_1)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  void *__s;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  ushort uVar9;
  int iVar10;
  int iVar11;
  char *local_1c [2];
  
  iVar8 = *(int *)(DAT_00054d24 + 0x54aa8);
  local_1c[0] = (char *)0x0;
  if (*(int *)(param_1 * 4 + iVar8) == 0) {
    __s = malloc(0x8b0);
    *(void **)(param_1 * 4 + iVar8) = __s;
    memset(__s,0,0x8b0);
    FILE_GetResourceData(DAT_00054d28 + 0x54ad2,local_1c);
    iVar5 = 1;
    cVar3 = *local_1c[0];
    uVar7 = 0;
    if (cVar3 == '\x01') {
      iVar5 = 3;
      uVar7 = (uint)*(ushort *)(local_1c[0] + 1);
    }
    iVar5 = iVar5 + 1;
    for (iVar10 = 0; iVar6 = iVar5 + 1, iVar10 < param_1; iVar10 = iVar10 + 1) {
      iVar11 = 0;
      if (cVar3 == '\x01') {
        iVar6 = iVar6 + (int)(short)uVar7 * (int)local_1c[0][iVar5];
      }
      else {
        for (; iVar11 < local_1c[0][iVar5]; iVar11 = iVar11 + 1) {
          uVar7 = (int)local_1c[0][iVar6] & 0xffff;
          iVar6 = (int)local_1c[0][iVar6] + iVar6 + 1;
        }
      }
      iVar5 = iVar6;
    }
    cVar2 = local_1c[0][iVar5];
    iVar10 = param_1 * 4;
    **(char **)(iVar8 + iVar10) = cVar2;
    for (iVar5 = 0; iVar5 < cVar2; iVar5 = iVar5 + 1) {
      if (cVar3 != '\x01') {
        pcVar1 = local_1c[0] + iVar6;
        iVar6 = iVar6 + 1;
        uVar7 = (int)*pcVar1 & 0xffff;
      }
      uVar9 = (ushort)uVar7;
      for (iVar11 = 0; iVar11 < (short)uVar9; iVar11 = iVar11 + 1) {
        *(char *)(*(int *)(iVar8 + iVar10) + iVar5 * 0xb + iVar11 + 2) = local_1c[0][iVar6 + iVar11]
        ;
      }
      iVar11 = (int)(short)(uVar9 & (short)~((short)uVar9 >> 0xf) >> 0xf);
      iVar6 = iVar6 + iVar11;
      if (cVar3 != '\x01') {
        for (; iVar11 < 0xb; iVar11 = iVar11 + 1) {
          *(undefined1 *)(*(int *)(iVar8 + iVar10) + iVar5 * 0xb + iVar11 + 2) = 0xff;
        }
      }
    }
    MC_knlFree(local_1c[0]);
    FILE_GetResourceData(DAT_00054d2c + 0x54bf0,local_1c);
    iVar5 = 1;
    cVar3 = *local_1c[0];
    if (cVar3 == '\x01') {
      iVar5 = 3;
      uVar7 = (uint)*(ushort *)(local_1c[0] + 1);
    }
    iVar5 = iVar5 + 1;
    for (iVar10 = 0; iVar6 = iVar5 + 1, iVar10 < param_1; iVar10 = iVar10 + 1) {
      iVar11 = 0;
      if (cVar3 == '\x01') {
        iVar6 = iVar6 + (int)(short)uVar7 * (int)local_1c[0][iVar5];
      }
      else {
        for (; iVar11 < local_1c[0][iVar5]; iVar11 = iVar11 + 1) {
          uVar7 = (int)local_1c[0][iVar6] & 0xffff;
          iVar6 = (int)local_1c[0][iVar6] + iVar6 + 1;
        }
      }
      iVar5 = iVar6;
    }
    cVar2 = local_1c[0][iVar5];
    param_1 = param_1 * 4;
    *(char *)(*(int *)(iVar8 + param_1) + 1) = cVar2;
    for (iVar5 = 0; iVar5 < cVar2; iVar5 = iVar5 + 1) {
      if (cVar3 != '\x01') {
        pcVar1 = local_1c[0] + iVar6;
        iVar6 = iVar6 + 1;
        uVar7 = (int)*pcVar1 & 0xffff;
      }
      uVar9 = (ushort)uVar7;
      for (iVar10 = 0; iVar10 < (short)uVar9; iVar10 = iVar10 + 1) {
        *(char *)(*(int *)(iVar8 + param_1) + iVar5 * 0x42 + iVar10 + 0x388) =
             local_1c[0][iVar10 + iVar6];
      }
      iVar10 = (int)(short)(uVar9 & (short)~((short)uVar9 >> 0xf) >> 0xf);
      iVar6 = iVar6 + iVar10;
      if (cVar3 != '\x01') {
        for (iVar11 = 0; iVar4 = iVar11 + iVar10, iVar4 < 0x42; iVar11 = iVar11 + 1) {
          *(undefined1 *)(*(int *)(iVar8 + param_1) + iVar5 * 0x42 + iVar4 + 0x388) = 0xff;
        }
      }
    }
    MC_knlFree(local_1c[0]);
  }
  return;
}

