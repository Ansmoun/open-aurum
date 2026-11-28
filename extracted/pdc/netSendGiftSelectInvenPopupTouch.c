// netSendGiftSelectInvenPopupTouch @ 00037eb0

void netSendGiftSelectInvenPopupTouch(void)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar5 = **(int **)(DAT_00037f44 + 0x37ec0);
  iVar4 = **(int **)(DAT_00037f48 + 0x37ec8);
  iVar3 = readyTouchPress();
  if (iVar3 != 0) {
    return;
  }
  iVar5 = iVar5 + -0x3f;
  iVar3 = closePointToRect(*puVar2,puVar2[1],iVar5,iVar4 + -0x1e,0x7e,0x16);
  if (iVar3 == 0) {
    iVar3 = closePointToRect(*puVar2,puVar2[1],iVar5,iVar4 + 9,0x7e,0x16);
    if (iVar3 == 0) {
      iVar3 = closePointToRect(*puVar2,puVar2[1],**(int **)(DAT_00037f4c + 0x37f12) + -0x1f,0,0x1f,
                               0x1f);
      if (iVar3 == 0) {
        return;
      }
      iVar3 = 0x10;
      goto LAB_00037f38;
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  setSendGiftInvenType(uVar1);
  iVar3 = 5;
LAB_00037f38:
  pressTouchKeyEvent(-iVar3);
  return;
}

