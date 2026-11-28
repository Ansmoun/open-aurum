// loadGameTouch @ 0003b39c

void loadGameTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int local_24;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar6 = DAT_0003b468 + 0x3b3ac;
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    iVar5 = **(int **)(iVar6 + DAT_0003b46c);
    local_24 = **(int **)(iVar6 + DAT_0003b470) + -0x71;
    iVar2 = 0;
    do {
      iVar3 = closePointToRect(*puVar1,puVar1[1],iVar5 + -0xa0,local_24,0x140,0x50);
      if (iVar3 != 0) {
        **(undefined1 **)(iVar6 + DAT_0003b474) = (char)iVar2;
        **(undefined1 **)(iVar6 + DAT_0003b478) = (char)iVar2;
        if (*(short *)(iVar2 * 2 + *(int *)(iVar6 + DAT_0003b47c)) == -1) {
          setPopupInfo(0,0xffffffff,DAT_0003b480 + 0x3b40a,DAT_0003b484,0xffffffff,4);
          **(undefined1 **)(iVar6 + DAT_0003b488) = 0;
          return;
        }
        setLoadType(2);
        uVar4 = 0x1b;
        goto LAB_0003b460;
      }
      iVar2 = iVar2 + 1;
      local_24 = local_24 + 0x54;
    } while (iVar2 != 3);
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar6 + DAT_0003b48c) + -0x1f,0,0x1f,0x1f)
    ;
    if (iVar2 != 0) {
      setGameStatusGameMenu(7);
      uVar4 = 0x1c;
      **(undefined1 **)(iVar6 + DAT_0003b474) = 1;
LAB_0003b460:
      play(uVar4,0);
    }
  }
  return;
}

