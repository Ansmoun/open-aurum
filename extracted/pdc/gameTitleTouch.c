// gameTitleTouch @ 0003a4d0

void gameTitleTouch(void)

{
  int iVar1;
  
  iVar1 = readyTouchPress();
  if (iVar1 == 0) {
    play(0x1c);
    setGameStatusGameMenu(7);
  }
  return;
}

