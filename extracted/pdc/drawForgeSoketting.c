// drawForgeSoketting @ 00051a2c

void drawForgeSoketting(void)

{
  char *param2;
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  int *piVar7;
  int iVar8;
  byte *pbVar9;
  int iVar10;
  int iVar11;
  char *param0;
  int iVar12;
  
  iVar11 = DAT_00051cc8 + 0x51a38;
  piVar5 = *(int **)(iVar11 + DAT_00051ccc);
  iVar12 = *piVar5;
  iVar10 = **(int **)(iVar11 + DAT_00051cd0);
  drawDarkBackground();
  drawGameUIBox(iVar12 + -0x8c,iVar10 + -0x7c,0x118,0x10e,0,2);
  drawGameUIWidthBox(iVar12 + -0x88,iVar10 + -0x78,0x5e,0,0x11);
  GRP_SetColor(DAT_00051cd4);
  GL_SetFontType(2);
  drawThickString(DAT_00051cd8 + 0x51a96,iVar12 + -0x5d,iVar10 + -0x6e,4);
  GL_SetFontType(1);
  drawGameUIBox(iVar12 + -0x73,iVar10 + -0x4f,0xe6,0x32,0,3);
  GRP_SetColor(DAT_00051cdc);
  GRP_FillBox(iVar12 + -0x71,iVar10 + -0x4d,0x82,0x10,0,1);
  GRP_SetColor(DAT_00051ce0);
  GL_DrawString(DAT_00051ce4 + 0x51ae8,iVar12 + -0x32,iVar10 + -0x4d,1);
  iVar2 = iVar12 + -0x5a;
  puVar6 = (undefined4 *)(*(int *)(iVar11 + DAT_00051ce8) + 0x8c);
  GRP_DrawImage(*puVar6,iVar2,iVar10 + -0x3b,1,0);
  piVar7 = *(int **)(iVar11 + DAT_00051cec);
  iVar3 = *(int *)(iVar11 + DAT_00051cf0);
  iVar4 = *(int *)(iVar11 + DAT_00051cf4);
  iVar8 = iVar4 + *(short *)*piVar7 * 9;
  GRP_DrawSubImage(iVar2,iVar10 + -0x38,0x12,0x12,*(undefined4 *)(*(char *)(iVar8 + 8) * 4 + iVar3),
                   *(char *)(iVar8 + 3) * 0x12,0,1,0);
  GRP_SetColor(DAT_00051cf8);
  GL_DrawString(*piVar7 + 0x2a,*piVar5,iVar10 + -0x39,1);
  GRP_SetColor(DAT_00051cfc);
  GRP_FillBox(iVar12 + -0x73,iVar10 + -0x16,0xe6,0x87,0,1);
  drawGameUIBox(iVar12 + -0x6e,iVar10 + -0xc,0xdc,0x25,0,5);
  GRP_DrawImage(*puVar6,iVar2,iVar10 + -6,1,0);
  pbVar9 = *(byte **)(iVar11 + DAT_00051d00);
  if ((char)*pbVar9 < 0) {
    GRP_SetColor(DAT_00051d1c);
    iVar2 = *piVar5;
    iVar3 = iVar10 + -1;
    param0 = (char *)(DAT_00051d20 + 0x51c86);
  }
  else {
    iVar12 = *(int *)(iVar11 + DAT_00051d04);
    iVar8 = (int)*(short *)(iVar12 + (char)*pbVar9 * 0x6a);
    if (-1 < iVar8) {
      iVar4 = iVar4 + iVar8 * 9;
      GRP_DrawSubImage(iVar2,iVar10 + -3,0x12,0x12,*(undefined4 *)(*(char *)(iVar4 + 8) * 4 + iVar3)
                       ,*(char *)(iVar4 + 3) * 0x12,0,1,0);
      getItemStrColor((int)*(char *)(iVar12 + (char)*pbVar9 * 0x6a + 0x12));
      GRP_SetColor();
      GL_DrawString(iVar8 * 0x2d + *(int *)(iVar11 + DAT_00051d08),*piVar5,iVar10 + -1,1);
    }
    GRP_SetColor(DAT_00051d0c);
    param2 = (char *)getLocalizedString(DAT_00051d10 + 0x51c46);
    param0 = *(char **)(iVar11 + DAT_00051d14);
    sprintf(param0,(char *)(DAT_00051d18 + 0x51c60),param2,
            (int)*(char *)(iVar12 + (char)*pbVar9 * 0x6a + 4));
    iVar2 = *piVar5;
    iVar3 = iVar10 + 0x29;
  }
  GL_DrawString(param0,iVar2,iVar3,1);
  iVar2 = *piVar5;
  drawGameUIWidthBox(iVar2,iVar10 + 0x47,0x92,1,0x10);
  if (*pbVar9 < 0x80) {
    uVar1 = DAT_00051d24;
  }
  else {
    uVar1 = DAT_00051d28;
  }
  GRP_SetColor(uVar1);
  GL_DrawString(DAT_00051d2c + 0x51cba,iVar2,iVar10 + 0x49,1);
  drawCancelButton();
  return;
}

