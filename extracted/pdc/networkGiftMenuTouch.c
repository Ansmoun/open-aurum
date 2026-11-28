// networkGiftMenuTouch @ 0002edd8

undefined8 networkGiftMenuTouch(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = (undefined4 *)getTouchEvent();
  puVar2 = (undefined4 *)getButtonUIInfo();
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    iVar3 = 0;
    do {
      param_1 = *puVar2;
      param_2 = puVar2[1];
      iVar4 = closePointToRect(*puVar1,puVar1[1],puVar2[3],iVar3 * puVar2[8] + puVar2[4],param_1,
                               param_2,param_3);
      if (iVar4 != 0) {
        setSelectIndex(iVar3);
        iVar3 = 5;
        goto LAB_0002ee3a;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 != 2);
    param_1 = 0x1f;
    param_2 = 0x1f;
    iVar3 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0002ee44 + 0x2ee28) + -0x1f);
    if (iVar3 != 0) {
      iVar3 = 0x10;
LAB_0002ee3a:
      pressTouchKeyEvent(-iVar3);
    }
  }
  return CONCAT44(param_2,param_1);
}

