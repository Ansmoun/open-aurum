// drawForgeMelting @ 000511b8

void drawForgeMelting(void)

{
  short sVar1;
  short sVar2;
  undefined4 uVar3;
  char *__format;
  char *__s;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  byte *pbVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  iVar11 = DAT_000514a0 + 0x511c4;
  piVar6 = *(int **)(iVar11 + DAT_000514a4);
  iVar13 = *piVar6;
  iVar12 = **(int **)(iVar11 + DAT_000514a8);
  drawDarkBackground();
  drawGameUIBox(iVar13 + -0x8c,iVar12 + -0x7c,0x118,0x10e,0,2);
  drawGameUIWidthBox(iVar13 + -0x88,iVar12 + -0x78,0x5e,0,0x11);
  GRP_SetColor(DAT_000514ac);
  drawThickString(DAT_000514b0 + 0x51216,iVar13 + -0x5d,iVar12 + -0x6e,4);
  drawGameUIBox(iVar13 + -0x73,iVar12 + -0x4f,0xe6,0x32,0,3);
  GRP_SetColor(DAT_000514b4);
  GRP_FillBox(iVar13 + -0x71,iVar12 + -0x4d,0x82,0x10,0,1);
  GRP_SetColor(DAT_000514b8);
  GL_DrawString(DAT_000514bc + 0x5126a,iVar13 + -0x32,iVar12 + -0x4d,1);
  iVar7 = *(int *)(iVar11 + DAT_000514c0);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x8c),iVar13 + -0x5f,iVar12 + -0x3b,1,0);
  piVar5 = *(int **)(iVar11 + DAT_000514c4);
  if (-1 < *piVar5) {
    iVar8 = *(int *)(iVar11 + DAT_000514c8) + *piVar5 * 9;
    GRP_DrawSubImage(iVar13 + -0x5f,iVar12 + -0x39,0x12,0x12,
                     *(undefined4 *)(*(char *)(iVar8 + 8) * 4 + *(int *)(iVar11 + DAT_000514cc)),
                     *(char *)(iVar8 + 3) * 0x12,0,1,0);
    GRP_SetColor(DAT_000514d0);
    GL_DrawString(*piVar5 * 0x2d + *(int *)(iVar11 + DAT_000514d4),iVar13 + -0x41,iVar12 + -0x39,0);
  }
  GRP_SetColor(DAT_000514d8);
  GRP_FillBox(iVar13 + -0x73,iVar12 + -0x16,0xe6,0x87,0,1);
  drawGameUIBox(iVar13 + -0x6e,iVar12 + -0xc,0xdc,0x25,0,5);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x8c),iVar13 + -0x5a,iVar12 + -6,1,0);
  pbVar9 = *(byte **)(iVar11 + DAT_000514dc);
  if ((char)*pbVar9 < 0) {
    GRP_SetColor(DAT_000514f0);
    iVar7 = *piVar6;
    iVar11 = iVar12 + -1;
    __s = (char *)(DAT_000514f4 + 0x5145e);
  }
  else {
    iVar10 = *(int *)(iVar11 + DAT_000514e0);
    iVar7 = (int)*(short *)(iVar10 + (char)*pbVar9 * 0x6a);
    iVar8 = *(int *)(iVar11 + DAT_000514d4);
    if (-1 < iVar7) {
      iVar4 = *(int *)(iVar11 + DAT_000514c8) + iVar7 * 9;
      GRP_DrawSubImage(iVar13 + -0x5a,iVar12 + -3,0x12,0x12,
                       *(undefined4 *)(*(char *)(iVar4 + 8) * 4 + *(int *)(iVar11 + DAT_000514cc)),
                       *(char *)(iVar4 + 3) * 0x12,0,1,0);
      getItemStrColor((int)*(char *)(iVar10 + (char)*pbVar9 * 0x6a + 0x12));
      GRP_SetColor();
      GL_DrawString(iVar8 + iVar7 * 0x2d,*piVar6 + 10,iVar12 + -1,1);
    }
    GRP_SetColor(DAT_000514e4);
    uVar3 = getMeltingResultRate((int)(short)*piVar5,iVar7);
    sVar1 = __divsi3(uVar3,0x14);
    sVar2 = __divsi3((int)*(short *)(iVar10 + (char)*pbVar9 * 0x6a + 0x10),0x1e);
    __format = (char *)getLocalizedString(DAT_000514e8 + 0x5141a);
    iVar7 = getMeltingResutItemId((int)(short)*piVar5);
    uVar3 = getLocalizedString(iVar8 + iVar7 * 0x2d);
    __s = *(char **)(iVar11 + DAT_000514ec);
    sprintf(__s,__format,uVar3,sVar1 + 1 + (int)sVar2);
    iVar7 = *piVar6;
    iVar11 = iVar12 + 0x29;
  }
  GL_DrawString(__s,iVar7,iVar11,1);
  iVar7 = *piVar6;
  drawGameUIWidthBox(iVar7,iVar12 + 0x47,0x88,1,0x10);
  if (*pbVar9 < 0x80) {
    uVar3 = DAT_000514f8;
  }
  else {
    uVar3 = DAT_000514fc;
  }
  GRP_SetColor(uVar3);
  GL_DrawString(DAT_00051500 + 0x51492,iVar7,iVar12 + 0x49,1);
  drawCancelButton();
  return;
}

