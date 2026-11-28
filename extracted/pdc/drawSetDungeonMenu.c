// drawSetDungeonMenu @ 00050254

void drawSetDungeonMenu(void)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  char *__s;
  
  iVar4 = DAT_00050384;
  drawDarkBackground();
  iVar4 = iVar4 + 0x50264;
  piVar3 = *(int **)(iVar4 + DAT_00050388);
  iVar2 = *piVar3;
  iVar5 = **(int **)(iVar4 + DAT_0005038c);
  drawGameUIBox(iVar2 + -0x8c,iVar5 + -0x78,0x118,0xf0,0,0);
  GRP_SetColor(DAT_00050390);
  GL_SetFontType(3);
  GL_DrawString(DAT_00050394 + 0x502a0,*piVar3,iVar5 + -0x6e,1);
  GL_SetFontType(1);
  iVar2 = iVar2 + -0x6e;
  drawSimpleText(DAT_00050398 + 0x502c2,iVar2,iVar5 + -0x50,0xdc,2,0,DAT_0005039c);
  GL_SetFontType(2);
  GRP_SetColor(DAT_000503a0);
  GRP_DrawBox(iVar2,iVar5 + 0xf,0xdc,0x32,0,2);
  GRP_SetColor(DAT_0005039c);
  pcVar1 = (char *)getLocalizedString(DAT_000503a4 + 0x502f4);
  __s = *(char **)(iVar4 + DAT_000503a8);
  sprintf(__s,pcVar1,(int)**(char **)(iVar4 + DAT_000503ac));
  GL_DrawString(__s,*piVar3,iVar5 + 0x14,1);
  pcVar1 = (char *)getLocalizedString(*(int *)(iVar4 + DAT_000503b0) + DAT_000503b4);
  sprintf(__s,(char *)(DAT_000503bc + 0x50332),pcVar1,(int)**(char **)(iVar4 + DAT_000503b8));
  GL_DrawString(__s,*piVar3,iVar5 + 0x28,1);
  drawGameUIWidthBox(*piVar3,iVar5 + 0x4b,0xf0,1,0xf);
  GRP_SetColor(DAT_00050390);
  GL_SetFontType(3);
  GL_DrawString(DAT_000503c0 + 0x50374,*piVar3,iVar5 + 0x50,1);
  GL_SetFontType(2);
  drawCancelButton();
  return;
}

