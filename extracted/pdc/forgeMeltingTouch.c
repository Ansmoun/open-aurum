// forgeMeltingTouch @ 000491fc

void forgeMeltingTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar3 = DAT_000492cc + 0x4920c;
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    piVar5 = *(int **)(iVar3 + DAT_000492d0);
    piVar4 = *(int **)(iVar3 + DAT_000492d4);
    iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar5 + -0x6e,*piVar4 + -10,0xdc,0x25);
    if (iVar2 == 0) {
      iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar5 + -0x44,*piVar4 + 0x46,0x88,0x15);
      if (iVar2 == 0) {
        iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar3 + DAT_000492e4) + -0x24,
                                 (*piVar4 - (**(int **)(iVar3 + DAT_000492e8) >> 1)) + 4,0x1f,0x1f);
        if (iVar2 != 0) {
          setGamePlayStatus(4);
          changeInGameMenu(2,1);
          play(0x1c,0);
        }
      }
      else if (**(byte **)(iVar3 + DAT_000492d8) < 0x80) {
        setPopupType(0x14);
        **(undefined2 **)(iVar3 + DAT_000492dc) = 0x8a;
        **(undefined1 **)(iVar3 + DAT_000492e0) = 0;
      }
    }
    else {
      getItemList(0xd);
      setPopupType(0x13);
    }
  }
  return;
}

