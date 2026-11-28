// newGameTouch @ 0003b490

void newGameTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int local_20;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar6 = DAT_0003b558 + 0x3b4a0;
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    iVar5 = **(int **)(iVar6 + DAT_0003b55c);
    local_20 = **(int **)(iVar6 + DAT_0003b560) + -0x71;
    iVar2 = 0;
    do {
      iVar3 = closePointToRect(*puVar1,puVar1[1],iVar5 + -0xa0,local_20,0x140,0x50);
      if (iVar3 != 0) {
        **(undefined1 **)(iVar6 + DAT_0003b564) = (char)iVar2;
        if (*(short *)(iVar2 * 2 + *(int *)(iVar6 + DAT_0003b568)) == -1) {
          setGameStatusGameMenu(0x17);
        }
        else {
          setPopupInfo(0,0xffffffff,DAT_0003b56c + 0x3b500,DAT_0003b570,0xffffffff,4);
          **(undefined1 **)(iVar6 + DAT_0003b574) = 1;
        }
        uVar4 = 0x1b;
        goto LAB_0003b550;
      }
      iVar2 = iVar2 + 1;
      local_20 = local_20 + 0x54;
    } while (iVar2 != 3);
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar6 + DAT_0003b578) + -0x1f,0,0x1f,0x1f)
    ;
    if (iVar2 != 0) {
      setGameStatusGameMenu(7);
      uVar4 = 0x1c;
      **(undefined1 **)(iVar6 + DAT_0003b57c) = 0;
LAB_0003b550:
      play(uVar4,0);
    }
  }
  return;
}

