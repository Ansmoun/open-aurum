// leftRightQuestionPopupTouch @ 0003af78

void leftRightQuestionPopupTouch(void)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar3 = getPopupArea();
  iVar4 = readyTouchPress();
  iVar6 = DAT_0003b044 + 0x3af94;
  if (iVar4 == 0) {
    iVar4 = closePointToRect(*puVar2,puVar2[1],*(undefined4 *)(iVar3 + 0x20),
                             *(undefined4 *)(iVar3 + 0x24),*(undefined4 *)(iVar3 + 0x30),
                             *(undefined4 *)(iVar3 + 0x34));
    if (iVar4 == 0) {
      iVar4 = closePointToRect(*puVar2,puVar2[1],*(undefined4 *)(iVar3 + 0x28),
                               *(undefined4 *)(iVar3 + 0x2c),*(undefined4 *)(iVar3 + 0x30),
                               *(undefined4 *)(iVar3 + 0x34));
      if (iVar4 == 0) {
        iVar3 = closePointToRect(*puVar2,puVar2[1],
                                 *(int *)(iVar3 + 8) + *(int *)(iVar3 + 0x10) + -0x19,
                                 *(int *)(iVar3 + 0xc) + 8,0x28,0x28);
        if (iVar3 == 0) {
          return;
        }
        setPopupType(0);
        play(0x1c,0);
        return;
      }
      uVar5 = **(undefined4 **)(iVar6 + DAT_0003b048);
      cVar1 = getSortIndex((int)**(char **)(iVar6 + DAT_0003b04c));
      wearItem(uVar5,(int)cVar1,4);
    }
    else {
      uVar5 = **(undefined4 **)(iVar6 + DAT_0003b048);
      cVar1 = getSortIndex((int)**(char **)(iVar6 + DAT_0003b04c));
      wearItem(uVar5,(int)cVar1,3);
    }
    setPopupType(0);
  }
  return;
}

