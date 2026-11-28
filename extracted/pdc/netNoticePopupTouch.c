// netNoticePopupTouch @ 0002d60c

undefined8 netNoticePopupTouch(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = getPopupArea();
  iVar3 = getNoticeTotalLineCount();
  iVar4 = readyTouchPress();
  if (iVar4 == 0) {
    param_1 = *(undefined4 *)(iVar2 + 0x30);
    param_2 = *(int *)(iVar2 + 0x34);
    iVar4 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 0x18),
                             *(undefined4 *)(iVar2 + 0x1c),param_1,param_2,param_3);
    if (iVar4 == 0) {
      if (iVar3 < 1) goto LAB_0002d68c;
      param_1 = *(undefined4 *)(iVar2 + 0x10);
      param_2 = *(int *)(iVar2 + 0x1c) - *(int *)(iVar2 + 0xc) >> 1;
      iVar3 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 8));
      if (iVar3 == 0) {
        param_1 = *(undefined4 *)(iVar2 + 0x10);
        param_2 = *(int *)(iVar2 + 0x1c) - *(int *)(iVar2 + 0xc) >> 1;
        iVar2 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 8),
                                 *(int *)(iVar2 + 0x1c) - param_2);
        if (iVar2 == 0) goto LAB_0002d68c;
        iVar2 = 2;
      }
      else {
        iVar2 = 1;
      }
    }
    else {
      iVar2 = 5;
    }
    pressTouchKeyEvent(-iVar2);
  }
LAB_0002d68c:
  return CONCAT44(param_2,param_1);
}

