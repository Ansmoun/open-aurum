// drawSimplePopup @ 000378b8

void drawSimplePopup(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = getPopupInfo();
  puVar2 = (undefined4 *)getPopupArea();
  iVar4 = iVar1 + 0x88;
  if (iVar4 != 0) {
    drawSimpleBaseBGPopup(puVar2,DAT_0003790c + 0x378d8);
    iVar5 = puVar2[4];
    iVar3 = getStrHalfHeight(iVar4,iVar5 + -0x14);
    drawSimpleText(iVar4,*puVar2,(puVar2[1] - ((int)puVar2[5] >> 3)) - iVar3,iVar5 + -0x28,5,1,
                   *(undefined4 *)(iVar1 + 0x84));
  }
  return;
}

