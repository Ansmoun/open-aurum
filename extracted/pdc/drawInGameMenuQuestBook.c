// drawInGameMenuQuestBook @ 00044144

void drawInGameMenuQuestBook(void)

{
  char cVar1;
  short sVar2;
  char cVar3;
  short sVar4;
  char *pcVar5;
  char *pcVar6;
  char *param0;
  int iVar7;
  char extraout_r1;
  short extraout_r1_00;
  short *psVar8;
  short *psVar9;
  char *pcVar10;
  int *piVar11;
  int iVar12;
  undefined4 uVar13;
  int iVar14;
  int iVar15;
  int *piVar16;
  short *psVar17;
  int *piVar18;
  int iVar19;
  undefined4 uVar20;
  short *local_3c;
  int local_38;
  
  iVar14 = DAT_00044494 + 0x44150;
  psVar9 = *(short **)(iVar14 + DAT_00044498);
  sVar2 = *psVar9;
  sVar4 = __divsi3((int)sVar2,6);
  pcVar10 = *(char **)(iVar14 + DAT_0004449c);
  cVar1 = *pcVar10;
  cVar3 = __divsi3((int)cVar1,6);
  __aeabi_idivmod((int)cVar1,6);
  __aeabi_idivmod((int)sVar2,6);
  if (0 < extraout_r1_00) {
    sVar4 = sVar4 + 1;
  }
  piVar16 = *(int **)(iVar14 + DAT_000444a0);
  piVar18 = *(int **)(iVar14 + DAT_000444a4);
  drawGameUIBox(0,0,*piVar16,*piVar18,0,2);
  drawGameUIWidthBox(4,4,0x46,0,0x11);
  GRP_SetColor(DAT_000444a8);
  GL_SetFontType(2);
  drawThickString(DAT_000444ac + 0x441ec,0x27,0xe,4);
  GL_SetFontType(1);
  piVar11 = *(int **)(iVar14 + DAT_000444b0);
  iVar12 = *piVar11;
  GRP_SetColor(DAT_000444b4);
  GRP_FillBox(iVar12 + 10,0x28,(*piVar16 >> 1) + -0x14,*piVar18 + -0x41,0,2);
  iVar12 = *(int *)(iVar14 + DAT_000444b8);
  local_38 = 0x37;
  local_3c = (short *)((short)(cVar3 * 6) * 2 + iVar12);
  iVar19 = 0;
  do {
    GRP_SetColor(DAT_000444bc);
    GRP_FillBox(0x14,local_38,0xdc,0x15,0,2);
    if ((short)iVar19 == (short)extraout_r1) {
      GRP_SetColor(DAT_000444c0);
      GRP_FillBox(0x14,local_38,0xdc,0x15,0,2);
    }
    if ((iVar19 + (short)(cVar3 * 6) < (int)*psVar9) && (-1 < *local_3c)) {
      GRP_SetColor(DAT_000444c4);
      if (*(char *)(*(int *)(iVar14 + DAT_000444c8) + (int)*local_3c) == '\0') {
        GRP_SetColor(DAT_000444cc);
      }
      GL_DrawString(*local_3c * 0x31 + *(int *)(iVar14 + DAT_000444d0),0x82,local_38 + 3,1);
    }
    iVar19 = iVar19 + 1;
    local_38 = local_38 + 0x25;
    local_3c = local_3c + 1;
  } while (iVar19 != 6);
  if ((int)*pcVar10 < (int)*psVar9) {
    iVar19 = *piVar11;
    iVar19 = iVar19 + (iVar19 >> 1);
    iVar15 = (*piVar16 >> 1) + -0x50;
    checkShowQuest((int)*(short *)(iVar12 + *pcVar10 * 2));
    iVar7 = (int)*(short *)(iVar12 + *pcVar10 * 2);
    if (*(char *)(*(int *)(iVar14 + DAT_000444c8) + iVar7) == '\0') {
      uVar13 = DAT_000444cc;
    }
    else {
      uVar13 = DAT_000444c4;
    }
    drawSimpleText(iVar7 * 0x31 + *(int *)(iVar14 + DAT_000444d0),iVar19,0x3c,iVar15,5,1,uVar13);
    psVar9 = *(short **)(iVar14 + DAT_000444d4);
    sVar2 = *psVar9;
    iVar7 = *(int *)(iVar14 + DAT_000444d8);
    if (sVar2 == 0) {
      param0 = (char *)(iVar7 + *(short *)(iVar12 + *pcVar10 * 2) * 0xff);
    }
    else {
      psVar17 = *(short **)(iVar14 + DAT_000444dc);
      if (sVar2 == 1) {
        sVar2 = *(short *)(*(int *)(iVar14 + DAT_000444e0) + *psVar17 * 8 + 6);
      }
      else {
        sVar2 = *(short *)(*(int *)(iVar14 + DAT_000444e4) + *psVar17 * 6 + 4);
      }
      psVar8 = *(short **)(iVar14 + DAT_000444e8);
      param0 = *(char **)(iVar14 + DAT_000444ec);
      if ((int)*psVar8 < (int)sVar2) {
        pcVar5 = (char *)getLocalizedString(iVar7 + *(short *)(iVar12 + *pcVar10 * 2) * 0xff);
        if (*psVar9 == 1) {
          iVar12 = *(short *)(*(int *)(iVar14 + DAT_000444e0) + *psVar17 * 8 + 2) * 0x39 +
                   *(int *)(iVar14 + DAT_000444f8);
        }
        else {
          iVar12 = *(short *)(*(int *)(iVar14 + DAT_000444e4) + *psVar17 * 6 + 2) * 0x2d +
                   *(int *)(iVar14 + DAT_000444fc);
        }
        pcVar6 = (char *)getLocalizedString(iVar12);
        sprintf(param0,(char *)(DAT_00044500 + 0x44438),pcVar5,pcVar6,(int)*psVar8,(int)sVar2);
      }
      else {
        pcVar5 = (char *)getLocalizedString(iVar7 + *(short *)(iVar12 + *pcVar10 * 2) * 0xff);
        pcVar6 = (char *)getLocalizedString(DAT_000444f0 + 0x443ba);
        sprintf(param0,(char *)(DAT_000444f4 + 0x443c6),pcVar5,pcVar6);
      }
    }
    drawSimpleText(param0,iVar19,100,iVar15,5,1,DAT_00044504);
  }
  iVar12 = sVar4 * -4 + 0x82;
  if (sVar4 == 0) {
    sVar4 = 1;
  }
  local_3c = (short *)iVar12;
  for (iVar19 = 0; iVar15 = *(int *)(iVar14 + DAT_00044598), (short)iVar19 < sVar4;
      iVar19 = iVar19 + 1) {
    iVar7 = __divsi3((int)*pcVar10,6);
    if (iVar7 == iVar19) {
      uVar13 = *(undefined4 *)(iVar15 + 0x10);
      uVar20 = 0;
      psVar9 = (short *)(iVar12 + iVar19 * 10);
    }
    else {
      uVar13 = *(undefined4 *)(iVar15 + 0x10);
      uVar20 = 6;
      psVar9 = local_3c;
    }
    GRP_DrawSubImage(psVar9,DAT_00044594,6,6,uVar13,uVar20,0,0,1);
    local_3c = (short *)((int)local_3c + 10);
  }
  GRP_DrawImage(*(undefined4 *)(iVar15 + 0x98),0x1e,0x11e,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar15 + 0x9c),0xeb,0x11e,4,1);
  return;
}

