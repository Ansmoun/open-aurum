// PNG_Make_CRC_Table @ 0007be3c

void PNG_Make_CRC_Table(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  
  uVar1 = DAT_0007be74;
  puVar5 = *(uint **)(DAT_0007be70 + 0x7be48);
  uVar3 = 0;
  do {
    iVar2 = 8;
    uVar4 = uVar3;
    do {
      uVar6 = uVar4 & 1;
      uVar4 = uVar4 >> 1;
      if (uVar6 != 0) {
        uVar4 = uVar4 ^ uVar1;
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    uVar3 = uVar3 + 1;
    *puVar5 = uVar4;
    puVar5 = puVar5 + 1;
  } while (uVar3 != 0x100);
  return;
}

