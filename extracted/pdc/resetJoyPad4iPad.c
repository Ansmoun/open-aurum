// resetJoyPad4iPad @ 0005fa8c

void resetJoyPad4iPad(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  iVar1 = isPad();
  iVar2 = DAT_0005fb54;
  if (iVar1 != 0) {
    puVar4 = *(undefined4 **)(DAT_0005fb50 + 0x5faa2);
    puVar3 = *(undefined4 **)(DAT_0005fb4c + 0x5faa0);
    *puVar4 = 0x50;
    *puVar3 = 0x50;
    iVar1 = **(int **)(iVar2 + 0x5fab0);
    iVar2 = **(int **)(DAT_0005fb58 + 0x5fab4);
    puVar3[3] = iVar1 + -0x3c;
    puVar4[3] = iVar1 + -0x3c;
    puVar4[4] = iVar2 + -0x3c;
    puVar3[6] = iVar1 + -0xe6;
    puVar4[6] = iVar1 + -0xe6;
    puVar3[4] = iVar2 + -0x2d;
    puVar4[7] = iVar2 + -0x2d;
    puVar3[9] = iVar1 + -0xa8;
    puVar4[9] = iVar1 + -0xa8;
    puVar3[10] = iVar2 + -0x32;
    puVar4[10] = iVar2 + -0x32;
    puVar3[0xc] = iVar1 + -0x93;
    puVar4[0xc] = iVar1 + -0x93;
    puVar3[0xd] = iVar2 + -0x69;
    puVar4[0xd] = iVar2 + -0x69;
    puVar3[1] = iVar2 + -0x50;
    puVar4[1] = iVar2 + -0x50;
    puVar3[2] = 1;
    puVar4[2] = 1;
    puVar3[5] = 1;
    puVar4[5] = 1;
    puVar3[8] = 1;
    puVar4[8] = 1;
    puVar3[0xb] = 1;
    puVar4[0xb] = 1;
    puVar3[0xe] = 1;
    puVar3[0xf] = iVar1 + -0x69;
    puVar4[0xf] = iVar1 + -0x69;
    iVar1 = iVar1 + -0x32;
    puVar3[0x10] = iVar2 + -0x93;
    puVar4[0x10] = iVar2 + -0x93;
    puVar4[0xe] = 1;
    puVar3[0x11] = 1;
    puVar4[0x11] = 1;
    puVar3[0x12] = iVar1;
    puVar4[0x12] = iVar1;
    puVar3[0x13] = iVar2 + -0xa8;
    puVar4[0x13] = iVar2 + -0xa8;
    puVar3[0x14] = 1;
    puVar4[0x14] = 1;
    puVar3[0x15] = iVar1;
    puVar4[0x15] = iVar1;
    puVar3[0x16] = iVar2 + -0xd4;
    puVar4[0x16] = iVar2 + -0xd4;
    puVar3[0x17] = 1;
    puVar4[0x17] = 1;
    loadJoypadFromFile();
  }
  return;
}

