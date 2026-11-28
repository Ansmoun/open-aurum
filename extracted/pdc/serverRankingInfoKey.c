// serverRankingInfoKey @ 0002e6ec

void serverRankingInfoKey(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = getSelectIndex();
  if (**(char **)(DAT_0002e758 + 0x2e6fa) == '\0') {
    return;
  }
  setNetNoTouchTime();
  iVar2 = **(int **)(DAT_0002e75c + 0x2e70a);
  if (iVar2 == -3) {
LAB_0002e72e:
    iVar2 = 3;
    if (iVar1 != 0) {
      iVar2 = iVar1 + -1;
    }
  }
  else {
    if (iVar2 < -2) {
      if (iVar2 == -0x10) {
LAB_0002e746:
        setGameStatusGameMenu(0x13);
        play(0x1c,0);
        return;
      }
      if (iVar2 != -4) {
        return;
      }
    }
    else {
      if (iVar2 == 0x34) goto LAB_0002e72e;
      if (iVar2 != 0x36) {
        if (iVar2 != 0x30) {
          return;
        }
        goto LAB_0002e746;
      }
    }
    iVar2 = 0;
    if (iVar1 != 3) {
      iVar2 = iVar1 + 1;
    }
  }
  setSelectIndex(iVar2);
  return;
}

