// downloadSaveDataTouch @ 0002ebb0

undefined8 downloadSaveDataTouch(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = getBoxUIInfo();
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    param_1 = 0x42;
    param_2 = 0x16;
    iVar2 = closePointToRect(*puVar1,puVar1[1],*(int *)(iVar2 + 0x10) + -0x21,
                             *(int *)(iVar2 + 0x14) + -0xb,0x42,0x16,param_3);
    iVar3 = 5;
    if (iVar2 == 0) {
      param_1 = 0x1f;
      param_2 = 0x1f;
      iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0002ec0c + 0x2ebf0) + -0x1f);
      if (iVar2 == 0) goto LAB_0002ec08;
      iVar3 = 0x10;
    }
    pressTouchKeyEvent(-iVar3);
  }
LAB_0002ec08:
  return CONCAT44(param_2,param_1);
}

