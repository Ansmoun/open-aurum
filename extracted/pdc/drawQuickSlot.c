// drawQuickSlot @ 0004ddf8

void drawQuickSlot(int param_1,int param_2)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  char cVar9;
  int iVar10;
  int iVar11;
  byte *pbVar12;
  undefined4 uVar13;
  int iVar14;
  int *piVar15;
  int *piVar16;
  int iVar17;
  undefined4 uVar18;
  int local_4c;
  int local_30;
  int local_2c;
  
  iVar4 = isThisTouchPhone();
  iVar5 = isPad();
  iVar14 = DAT_0004e114 + 0x4de12;
  if (iVar5 == 0) {
    piVar15 = *(int **)(iVar14 + DAT_0004e118);
    piVar16 = *(int **)(iVar14 + DAT_0004e11c);
    pcVar6 = *(char **)(iVar14 + DAT_0004e120);
    iVar5 = *(int *)(iVar14 + DAT_0004e124);
    GRP_DrawImage(*(undefined4 *)((0x15 - (uint)(*pcVar6 == '\0')) * 4 + iVar5),*piVar15 + -0xe3,
                  *piVar16 + -0x34,0,0);
    local_2c = -0x60;
    cVar9 = '\0';
    local_30 = 0;
    do {
      if (iVar4 == 0) {
        local_4c = (*piVar15 >> 1) + -0x13 + local_2c;
LAB_0004deaa:
        iVar17 = *piVar16 + -0x32;
      }
      else if (cVar9 == '\x02') {
        local_4c = *piVar15 + -0x69;
        iVar17 = *piVar16 + -0x93;
      }
      else if (cVar9 == '\x03') {
        local_4c = *piVar15 + -0x32;
        iVar17 = *piVar16 + -0xa8;
      }
      else {
        if (cVar9 != '\x01') {
          local_4c = *piVar15 + -0xa8;
          goto LAB_0004deaa;
        }
        local_4c = *piVar15 + -0x93;
        iVar17 = *piVar16 + -0x69;
      }
      cVar1 = *pcVar6;
      if (**(int **)(iVar14 + DAT_0004e128) == 0xd) {
        GRP_DrawImage(*(undefined4 *)(iVar5 + 0x80),local_4c,iVar17,0,1);
      }
      iVar10 = (int)(char)(cVar9 + cVar1 * '\x04');
      iVar11 = *(int *)(iVar14 + DAT_0004e12c);
      if (0 < *(short *)(iVar11 + iVar10 * 10 + 6)) {
        GRP_SetAlpha(0x96);
      }
      GRP_DrawImage(*(undefined4 *)(iVar5 + 0x80),local_4c,iVar17,0,1);
      iVar7 = iVar11 + iVar10 * 10;
      sVar3 = *(short *)(iVar7 + 2);
      if ((-1 < sVar3) && (cVar1 = *(char *)(iVar11 + iVar10 * 10), -1 < cVar1)) {
        if (cVar1 < '\x03') {
          iVar8 = (int)*(short *)(iVar7 + 4);
          GRP_SetScale(3);
          iVar7 = *(int *)(iVar14 + DAT_0004e130) + sVar3 * 9;
          GRP_DrawSubImageEX(local_4c + 0x13,iVar17 + 0x13,0x12,0x12,
                             *(undefined4 *)
                              (*(char *)(iVar7 + 8) * 4 + *(int *)(iVar14 + DAT_0004e134)),
                             *(char *)(iVar7 + 3) * 0x12,0,4,0,0);
          if (iVar8 < 2) {
            if (iVar8 != 1) {
              GRP_SetColor(0);
              uVar13 = *(undefined4 *)(iVar5 + 0x80);
              uVar18 = 0;
              goto LAB_0004e078;
            }
          }
          else {
            GRP_SetColor(DAT_0004e138);
            drawImageNumber(iVar8,local_4c + 0x20,iVar17 + 0x1a,2,1,0,0,1);
          }
        }
        else if (cVar1 == '\x03') {
          GRP_SetScale();
          iVar7 = *(short *)(iVar7 + 2) * 0x1a;
          GRP_DrawSubImageEX(local_4c + 0x13,iVar17 + 0x13,0x12,0x12,
                             *(undefined4 *)
                              (*(short *)(iVar7 + *(int *)(iVar14 + DAT_0004e140)) * 4 +
                              *(int *)(iVar14 + DAT_0004e13c)),
                             *(short *)(*(int *)(iVar14 + DAT_0004e140) + iVar7 + 2) * 0x12,0,4,0,0)
          ;
          GRP_SetColor(DAT_0004e144);
          GRP_DrawBox(local_4c + 0x13,iVar17 + 0x13,0x18,0x18,4,1);
          iVar7 = checkCanUseSkillMap();
          if (iVar7 == 0) {
            GRP_SetColor();
            uVar13 = *(undefined4 *)(iVar5 + 0x80);
            uVar18 = 1;
LAB_0004e078:
            GRP_DrawImageEX(uVar13,local_4c,iVar17,0,1,uVar18);
          }
        }
      }
      iVar8 = iVar11 + iVar10 * 10;
      iVar7 = (int)*(short *)(iVar8 + 2);
      if (-1 < iVar7) {
        sVar3 = *(short *)(iVar8 + 6);
        sVar2 = 0x3c;
        if (*(char *)(iVar11 + iVar10 * 10) == '\x03') {
          sVar2 = *(short *)(iVar8 + 8);
          iVar11 = *(int *)(**(int **)(iVar14 + DAT_0004e148) + 0x24);
          iVar10 = getActiveSkillRequireMp
                             (iVar7,(int)*(char *)(*(int *)(iVar14 + DAT_0004e14c) + iVar7) +
                                    (int)*(char *)(*(int *)(iVar14 + DAT_0004e150) + iVar7));
          if (iVar11 < iVar10) {
            sVar3 = *(short *)(*(int *)(iVar14 + DAT_0004e140) + *(short *)(iVar8 + 2) * 0x1a + 6) *
                    10;
            sVar2 = sVar3;
          }
        }
        iVar10 = (int)sVar3;
        if (iVar10 == 1) {
          GRP_SetColor(DAT_0004e154);
          GRP_DrawImageEX(*(undefined4 *)(iVar5 + 0x80),local_4c,iVar17,0,1,0);
        }
        else if (0 < iVar10) {
          if (0 < sVar2) {
            local_30 = __divsi3(iVar10 * 0x26);
          }
          GRP_SetColor(0);
          GRP_DrawSubImageEX(local_4c,(iVar17 + 0x26) - local_30,0x26,local_30,
                             *(undefined4 *)(iVar5 + 0x80),0,0x26 - local_30,0,1,0);
        }
      }
      cVar9 = cVar9 + '\x01';
      local_2c = local_2c + 0x30;
    } while (cVar9 != '\x04');
    iVar17 = *piVar15;
    iVar10 = *piVar16;
    iVar4 = iVar10 + -0xdc;
    GRP_DrawImage(*(undefined4 *)(iVar5 + 0x80),iVar17 + -0x32,iVar4,0,1);
    pbVar12 = *(byte **)(iVar14 + DAT_0004e304);
    if (*pbVar12 < 0x80) {
      GRP_SetColor(0xff00);
      GRP_SetScale(3);
      GRP_DrawSubImageEX(iVar17 + -0x1f,iVar10 + -0xc9,0x12,0x12,
                         *(undefined4 *)
                          (*(short *)(*(int *)(iVar14 + DAT_0004e308) + 0x1a) * 4 +
                          *(int *)(iVar14 + DAT_0004e30c)),(char)*pbVar12 * 0x12 + DAT_0004e310,0,4,
                         0,0);
      GRP_SetColor(DAT_0004e314);
      GRP_DrawBox(iVar17 + -0x1f,iVar10 + -0xc9,0x18,0x18,4,1);
      GRP_SetColor(0xff00);
      drawKeyInfo(0x39,iVar17 + -0x30,iVar10 + -0xda);
      iVar7 = *(int *)(**(int **)(iVar14 + DAT_0004e318) + 0x24);
      iVar11 = getBladeDataValue((int)(char)*pbVar12,8);
      if (iVar7 < iVar11) {
        GRP_SetColor(0);
        uVar13 = *(undefined4 *)(iVar5 + 0x80);
        iVar5 = 0;
        local_30 = 0x26;
      }
      else {
        if (0 < **(short **)(iVar14 + DAT_0004e31c)) {
          local_30 = __divsi3(**(short **)(iVar14 + DAT_0004e320) * 0x26);
        }
        GRP_SetColor(0);
        uVar13 = *(undefined4 *)(iVar5 + 0x80);
        iVar5 = 0x26 - local_30;
        iVar4 = (iVar10 + -0xb6) - local_30;
      }
      GRP_DrawSubImageEX(iVar17 + -0x32,iVar4,0x26,local_30,uVar13,0,iVar5,0,1,0);
    }
  }
  else {
    drawQuickSlot4iPad(param_1,param_2);
  }
  return;
}

