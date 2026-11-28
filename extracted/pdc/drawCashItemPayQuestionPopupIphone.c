// drawCashItemPayQuestionPopupIphone @ 0004f3f0

void drawCashItemPayQuestionPopupIphone(void)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  char *__dest;
  int iVar13;
  int iVar14;
  char acStack_11c [256];
  int local_1c;
  
  iVar13 = DAT_0004f760 + 0x4f3fc;
  piVar7 = *(int **)(iVar13 + DAT_0004f764);
  local_1c = *piVar7;
  puVar2 = (undefined4 *)getPopupArea();
  iVar3 = getSelectIndex();
  iVar8 = *(int *)(iVar13 + DAT_0004f768);
  iVar14 = (int)*(short *)(iVar3 * 8 + iVar8);
  memset(acStack_11c,0,0x20);
  drawGameUIBox(puVar2[2] + -0x14,puVar2[3] + -0x1e,puVar2[4] + 0x28,puVar2[5] + 0x1e,0,1);
  iVar9 = puVar2[2];
  iVar4 = puVar2[3];
  iVar6 = puVar2[4];
  iVar10 = puVar2[5];
  GRP_SetColor(DAT_0004f76c);
  GRP_FillBox(iVar9 + -10,iVar4 + -0x14,0x12,0x12,0,2);
  iVar11 = iVar14 * 9 + *(int *)(iVar13 + DAT_0004f774);
  GRP_DrawSubImage(iVar9 + -1,iVar4 + -0xb,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar11 + 8) * 4 + *(int *)(iVar13 + DAT_0004f770)),
                   *(char *)(iVar11 + 3) * 0x12,0,4,0);
  iVar12 = (int)*(short *)(iVar8 + iVar3 * 8 + 2);
  iVar11 = *(int *)(iVar13 + DAT_0004f778);
  __dest = *(char **)(iVar13 + DAT_0004f77c);
  if (iVar12 < 2) {
    pcVar5 = (char *)getLocalizedString(iVar11 + iVar14 * 0x2d);
    strcpy(__dest,pcVar5);
  }
  else {
    pcVar5 = (char *)getLocalizedString(iVar11 + iVar14 * 0x2d);
    sprintf(__dest,(char *)(DAT_0004f780 + 0x4f4f2),iVar12,pcVar5);
  }
  drawSimpleText(__dest,iVar9 + 0x12,iVar4 + -0x14,200,2,0,DAT_0004f784);
  GRP_SetColor(DAT_0004f788);
  sprintf(__dest,(char *)(DAT_0004f78c + 0x4f53a),(int)*(short *)(iVar8 + iVar3 * 8 + 4));
  GL_DrawString(__dest,iVar9 + iVar6 + -10,iVar4 + 6,5);
  iVar3 = checkPackageItem(iVar14);
  if (iVar3 == 0) {
    iVar3 = 0;
    if (DAT_0004f7b0 < iVar14) {
      iVar3 = iVar14 + DAT_0004f7b4;
    }
    __dest = (char *)(iVar3 * 0x99 + *(int *)(iVar13 + DAT_0004f7b8));
  }
  else {
    iVar3 = getPackageItemIndex(iVar14);
    iVar13 = *(int *)(iVar13 + DAT_0004f790);
    iVar8 = iVar13 + iVar3 * 0x16;
    iVar12 = (int)*(short *)(iVar8 + 2);
    sVar1 = *(short *)(iVar8 + 4);
    if (-1 < iVar12) {
      pcVar5 = (char *)getLocalizedString(iVar11 + iVar12 * 0x2d);
      sprintf(__dest,(char *)(DAT_0004f794 + 0x4f594),pcVar5,(int)sVar1);
    }
    iVar8 = iVar13 + iVar3 * 0x16;
    iVar12 = (int)*(short *)(iVar8 + 6);
    sVar1 = *(short *)(iVar8 + 8);
    if (-1 < iVar12) {
      pcVar5 = (char *)getLocalizedString(iVar11 + iVar12 * 0x2d);
      sprintf(acStack_11c,(char *)(DAT_0004f798 + 0x4f5c4),pcVar5,(int)sVar1);
      strcat(__dest,acStack_11c);
    }
    iVar8 = iVar13 + iVar3 * 0x16;
    iVar12 = (int)*(short *)(iVar8 + 10);
    sVar1 = *(short *)(iVar8 + 0xc);
    if (-1 < iVar12) {
      pcVar5 = (char *)getLocalizedString(iVar11 + iVar12 * 0x2d);
      sprintf(acStack_11c,(char *)(DAT_0004f79c + 0x4f5fc),pcVar5,(int)sVar1);
      strcat(__dest,acStack_11c);
    }
    iVar8 = iVar13 + iVar3 * 0x16;
    iVar12 = (int)*(short *)(iVar8 + 0xe);
    sVar1 = *(short *)(iVar8 + 0x10);
    if (-1 < iVar12) {
      pcVar5 = (char *)getLocalizedString(iVar11 + iVar12 * 0x2d);
      sprintf(acStack_11c,(char *)(DAT_0004f7a0 + 0x4f634),pcVar5,(int)sVar1);
      strcat(__dest,acStack_11c);
    }
    iVar13 = iVar13 + iVar3 * 0x16;
    iVar3 = (int)*(short *)(iVar13 + 0x12);
    sVar1 = *(short *)(iVar13 + 0x14);
    if (-1 < iVar3) {
      pcVar5 = (char *)getLocalizedString(iVar11 + iVar3 * 0x2d);
      sprintf(__dest,(char *)(DAT_0004f7a4 + 0x4f668),pcVar5,(int)sVar1);
      strcat(__dest,acStack_11c);
    }
    pcVar5 = (char *)getLocalizedString(DAT_0004f7a8 + 0x4f67c);
    strcat(__dest,pcVar5);
  }
  drawSimpleText(__dest,iVar9 + -7,iVar4 + 0x14,iVar6,3,0,DAT_0004f7ac);
  GRP_SetColor(DAT_0004f7bc);
  GL_DrawString(DAT_0004f7c0 + 0x4f6e0,*puVar2,iVar4 + iVar10 + -0x3f,1);
  drawGameUIWidthBox(puVar2[8],puVar2[9],puVar2[0xc],0,0x10);
  drawGameUIWidthBox(puVar2[10],puVar2[0xb],puVar2[0xc],0,0x10);
  drawImageAlphabet(DAT_0004f7c4 + 0x4f71e,((int)puVar2[0xc] >> 1) + puVar2[8],
                    ((int)puVar2[0xd] >> 1) + puVar2[9],4,0,1,0,0);
  drawImageAlphabet(DAT_0004f7c8 + 0x4f73e,((int)puVar2[0xc] >> 1) + puVar2[10],
                    ((int)puVar2[0xd] >> 1) + puVar2[0xb],4,0,1,0,0);
  if (local_1c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

