// cutSceneTouch @ 0005720c

undefined8 cutSceneTouch(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 local_10;
  undefined4 local_c;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  local_10 = param_1;
  local_c = param_2;
  if (iVar2 == 0) {
    local_10 = 0x4b;
    local_c = 0x23;
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_00057240 + 0x57226) + -0x4b);
    if (iVar2 != 0) {
      pressTouchKeyEvent(0x23);
    }
  }
  return CONCAT44(local_c,local_10);
}

