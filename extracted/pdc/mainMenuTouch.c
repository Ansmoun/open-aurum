// mainMenuTouch @ 0003a3d0

void mainMenuTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  int *piVar7;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar4 = DAT_0003a494 + 0x3a3e2;
  piVar7 = *(int **)(iVar4 + DAT_0003a498);
  iVar3 = *piVar7;
  iVar6 = **(int **)(iVar4 + DAT_0003a49c);
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    iVar6 = iVar6 + -0x5b;
    bVar5 = 0;
    do {
      iVar2 = closePointToRect(*puVar1,puVar1[1],iVar3 + -0xe2,iVar6,200,0x20);
      if (iVar2 != 0) {
        play(0x1b,0);
        **(byte **)(iVar4 + DAT_0003a4a0) = bVar5;
        setGameStatusGameMenu((int)*(char *)(DAT_0003a4a4 + 0x3a461 + (uint)bVar5));
        return;
      }
      bVar5 = bVar5 + 1;
      iVar6 = iVar6 + 0x32;
    } while (bVar5 != 4);
    iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar7 + -0x24,4,0x1f,0x1f);
    if (iVar2 == 0) {
      iVar2 = closePointToRect(*puVar1,puVar1[1],0,**(int **)(iVar4 + DAT_0003a4a8) + -0x3c,0x3c,
                               0x3c);
      if (iVar2 != 0) {
        gotoFaceBook();
      }
    }
    else {
      setGameStatusGameMenu(6);
      **(undefined1 **)(iVar4 + DAT_0003a4a0) = 0;
    }
  }
  return;
}

