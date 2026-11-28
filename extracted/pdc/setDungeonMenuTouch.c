// setDungeonMenuTouch @ 000500e0

undefined8 setDungeonMenuTouch(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  iVar3 = DAT_0005018c + 0x500f4;
  if (iVar2 == 0) {
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar3 + DAT_00050190) + -100,
                             **(int **)(iVar3 + DAT_00050194) + 0x4b,200,0x23,param_3);
    if (iVar2 == 0) {
      param_1 = 0x1f;
      param_2 = 0x1f;
      iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar3 + DAT_000501b0) + -0x1f,0,0x1f,
                               0x1f,param_3);
      if (iVar2 != 0) {
        setGamePlayStatus(2);
        setGameStatusGamePlaying(1);
        play(0x1b,0);
      }
    }
    else {
      if (**(char **)(iVar3 + DAT_00050198) < '\x01') {
        if (**(char **)(iVar3 + DAT_000501a0) < '\x01') {
          iVar2 = DAT_000501ac + 0x5015a;
        }
        else {
          iVar2 = DAT_000501a4 + 0x50146;
        }
      }
      else {
        iVar2 = DAT_0005019c + 0x50132;
      }
      param_2 = 4;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,iVar2,DAT_000501a8);
    }
  }
  return CONCAT44(param_2,param_1);
}

