// checkAutoLootItem @ 0005f070

void checkAutoLootItem(void)

{
  int iVar1;
  undefined4 in_r3;
  
  iVar1 = getItemTotalCount(*(undefined4 *)(DAT_0005f098 + 0x5f080),
                            (int)**(char **)(DAT_0005f094 + 0x5f07c),DAT_0005f09c,
                            *(char **)(DAT_0005f094 + 0x5f07c),in_r3);
  setAutoLootState((uint)((iVar1 >> 0x1f) - iVar1) >> 0x1f);
  return;
}

