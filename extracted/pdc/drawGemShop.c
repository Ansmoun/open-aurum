// drawGemShop @ 0004fc30

void drawGemShop(undefined4 param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  char *param0;
  
  piVar1 = (int *)getBoxUIInfo();
  piVar2 = (int *)getButtonUIInfo();
  uVar3 = getSelectIndex();
  uVar9 = 0;
  drawGameUIBox(piVar1[2],piVar1[3],*piVar1,piVar1[1],0,9);
  drawGameUIBox(piVar1[2] + 5,piVar1[3] + 0x2d,*piVar1 + -10,piVar1[1] + -0x49,0,10);
  GL_SetFontType(2);
  drawGameUIWidthBox(piVar1[2] + 4,piVar1[3] + 8,0xb4,0,0x11);
  iVar8 = DAT_0004fe10;
  GRP_SetScale(3);
  iVar8 = iVar8 + 0x4fc9e;
  GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar8 + DAT_0004fe14) + 0x114),piVar1[2] + 0x12,
                  piVar1[3] + 0x11,4,0,0);
  GRP_SetColor(DAT_0004fe18);
  drawThickString(param_1,piVar1[2] + 0x69,piVar1[3] + 0x12,4);
  while( true ) {
    iVar5 = (uVar9 & 1) * (*piVar2 + (piVar2[7] >> 1)) + piVar2[3];
    iVar6 = ((int)uVar9 >> 1) * piVar2[8] + piVar2[4];
    drawGameUIGemItemBoxIphone(iVar5,iVar6,*piVar2,piVar2[1],uVar9);
    if (uVar9 == uVar3) {
      drawGameUIActiveBox(iVar5 + -2,iVar6 + -2,*piVar2 + 4,piVar2[1] + 4,0,0xc);
    }
    if (uVar9 == 5) break;
    uVar9 = uVar9 + 1;
  }
  drawCancelButton();
  iVar7 = piVar1[3];
  iVar5 = *piVar1;
  param0 = *(char **)(iVar8 + DAT_0004fe20);
  iVar6 = piVar1[2];
  piVar1 = *(int **)(iVar8 + DAT_0004fe24);
  if (**(char **)(iVar8 + DAT_0004fe1c) == '\0') {
    iVar6 = (iVar5 >> 1) + iVar6;
    GRP_SetAlpha(0x96);
    GRP_SetColor(DAT_0004fe28);
    GRP_DrawBox(iVar6 + 0x50,iVar7 + 0xc,200,0x1a,1,2);
    pcVar4 = (char *)getLocalizedString(DAT_0004fe2c + 0x4fd76);
    sprintf(param0,(char *)(DAT_0004fe30 + 0x4fd82),pcVar4,*piVar1);
    GRP_SetColor(DAT_0004fe34);
    GL_DrawString(param0,iVar6 + -10,iVar7 + 0x11,0);
    GRP_DrawImage(*(undefined4 *)(*(int *)(iVar8 + DAT_0004fe38) + 0x80),iVar6 + 0xaa,iVar7 + 0xf,2,
                  0);
  }
  else {
    GRP_SetAlpha(0x96);
    GRP_SetColor(DAT_0004fe28);
    iVar8 = (iVar5 >> 1) + iVar6 + 0x50;
    GRP_DrawBox(iVar8,iVar7 + 0xc,200,0x1a,1,2);
    pcVar4 = (char *)getLocalizedString(DAT_0004fe3c + 0x4fde6);
    sprintf(param0,(char *)(DAT_0004fe40 + 0x4fdf2),pcVar4,*piVar1);
    GRP_SetColor(DAT_0004fe34);
    GL_DrawString(param0,iVar8,iVar7 + 0x11,1);
  }
  return;
}

