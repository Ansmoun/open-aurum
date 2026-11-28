// drawBasePopup @ 0003b2d8

undefined4 drawBasePopup(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = getPopupType();
  if (uVar1 == 0) {
    return 0;
  }
  GRP_SetScale(0);
  if (uVar1 == 2) {
LAB_0003b306:
    drawMutiBoxPopup();
  }
  else if ((int)uVar1 < 3) {
    if (uVar1 == 1) {
      drawSimplePopup();
      goto LAB_0003b322;
    }
  }
  else {
    if (uVar1 == 3) {
      drawImagePopup();
      goto LAB_0003b322;
    }
    if (uVar1 == 0x17) goto LAB_0003b306;
  }
  if ((0x17 < uVar1) || ((1 << (uVar1 & 0xff) & DAT_0003b330) == 0)) {
    return 0;
  }
LAB_0003b322:
  totalPopupTouch();
  uVar2 = totalPopupKey();
  return uVar2;
}

