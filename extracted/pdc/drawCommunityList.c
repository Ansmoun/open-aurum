// drawCommunityList @ 0002d71c

void drawCommunityList(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  void *__src;
  int iVar7;
  undefined1 auStack_48 [16];
  undefined1 auStack_38 [13];
  undefined1 auStack_2b [3];
  undefined1 auStack_28 [13];
  undefined1 auStack_1b [7];
  
  puVar1 = (undefined4 *)getBoxUIInfo();
  puVar2 = (undefined4 *)getButtonUIInfo();
  memset(auStack_48,0,0x30);
  iVar3 = DAT_0002d818;
  __src = (void *)(DAT_0002d818 + 0x2d740);
  memcpy(auStack_48,(void *)(DAT_0002d81c + 0x2d742),0x10);
  memcpy(auStack_38,__src,0xd);
  memset(auStack_2b,0,3);
  memcpy(auStack_28,(void *)(iVar3 + 0x2d750),0xd);
  memset(auStack_1b,0,3);
  iVar3 = getSelectIndex();
  iVar7 = 0;
  drawGameUIBox(puVar1[2],puVar1[3],*puVar1,puVar1[1],0,0);
  drawGameUIWidthBox(0,0x14,0x96,0,0x11);
  GRP_SetColor(DAT_0002d820);
  GL_SetFontType(3);
  GL_DrawString(DAT_0002d824 + 0x2d7b0,0x4b,0x1e,4);
  GL_SetFontType(2);
  do {
    drawGameUIWidthBox(puVar2[3],iVar7 * puVar2[8] + puVar2[4],*puVar2,0,0xf);
    if (iVar7 == iVar3) {
      uVar4 = DAT_0002d828;
    }
    else {
      uVar4 = DAT_0002d82c;
    }
    GRP_SetColor(uVar4);
    iVar5 = iVar7 * 0x10;
    iVar6 = iVar7 * puVar2[8];
    iVar7 = iVar7 + 1;
    GL_DrawString(auStack_48 + iVar5,puVar2[5],puVar2[4] + puVar2[2] + iVar6,4);
  } while (iVar7 != 3);
  drawUDCursor(puVar2[3],puVar2[4],*puVar2,puVar2[1],puVar2[7],iVar3);
  drawCancelButton();
  return;
}

