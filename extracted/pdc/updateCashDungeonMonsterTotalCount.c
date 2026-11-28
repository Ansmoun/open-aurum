// updateCashDungeonMonsterTotalCount @ 00035b30

void updateCashDungeonMonsterTotalCount(void)

{
  byte bVar1;
  char *pcVar2;
  
  pcVar2 = *(char **)(DAT_00035b4c + 0x35b38);
  bVar1 = pcVar2[*pcVar2 + 1];
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    pcVar2[*pcVar2 + 1] = bVar1 - 1;
  }
  return;
}

