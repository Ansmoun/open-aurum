// inGameMenuCharInfoTouch @ 00040918

undefined8 inGameMenuCharInfoTouch(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  local_18 = param_1;
  local_14 = param_2;
  if (iVar2 == 0) {
    local_18 = 0x8c;
    local_14 = 0x8c;
    iVar2 = closePointToRect(*puVar1,puVar1[1],0,0xb4);
    if (iVar2 == 0) {
      local_18 = 0x28;
      local_14 = 0x28;
      iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0004098c + 0x40962) + -0x29,0);
      if (iVar2 == 0) goto LAB_00040986;
      changeInGameMenu(0x1c,0);
    }
    else {
      if (*(int *)(**(int **)(DAT_00040988 + 0x40944) + 0xc0) < 1) goto LAB_00040986;
      setPopupType(0x1d);
    }
    play(0x1b,0);
  }
LAB_00040986:
  return CONCAT44(local_14,local_18);
}

