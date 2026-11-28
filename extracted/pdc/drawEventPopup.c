// drawEventPopup @ 0005b388

void drawEventPopup(void)

{
  int iVar1;
  
  iVar1 = getPopupType();
  if (iVar1 == 0) {
    return;
  }
  if (iVar1 != 2) {
    if (iVar1 < 3) {
      if (iVar1 == 1) {
        drawSimplePopup();
        return;
      }
      return;
    }
    if (iVar1 == 3) {
      drawImagePopup();
      return;
    }
    if (iVar1 != 0x17) {
      return;
    }
  }
  drawMutiBoxPopup();
  return;
}

