// updateUnitActionCount @ 00068ecc

void updateUnitActionCount(int param_1)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  ushort *puVar4;
  
  uVar3 = DAT_00068f20;
  puVar4 = (ushort *)(param_1 + 0xac);
  uVar1 = *puVar4;
  *puVar4 = uVar1 + 1;
  if (uVar3 < (ushort)(uVar1 + 1)) {
    *puVar4 = 0;
  }
  if ((**(char **)(DAT_00068f24 + 0x68eea) == '\0') && (*(short *)(param_1 + 0xa6) != 2)) {
    sVar2 = *(short *)(param_1 + 0xae);
    if (0 < sVar2) {
      *(short *)(param_1 + 0xae) = sVar2 + -1;
    }
    sVar2 = *(short *)(param_1 + 0xb8);
    if (0 < sVar2) {
      *(short *)(param_1 + 0xb8) = sVar2 + -1;
    }
  }
  return;
}

