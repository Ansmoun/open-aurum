// loadEvent @ 00034584

undefined8 loadEvent(int param_1)

{
  undefined2 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_1c;
  
  iVar4 = DAT_000345d4;
  *(undefined4 *)(param_1 + DAT_000345d4) = 0;
  uVar2 = readDataByte();
  iVar3 = DAT_000345d8;
  *(undefined4 *)(param_1 + iVar4) = uVar2;
  local_1c = 0;
  iVar4 = *(int *)(iVar3 + 0x3459c);
  while( true ) {
    if (*(int *)(param_1 + DAT_000345d4) <= local_1c) break;
    iVar3 = readDataByte();
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x100;
    }
    for (iVar5 = 0; iVar5 < iVar3; iVar5 = iVar5 + 1) {
      uVar1 = readDataShort();
      *(undefined2 *)(iVar4 + iVar5 * 2) = uVar1;
    }
    iVar4 = iVar4 + 0x100;
    local_1c = local_1c + 1;
  }
  return CONCAT44(local_1c,param_1);
}

