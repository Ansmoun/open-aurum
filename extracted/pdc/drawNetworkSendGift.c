// drawNetworkSendGift @ 0002f1a0

void drawNetworkSendGift(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined1 auStack_60 [26];
  undefined1 auStack_46 [10];
  undefined1 auStack_3c [14];
  undefined1 auStack_2e [26];
  
  piVar1 = (int *)getBoxUIInfo();
  piVar2 = (int *)getButtonUIInfo();
  memset(auStack_60,0,0x48);
  memcpy(auStack_60,(void *)(DAT_0002f3a8 + 0x2f23c),0x1a);
  memset(auStack_46,0,10);
  memcpy(auStack_3c,(void *)(DAT_0002f3ac + 0x2f1fa),0xe);
  memset(auStack_2e,0,0x16);
  iVar3 = getSelectIndex();
  iVar5 = piVar2[4];
  drawGameUIBox(piVar1[2],piVar1[3],*piVar1,piVar1[1],0,2);
  drawGameUIBox(piVar1[2] + 0xe,piVar1[3] + 0x1f,*piVar1 + -0x1c,piVar1[1] + -0x2a,0,5);
  drawGameUIWidthBox(piVar1[2] + 4,piVar1[3] + 4,100,0,0x11);
  iVar8 = DAT_0002f3b0;
  GRP_SetColor(DAT_0002f3b4);
  drawThickString(iVar8 + 0x2f24e,piVar1[2] + 0x34,piVar1[3] + 0xe,4);
  iVar7 = piVar1[3] + 0x38;
  drawGameUIWidthBox(piVar1[4],iVar7,0x60,4,0x11);
  GRP_DrawSubImage(piVar1[4] + -0x30,iVar7,0x13,0x15,
                   *(undefined4 *)(*(int *)(DAT_0002f3b8 + 0x2f278) + 0xf8),0x16,0,4,0);
  GRP_SetColor(DAT_0002f3bc);
  GL_DrawString(iVar8 + 0x2f24e,piVar1[4],iVar7,4);
  iVar8 = 0;
  do {
    drawGameUISubjectBox(piVar2[3],iVar5 + 0xf + iVar8 * piVar2[8],*piVar2,piVar2[1],0xff);
    if (iVar8 == iVar3) {
      uVar4 = DAT_0002f3c0;
    }
    else {
      uVar4 = DAT_0002f3c4;
    }
    GRP_SetColor(uVar4);
    iVar7 = iVar8 * 0x24;
    iVar6 = iVar8 * piVar2[8];
    iVar8 = iVar8 + 1;
    GL_DrawString(auStack_60 + iVar7,piVar2[5],iVar5 + 0x19 + iVar6,4);
  } while (iVar8 != 2);
  if ('\0' < **(char **)(DAT_0002f3c8 + 0x2f2f4)) {
    GRP_SetColor(DAT_0002f3cc);
    GL_DrawString(*(undefined4 *)(DAT_0002f3d0 + 0x2f30e),piVar2[5],iVar5 + 0x34,4);
  }
  iVar8 = getSendGiftInvenIndex();
  if (-1 < iVar8) {
    iVar8 = getSendGiftItem();
    iVar7 = piVar2[8];
    getItemStrColor((int)*(char *)(iVar8 + 0x12));
    GRP_SetColor();
    GL_DrawString(iVar8 + 0x2a,piVar2[5],iVar5 + 0x34 + iVar7,4);
  }
  iVar8 = piVar1[3] + piVar1[1] + -0x1f;
  drawGameUIWidthBox(piVar1[4],iVar8,0x3f,4,0x10);
  if (iVar3 == 2) {
    uVar4 = DAT_0002f3cc;
  }
  else {
    uVar4 = DAT_0002f3d4;
  }
  GRP_SetColor(uVar4);
  GL_DrawString(DAT_0002f3d8 + 0x2f378,piVar1[4],iVar8,4);
  iVar8 = *piVar2;
  iVar7 = piVar2[1];
  if (1 < iVar3) {
    iVar8 = iVar8 + -0x32;
    iVar7 = iVar7 + -8;
  }
  drawUDCursor(piVar2[3],iVar5 + 0xf,iVar8,iVar7,piVar2[7],iVar3);
  drawCancelButton();
  return;
}

