// drawForgeInchant @ 00051504

void drawForgeInchant(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  short sVar8;
  int *piVar9;
  int iVar10;
  short *psVar11;
  int iVar12;
  char *param0;
  uint uVar13;
  int iVar14;
  int iVar15;
  char cVar16;
  int iVar17;
  
  iVar17 = DAT_0005174c + 0x51510;
  piVar9 = *(int **)(iVar17 + DAT_00051750);
  iVar14 = *piVar9;
  iVar15 = **(int **)(iVar17 + DAT_00051754);
  drawDarkBackground();
  drawGameUIBox(iVar14 + -0x8c,iVar15 + -0x7c,0x118,0x10e,0,2);
  drawGameUIWidthBox(iVar14 + -0x88,iVar15 + -0x78,0x6e,0,0x11);
  GRP_SetColor(DAT_00051758);
  GL_SetFontType(2);
  drawThickString(DAT_0005175c + 0x5156e,iVar14 + -0x55,iVar15 + -0x6e,4);
  GL_SetFontType(1);
  drawGameUIBox(iVar14 + -0x73,iVar15 + -0x5e,0xe6,0x3a,0,3);
  GRP_SetColor(DAT_00051760);
  iVar4 = iVar15 + -0x5c;
  GRP_FillBox(iVar14 + -0x71,iVar4,0x50,0x10,0,1);
  GRP_SetColor(DAT_00051764);
  GL_DrawString(DAT_00051768 + 0x515c0,iVar14 + -0x4b,iVar4,1);
  iVar10 = *(int *)(iVar17 + DAT_0005176c);
  GRP_DrawImage(*(undefined4 *)(iVar10 + 0x8c),iVar14 + -0x6b,iVar15 + -0x4a,0,0);
  psVar11 = *(short **)(iVar17 + DAT_00051770);
  iVar5 = *(int *)(iVar17 + DAT_00051774);
  iVar6 = *(int *)(iVar17 + DAT_00051778);
  iVar12 = iVar6 + *psVar11 * 9;
  GRP_DrawSubImage(iVar14 + -0x5f,iVar15 + -0x46,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar12 + 8) * 4 + iVar5),*(char *)(iVar12 + 3) * 0x12,0
                   ,1,0);
  getItemStrColor((int)(char)psVar11[9]);
  GRP_SetColor();
  pcVar2 = (char *)getLocalizedString(DAT_0005177c + 0x51642);
  param0 = *(char **)(iVar17 + DAT_00051780);
  sprintf(param0,(char *)(DAT_00051784 + 0x5165a),pcVar2,(int)(char)psVar11[6],0xf);
  GL_DrawString(param0,iVar14 + 0x23,iVar4,1);
  strcpy(param0,(char *)(psVar11 + 0x15));
  GL_DrawString(param0,iVar14 + -0x45,iVar15 + -0x46,0);
  GRP_SetColor(DAT_00051788);
  if (*(byte *)(iVar6 + *psVar11 * 9) < 9) {
    if ((char)psVar11[6] != '\x0f') {
      uVar13 = (int)(char)psVar11[6] - 1;
      sVar8 = 2;
      if (uVar13 < 0xe) {
        sVar8 = (short)*(char *)(DAT_0005178c + 0x51712 + uVar13);
      }
      pcVar2 = (char *)getLocalizedString(DAT_00051790 + 0x516cc);
      sprintf(param0,(char *)(DAT_00051794 + 0x516f4),pcVar2,(int)psVar11[10],(int)psVar11[0xb],
              (int)psVar11[10] + (int)sVar8,(int)psVar11[0xb] + (int)sVar8);
      goto LAB_000517c2;
    }
    uVar3 = getLocalizedString(DAT_00051798 + 0x51706);
    iVar12 = (int)psVar11[10];
    iVar4 = (int)psVar11[0xb];
    pcVar2 = (char *)(DAT_0005179c + 0x5171e);
  }
  else {
    if ((char)psVar11[6] == '\x0f') {
      pcVar2 = (char *)getLocalizedString(DAT_000519d4 + 0x517ae);
      sprintf(param0,(char *)(DAT_000519d8 + 0x517ba),pcVar2,(int)psVar11[10]);
      goto LAB_000517c2;
    }
    uVar3 = getLocalizedString(DAT_000517a0 + 0x51732);
    iVar12 = (int)psVar11[10];
    iVar4 = iVar12 + 2;
    pcVar2 = (char *)(DAT_000517a4 + 0x51746);
  }
  sprintf(param0,pcVar2,uVar3,iVar12,iVar4);
LAB_000517c2:
  GL_DrawString(param0,*piVar9,iVar15 + -0x34,1);
  GRP_SetColor(DAT_000519dc);
  GRP_FillBox(iVar14 + -0x73,iVar15 + -0x20,0xe6,0x9c,0,1);
  GRP_SetColor(DAT_000519e0);
  GRP_FillBox(iVar14 + -0x71,iVar15 + -0x1e,0x78,0x10,0,1);
  GRP_SetColor(DAT_000519e4);
  GL_DrawString(DAT_000519e8 + 0x5181e,iVar14 + -0x37,iVar15 + -0x1e,1);
  drawGameUIBox(iVar14 + -0x62,iVar15 + -0xc,0xc4,0x25,0,5);
  GRP_DrawImage(*(undefined4 *)(iVar10 + 0x8c),iVar14 + -0x4d,iVar15 + -6,1,0);
  pbVar7 = *(byte **)(iVar17 + DAT_000519ec);
  if ((char)*pbVar7 < 0) {
    GRP_SetColor(DAT_00051a18);
    iVar4 = iVar15 + -1;
    param0 = (char *)(DAT_00051a1c + 0x5198e);
    iVar14 = iVar14 + 0xc;
  }
  else {
    iVar10 = *(int *)(iVar17 + DAT_000519f0);
    iVar4 = (int)*(short *)(iVar10 + (char)*pbVar7 * 0x6a);
    if (-1 < iVar4) {
      iVar6 = iVar6 + iVar4 * 9;
      GRP_DrawSubImage(iVar14 + -0x4d,iVar15 + -3,0x12,0x12,
                       *(undefined4 *)(iVar5 + *(char *)(iVar6 + 8) * 4),*(char *)(iVar6 + 3) * 0x12
                       ,0,1,0);
      getItemStrColor((int)*(char *)(iVar10 + (char)*pbVar7 * 0x6a + 0x12));
      GRP_SetColor();
      GL_DrawString(iVar4 * 0x2d + *(int *)(iVar17 + DAT_000519f4),iVar14 + 0xc,iVar15 + -1,1);
    }
    GRP_SetColor(DAT_000519f8);
    cVar16 = 'd';
    cVar1 = (char)psVar11[6];
    if ('\x03' < cVar1) {
      if (cVar1 < '\f') {
        cVar16 = cVar1 * -9 + '\x7f';
      }
      else {
        cVar16 = '\n';
        if (cVar1 < '\x0e') {
          cVar16 = '\x19';
        }
      }
    }
    pcVar2 = (char *)getLocalizedString(DAT_000519fc + 0x51912);
    sprintf(param0,(char *)(DAT_00051a04 + 0x51922),pcVar2,(int)cVar16,
            (char *)(DAT_00051a00 + 0x51920));
    GL_DrawString(param0,*piVar9,iVar15 + 0x1c,1);
    if ((iVar4 + DAT_00051a08 == 0) ||
       (uVar13 = (uint)(char)psVar11[6], (uint)(uVar13 < 6) != (int)uVar13 >> 0x1f)) {
      pcVar2 = (char *)(DAT_00051a0c + 0x51960);
    }
    else if ((int)uVar13 < 0xb) {
      pcVar2 = (char *)(DAT_00051a10 + 0x5196a);
    }
    else {
      pcVar2 = (char *)(DAT_00051a14 + 0x51970);
    }
    strcpy(param0,pcVar2);
    iVar14 = *piVar9;
    iVar4 = iVar15 + 0x30;
  }
  GL_DrawString(param0,iVar14,iVar4,1);
  iVar4 = *piVar9;
  drawGameUIWidthBox(iVar4,iVar15 + 0x56,0x88,1,0x10);
  if (*pbVar7 < 0x80) {
    uVar3 = DAT_00051a20;
  }
  else {
    uVar3 = DAT_00051a24;
  }
  GRP_SetColor(uVar3);
  GL_DrawString(DAT_00051a28 + 0x519c4,iVar4,iVar15 + 0x58,1);
  drawCancelButton();
  return;
}

