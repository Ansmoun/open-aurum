// setCamera @ 00033fe4

void setCamera(int param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_00034080;
  if (param_2 == 1) {
    if (*(char *)(param_1 + DAT_0003408c) == '\x02') {
      iVar2 = *(int *)(DAT_00034090 + 0x3402c) + *(short *)(param_1 + DAT_00034080) * 0x1e0;
      *(undefined2 *)(param_1 + DAT_00034084) = *(undefined2 *)(iVar2 + 0x92);
      *(undefined2 *)(param_1 + DAT_00034088) = *(undefined2 *)(iVar2 + 0x94);
    }
    uVar1 = cOtP(param_3);
    *(undefined2 *)(param_1 + DAT_0003407c) = uVar1;
    uVar1 = cOtP(param_4);
    *(undefined2 *)(param_1 + iVar3) = uVar1;
  }
  else if (param_2 == 2) {
    *(short *)(param_1 + DAT_0003407c) = (short)param_3;
    *(short *)(param_1 + DAT_00034080) = (short)param_4;
    iVar3 = *(int *)(DAT_00034094 + 0x34066) + param_4 * 0x1e0;
    *(undefined2 *)(param_1 + DAT_00034084) = *(undefined2 *)(iVar3 + 0x92);
    *(undefined2 *)(param_1 + DAT_00034088) = *(undefined2 *)(iVar3 + 0x94);
  }
  else if (param_2 == 0) {
    uVar1 = cOtP(param_3);
    iVar3 = DAT_0003407c;
    *(undefined2 *)(param_1 + DAT_0003407c) = uVar1;
    uVar1 = cOtP(param_4);
    *(undefined2 *)(param_1 + DAT_00034080) = uVar1;
    *(undefined2 *)(param_1 + DAT_00034084) = *(undefined2 *)(param_1 + iVar3);
    *(undefined2 *)(param_1 + DAT_00034088) = uVar1;
  }
  *(char *)(param_1 + DAT_0003408c) = (char)param_2;
  return;
}

