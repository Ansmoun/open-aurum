// drawSelectHero @ 00050adc

void drawSelectHero(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int local_1c;
  
  iVar5 = DAT_00050c8c + 0x50ae8;
  GRP_DrawImage(**(undefined4 **)(iVar5 + DAT_00050c90),0,**(undefined4 **)(iVar5 + DAT_00050c94),6,
                1);
  drawDarkBackground();
  drawGameUIWidthBox(0,0x14,0xd2,0,0x11);
  GRP_SetColor(DAT_00050c98);
  GL_SetFontType(3);
  GL_DrawString(DAT_00050c9c + 0x50b2a,0x69,0x1e,4);
  GL_SetFontType(2);
  iVar6 = **(int **)(iVar5 + DAT_00050ca0);
  iVar7 = **(int **)(iVar5 + DAT_00050ca4);
  drawGameUIBox(iVar6 + -0xfa,iVar7 + -100,0xdc,200,0,0);
  iVar1 = iVar6 + -0x8c;
  GL_SetFontType(2);
  GRP_SetColor(DAT_00050ca8);
  pcVar3 = *(char **)(iVar5 + DAT_00050cac);
  drawThickString(*pcVar3 * 0x10 + *(int *)(iVar5 + DAT_00050cb0),iVar1,iVar7 + -0x4b,4);
  if (**(int **)(iVar5 + DAT_00050cb4) != 0) {
    drawUnit(**(int **)(iVar5 + DAT_00050cb4),iVar1,iVar7 + -0x14,0);
  }
  GL_SetFontType(1);
  drawSimpleText(*pcVar3 * 0x9d + *(int *)(iVar5 + DAT_00050cb8),iVar6 + -0xe6,iVar7 + -10,0xb4,5,0,
                 DAT_00050cbc);
  iVar2 = iVar7 + 0x46;
  iVar5 = *(int *)(iVar5 + DAT_00050cc0);
  GRP_DrawImage(*(undefined4 *)(iVar5 + 0x98),iVar6 + -0xe1,iVar2,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar5 + 0x9c),iVar6 + -0x37,iVar2,4,1);
  local_1c = iVar6 + -0xa4;
  cVar4 = '\0';
  do {
    GRP_DrawSubImage(local_1c,iVar2,6,6,*(undefined4 *)(iVar5 + 0x10),-(*pcVar3 != cVar4) & 6,0,4,1)
    ;
    cVar4 = cVar4 + '\x01';
    local_1c = local_1c + 0xf;
  } while (cVar4 != '\x03');
  drawGameUIWidthBox(iVar6 + -0xf0,iVar7 + 0x6e,200,0,0xf);
  GRP_SetColor(DAT_00050cc4);
  GL_SetFontType(3);
  GL_DrawString(DAT_00050cc8 + 0x50c7a,iVar1,iVar7 + 0x7e,4);
  GL_SetFontType(2);
  drawCancelButton();
  return;
}

