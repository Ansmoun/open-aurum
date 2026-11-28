// initCashDungeonPlayStruct @ 00060d68

void initCashDungeonPlayStruct(void)

{
  memset(*(void **)(DAT_00060d88 + 0x60d74),0,8);
  endEvenPlayTime();
  **(undefined2 **)(DAT_00060d8c + 0x60d84) = 0;
  return;
}

