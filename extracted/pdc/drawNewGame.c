// drawNewGame @ 0004af70

void drawNewGame(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  
  drawGameUIWidthBox(0,0x14,0x96,0,0x11);
  GRP_SetColor(DAT_0004b054);
  GL_SetFontType(3);
  GL_DrawString(DAT_0004b058 + 0x4af9a,0x4b,0x1e,4);
  iVar3 = DAT_0004b05c;
  GL_SetFontType(2);
  iVar3 = iVar3 + 0x4afac;
  iVar6 = 0;
  iVar1 = **(int **)(iVar3 + DAT_0004b060);
  iVar2 = **(int **)(iVar3 + DAT_0004b064);
  iVar5 = iVar2 + -0x71;
  do {
    drawGameUIBox(iVar1 + -0xa0,iVar5,0x140,0x50,0,0);
    GRP_SetColor(DAT_0004b068);
    if (*(short *)(*(int *)(iVar3 + DAT_0004b06c) + iVar6 * 2) == -1) {
      GL_DrawString(DAT_0004b070 + 0x4b006,iVar1,iVar5 + 0x28,4);
    }
    else {
      drawSaveSlot(iVar1,iVar5 + 0xc,(int)(char)iVar6);
    }
    iVar6 = iVar6 + 1;
    iVar5 = iVar5 + 0x54;
  } while (iVar6 != 3);
  cVar4 = '\0';
  pcVar7 = *(char **)(iVar3 + DAT_0004b074);
  iVar2 = iVar2 + -0x2b;
  do {
    if (cVar4 == *pcVar7) {
      GRP_DrawImage(*(undefined4 *)(*(int *)(iVar3 + DAT_0004b078) + 0x18),iVar1 + 0x8c,iVar2,0,0);
    }
    cVar4 = cVar4 + '\x01';
    iVar2 = iVar2 + 0x54;
  } while (cVar4 != '\x03');
  drawCancelButton();
  return;
}

