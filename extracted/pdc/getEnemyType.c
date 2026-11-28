// getEnemyType @ 0006b44c

int getEnemyType(int param_1)

{
  char cVar1;
  
  cVar1 = -1;
  if (*(byte *)(param_1 + 0x12) < 0xb) {
    cVar1 = *(char *)(DAT_0006b460 + 0x6b45a + (uint)*(byte *)(param_1 + 0x12));
  }
  return (int)cVar1;
}

