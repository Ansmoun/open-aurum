// drawNetSendGiftSelectInvenPopup @ 00037dcc

void drawNetSendGiftSelectInvenPopup(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_58 [17];
  undefined1 auStack_47 [15];
  undefined1 auStack_38 [23];
  undefined1 auStack_21 [13];
  
  iVar5 = DAT_00037e9c;
  memset(auStack_58,0,0x40);
  memcpy(auStack_58,(void *)(iVar5 + 0x37e08),0x11);
  memset(auStack_47,0,0xf);
  memcpy(auStack_38,(void *)(iVar5 + 0x37e28),0x17);
  memset(auStack_21,0,9);
  iVar7 = **(int **)(DAT_00037ea0 + 0x37e14);
  iVar5 = **(int **)(DAT_00037ea4 + 0x37e1c);
  iVar4 = iVar5 + -0x1e;
  iVar1 = getSendGiftInvenType();
  iVar6 = 0;
  drawGameUIBox(iVar7 + -0x5a,iVar5 + -0x5a,0xb4,0xb4,0,0);
  iVar5 = iVar4;
  do {
    drawGameUIWidthBox(iVar7 + -0x3f,iVar5,0x7e,0,0x10);
    if (iVar6 == iVar1) {
      uVar2 = DAT_00037ea8;
    }
    else {
      uVar2 = DAT_00037eac;
    }
    GRP_SetColor(uVar2);
    iVar3 = iVar6 * 0x20;
    iVar6 = iVar6 + 1;
    GL_DrawString(auStack_58 + iVar3,iVar7,iVar5 + 0xb,4);
    iVar5 = iVar5 + 0x27;
  } while (iVar6 != 2);
  drawUDCursor(iVar7 + -0x3f,iVar4,0x7e,0x16,0x11,iVar1);
  drawCancelButton();
  return;
}

