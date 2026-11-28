// drawQuickSlot4iPad @ 0004d840

/* drawQuickSlot4iPad(int, int) */

void drawQuickSlot4iPad(int param_1,int param_2)

{
  char cVar1;
  short sVar2;
  short sVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  byte *pbVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  int iVar18;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_30;
  
  iVar14 = DAT_0004db9c + 0x4d84c;
  iVar13 = *(int *)(iVar14 + DAT_0004dba0);
  uVar16 = *(undefined4 *)(iVar13 + 0x18);
  uVar17 = *(undefined4 *)(iVar13 + 0x1c);
  GRP_SetScale(*(undefined4 *)(iVar13 + 0x20));
  pcVar8 = *(char **)(iVar14 + DAT_0004dba4);
  iVar18 = *(int *)(iVar14 + DAT_0004dba8);
  GRP_DrawImageEX(*(undefined4 *)((0x15 - (uint)(*pcVar8 == '\0')) * 4 + iVar18),uVar16,uVar17,0,0,0
                 );
  local_30 = 0;
  cVar7 = '\0';
  do {
    iVar15 = *(int *)(iVar14 + DAT_0004dbac);
    if (cVar7 == '\x02') {
      local_44 = *(int *)(iVar13 + 0x3c);
      local_48 = *(int *)(iVar13 + 0x40);
      local_4c = *(int *)(iVar15 + 0x28);
      local_40 = *(int *)(iVar15 + 0x2c);
      uVar16 = *(undefined4 *)(iVar13 + 0x44);
    }
    else if (cVar7 == '\x03') {
      local_44 = *(int *)(iVar13 + 0x48);
      local_48 = *(int *)(iVar13 + 0x4c);
      local_4c = *(int *)(iVar15 + 0x30);
      local_40 = *(int *)(iVar15 + 0x34);
      uVar16 = *(undefined4 *)(iVar13 + 0x50);
    }
    else if (cVar7 == '\x01') {
      local_44 = *(int *)(iVar13 + 0x30);
      local_48 = *(int *)(iVar13 + 0x34);
      local_4c = *(int *)(iVar15 + 0x20);
      local_40 = *(int *)(iVar15 + 0x24);
      uVar16 = *(undefined4 *)(iVar13 + 0x38);
    }
    else {
      local_44 = *(int *)(iVar13 + 0x24);
      local_48 = *(int *)(iVar13 + 0x28);
      local_4c = *(int *)(iVar15 + 0x18);
      local_40 = *(int *)(iVar15 + 0x1c);
      uVar16 = *(undefined4 *)(iVar13 + 0x2c);
    }
    cVar1 = *pcVar8;
    if (**(int **)(iVar14 + DAT_0004dbb0) == 0xd) {
      GRP_SetScale(uVar16);
      GRP_DrawImageEX(*(undefined4 *)(iVar18 + 0x80),local_44,local_48,0,0,1);
    }
    GRP_SetScale(uVar16);
    iVar9 = (int)(char)(cVar7 + cVar1 * '\x04');
    iVar10 = *(int *)(iVar14 + DAT_0004dbb4);
    if (0 < *(short *)(iVar10 + iVar9 * 10 + 6)) {
      GRP_SetAlpha(0x96);
    }
    GRP_DrawImageEX(*(undefined4 *)(iVar18 + 0x80),local_44,local_48,0,0,1);
    iVar5 = iVar10 + iVar9 * 10;
    sVar3 = *(short *)(iVar5 + 2);
    if ((-1 < sVar3) && (cVar1 = *(char *)(iVar10 + iVar9 * 10), -1 < cVar1)) {
      if (cVar1 < '\x03') {
        iVar6 = (int)*(short *)(iVar5 + 4);
        GRP_SetScale(uVar16);
        iVar5 = *(int *)(iVar14 + DAT_0004dbb8) + sVar3 * 9;
        GRP_DrawSubImageEX(local_44 + (local_4c >> 1),local_48 + (local_40 >> 1),0x12,0x12,
                           *(undefined4 *)
                            (*(char *)(iVar5 + 8) * 4 + *(int *)(iVar14 + DAT_0004dbbc)),
                           *(char *)(iVar5 + 3) * 0x12,0,4,0,0);
        if (iVar6 < 2) {
          if (iVar6 != 1) {
            GRP_SetColor(0);
            GRP_SetScale(uVar16);
            uVar17 = *(undefined4 *)(iVar18 + 0x80);
            uVar4 = 0;
            goto LAB_0004dafa;
          }
        }
        else {
          GRP_SetColor(DAT_0004dbc0);
          drawImageNumber(iVar6,local_44 + local_4c + -6,local_48 + local_40 + -0xc,2,1,0,0,1);
        }
      }
      else if (cVar1 == '\x03') {
        GRP_SetScale(uVar16);
        iVar11 = local_44 + (local_4c >> 1);
        iVar6 = local_48 + (local_40 >> 1);
        iVar5 = *(short *)(iVar5 + 2) * 0x1a;
        GRP_DrawSubImageEX(iVar11,iVar6,0x12,0x12,
                           *(undefined4 *)
                            (*(short *)(iVar5 + *(int *)(iVar14 + DAT_0004dbc8)) * 4 +
                            *(int *)(iVar14 + DAT_0004dbc4)),
                           *(short *)(*(int *)(iVar14 + DAT_0004dbc8) + iVar5 + 2) * 0x12,0,4,0,0);
        GRP_SetColor(DAT_0004dbcc);
        uVar17 = calcScaledSize(0x18,uVar16);
        uVar4 = calcScaledSize(0x18,uVar16);
        GRP_DrawBox(iVar11,iVar6,uVar17,uVar4,4,1);
        iVar5 = checkCanUseSkillMap();
        if (iVar5 == 0) {
          GRP_SetColor();
          GRP_SetScale(uVar16);
          uVar17 = *(undefined4 *)(iVar18 + 0x80);
          uVar4 = 1;
LAB_0004dafa:
          GRP_DrawImageEX(uVar17,local_44,local_48,0,1,uVar4);
        }
      }
    }
    iVar6 = iVar10 + iVar9 * 10;
    iVar5 = (int)*(short *)(iVar6 + 2);
    if (-1 < iVar5) {
      sVar3 = *(short *)(iVar6 + 6);
      sVar2 = 0x3c;
      if (*(char *)(iVar10 + iVar9 * 10) == '\x03') {
        sVar2 = *(short *)(iVar6 + 8);
        iVar10 = *(int *)(**(int **)(iVar14 + DAT_0004dbd0) + 0x24);
        iVar9 = getActiveSkillRequireMp
                          (iVar5,(int)*(char *)(*(int *)(iVar14 + DAT_0004dbd4) + iVar5) +
                                 (int)*(char *)(*(int *)(iVar14 + DAT_0004dbd8) + iVar5));
        if (iVar10 < iVar9) {
          sVar3 = *(short *)(*(int *)(iVar14 + DAT_0004dbc8) + *(short *)(iVar6 + 2) * 0x1a + 6) *
                  10;
          sVar2 = sVar3;
        }
      }
      iVar9 = (int)sVar3;
      if (iVar9 == 1) {
        GRP_SetColor(DAT_0004dbdc);
        GRP_SetScale(uVar16);
        GRP_DrawImageEX(*(undefined4 *)(iVar18 + 0x80),local_44,local_48,0,1,0);
      }
      else if (0 < iVar9) {
        if (0 < sVar2) {
          local_30 = __divsi3(iVar9 * 0x26);
        }
        GRP_SetColor(0);
        GRP_SetScale(uVar16);
        iVar9 = calcScaledSize(0x26,uVar16);
        iVar10 = calcScaledSize(local_30,uVar16);
        GRP_DrawSubImageEX(local_44,(local_48 + iVar9) - iVar10,0x26,local_30,
                           *(undefined4 *)(iVar18 + 0x80),0,0x26 - local_30,0,1,0);
      }
    }
    cVar7 = cVar7 + '\x01';
    if (cVar7 == '\x04') {
      iVar5 = *(int *)(iVar13 + 0x54);
      iVar9 = *(int *)(iVar13 + 0x58);
      iVar10 = *(int *)(iVar15 + 0x38);
      iVar15 = *(int *)(iVar15 + 0x3c);
      uVar16 = *(undefined4 *)(iVar13 + 0x5c);
      GRP_SetScale(uVar16);
      GRP_DrawImageEX(*(undefined4 *)(iVar18 + 0x80),iVar5,iVar9,0,0,1);
      pbVar12 = *(byte **)(iVar14 + DAT_0004ddd8);
      if (*pbVar12 < 0x80) {
        GRP_SetScale(uVar16);
        iVar13 = iVar5 + (iVar10 >> 1);
        iVar6 = iVar9 + (iVar15 >> 1);
        GRP_DrawSubImageEX(iVar13,iVar6,0x12,0x12,
                           *(undefined4 *)
                            (*(short *)(*(int *)(iVar14 + DAT_0004dddc) + 0x1a) * 4 +
                            *(int *)(iVar14 + DAT_0004dde0)),(char)*pbVar12 * 0x12 + DAT_0004dde4,0,
                           4,0,0);
        GRP_SetColor(DAT_0004dde8);
        uVar17 = calcScaledSize(0x18,uVar16);
        uVar4 = calcScaledSize(0x18,uVar16);
        GRP_DrawBox(iVar13,iVar6,uVar17,uVar4,4,1);
        GRP_SetColor(0xff00);
        drawKeyInfo(0x39,iVar5 + 2,iVar9 + 2);
        iVar6 = *(int *)(**(int **)(iVar14 + DAT_0004ddec) + 0x24);
        iVar13 = getBladeDataValue((int)(char)*pbVar12,8);
        if (iVar6 < iVar13) {
          GRP_SetColor(0);
          GRP_SetScale(uVar16);
          uVar16 = *(undefined4 *)(iVar18 + 0x80);
          iVar13 = 0;
          local_30 = iVar15;
        }
        else {
          if (0 < **(short **)(iVar14 + DAT_0004ddf0)) {
            local_30 = __divsi3(**(short **)(iVar14 + DAT_0004ddf4) * 0x26);
          }
          GRP_SetColor(0);
          GRP_SetScale(uVar16);
          iVar13 = calcScaledSize(0x26,uVar16);
          iVar14 = calcScaledSize(local_30,uVar16);
          iVar9 = (iVar9 + iVar13) - iVar14;
          iVar10 = 0x26;
          uVar16 = *(undefined4 *)(iVar18 + 0x80);
          iVar13 = 0x26 - local_30;
        }
        GRP_DrawSubImageEX(iVar5,iVar9,iVar10,local_30,uVar16,0,iVar13,0,1,0);
      }
      return;
    }
  } while( true );
}

