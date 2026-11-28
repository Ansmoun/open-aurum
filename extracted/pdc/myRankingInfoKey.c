// myRankingInfoKey @ 000310e4

void myRankingInfoKey(void)

{
  undefined4 extraout_r2;
  undefined4 in_r3;
  int iVar1;
  
  if (**(char **)(DAT_00031134 + 0x310ec) != '\0') {
    setNetNoTouchTime();
    iVar1 = **(int **)(DAT_00031138 + 0x310fc);
    if (iVar1 == 0x23) {
      makeDataPacket(2,0,extraout_r2,0x23,in_r3);
      setPopupType(6);
    }
    else if ((iVar1 == 0x30) || (iVar1 == -0x10)) {
      setGameStatusGameMenu(0x10);
      setSelectIndex(0);
      play(0x1c,0);
    }
  }
  return;
}

