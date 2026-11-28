// drawLoadGame @ 0004ae64

void drawLoadGame(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  
  drawGameUIWidthBox(0,0x14,0x96,0,0x11);
  GRP_SetColor(DAT_0004af48);
  GL_SetFontType(3);
  GL_DrawString(DAT_0004af4c + 0x4ae8e,0x4b,0x1e,4);
  iVar3 = DAT_0004af50;
  GL_SetFontType(2);
  iVar3 = iVar3 + 0x4aea0;
  iVar6 = 0;
  iVar1 = **(int **)(iVar3 + DAT_0004af54);
  iVar2 = **(int **)(iVar3 + DAT_0004af58);
  iVar5 = iVar2 + -0x71;
  do {
    drawGameUIBox(iVar1 + -0xa0,iVar5,0x140,0x50,0,0);
    GRP_SetColor(DAT_0004af5c);
    if (*(short *)(*(int *)(iVar3 + DAT_0004af60) + iVar6 * 2) == -1) {
      GL_DrawString(DAT_0004af64 + 0x4aefa,iVar1,iVar5 + 0x28,4);
    }
    else {
      drawSaveSlot(iVar1,iVar5 + 0xc,(int)(char)iVar6);
    }
    iVar6 = iVar6 + 1;
    iVar5 = iVar5 + 0x54;
  } while (iVar6 != 3);
  cVar4 = '\0';
  pcVar7 = *(char **)(iVar3 + DAT_0004af68);
  iVar2 = iVar2 + -0x2b;
  do {
    if (cVar4 == *pcVar7) {
      GRP_DrawImage(*(undefined4 *)(*(int *)(iVar3 + DAT_0004af6c) + 0x18),iVar1 + 0x8c,iVar2,0,0);
    }
    cVar4 = cVar4 + '\x01';
    iVar2 = iVar2 + 0x54;
  } while (cVar4 != '\x03');
  drawCancelButton();
  return;
}

