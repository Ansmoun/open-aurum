// bladeSimpleInfoTouch @ 00042d48

undefined8 bladeSimpleInfoTouch(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    param_1 = 100;
    param_2 = 0x23;
    iVar2 = closePointToRect(*puVar1,puVar1[1],0x136,**(int **)(DAT_00042d98 + 0x42d62) + -0x41,100,
                             0x23,param_3);
    if (iVar2 != 0) {
      **(undefined1 **)(DAT_00042da0 + 0x42d86) = **(undefined1 **)(DAT_00042d9c + 0x42d82);
      setPopupType(0);
      play(0x1b,0);
    }
  }
  return CONCAT44(param_2,param_1);
}

