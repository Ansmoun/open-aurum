// drawPowerDungeonMenu @ 000503c4

void drawPowerDungeonMenu(void)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  char *__s;
  
  iVar4 = DAT_000504f4;
  drawDarkBackground();
  iVar4 = iVar4 + 0x503d4;
  piVar3 = *(int **)(iVar4 + DAT_000504f8);
  iVar2 = *piVar3;
  iVar5 = **(int **)(iVar4 + DAT_000504fc);
  drawGameUIBox(iVar2 + -0x8c,iVar5 + -0x78,0x118,0xf0,0,0);
  GRP_SetColor(DAT_00050500);
  GL_SetFontType(3);
  GL_DrawString(DAT_00050504 + 0x50410,*piVar3,iVar5 + -0x6e,1);
  GL_SetFontType(1);
  iVar2 = iVar2 + -0x6e;
  drawSimpleText(DAT_00050508 + 0x50432,iVar2,iVar5 + -0x50,0xdc,2,0,DAT_0005050c);
  GL_SetFontType(2);
  GRP_SetColor(DAT_00050510);
  GRP_DrawBox(iVar2,iVar5 + 0xf,0xdc,0x32,0,2);
  GRP_SetColor(DAT_0005050c);
  pcVar1 = (char *)getLocalizedString(DAT_00050514 + 0x50464);
  __s = *(char **)(iVar4 + DAT_00050518);
  sprintf(__s,pcVar1,(int)**(char **)(iVar4 + DAT_0005051c));
  GL_DrawString(__s,*piVar3,iVar5 + 0x14,1);
  pcVar1 = (char *)getLocalizedString(*(int *)(iVar4 + DAT_00050520) + DAT_00050524);
  sprintf(__s,(char *)(DAT_0005052c + 0x504a2),pcVar1,(int)**(char **)(iVar4 + DAT_00050528));
  GL_DrawString(__s,*piVar3,iVar5 + 0x28,1);
  drawGameUIWidthBox(*piVar3,iVar5 + 0x4b,200,1,0xf);
  GRP_SetColor(DAT_00050500);
  GL_SetFontType(3);
  GL_DrawString(DAT_00050530 + 0x504e4,*piVar3,iVar5 + 0x50,1);
  GL_SetFontType(2);
  drawCancelButton();
  return;
}

