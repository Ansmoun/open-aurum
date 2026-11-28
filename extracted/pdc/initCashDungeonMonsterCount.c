// initCashDungeonMonsterCount @ 00035afc

void initCashDungeonMonsterCount(void)

{
  int iVar1;
  int iVar2;
  undefined2 *puVar3;
  void *__s;
  
  __s = *(void **)(DAT_00035b28 + 0x35b08);
  memset(__s,0,0x17);
  puVar3 = (undefined2 *)(*(int *)(DAT_00035b2c + 0x35b16) + 2);
  iVar1 = 0;
  do {
    iVar2 = iVar1 + 1;
    *(char *)((int)__s + iVar1 + 1) = (char)*puVar3;
    puVar3 = puVar3 + 0xc;
    iVar1 = iVar2;
  } while (iVar2 != 0x16);
  return;
}

