// setCutScene @ 0003516c

void setCutScene(int param_1)

{
  short sVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  void *pvVar4;
  short *psVar5;
  int iVar6;
  char *param0;
  int iVar7;
  int iVar8;
  undefined1 local_28;
  undefined4 local_1c [2];
  
  iVar6 = DAT_00035240 + 0x3517a;
  local_1c[0] = 0;
  param0 = *(char **)(iVar6 + DAT_00035244);
  sprintf(param0,(char *)(DAT_00035248 + 0x35188),param_1);
  FILE_GetResourceData(param0,local_1c);
  **(undefined4 **)(iVar6 + DAT_0003524c) = local_1c[0];
  **(undefined4 **)(iVar6 + DAT_00035250) = 1;
  uVar3 = readDataShort();
  sVar1 = __divsi3(uVar3,6);
  psVar5 = *(short **)(iVar6 + DAT_00035254);
  *psVar5 = sVar1;
  for (iVar8 = 0; (short)iVar8 < sVar1; iVar8 = iVar8 + 1) {
    *(undefined1 *)(iVar8 + *(int *)(iVar6 + DAT_00035258)) = 0;
  }
  for (iVar8 = 0; (short)iVar8 < *psVar5; iVar8 = iVar8 + 1) {
    pvVar4 = malloc(0xc);
    iVar7 = 0;
    *(void **)(*(int *)(iVar6 + DAT_0003525c) + iVar8 * 4) = pvVar4;
    do {
      uVar2 = readDataShort();
      *(undefined2 *)((int)pvVar4 + iVar7) = uVar2;
      iVar7 = iVar7 + 2;
    } while (iVar7 != 0xc);
  }
  **(undefined1 **)(iVar6 + DAT_00035260) = 1;
  local_28 = (undefined1)param_1;
  **(undefined1 **)(iVar6 + DAT_00035264) = local_28;
  **(undefined1 **)(iVar6 + DAT_00035268) = 0;
  **(undefined2 **)(iVar6 + DAT_0003526c) = 0xffff;
  **(undefined1 **)(iVar6 + DAT_00035270) = 0;
  MC_knlFree(local_1c[0]);
  setGameStatusGamePlaying(6);
  return;
}

