// rankingInfoTouch @ 0003a138

undefined8 rankingInfoTouch(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 local_18;
  undefined4 local_14;
  
  puVar1 = (undefined4 *)getTouchEvent();
  puVar2 = (undefined4 *)getBoxUIInfo();
  iVar3 = readyTouchPress();
  local_18 = param_1;
  local_14 = param_2;
  if (iVar3 == 0) {
    local_18 = *puVar2;
    local_14 = 0x23;
    iVar3 = closePointToRect(*puVar1,puVar1[1],puVar2[2],puVar2[3] + puVar2[1] + -0x1f);
    if (iVar3 == 0) {
      local_18 = 0x1f;
      local_14 = 0x1f;
      iVar3 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0003a1a4 + 0x3a174) + -0x1f,0);
      if (iVar3 != 0) {
        setGameStatusGameMenu(7);
        **(undefined1 **)(DAT_0003a1a8 + 0x3a198) = 4;
        play(0x1c,0);
      }
    }
  }
  return CONCAT44(local_14,local_18);
}

