// getCashDungeonMonsterTotalCount @ 00035b50

int getCashDungeonMonsterTotalCount(void)

{
  int iVar1;
  undefined1 *puVar2;
  
  iVar1 = getCashDungeonMapIndex();
  puVar2 = *(undefined1 **)(DAT_00035b68 + 0x35b5c);
  *puVar2 = (char)iVar1;
  return (int)(char)puVar2[iVar1 + 1];
}

