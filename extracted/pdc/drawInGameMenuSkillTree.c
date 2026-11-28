// drawInGameMenuSkillTree @ 000433f8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void drawInGameMenuSkillTree(void)

{
  byte bVar1;
  undefined1 *puVar2;
  char *param1;
  char *pcVar3;
  byte *pbVar4;
  undefined4 uVar5;
  short sVar6;
  int *piVar7;
  undefined4 uVar8;
  char *__s;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  int *piVar19;
  int *piVar20;
  int local_6c;
  int local_64;
  char local_48 [4];
  undefined4 local_44;
  char local_38 [4];
  undefined4 local_34;
  char local_28 [4];
  char local_24 [16];
  
  iVar16 = DAT_00043704 + 0x43404;
  piVar19 = *(int **)(iVar16 + DAT_00043708);
  iVar11 = *piVar19;
  piVar7 = *(int **)(iVar16 + DAT_0004370c);
  iVar17 = 0;
  iVar12 = *piVar7;
  memset(local_48,0,0x30);
  local_48[0] = s_BladActive_00043710[0];
  local_48[1] = s_BladActive_00043710[1];
  local_48[2] = s_BladActive_00043710[2];
  local_48[3] = s_BladActive_00043710[3];
  local_44 = 0x65;
  local_38[0] = s_BladActive_00043710[4];
  local_38[1] = s_BladActive_00043710[5];
  local_38[2] = s_BladActive_00043710[6];
  local_38[3] = s_BladActive_00043710[7];
  local_34 = ram0x00043718;
  local_28[0] = s_Passive_0004371c[0];
  local_28[1] = s_Passive_0004371c[1];
  local_28[2] = s_Passive_0004371c[2];
  local_28[3] = s_Passive_0004371c[3];
  local_24[0] = s_Passive_0004371c[4];
  local_24[1] = s_Passive_0004371c[5];
  local_24[2] = s_Passive_0004371c[6];
  local_24[3] = s_Passive_0004371c[7];
  drawGameUIBox(0,0,iVar11,iVar12,0,2);
  drawGameUIWidthBox(4,4,0x44,0,0x11);
  GRP_SetColor(DAT_00043724);
  GL_SetFontType(2);
  drawThickString(DAT_00043728 + 0x4346e,0x22,0xe,4);
  GL_SetFontType(1);
  iVar11 = 0x18;
  do {
    drawGameUIWidthBox(iVar11,0x1e,0x40,0,0x10);
    pcVar3 = *(char **)(iVar16 + DAT_0004372c);
    if ((char)iVar17 == *pcVar3) {
      uVar5 = DAT_00043730;
    }
    else {
      uVar5 = DAT_00043734;
    }
    GRP_SetColor(uVar5);
    iVar12 = iVar17 * 0x10;
    iVar17 = iVar17 + 1;
    GL_DrawString(local_48 + iVar12,iVar11 + 0x20,0x29,4);
    iVar11 = iVar11 + 0x45;
  } while (iVar17 != 3);
  piVar20 = *(int **)(iVar16 + DAT_00043738);
  iVar11 = *piVar20;
  GRP_SetColor(DAT_0004373c);
  GRP_FillBox(iVar11 + 10,0x28,(*piVar19 >> 1) + -0x14,*piVar7 + -0x41,0,2);
  drawCancelButton();
  pbVar4 = *(byte **)(iVar16 + DAT_00043740);
  if (*pcVar3 == '\0') {
    iVar12 = 0x4e;
    local_64 = DAT_00043744;
    local_6c = 0x4c;
    iVar11 = 0;
    do {
      GRP_SetColor(DAT_00043748);
      GRP_FillBox(0x14,iVar12 + -3,0xdc,0x15,0,2);
      iVar17 = (int)(char)iVar11;
      if ((char)*pbVar4 == iVar17) {
        GRP_SetColor(DAT_0004374c);
        GRP_FillBox(0x14,iVar12 + -3,0xdc,0x15,0,2);
      }
      iVar13 = *(int *)(iVar16 + DAT_00043750);
      uVar18 = (uint)*(byte *)(iVar13 + iVar11);
      iVar15 = *(int *)(iVar16 + DAT_00043754);
      iVar14 = *(int *)(iVar16 + DAT_00043758);
      if ((int)(uVar18 * 0x1000000) < 0) {
        GRP_DrawImage(*(undefined4 *)(iVar15 + 0xcc),0x19,local_6c,0,0);
        GRP_SetColor(DAT_0004375c);
        pcVar3 = (char *)(iVar14 + iVar11 * 0x40);
LAB_00043632:
        uVar5 = 0x8c;
        uVar8 = 1;
      }
      else {
        if (**(char **)(iVar16 + DAT_00043760) == iVar17) {
          GRP_DrawSubImage(5,iVar12,0x10,0x10,*(undefined4 *)(iVar15 + 0xe8),0,0,0,1);
          uVar5 = DAT_00043764;
        }
        else if (uVar18 == 0) {
          uVar5 = DAT_0004375c;
        }
        else {
          uVar5 = DAT_00043768;
        }
        GRP_SetColor(uVar5);
        GRP_DrawImage(*(undefined4 *)(iVar15 + 0x8c),0x16,iVar12 + -5,0,0);
        GRP_DrawSubImage(0x19,local_6c,0x12,0x12,
                         *(undefined4 *)
                          (*(short *)(*(int *)(iVar16 + DAT_0004376c) + 0x1a) * 4 +
                          *(int *)(iVar16 + DAT_00043770)),local_64,0,0,0);
        iVar15 = getBladeDataValue(iVar17,9);
        iVar10 = iVar11 * 0x40;
        pcVar3 = *(char **)(iVar16 + DAT_00043774);
        if (iVar15 < 1) {
          strcpy(pcVar3,(char *)(iVar14 + iVar10));
          goto LAB_00043632;
        }
        if (**(char **)(iVar16 + DAT_00043778) == '\x02') {
          GL_DrawString(iVar14 + iVar10,0xb4,iVar12);
          iVar17 = getBladeDataValue(iVar17,9);
          sprintf(pcVar3,(char *)(DAT_0004377c + 0x43662),iVar17);
          uVar5 = 0xbe;
        }
        else {
          GL_DrawString(iVar14 + iVar10,0x96,iVar12,2);
          iVar17 = getBladeDataValue(iVar17,9);
          sprintf(pcVar3,(char *)(DAT_00043780 + 0x4368a),iVar17);
          uVar5 = 0xa0;
        }
        uVar8 = 0;
      }
      GL_DrawString(pcVar3,uVar5,iVar12,uVar8);
      iVar11 = iVar11 + 1;
      iVar12 = iVar12 + 0x25;
      local_6c = local_6c + 0x25;
      local_64 = local_64 + 0x12;
      if (iVar11 == 6) {
        iVar11 = *piVar20 + (*piVar20 >> 1);
        bVar1 = *(byte *)(iVar13 + (char)*pbVar4);
        if ((int)((uint)bVar1 << 0x18) < 0) {
          iVar12 = DAT_00043788 + 0x436da;
        }
        else {
          if (bVar1 != 0) {
            **(undefined1 **)(iVar16 + DAT_00043794) = 3;
            drawBladeSimpleInfo(bVar1,iVar11);
            return;
          }
          iVar12 = DAT_0004378c + 0x436e4;
        }
        drawSimpleText(iVar12,iVar11,**(int **)(iVar16 + DAT_00043784) + -0x28,
                       (*piVar19 >> 1) + -0x50,5,1,DAT_00043790);
        return;
      }
    } while( true );
  }
  GL_SetFontType(0);
  GRP_SetColor(DAT_00043b0c);
  GRP_FillBox(0x7d,0x37,0x72,0xe,0,1);
  GRP_SetColor(DAT_00043b10);
  GL_DrawString(DAT_00043b14 + 0x437c8,0x8d,0x38,0);
  GRP_SetColor(DAT_00043b18);
  __s = *(char **)(iVar16 + DAT_00043b1c);
  piVar7 = *(int **)(iVar16 + DAT_00043b24);
  sprintf(__s,(char *)(DAT_00043b20 + 0x437da),*(undefined4 *)(*piVar7 + 0xc4));
  GL_DrawString(__s,0xeb,0x38,2);
  GRP_SetColor(DAT_00043b28);
  GRP_FillBox(0x7f,0x39,10,10,0,1);
  GRP_SetColor(DAT_00043b2c);
  GRP_FillBox(0x80,0x3a,8,8,0,0);
  GRP_SetColor(DAT_00043b30);
  GRP_FillBox(0x83,0x3a,2,8,0,0);
  GRP_FillBox(0x80,0x3d,8,2,0,0);
  drawGameUIBox(0x14,0x50,0x5f,100,0,3);
  drawGameUIBox(0x88,0x50,0x5f,100,0,3);
  drawGameUIBox(0x14,0xc4,0x5f,100,0,3);
  uVar18 = 0;
  drawGameUIBox(0x88,0xc4,0x5f,100,0,3);
  sVar6 = 0;
  do {
    if (*pcVar3 == '\x01') {
      iVar11 = DAT_00043b34;
LAB_000438a6:
      sVar6 = (short)*(char *)(*(int *)(iVar16 + iVar11) +
                               **(char **)(iVar16 + DAT_00043b3c) * 4 +
                               ((int)(uVar18 << 0x18) >> 0x1a) * 0xc + (uVar18 & 3));
    }
    else if (*pcVar3 == '\x02') {
      iVar11 = DAT_00043b38;
      goto LAB_000438a6;
    }
    uVar9 = uVar18 & 3;
    if (uVar9 < 2) {
      iVar11 = uVar9 * 0x2d + 0x24;
    }
    else {
      iVar11 = (uVar9 - 2) * 0x2d + 0x97;
    }
    iVar17 = (int)(uVar18 << 0x18) >> 0x18;
    iVar12 = (int)(uVar18 << 0x18) >> 0x1a;
    if (iVar17 < 8) {
      iVar12 = iVar12 * 0x25 + 0x67;
    }
    else {
      iVar12 = (iVar12 + -2) * 0x25 + 0xd9;
    }
    iVar13 = iVar11 + 9;
    iVar14 = iVar12 + 9;
    iVar15 = (int)sVar6;
    if ((char)*pbVar4 == iVar17) {
      drawGameUIActiveBox(iVar13,iVar14,0x22,0x22,4,0xc);
      GRP_DrawImage(*(undefined4 *)(*(int *)(iVar16 + DAT_00043b40) + 0x18),iVar11 + 0x16,
                    iVar12 + 0x11,0,0);
      if (-1 < iVar15) {
        if (**(int **)(iVar16 + DAT_00043b44) != 1) {
          strcpy(__s,(char *)(iVar15 * 0x27 + *(int *)(iVar16 + DAT_00043b48)));
          iVar17 = getImageStringLength(__s);
          piVar19 = *(int **)(iVar16 + DAT_00043b4c);
          *piVar19 = iVar17;
          GRP_SetColor(0);
          GRP_SetAlpha(100);
          iVar17 = *piVar19;
          GRP_FillBox(((iVar11 + 0xd) - (iVar17 >> 1)) + -2,iVar12 + -0x11,iVar17 + 4,0x10,0,1);
          GRP_SetColor(DAT_00043b50);
          GL_DrawString(__s,iVar11 + 0xd,iVar12 + -0xf,1);
        }
LAB_000439dc:
        GRP_SetScale(3);
        iVar10 = *(int *)(iVar16 + DAT_00043b5c) + iVar15 * 0x1a;
        GRP_DrawSubImageEX(iVar13,iVar14,0x12,0x12,
                           *(undefined4 *)
                            (*(short *)(iVar15 * 0x1a + *(int *)(iVar16 + DAT_00043b5c)) * 4 +
                            *(int *)(iVar16 + DAT_00043b58)),*(short *)(iVar10 + 2) * 0x12,0,4,0,0);
        iVar17 = *(int *)(iVar16 + DAT_00043b60);
        if ((*(short *)(*piVar7 + 0x90) < *(short *)(iVar10 + 0x12)) ||
           ((-1 < *(short *)(iVar10 + 0x16) &&
            ((int)*(char *)(iVar17 + *(short *)(iVar10 + 0x14)) < (int)*(short *)(iVar10 + 0x16)))))
        {
          GRP_SetColor(0);
          GRP_SetAlpha(0x96);
          GRP_FillBox(iVar13,iVar14,0x18,0x18,4,0);
        }
        GRP_SetColor(DAT_00043b64);
        if (*(char *)(iVar17 + iVar15) < '\n') {
          iVar13 = iVar11 + 0x18;
          uVar5 = 7;
        }
        else {
          iVar13 = iVar11 + 0x1e;
          uVar5 = 0xd;
        }
        GRP_FillBox(iVar13,iVar12 + 0xc,uVar5,0xb,2,0);
        iVar13 = *(int *)(iVar16 + DAT_00043b68);
        if (*(char *)(iVar13 + iVar15) < '\x01') {
          sprintf(__s,(char *)(DAT_00043c34 + 0x43b7e),(int)*(char *)(iVar17 + iVar15));
        }
        else {
          if (*(char *)(iVar17 + iVar15) < '\n') {
            GRP_SetColor(DAT_00043b64);
            GRP_FillBox(iVar11 + 0x24,iVar12 + 0xc,0x12,0xb,2,0);
            param1 = (char *)(DAT_00043b6c + 0x43ade);
          }
          else {
            GRP_SetColor(DAT_00043b64);
            GRP_FillBox(iVar11 + 0x2a,iVar12 + 0xc,0x18,0xb,2,0);
            param1 = (char *)(DAT_00043b70 + 0x43afe);
          }
          sprintf(__s,param1,(int)*(char *)(iVar17 + iVar15),(int)*(char *)(iVar13 + iVar15));
        }
        GRP_SetColor(DAT_00043c38);
        GL_DrawString(__s,iVar11 + 0x12,iVar12 + 0xb,0);
      }
    }
    else if (-1 < iVar15) {
      GRP_SetScale(3);
      GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar16 + DAT_00043b54) + 0x8c),iVar13,iVar14,4,0,0);
      goto LAB_000439dc;
    }
    uVar18 = uVar18 + 1 & 0xff;
  } while (uVar18 != 0x10);
  if (*pcVar3 == '\x01') {
    puVar2 = *(undefined1 **)(iVar16 + DAT_00043c3c);
    bVar1 = *pbVar4;
    iVar11 = DAT_00043c40;
  }
  else {
    if (*pcVar3 != '\x02') goto LAB_00043c04;
    puVar2 = *(undefined1 **)(iVar16 + DAT_00043c3c);
    bVar1 = *pbVar4;
    iVar11 = DAT_00043c44;
  }
  uVar18 = DAT_00043c4c & (int)(char)bVar1;
  if ((int)uVar18 < 0) {
    uVar18 = (uVar18 - 1 | 0xfffffffc) + 1;
  }
  *puVar2 = *(undefined1 *)
             (*(int *)(iVar16 + iVar11) +
              **(char **)(iVar16 + DAT_00043c48) * 4 +
              ((int)(((uint)((int)((uint)bVar1 << 0x18) >> 0x1f) >> 0x1e) + (int)(char)bVar1) >> 2)
              * 0xc + (int)(char)uVar18);
LAB_00043c04:
  if ((**(int **)(iVar16 + DAT_00043c50) == 1) &&
     (pbVar4 = *(byte **)(iVar16 + DAT_00043c3c), *pbVar4 < 0x80)) {
    iVar11 = *piVar20;
    GL_SetFontType();
    drawSkillSimpleInfo(iVar11 + 10,0x1e,(int)(char)*pbVar4);
  }
  return;
}

