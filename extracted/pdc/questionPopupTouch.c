// questionPopupTouch @ 00037b84

undefined8 questionPopupTouch(int param_1,int param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = getPopupArea();
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    param_1 = *(int *)(iVar2 + 0x30) + 10;
    param_2 = *(int *)(iVar2 + 0x34) + 0x14;
    iVar3 = closePointToRect(*puVar1,puVar1[1],*(int *)(iVar2 + 0x20) + -5,
                             *(int *)(iVar2 + 0x24) + -10,param_1,param_2,param_3);
    if (iVar3 == 0) {
      param_1 = *(int *)(iVar2 + 0x30) + 10;
      param_2 = *(int *)(iVar2 + 0x34) + 0x14;
      iVar2 = closePointToRect(*puVar1,puVar1[1],*(int *)(iVar2 + 0x28) + -5,
                               *(int *)(iVar2 + 0x2c) + -10,param_1,param_2,param_3);
      if (iVar2 == 0) goto LAB_00037bf4;
      **(undefined1 **)(DAT_00037bfc + 0x37bea) = 1;
    }
    else {
      **(undefined1 **)(DAT_00037bf8 + 0x37bc0) = 0;
    }
    pressTouchKeyEvent(0xfffffffb);
  }
LAB_00037bf4:
  return CONCAT44(param_2,param_1);
}

