// drawNetNoticePopup @ 0002d524

void drawNetNoticePopup(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  puVar1 = (undefined4 *)getPopupInfo();
  puVar2 = (undefined4 *)getPopupArea();
  iVar3 = getNoticeTotalLineCount();
  iVar4 = getNoticeIndex();
  if (puVar1 + 0x22 != (undefined4 *)0x0) {
    drawSimpleBaseBGPopup(puVar2,DAT_0002d5fc + 0x2d554);
    GRP_SetColor(*puVar1);
    GL_DrawString(puVar1 + 1,*puVar2,puVar2[3] + 0xc,1);
    iVar5 = puVar2[2];
    iVar7 = puVar2[4];
    iVar6 = puVar2[3] + 0x28 + iVar4 * -0x10;
    GL_SetClip(iVar5 + 10,iVar6,iVar7,puVar2[5]);
    drawSimpleText(puVar1 + 0x22,iVar5 + 10,iVar6,iVar7 + -0x14,3,0,puVar1[0x21]);
    GL_SetClip(0,0,**(undefined4 **)(DAT_0002d600 + 0x2d5ae),
               **(undefined4 **)(DAT_0002d604 + 0x2d5b6));
    if ((0 < iVar3) && ((**(uint **)(DAT_0002d608 + 0x2d5c8) & 6) == 0)) {
      if (0 < iVar4) {
        drawUpArrow(*puVar2,puVar2[3] + 0x20,4);
      }
      if (iVar4 < iVar3 + -1) {
        drawDownArrow(*puVar2,puVar2[3] + puVar2[5] + -0x29,4);
      }
    }
  }
  return;
}

