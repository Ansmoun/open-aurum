// readDataBuff @ 000677d4

void readDataBuff(undefined1 *param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  uVar1 = readDataBoolean();
  *param_1 = uVar1;
  uVar2 = readDataInt();
  *(undefined4 *)(param_1 + 4) = uVar2;
  uVar2 = readDataInt();
  *(undefined4 *)(param_1 + 8) = uVar2;
  return;
}

