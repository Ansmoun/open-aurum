// forgeSokettingTouch @ 000481fc

void forgeSokettingTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar3 = DAT_000482cc + 0x4820c;
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    piVar5 = *(int **)(iVar3 + DAT_000482d0);
    piVar4 = *(int **)(iVar3 + DAT_000482d4);
    iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar5 + -0x6e,*piVar4 + -0xc,0xdc,0x25);
    if (iVar2 == 0) {
      iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar5 + -0x48,*piVar4 + 0x46,0x91,0x15);
      if (iVar2 == 0) {
        iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar3 + DAT_000482e4) + -0x24,
                                 (*piVar4 - (**(int **)(iVar3 + DAT_000482e8) >> 1)) + 4,0x1f,0x1f);
        if (iVar2 != 0) {
          setGamePlayStatus(4);
          changeInGameMenu(2,1);
          play(0x1c,0);
        }
      }
      else if (**(byte **)(iVar3 + DAT_000482d8) < 0x80) {
        setPopupType(0x14);
        **(undefined2 **)(iVar3 + DAT_000482dc) = 0x83;
        **(undefined1 **)(iVar3 + DAT_000482e0) = 0;
      }
    }
    else {
      getItemList(10);
      setPopupType(0x13);
    }
  }
  return;
}

