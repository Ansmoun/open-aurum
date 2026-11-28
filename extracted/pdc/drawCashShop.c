// drawCashShop @ 0004f05c

void drawCashShop(undefined4 param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  char *param2;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  char *param0;
  uint uVar8;
  int iVar9;
  int local_28;
  
  piVar1 = (int *)getBoxUIInfo();
  piVar2 = (int *)getButtonUIInfo();
  iVar3 = getSelectIndex();
  uVar8 = 0;
  drawGameUIBox(piVar1[2],piVar1[3],*piVar1,piVar1[1],0,9);
  drawGameUIBox(piVar1[2] + 5,piVar1[3] + 0x2d,*piVar1 + -10,piVar1[1] + -0x53,0,10);
  GL_SetFontType(2);
  drawGameUIWidthBox(piVar1[2] + 4,piVar1[3] + 8,0xb4,0,0x11);
  GRP_DrawSubImage(piVar1[2] + 0x12,piVar1[3] + 0x11,0x16,0x16,
                   *(undefined4 *)(*(int *)(DAT_0004f260 + 0x4f0c6) + 0xf8),0,0,4,1);
  GRP_SetColor(DAT_0004f264);
  drawThickString(param_1,piVar1[2] + 0x69,piVar1[3] + 0x12,4);
  iVar4 = __divsi3(iVar3,6);
  iVar9 = iVar4 * 6;
  do {
    if (0x15 < iVar9) break;
    iVar5 = (uVar8 & 1) * (*piVar2 + (piVar2[7] >> 1)) + piVar2[3];
    iVar6 = ((int)uVar8 >> 1) * piVar2[8] + piVar2[4];
    drawGameUICashItemBoxIphone(iVar5,iVar6,*piVar2,piVar2[1],iVar9);
    if (iVar9 == iVar3) {
      drawGameUIActiveBox(iVar5 + -2,iVar6 + -2,*piVar2 + 4,piVar2[1] + 4,0,0xc);
    }
    uVar8 = uVar8 + 1;
    iVar9 = iVar9 + 1;
  } while (uVar8 != 6);
  iVar9 = 0;
  iVar3 = *(int *)(DAT_0004f268 + 0x4f170);
  local_28 = piVar1[4] + -0x15;
  do {
    uVar7 = 0x26;
    if (iVar9 == iVar4) {
      uVar7 = 0x20;
    }
    GRP_DrawSubImage(local_28,piVar1[3] + piVar1[1] + -0x11,6,6,*(undefined4 *)(iVar3 + 0x58),uVar7,
                     0,3,1);
    iVar9 = iVar9 + 1;
    local_28 = local_28 + 0xc;
  } while (iVar9 != 4);
  drawLeftArrow(piVar1[2] + 0x2d,piVar1[3] + piVar1[1] + -0x11,4,0);
  drawRightArrow(piVar1[2] + *piVar1 + -0x2d,piVar1[3] + piVar1[1] + -0x11,4,0);
  drawCancelButton();
  iVar9 = piVar1[3];
  iVar5 = (*piVar1 >> 1) + piVar1[2];
  GRP_SetAlpha(0x96);
  GRP_SetColor(DAT_0004f26c);
  GRP_DrawBox(iVar5 + 0x50,iVar9 + 0xc,200,0x1a,1,2);
  iVar4 = DAT_0004f274;
  param2 = (char *)getLocalizedString(DAT_0004f270 + 0x4f216);
  param0 = *(char **)(iVar4 + 0x4f21e);
  sprintf(param0,(char *)(DAT_0004f27c + 0x4f22c),param2,**(int **)(DAT_0004f278 + 0x4f222));
  GRP_SetColor(DAT_0004f280);
  GL_DrawString(param0,iVar5 + -10,iVar9 + 0x11,0);
  GRP_DrawImage(*(undefined4 *)(iVar3 + 0xa8),iVar5 + 0xaa,iVar9 + 0xf,2,0);
  return;
}

