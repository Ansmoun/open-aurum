// drawWarStat @ 0005bfd4

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005c066) */
/* WARNING: Removing unreachable block (ram,0x0005c066) */

void drawWarStat(void)

{
  char cVar1;
  undefined4 uVar2;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int extraout_r1_02;
  int extraout_r1_03;
  int extraout_r1_04;
  int *piVar3;
  char *param2;
  short *psVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  short *psVar8;
  short sVar9;
  undefined4 uVar10;
  int iVar11;
  undefined4 *puVar12;
  int iVar13;
  int iVar14;
  short sVar15;
  int iVar16;
  int iVar17;
  char *local_38;
  int *local_34;
  
  iVar13 = DAT_0005c28c + 0x5bfe0;
  if (((-1 < **(char **)(iVar13 + DAT_0005c290)) &&
      (iVar14 = **(char **)(iVar13 + DAT_0005c290) * 0x1e0 + *(int *)(iVar13 + DAT_0005c294),
      *(char *)(iVar14 + 0x96) != '\x04')) && (-1 < *(short *)(iVar14 + 2))) {
    iVar5 = **(int **)(iVar13 + DAT_0005c298);
    GRP_SetColor(DAT_0005c29c);
    GRP_DrawBox(iVar5 + -0x87,0x34,0x87,0x19,0,2);
    GRP_SetAlpha(0x96);
    GRP_SetColor(DAT_0005c2a0);
    GRP_FillBox(iVar5 + -0x86,0x35,0x85,0x17,0,1);
    cVar1 = *(char *)(iVar14 + 0x82);
    if (cVar1 == '\0') {
      if (*(char *)(iVar14 + 0x6c) == '\0') {
        uVar10 = DAT_0005c2b8;
      }
      else {
        uVar10 = DAT_0005c2b4;
      }
      GRP_SetColor(uVar10);
    }
    else if ((int)cVar1 - 1U < 4) {
                    /* WARNING: Could not recover jumptable at 0x0005c066. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_0005c066::switchdataD_0005c06a + (uint)*(byte *)(cVar1 + 0x5c069) * 2))();
      return;
    }
    GL_SetFontType(0);
    GL_DrawString(*(short *)(iVar14 + 2) * 0x39 + *(int *)(iVar13 + DAT_0005c2bc),iVar5 + -0x44,0x36
                  ,1);
    GRP_SetColor(DAT_0005c2c0);
    GRP_DrawImage(*(undefined4 *)(*(int *)(iVar13 + DAT_0005c2c4) + 0x3c),iVar5 + -0x83,0x46,0,0);
    GRP_SetColor(DAT_0005c2b8);
    pcVar6 = *(char **)(iVar13 + DAT_0005c2c8);
    sprintf(pcVar6,(char *)(DAT_0005c2cc + 0x5c0de),(int)*(short *)(iVar14 + 0x90));
    GL_DrawString(pcVar6,iVar5 + -0x78,0x40,0);
    GL_SetFontType(1);
    GRP_SetColor(0);
    GRP_FillBox(iVar5 + -0x5f,0x45,0x5a,3,0,0);
    GRP_SetColor(DAT_0005c2d0);
    uVar10 = __divsi3(*(int *)(iVar14 + 0x1c) * 0x59,*(undefined4 *)(iVar14 + 0x20));
    GRP_FillBox(iVar5 + -0x5e,0x46,uVar10,1,0,0);
  }
  piVar3 = *(int **)(iVar13 + DAT_0005c2d4);
  iVar14 = *piVar3;
  psVar4 = *(short **)(iVar13 + DAT_0005c2d8);
  if (*psVar4 != 1) {
    GRP_SetAlpha(200);
    iVar5 = *(int *)(iVar13 + DAT_0005c2c4);
    GRP_DrawImage(*(undefined4 *)(iVar5 + 0x100),2,2,0,0);
    GRP_SetAlpha(0x7d);
    GRP_SetColor(0);
    GRP_FillBox(2,0x1e,0x32,0xe,0,1);
    GL_SetFontType(0);
    GRP_SetColor(DAT_0005c2dc);
    pcVar6 = *(char **)(iVar13 + DAT_0005c2c8);
    sprintf(pcVar6,(char *)(DAT_0005c2e0 + 0x5c1a8),(int)*(short *)(iVar14 + 0x90));
    GL_DrawString(pcVar6,0x1b,0x1f,1);
    GL_SetFontType(1);
    if (0 < *(int *)(iVar14 + 0x1c)) {
      iVar11 = __divsi3(*(int *)(iVar14 + 0x1c) * 0x83,*(undefined4 *)(iVar14 + 0x20));
      GRP_DrawSubImage(0x1f,5,iVar11 + 2,6,*(undefined4 *)(iVar5 + 0x104),0x83 - iVar11,0,0,0);
    }
    if (0 < *(int *)(iVar14 + 0x24)) {
      iVar11 = __divsi3(*(int *)(iVar14 + 0x24) * 0x7b,*(undefined4 *)(iVar14 + 0x28));
      GRP_DrawSubImage(0x1f,0xe,iVar11 + 2,5,*(undefined4 *)(iVar5 + 0x104),0x7b - iVar11,6,0,0);
    }
    if (0 < *(int *)(iVar14 + 0x1c)) {
      iVar11 = __divsi3(*(int *)(iVar14 + 0x88) * 0x7b,*(undefined4 *)(iVar14 + 0x8c));
      GRP_DrawSubImage(0x1f,0x16,iVar11 + 2,5,*(undefined4 *)(iVar5 + 0x104),0x7b - iVar11,0xb,0,0);
    }
    iVar11 = __divsi3(*(int *)(iVar14 + 0x1c) * 100,*(undefined4 *)(iVar14 + 0x20));
    if (iVar11 < 0x1e) {
      GRP_SetColor(DAT_0005c2e4);
      __aeabi_idivmod(**(undefined4 **)(iVar13 + DAT_0005c2e8),0xc);
      if (extraout_r1 < 6) {
        iVar11 = extraout_r1 * 0x14;
      }
      else {
        iVar11 = extraout_r1 * -0x14 + 0xf0;
      }
      GRP_SetAlpha(iVar11);
      GRP_DrawImageEX(*(undefined4 *)(iVar5 + 0x100),2,2,0,1,0);
    }
    if ((0 < *(int *)(*piVar3 + 0xc0)) &&
       (__aeabi_idivmod(**(undefined4 **)(iVar13 + DAT_0005c57c),6), extraout_r1_00 < 3)) {
      GRP_DrawSubImage(0x3e,0x1f,8,8,*(undefined4 *)(iVar5 + 0xfc),0x1e,0,0,0);
    }
    if ((0 < *(int *)(*piVar3 + 0xc4)) &&
       (__aeabi_idivmod(**(undefined4 **)(iVar13 + DAT_0005c57c),6), extraout_r1_01 < 3)) {
      GRP_DrawSubImage(0x52,0x1f,8,8,*(undefined4 *)(iVar5 + 0xfc),0x1e,8,0,0);
    }
  }
  iVar5 = *(int *)(iVar13 + DAT_0005c580);
  if (*(short *)(*psVar4 * 0x24 + iVar5) == 6) {
    uVar10 = **(undefined4 **)(iVar13 + DAT_0005c584);
    GRP_SetAlpha(0x99);
    iVar16 = (int)(short)((short)uVar10 + -0x104);
    GRP_SetColor(0);
    iVar11 = iVar16 + -3;
    GRP_FillBox(iVar11,2,0x89,0xc,0,2);
    GRP_SetColor(DAT_0005c588);
    GRP_DrawBox(iVar11,2,0x89,0xc,0,2);
    GRP_SetColor(DAT_0005c58c);
    iVar11 = __divsi3(*(int *)(piVar3[0x50] + 0x1c) * 0x83,*(undefined4 *)(piVar3[0x50] + 0x20));
    GRP_DrawSubImageEX(iVar16,5,iVar11 + 2,6,
                       *(undefined4 *)(*(int *)(iVar13 + DAT_0005c590) + 0x104),0x83 - iVar11,0,0,1,
                       0);
  }
  iVar11 = getDrawEventTime();
  if (iVar11 != 0) {
    iVar11 = getEventPlayTime();
    uVar10 = __divsi3(iVar11,0x3c);
    __aeabi_idivmod(iVar11,0x3c);
    if (DAT_0005c598 < **(int **)(iVar13 + DAT_0005c584)) {
      sVar9 = (short)**(undefined4 **)(iVar13 + DAT_0005c594) + -0xf;
      sVar15 = 0x14;
    }
    else {
      sVar9 = 0x25;
      sVar15 = 3;
    }
    iVar17 = (int)sVar15;
    __aeabi_idivmod(**(undefined4 **)(iVar13 + DAT_0005c57c),10);
    iVar16 = (int)sVar9;
    if (extraout_r1_03 < 8) {
      GRP_DrawImage(*(undefined4 *)(*(int *)(iVar13 + DAT_0005c590) + 0x108),iVar17,iVar16,0,0);
    }
    GRP_SetColor(0);
    GRP_SetAlpha(0x96);
    GRP_FillBox(iVar17 + 0x1e,iVar16 + 4,0xb6,4,0,0);
    GRP_SetColor(DAT_0005c59c);
    uVar2 = getEventTotalPlayTime();
    uVar2 = __divsi3(iVar11 * 0xb4,uVar2);
    GRP_FillBox(iVar17 + 0x1e,iVar16 + 5,uVar2,2,0,0);
    GRP_SetColor(0);
    GRP_FillBox(iVar17 + 0xd4,iVar16,0x28,0xc,0,1);
    GRP_SetColor(DAT_0005c5a0);
    pcVar6 = *(char **)(iVar13 + DAT_0005c5a4);
    if (extraout_r1_02 < 10) {
      pcVar7 = (char *)(DAT_0005c5a8 + 0x5c51a);
    }
    else {
      pcVar7 = (char *)(DAT_0005c5ac + 0x5c524);
    }
    sprintf(pcVar6,pcVar7,uVar10,extraout_r1_02);
    GL_SetFontType(0);
    GL_DrawString(pcVar6,iVar17 + 0xe8,iVar16,1);
    GL_SetFontType(1);
  }
  piVar3 = *(int **)(iVar13 + DAT_0005c5b0);
  if ((0 < *piVar3) && (*(short *)(iVar5 + *psVar4 * 0x24) == 0)) {
    if (DAT_0005c598 < **(int **)(iVar13 + DAT_0005c584)) {
      sVar9 = (short)**(undefined4 **)(iVar13 + DAT_0005c594) + -0xf;
      sVar15 = 0x14;
    }
    else {
      sVar9 = 0x25;
      sVar15 = 3;
    }
    __aeabi_idivmod(**(undefined4 **)(iVar13 + DAT_0005c818),10);
    iVar5 = (int)sVar9;
    if (extraout_r1_04 < 8) {
      GRP_DrawImage(*(undefined4 *)(*(int *)(iVar13 + DAT_0005c81c) + 0x108),(int)sVar15,iVar5,0,0);
    }
    GRP_SetColor(0);
    iVar11 = sVar15 + 0x1e;
    GRP_SetAlpha(0x96);
    GRP_FillBox(iVar11,iVar5 + 4,0xb6,4,0,0);
    GRP_SetColor(DAT_0005c820);
    uVar10 = __divsi3(*piVar3 * 0xb4,**(undefined4 **)(iVar13 + DAT_0005c824));
    GRP_FillBox(iVar11,iVar5 + 5,uVar10,2,0,0);
  }
  if ((**(int **)(iVar13 + DAT_0005c828) != 0) && (**(char **)(iVar13 + DAT_0005c82c) == '\x01')) {
    drawDetailMiniMap(**(int **)(iVar13 + DAT_0005c830) + -0x30,3,0);
  }
  if ((0x7f < **(byte **)(iVar13 + DAT_0005c834)) || (**(char **)(iVar13 + DAT_0005c838) == '\0')) {
    drawQuickSlot(0,0);
    iVar5 = 0x2e;
    iVar11 = 0;
    local_34 = *(int **)(iVar13 + DAT_0005c83c);
    pcVar6 = *(char **)(iVar13 + DAT_0005c840);
    local_38 = pcVar6;
    do {
      iVar16 = *local_34;
      local_34 = local_34 + 1;
      if ((iVar16 < 0x1e) && (*local_38 != '\0')) {
        GRP_SetColor(DAT_0005c844);
        pcVar7 = pcVar6 + iVar11 * 0x32;
        iVar16 = getImageStringLength(pcVar7);
        GRP_DrawBox(1,iVar5,iVar16 + 10,0x14,0,2);
        GRP_SetAlpha(0x96);
        GRP_SetColor(DAT_0005c848);
        GRP_FillBox(2,iVar5 + 1,iVar16 + 8,0x12,0,1);
        GRP_SetColor(*(undefined4 *)(*(int *)(iVar13 + DAT_0005c84c) + iVar11 * 4));
        GL_DrawString(pcVar7,6,iVar5 + 4,0);
      }
      iVar11 = iVar11 + 1;
      iVar5 = iVar5 + 0x14;
      local_38 = local_38 + 0x32;
    } while (iVar11 != 3);
  }
  drawSimpleInfoAni();
  psVar4 = *(short **)(iVar13 + DAT_0005c850);
  if (0 < *psVar4) {
    puVar12 = *(undefined4 **)(iVar13 + DAT_0005c858);
    iVar5 = (**(int **)(iVar13 + DAT_0005c854) + -0x6e) * 0x10000 >> 0x10;
    drawGameUIBox(*puVar12,iVar5,0xf0,100,1,0);
    GRP_SetColor(DAT_0005c85c);
    GL_SetFontType(3);
    pcVar6 = *(char **)(iVar13 + DAT_0005c860);
    psVar8 = *(short **)(iVar13 + DAT_0005c868);
    sprintf(pcVar6,(char *)(DAT_0005c864 + 0x5c75a),(int)*psVar8);
    GL_DrawString(pcVar6,*puVar12,iVar5 + 0x14,1);
    GL_SetFontType(2);
    sprintf(pcVar6,(char *)(DAT_0005c870 + 0x5c788),
            (int)**(short **)(iVar13 + DAT_0005c86c) - (int)*psVar8);
    GL_DrawString(pcVar6,*puVar12,iVar5 + 0x3c,1);
    GL_SetFontType(1);
    *psVar4 = *psVar4 + -1;
  }
  psVar4 = *(short **)(iVar13 + DAT_0005c878);
  iVar5 = (int)**(char **)(iVar13 + DAT_0005c874);
  if (0 < iVar5) {
    iVar11 = (int)*(short *)(iVar14 + 0x92) -
             (int)*(short *)(*(int *)(iVar13 + DAT_0005c87c) + DAT_0005c880);
    iVar16 = (int)*(short *)(iVar14 + 0x94) -
             (int)*(short *)(*(int *)(iVar13 + DAT_0005c87c) + DAT_0005c884);
    iVar17 = *(int *)(iVar13 + DAT_0005c81c);
    if (iVar5 < 8) {
      GRP_SetAlpha(iVar5 * 0x1e);
      GRP_DrawImageEX(*(undefined4 *)(iVar17 + 0x38),iVar11,iVar16 + *psVar4 + -0x44,1,0,1);
    }
    else {
      GRP_DrawImage(*(undefined4 *)(iVar17 + 0x38),iVar11,iVar16 + -0x3c,1,1);
    }
  }
  if (0 < *psVar4) {
    iVar5 = (int)*(short *)(iVar14 + 0x92) -
            (int)*(short *)(*(int *)(iVar13 + DAT_0005cb8c) + DAT_0005cb90);
    iVar11 = (int)*(short *)(iVar14 + 0x94) -
             (int)*(short *)(*(int *)(iVar13 + DAT_0005cb8c) + DAT_0005cb94);
    GRP_SetColor(DAT_0005cb98);
    if (0xd < *psVar4) {
      GRP_SetAlpha(*psVar4 * 0x28 + DAT_0005cb9c);
      GRP_FillBox(0,0,**(undefined4 **)(iVar13 + DAT_0005cba0),
                  **(undefined4 **)(iVar13 + DAT_0005cba4),0,0);
    }
    if ((ushort)(*psVar4 - 0xfU) < 3) {
      GRP_SetAlpha(200);
      GRP_FillBox((iVar5 + -0xe) - (*psVar4 + -0xd >> 1),0,*psVar4 + -0xd,iVar11 + 2,0,0);
    }
    if ((ushort)(*psVar4 - 0xbU) < 4) {
      GRP_SetAlpha(200);
      GRP_FillBox((iVar5 + 0xb) - (*psVar4 + -9 >> 1),0,*psVar4 + -9,iVar11 + -8,0,0);
    }
    if ((ushort)(*psVar4 - 9U) < 3) {
      GRP_SetAlpha(200);
      GRP_FillBox(iVar5 - (*psVar4 + -7 >> 1),0,*psVar4 + -7,iVar11 + 0xc,0,0);
    }
    iVar16 = (int)*psVar4;
    if (iVar16 < 0xd) {
      if (iVar16 < 9) {
        GRP_SetScale(5);
        iVar16 = *psVar4 * 0x1e;
        goto LAB_0005c9ba;
      }
      GRP_SetScale(5);
    }
    else {
      GRP_SetScale(0xc - iVar16);
      iVar16 = *psVar4 * -0x1e + 0x21c;
LAB_0005c9ba:
      GRP_SetAlpha(iVar16);
    }
    iVar16 = *(int *)(iVar13 + DAT_0005cba8);
    GRP_DrawImageEX(*(undefined4 *)(iVar16 + 0x38),iVar5,iVar11 + *psVar4 + -0x4e,1,0,1);
    if (0xc < *psVar4) {
      GRP_SetAlpha(*psVar4 * -0x1e + 0x21c);
    }
    GRP_DrawImageEX(*(undefined4 *)(iVar16 + 0x18),**(undefined4 **)(iVar13 + DAT_0005cbac),0x1e,1,7
                    ,1);
  }
  drawHeroBuffIcon(iVar14);
  psVar4 = *(short **)(iVar13 + DAT_0005cbb0);
  if (*psVar4 < 1) {
    if (**(char **)(iVar13 + DAT_0005cbe4) == '\x19') {
      psVar4 = *(short **)(iVar13 + DAT_0005cbb4);
      sVar9 = *psVar4;
      if (sVar9 != 0) {
        if (sVar9 == 1) {
          iVar14 = **(short **)(iVar13 + DAT_0005cbc0) * 8;
          if (*(short *)(*(int *)(iVar13 + DAT_0005cbbc) + iVar14 + 6) <=
              **(short **)(iVar13 + DAT_0005cbc8)) {
            uVar10 = *(undefined4 *)(iVar13 + DAT_0005cb8c);
            sVar9 = *(short *)(iVar14 + *(int *)(iVar13 + DAT_0005cbbc));
LAB_0005cc16:
            putEvent(uVar10,2,0xf,3,(int)sVar9);
            *psVar4 = 0;
          }
        }
        else if (sVar9 == 2) {
          iVar14 = **(short **)(iVar13 + DAT_0005cd14) * 6;
          if (*(short *)(*(int *)(iVar13 + DAT_0005cd1c) + iVar14 + 4) <=
              **(short **)(iVar13 + DAT_0005cd18)) {
            sVar9 = *(short *)(iVar14 + *(int *)(iVar13 + DAT_0005cd1c));
            uVar10 = *(undefined4 *)(iVar13 + DAT_0005cd20);
            goto LAB_0005cc16;
          }
        }
      }
    }
  }
  else {
    GRP_SetColor(0);
    iVar5 = (int)*psVar4;
    iVar14 = 0x78;
    if (iVar5 < 6) {
      iVar14 = (6 - iVar5) * -0x10 + 0x78;
    }
    GRP_SetAlpha(iVar14);
    GRP_FillBox(0,0x3c,**(undefined4 **)(iVar13 + DAT_0005cba0),0xf,0,0);
    pcVar6 = *(char **)(iVar13 + DAT_0005cbb8);
    if (**(short **)(iVar13 + DAT_0005cbb4) == 1) {
      iVar14 = *(int *)(iVar13 + DAT_0005cbbc);
      psVar4 = *(short **)(iVar13 + DAT_0005cbc0);
      pcVar7 = (char *)getLocalizedString(*(short *)(iVar14 + *psVar4 * 8 + 2) * 0x39 +
                                          *(int *)(iVar13 + DAT_0005cbc4));
      psVar8 = *(short **)(iVar13 + DAT_0005cbc8);
      sprintf(pcVar6,(char *)(DAT_0005cbcc + 0x5ca8e),pcVar7,(int)*psVar8,
              (int)*(short *)(*psVar4 * 8 + iVar14 + 6));
      sVar9 = *psVar8;
      sVar15 = *(short *)(iVar14 + *psVar4 * 8 + 6);
LAB_0005cb20:
      if (sVar9 == sVar15) {
        uVar10 = DAT_0005cbdc;
      }
      else {
        uVar10 = DAT_0005cbe0;
      }
      GRP_SetColor(uVar10);
    }
    else if (**(short **)(iVar13 + DAT_0005cbb4) == 2) {
      iVar14 = *(int *)(iVar13 + DAT_0005cbd0);
      psVar8 = *(short **)(iVar13 + DAT_0005cbc0);
      pcVar7 = (char *)getLocalizedString(*(short *)(iVar14 + *psVar8 * 6 + 2) * 0x2d +
                                          *(int *)(iVar13 + DAT_0005cbd4));
      psVar4 = *(short **)(iVar13 + DAT_0005cbc8);
      sprintf(pcVar6,(char *)(DAT_0005cbd8 + 0x5caee),pcVar7,(int)*psVar4,
              (int)*(short *)(*psVar8 * 6 + iVar14 + 4));
      sVar15 = *(short *)(iVar14 + *psVar8 * 6 + 4);
      sVar9 = *psVar4;
      goto LAB_0005cb20;
    }
    GL_DrawString(pcVar6,**(undefined4 **)(iVar13 + DAT_0005cbac),0x3d,1);
  }
  pcVar6 = *(char **)(iVar13 + DAT_0005cd24);
  if (*pcVar6 < '\x01') {
    return;
  }
  GRP_SetColor(0);
  iVar14 = 0x78;
  iVar5 = (int)*pcVar6;
  if (iVar5 < 6) {
    iVar14 = (6 - iVar5) * -0x10 + 0x78;
  }
  GRP_SetAlpha(iVar14);
  piVar3 = *(int **)(iVar13 + DAT_0005cd28);
  GRP_FillBox(0,*piVar3 + -8,**(undefined4 **)(iVar13 + DAT_0005cd2c),0xf,0,0);
  if (**(short **)(iVar13 + DAT_0005cd30) == 1) {
    pcVar7 = (char *)(DAT_0005cd34 + 0x5cc7e);
    pcVar6 = *(char **)(iVar13 + DAT_0005cd38);
    iVar14 = *(int *)(iVar13 + DAT_0005cd3c) + **(short **)(iVar13 + DAT_0005cd14) * 8;
    sVar9 = *(short *)(iVar14 + 6);
    param2 = (char *)(*(short *)(iVar14 + 2) * 0x39 + *(int *)(iVar13 + DAT_0005cd40));
    sVar15 = **(short **)(iVar13 + DAT_0005cd18);
  }
  else {
    if (**(short **)(iVar13 + DAT_0005cd30) != 2) goto LAB_0005cce6;
    pcVar7 = (char *)(DAT_0005cd44 + 0x5ccb8);
    pcVar6 = *(char **)(iVar13 + DAT_0005cd38);
    iVar14 = *(int *)(iVar13 + DAT_0005cd1c) + **(short **)(iVar13 + DAT_0005cd14) * 6;
    sVar9 = *(short *)(iVar14 + 4);
    param2 = (char *)(*(short *)(iVar14 + 2) * 0x2d + *(int *)(iVar13 + DAT_0005cd48));
    sVar15 = **(short **)(iVar13 + DAT_0005cd18);
  }
  sprintf(pcVar6,pcVar7,param2,(int)sVar15,(int)sVar9);
LAB_0005cce6:
  GRP_SetColor(DAT_0005cd4c);
  GL_DrawString(**(short **)(iVar13 + DAT_0005cd50) * 0x31 + *(int *)(iVar13 + DAT_0005cd54),
                **(undefined4 **)(iVar13 + DAT_0005cd58),*piVar3 + -6,1);
  return;
}

