// drawMainMenuHelp @ 0004ecb0

void drawMainMenuHelp(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int param3;
  int iVar4;
  char *param0;
  int *piVar5;
  int *piVar6;
  int iVar7;
  
  drawGameUIWidthBox(0,0x14,0x96,0,0x11);
  GRP_SetColor(DAT_0004ee34);
  GL_SetFontType(3);
  GL_DrawString(DAT_0004ee38 + 0x4ecdc,0x4b,0x1e,4);
  iVar7 = DAT_0004ee3c;
  GL_SetFontType(2);
  iVar7 = iVar7 + 0x4ecec;
  piVar6 = *(int **)(iVar7 + DAT_0004ee40);
  piVar5 = *(int **)(iVar7 + DAT_0004ee44);
  drawGameUIBox(*piVar6 + -0x8c,*piVar5 + -0x6f,0x118,0xe6,0,0);
  iVar2 = *piVar6;
  iVar4 = *piVar5;
  GRP_SetAlpha(0x7d);
  GRP_SetColor(DAT_0004ee48);
  GRP_FillBox(iVar2,iVar4 + -0x51,0xf0,2,1,0);
  GRP_SetColor(DAT_0004ee4c);
  pcVar3 = *(char **)(iVar7 + DAT_0004ee50);
  GL_DrawString(*pcVar3 * 0x27 + *(int *)(iVar7 + DAT_0004ee54),*piVar6 + 0x78,*piVar5 + -0x65,2);
  iVar2 = *piVar5;
  if (*pcVar3 == '$') {
    GL_SetFontType(1);
    drawGameInfo(*piVar6,iVar2 + -0x48);
  }
  else {
    GL_SetFontType(1);
    drawSimpleText(*pcVar3 * 0x181 + *(int *)(iVar7 + DAT_0004ee58),*piVar6 + -0x78,iVar2 + -0x48,
                   0xf0,3,0,DAT_0004ee5c);
  }
  GL_SetFontType(2);
  iVar2 = *piVar6;
  iVar4 = *piVar5;
  GRP_SetColor(DAT_0004ee60);
  param0 = *(char **)(iVar7 + DAT_0004ee68);
  if (**(char **)(iVar7 + DAT_0004ee64) == '\x01') {
    cVar1 = *pcVar3;
    pcVar3 = (char *)(DAT_0004ee6c + 0x4ede2);
    param3 = 0x25;
  }
  else {
    cVar1 = *pcVar3;
    pcVar3 = (char *)(DAT_0004ee70 + 0x4edf2);
    param3 = 0x24;
  }
  iVar4 = iVar4 + 0x5e;
  sprintf(param0,pcVar3,cVar1 + 1,param3);
  GL_DrawString(param0,iVar2 + 2,iVar4,1);
  iVar7 = *(int *)(iVar7 + DAT_0004ee74);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x20),iVar2 + -0x2b,iVar4,0,0);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x24),iVar2 + 0x1d,iVar4,0,0);
  drawCancelButton();
  return;
}

