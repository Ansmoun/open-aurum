// drawInGameMenuHelp @ 0004eb28

void drawInGameMenuHelp(void)

{
  char cVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *param0;
  int iVar7;
  int *piVar8;
  
  iVar5 = DAT_0004ec70 + 0x4eb34;
  piVar8 = *(int **)(iVar5 + DAT_0004ec74);
  iVar6 = *piVar8;
  piVar2 = *(int **)(iVar5 + DAT_0004ec78);
  iVar7 = *piVar2;
  drawGameUIBox(iVar6 + -0x8c,iVar7 + -0x5d,0x118,0xd8,0,1);
  GRP_SetColor(DAT_0004ec7c);
  GL_SetFontType(2);
  GL_DrawString(DAT_0004ec80 + 0x4eb74,iVar6 + -0x82,iVar7 + -0x48,0);
  GL_SetFontType(1);
  GRP_SetColor(DAT_0004ec84);
  pcVar3 = *(char **)(iVar5 + DAT_0004ec88);
  GL_DrawString(*pcVar3 * 0x27 + *(int *)(iVar5 + DAT_0004ec8c),iVar6 + 0x82,iVar7 + -0x48,2);
  iVar4 = (int)*pcVar3;
  if (*pcVar3 == '$') {
    drawGameInfo(iVar6,iVar7 + -0x2f);
  }
  else {
    iVar6 = iVar6 + -0x78;
    if (iVar4 == 0x23) {
      iVar6 = *piVar8;
    }
    drawSimpleText(iVar4 * 0x181 + *(int *)(iVar5 + DAT_0004ec90),iVar6,iVar7 + -0x2f,0xf0,3,
                   iVar4 == 0x23,DAT_0004ec94);
  }
  iVar6 = *piVar8;
  iVar4 = *piVar2;
  GRP_SetColor(DAT_0004ec98);
  param0 = *(char **)(iVar5 + DAT_0004eca0);
  if (**(char **)(iVar5 + DAT_0004ec9c) == '\x01') {
    cVar1 = *pcVar3;
    pcVar3 = (char *)(DAT_0004eca4 + 0x4ec1c);
    iVar7 = 0x25;
  }
  else {
    cVar1 = *pcVar3;
    pcVar3 = (char *)(DAT_0004eca8 + 0x4ec2e);
    iVar7 = 0x24;
  }
  iVar4 = iVar4 + 0x61;
  sprintf(param0,pcVar3,cVar1 + 1,iVar7);
  GL_DrawString(param0,iVar6 + 2,iVar4,1);
  iVar5 = *(int *)(iVar5 + DAT_0004ecac);
  GRP_DrawImage(*(undefined4 *)(iVar5 + 0x20),iVar6 + -0x2b,iVar4,0,0);
  GRP_DrawImage(*(undefined4 *)(iVar5 + 0x24),iVar6 + 0x1d,iVar4,0,0);
  drawCancelButton();
  return;
}

