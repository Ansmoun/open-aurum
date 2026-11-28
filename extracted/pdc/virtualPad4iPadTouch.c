// virtualPad4iPadTouch @ 0005fe0c

void virtualPad4iPadTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  iVar4 = DAT_0005ff54 + 0x5fe22;
  if (iVar2 != 0) {
    return;
  }
  iVar2 = closePointToRect(*puVar1,puVar1[1],0,0,0xa0,0x28);
  if (iVar2 == 0) {
    piVar5 = *(int **)(iVar4 + DAT_0005ff68);
    iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar5 + -0x32,0,0x32,0x32);
    if (iVar2 == 0) {
      iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar5 + -0x88,0,0x3c,0x28);
      if (iVar2 != 0) {
        iVar2 = canISave();
        if (iVar2 == 0) {
          return;
        }
        stop();
        stopVib();
        play(0x1c,0);
        setGamePlayStatus(4);
        changeInGameMenu(0x14,1);
        setPopupInfo(0,0xffffffff,DAT_0005ff6c + 0x5ff08,DAT_0005ff70,0xffffffff,4);
        **(undefined1 **)(iVar4 + DAT_0005ff74) = 0;
        return;
      }
      iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar5 + -0xd2,0,0x32,0x28);
      if (iVar2 == 0) {
        return;
      }
      iVar2 = canISave();
      if (iVar2 == 0) {
        return;
      }
      play(0x1c,0);
      setGamePlayStatus(4);
      uVar3 = 0x21;
    }
    else {
      stop();
      stopVib();
      play(0x1b,0);
      setGamePlayStatus(4);
      uVar3 = 0x17;
    }
  }
  else {
    if (**(short **)(iVar4 + DAT_0005ff58) == 1) {
      return;
    }
    stop();
    stopVib();
    play(0x1c,0);
    **(undefined1 **)(iVar4 + DAT_0005ff5c) = 0xff;
    setUnitStatus(**(undefined4 **)(iVar4 + DAT_0005ff60),0);
    **(undefined1 **)(iVar4 + DAT_0005ff64) = 0;
    setGamePlayStatus(4);
    uVar3 = 0x1c;
  }
  changeInGameMenu(uVar3,1);
  return;
}

