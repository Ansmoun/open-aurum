// readDataQuickSlot @ 00059a7c

void readDataQuickSlot(undefined1 *param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  
  uVar1 = readDataByte();
  *param_1 = uVar1;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 2) = uVar2;
  *(undefined2 *)(param_1 + 6) = 0;
  return;
}

