// checkMonsterCostumeStatus @ 00068d1c

undefined4 checkMonsterCostumeStatus(int param_1)

{
  undefined4 uVar1;
  
  if ((10 < *(ushort *)(param_1 * 0x1a + *(int *)(DAT_00068d40 + 0x68d26))) ||
     (uVar1 = 1,
     (1 << ((int)*(short *)(param_1 * 0x1a + *(int *)(DAT_00068d40 + 0x68d26)) & 0xffU) &
     DAT_00068d44) == 0)) {
    uVar1 = 0;
  }
  return uVar1;
}

