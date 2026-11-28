// checkFreePowerDungeon @ 00059fbc

uint checkFreePowerDungeon(void)

{
  int iVar1;
  
  loadJoypadFromFile();
  iVar1 = *(int *)(*(int *)(DAT_00059fd4 + 0x59fc8) + 0xc);
  return (uint)((iVar1 >> 0x1f) - iVar1) >> 0x1f;
}

