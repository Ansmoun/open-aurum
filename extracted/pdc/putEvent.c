// putEvent @ 000345dc

void putEvent(int param_1,undefined2 param_2,undefined4 param_3,undefined2 param_4,
             undefined4 param_5)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_00034624;
  iVar2 = *(int *)(param_1 + DAT_00034624) + 1;
  *(int *)(param_1 + DAT_00034624) = iVar2;
  if (0x27 < iVar2) {
    *(undefined4 *)(param_1 + iVar1) = 0;
  }
  param_1 = param_1 + *(int *)(param_1 + iVar1) * 0xc;
  *(undefined2 *)(param_1 + DAT_00034628 + 6) = param_2;
  iVar1 = DAT_00034630;
  *(short *)(param_1 + DAT_0003462c + 6) = (short)param_3;
  *(short *)(param_1 + iVar1 + 6) = (short)((uint)param_3 >> 8);
  *(undefined2 *)(param_1 + DAT_00034634 + 6) = param_4;
  *(short *)(param_1 + DAT_00034638 + 6) = (short)param_5;
  *(short *)(param_1 + DAT_0003463c + 6) = (short)((uint)param_5 >> 8);
  return;
}

