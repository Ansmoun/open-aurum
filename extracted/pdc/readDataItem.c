// readDataItem @ 000737e4

void readDataItem(undefined2 *param_1)

{
  int iVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  
  uVar3 = readDataShort();
  *param_1 = uVar3;
  uVar3 = readDataShort();
  param_1[1] = uVar3;
  uVar2 = readDataByte();
  *(undefined1 *)(param_1 + 2) = uVar2;
  uVar3 = readDataShort();
  param_1[3] = uVar3;
  uVar3 = readDataShort();
  param_1[4] = uVar3;
  uVar3 = readDataShort();
  param_1[5] = uVar3;
  uVar2 = readDataByte();
  *(undefined1 *)(param_1 + 6) = uVar2;
  uVar3 = readDataShort();
  param_1[7] = uVar3;
  uVar3 = readDataShort();
  param_1[8] = uVar3;
  uVar2 = readDataByte();
  *(undefined1 *)(param_1 + 9) = uVar2;
  uVar3 = readDataShort();
  param_1[10] = uVar3;
  uVar3 = readDataShort();
  param_1[0xb] = uVar3;
  uVar2 = readDataByte();
  *(undefined1 *)(param_1 + 0xc) = uVar2;
  uVar2 = readDataByte();
  *(undefined1 *)((int)param_1 + 0x19) = uVar2;
  uVar2 = readDataByte();
  *(undefined1 *)(param_1 + 0xd) = uVar2;
  uVar2 = readDataByte();
  *(undefined1 *)((int)param_1 + 0x1b) = uVar2;
  uVar2 = readDataByte();
  *(undefined1 *)(param_1 + 0xe) = uVar2;
  uVar2 = readDataByte();
  *(undefined1 *)((int)param_1 + 0x1d) = uVar2;
  uVar3 = readDataShort();
  param_1[0xf] = uVar3;
  uVar3 = readDataShort();
  param_1[0x10] = uVar3;
  uVar3 = readDataShort();
  param_1[0x11] = uVar3;
  uVar3 = readDataShort();
  param_1[0x12] = uVar3;
  uVar3 = readDataShort();
  param_1[0x13] = uVar3;
  uVar3 = readDataShort();
  iVar4 = 0;
  param_1[0x14] = uVar3;
  do {
    uVar2 = readDataByte();
    iVar1 = iVar4 + 0x2a;
    iVar4 = iVar4 + 1;
    *(undefined1 *)((int)param_1 + iVar1) = uVar2;
  } while (iVar4 != 0x20);
  *(undefined1 *)((int)param_1 + 0x49) = 0;
  return;
}

