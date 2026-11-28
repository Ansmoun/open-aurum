// gameTitleKey @ 0003a4ac

void gameTitleKey(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (**(char **)(DAT_0003a4cc + 0x3a4b4) != '\0') {
    play(0x1c,0,param_3,**(char **)(DAT_0003a4cc + 0x3a4b4),param_4);
    setGameStatusGameMenu(7);
  }
  return;
}

