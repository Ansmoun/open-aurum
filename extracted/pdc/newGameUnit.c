// newGameUnit @ 00068c80

void newGameUnit(undefined1 *param_1,undefined1 param_2)

{
  *(undefined4 *)(param_1 + 0x14) = 1;
  *(undefined4 *)(param_1 + 0x18) = 1;
  *(undefined4 *)(param_1 + 0x1c) = 1;
  *(undefined4 *)(param_1 + 0x20) = 1;
  *(undefined4 *)(param_1 + 0x24) = 1;
  *(undefined4 *)(param_1 + 0x28) = 1;
  param_1[0x11] = 0;
  param_1[0x2c] = 1;
  param_1[0x2d] = 1;
  param_1[0x2e] = 0;
  param_1[0x83] = 9;
  *(undefined4 *)(param_1 + 0x88) = 0;
  *(undefined4 *)(param_1 + 0x8c) = 10;
  param_1[0x96] = 0;
  param_1[0x97] = 0;
  param_1[200] = 0xff;
  **(undefined1 **)(DAT_00068cd4 + 0x68cbc) = 0;
  *param_1 = param_2;
  *(undefined2 *)(param_1 + 0x90) = 1;
  *(undefined4 *)(param_1 + 0xc0) = 0;
  *(undefined4 *)(param_1 + 0xc4) = 0;
  return;
}

