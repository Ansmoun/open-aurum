// networkSendGiftTouch @ 0002f3dc

void networkSendGiftTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = getBoxUIInfo();
  puVar3 = (undefined4 *)getButtonUIInfo();
  iVar6 = puVar3[4];
  iVar4 = readyTouchPress();
  if (iVar4 == 0) {
    iVar4 = 0;
    do {
      iVar5 = closePointToRect(*puVar1,puVar1[1],puVar3[3],iVar6 + 0xf + iVar4 * puVar3[8],*puVar3,
                               puVar3[1]);
      if (iVar5 != 0) goto LAB_0002f450;
      iVar4 = iVar4 + 1;
    } while (iVar4 != 2);
    iVar2 = closePointToRect(*puVar1,puVar1[1],*(int *)(iVar2 + 0x10) + -0x20,
                             *(int *)(iVar2 + 0xc) + *(int *)(iVar2 + 4) + -0x2a,0x3f,0x16);
    if (iVar2 == 0) {
      iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0002f480 + 0x2f464) + -0x1f,0,0x1f,
                               0x1f);
      if (iVar2 == 0) {
        return;
      }
      iVar2 = 0x10;
    }
    else {
LAB_0002f450:
      setSelectIndex(iVar4);
      iVar2 = 5;
    }
    pressTouchKeyEvent(-iVar2);
  }
  return;
}

