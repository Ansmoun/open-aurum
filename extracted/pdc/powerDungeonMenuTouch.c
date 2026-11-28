// powerDungeonMenuTouch @ 0005000c

undefined8 powerDungeonMenuTouch(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  iVar3 = DAT_000500b8 + 0x50020;
  if (iVar2 == 0) {
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar3 + DAT_000500bc) + -100,
                             **(int **)(iVar3 + DAT_000500c0) + 0x4b,200,0x23,param_3);
    if (iVar2 == 0) {
      param_1 = 0x1f;
      param_2 = 0x1f;
      iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar3 + DAT_000500dc) + -0x1f,0,0x1f,
                               0x1f,param_3);
      if (iVar2 != 0) {
        setGamePlayStatus(2);
        setGameStatusGamePlaying(1);
        play(0x1b,0);
      }
    }
    else {
      if (**(char **)(iVar3 + DAT_000500c4) < '\x01') {
        if (**(char **)(iVar3 + DAT_000500cc) < '\x01') {
          iVar2 = DAT_000500d8 + 0x50086;
        }
        else {
          iVar2 = DAT_000500d0 + 0x50072;
        }
      }
      else {
        iVar2 = DAT_000500c8 + 0x5005e;
      }
      param_2 = 4;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,iVar2,DAT_000500d4);
    }
  }
  return CONCAT44(param_2,param_1);
}

