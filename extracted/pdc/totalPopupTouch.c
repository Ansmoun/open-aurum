// totalPopupTouch @ 00037a78

undefined8 totalPopupTouch(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = getPopupArea();
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    param_1 = *(undefined4 *)(iVar2 + 0x30);
    param_2 = *(undefined4 *)(iVar2 + 0x34);
    iVar2 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 0x18),
                             *(undefined4 *)(iVar2 + 0x1c),param_1,param_2,param_3);
    if (iVar2 != 0) {
      pressTouchKeyEvent(0xfffffffb);
    }
  }
  return CONCAT44(param_2,param_1);
}

