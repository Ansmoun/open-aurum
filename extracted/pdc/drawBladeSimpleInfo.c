// drawBladeSimpleInfo @ 00042810

void drawBladeSimpleInfo(void)

{
  short sVar1;
  ushort uVar2;
  undefined4 uVar3;
  int param4;
  char *pcVar4;
  uint uVar5;
  char *pcVar6;
  int iVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  char *param1;
  int iVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  char *__s;
  int *piVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  
  iVar18 = DAT_00042b84 + 0x4281c;
  iVar17 = (int)**(char **)(iVar18 + DAT_00042b88);
  iVar12 = **(int **)(iVar18 + DAT_00042b8c);
  GL_SetFontType(1);
  iVar13 = *(int *)(iVar18 + DAT_00042b90);
  iVar19 = iVar12 + 0xf;
  sVar1 = *(short *)(iVar13 + iVar17 * 10 + 2);
  iVar15 = *(int *)(iVar18 + DAT_00042b94);
  GRP_DrawImage(*(undefined4 *)(iVar15 + 0x8c),iVar12 + 0xc,0x30,0,0);
  GRP_DrawSubImage(iVar19,0x33,0x12,0x12,
                   *(undefined4 *)
                    (*(short *)(*(int *)(iVar18 + DAT_00042b98) + 0x1a) * 4 +
                    *(int *)(iVar18 + DAT_00042b9c)),iVar17 * 0x12 + DAT_00042ba0,0,0,0);
  pcVar8 = *(char **)(iVar18 + DAT_00042ba4);
  iVar9 = *(int *)(iVar18 + DAT_00042ba8);
  __s = *(char **)(iVar18 + DAT_00042bac);
  iVar10 = *(int *)(iVar18 + DAT_00042bb0);
  if (*pcVar8 == '\x02') {
    uVar3 = getLocalizedString(iVar9 + iVar17 * 0x40);
    pcVar6 = (char *)(DAT_00042bb4 + 0x428c6);
  }
  else {
    uVar3 = getLocalizedString(iVar9 + iVar17 * 0x40);
    pcVar6 = (char *)(DAT_00042bb8 + 0x428d6);
  }
  sprintf(__s,pcVar6,uVar3,(int)*(char *)(iVar10 + iVar17));
  drawSimpleText(__s,iVar12 + 0x28,0x36,0xb4,3,0,DAT_00042bbc);
  iVar7 = (int)sVar1;
  iVar11 = *(int *)(iVar18 + DAT_00042bc0);
  if (*pcVar8 == '\x02') {
    pcVar6 = (char *)getLocalizedString(iVar11 + iVar7 * 0x39);
    iVar7 = getBladeDataValue(iVar17,9);
    sprintf(__s,(char *)(DAT_00042bc4 + 0x4292a),pcVar6,iVar7);
  }
  else {
    pcVar6 = (char *)getLocalizedString(DAT_00042bc8 + 0x42936);
    pcVar4 = (char *)getLocalizedString(iVar11 + iVar7 * 0x39);
    iVar7 = getBladeDataValue(iVar17,9);
    sprintf(__s,(char *)(DAT_00042bcc + 0x4295c),pcVar6,pcVar4,iVar7);
  }
  drawSimpleText(__s,iVar19,0x5e,0xf0,3,0,DAT_00042bd0);
  iVar7 = getBladeDataValue(iVar17,3);
  iVar11 = getBladeDataValue(iVar17,4);
  param4 = getBladeDataValue(iVar17,5);
  sprintf(__s,(char *)(DAT_00042bd4 + 0x429a0),iVar7,iVar11,param4);
  drawSimpleText(__s,iVar19,0x72,0xf0,3,0,DAT_00042bbc);
  pcVar6 = (char *)getLocalizedString(DAT_00042bd8 + 0x429c4);
  iVar7 = getBladeDataValue(iVar17,1);
  pcVar4 = (char *)getLocalizedString(DAT_00042bdc + 0x429d8);
  uVar3 = getBladeDataValue(iVar17,0);
  param1 = (char *)(DAT_00042be0 + 0x429ee);
  iVar11 = __divsi3(uVar3,10);
  sprintf(__s,param1,pcVar6,iVar7,pcVar4,iVar11);
  drawSimpleText(__s,iVar19,0x86,0xf0,3,0,DAT_00042bbc);
  iVar7 = *(int *)(iVar18 + DAT_00042be4);
  if (*pcVar8 == '\x02') {
    pcVar8 = (char *)(iVar7 + *(short *)(iVar13 + iVar17 * 10 + 8) * 0x40);
  }
  else {
    pcVar8 = (char *)getLocalizedString(DAT_00042bec + 0x42a4e);
    pcVar6 = (char *)getLocalizedString(iVar7 + *(short *)(iVar13 + iVar17 * 10 + 8) * 0x40);
    sprintf(__s,(char *)(DAT_00042bf0 + 0x42a72),pcVar8,pcVar6);
    pcVar8 = __s;
  }
  drawSimpleText(pcVar8,iVar19,0x9a,0xf0,3,0,DAT_00042be8);
  uVar2 = *(ushort *)(iVar13 + iVar17 * 10 + 8);
  if (uVar2 < 6) {
    uVar5 = (uint)(short)uVar2;
    uVar14 = 1 << (uVar5 & 0xff);
    if ((uVar14 & 0x24) == 0) {
      if ((uVar14 & 0x1b) != 0) {
        pcVar8 = (char *)getLocalizedString(uVar5 * 0x40 + *(int *)(iVar18 + DAT_00042bf4));
        iVar13 = getBladeSkillValue(iVar17);
        sprintf(__s,(char *)(DAT_00042bfc + 0x42ad2),pcVar8,iVar13,(char *)(DAT_00042bf8 + 0x42ace))
        ;
      }
    }
    else {
      pcVar8 = (char *)getLocalizedString(uVar5 * 0x40 + *(int *)(iVar18 + DAT_00042bf4));
      iVar13 = getBladeSkillValue(iVar17);
      sprintf(__s,(char *)(DAT_00042c00 + 0x42af8),pcVar8,iVar13);
    }
  }
  drawSimpleText(__s,iVar19,0xae,0xdc,3,0,DAT_00042be8);
  pcVar8 = (char *)getLocalizedString(DAT_00042c04 + 0x42b1a);
  iVar13 = getBladeDataValue(iVar17,8);
  sprintf(__s,(char *)(DAT_00042c08 + 0x42b30),pcVar8,iVar13);
  drawSimpleText(__s,iVar12 + 0xe1,0xc2,0xf0,3,2,DAT_00042c0c);
  iVar9 = iVar9 + iVar17 * 0x40;
  if (*(char *)(iVar10 + iVar17) < '\x14') {
    pcVar8 = (char *)getLocalizedString(iVar9);
    pcVar6 = (char *)getLocalizedString(DAT_00042c10 + 0x42b68);
    sprintf(__s,(char *)(DAT_00042c14 + 0x42b74),pcVar8,pcVar6);
    uVar3 = DAT_00042be8;
  }
  else {
    pcVar8 = (char *)getLocalizedString(iVar9);
    pcVar6 = (char *)getLocalizedString(DAT_00042c84 + 0x42c24);
    sprintf(__s,(char *)(DAT_00042c88 + 0x42c30),pcVar8,pcVar6);
    uVar3 = DAT_00042c8c;
  }
  drawSimpleText(__s,iVar19,0xd6,0xdc,3,0,uVar3);
  piVar16 = *(int **)(iVar18 + DAT_00042c90);
  GRP_DrawImage(*(undefined4 *)(iVar15 + 0xc0),iVar12 + 0x78,*piVar16 + -0x3c,1,0);
  GRP_SetColor(DAT_00042c94);
  drawThickString(DAT_00042c98 + 0x42c7c,iVar12 + 0x78,*piVar16 + -0x30,4);
  return;
}

