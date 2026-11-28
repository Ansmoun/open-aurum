// loadTile @ 00033358

void loadTile(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int local_b0;
  undefined4 local_a0;
  char acStack_9c [128];
  int local_1c;
  
  iVar8 = DAT_000334d8 + 0x33364;
  piVar9 = *(int **)(iVar8 + DAT_000334dc);
  local_1c = *piVar9;
  local_a0 = 0;
  memset(acStack_9c,0,0x80);
  sprintf(acStack_9c,(char *)(DAT_000334e4 + 0x33384),(int)*(short *)(*param_1 + DAT_000334e0));
  FILE_GetResourceData(acStack_9c,&local_a0);
  puVar5 = *(undefined4 **)(iVar8 + DAT_000334e8);
  *puVar5 = local_a0;
  puVar6 = *(undefined4 **)(iVar8 + DAT_000334ec);
  *puVar6 = 0;
  local_b0 = readDataByte();
  if (local_b0 < 0) {
    local_b0 = local_b0 + 0x100;
  }
  readDataByte();
  MC_knlFree(local_a0);
  sprintf(acStack_9c,(char *)(DAT_000334f4 + 0x333d0),(int)*(short *)(*param_1 + DAT_000334f0));
  FILE_GetResourceData(acStack_9c,&local_a0);
  *puVar5 = local_a0;
  *puVar6 = 0;
  iVar1 = readDataByte();
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x100;
  }
  readDataByte();
  MC_knlFree(local_a0);
  for (iVar4 = 0; iVar4 < *(char *)(*param_1 + DAT_00033500); iVar4 = iVar4 + 1) {
    iVar3 = iVar4 * 0x33;
    for (iVar7 = 0; iVar2 = *param_1, iVar7 < *(char *)(iVar2 + DAT_000334fc); iVar7 = iVar7 + 1) {
      if (local_b0 <= *(short *)((iVar3 + iVar7 + 0x518) * 2 + iVar2 + 6)) {
        *(undefined1 *)(iVar2 + iVar3 + iVar7 + 0xd) = 1;
      }
      if (iVar1 <= *(short *)((iVar3 + iVar7 + DAT_000334f8) * 2 + *param_1)) {
        *(undefined1 *)(*param_1 + iVar3 + iVar7 + 0xd) = 1;
      }
    }
  }
  if (param_1[1] != 0) {
    GL_DestroyTexture();
    iVar1 = DAT_00033504;
    param_1[1] = 0;
    **(undefined4 **)(iVar8 + iVar1) = 0;
  }
  sprintf(acStack_9c,(char *)(DAT_00033508 + 0x3348a),(int)*(short *)(*param_1 + DAT_000334e0));
  createImage(param_1 + 1,acStack_9c);
  if (param_1[2] != 0) {
    GL_DestroyTexture();
    iVar1 = DAT_00033504;
    param_1[2] = 0;
    **(undefined4 **)(iVar8 + iVar1) = 0;
  }
  sprintf(acStack_9c,(char *)(DAT_0003350c + 0x334b8),(int)*(short *)(*param_1 + DAT_000334f0));
  createImage(param_1 + 2,acStack_9c);
  if (local_1c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

