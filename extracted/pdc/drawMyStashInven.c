// drawMyStashInven @ 0004bc18

void drawMyStashInven(int param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  short sVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  char *pcVar13;
  undefined4 uVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  short sVar18;
  char *__dest;
  char *pcVar19;
  uint uVar20;
  undefined4 uVar21;
  int local_4c;
  int local_48;
  
  GRP_SetColor(DAT_0004be20);
  uVar16 = 0;
  iVar15 = DAT_0004be24 + 0x4bc3c;
  GRP_FillBox(param_1 + -0x16,param_2 + -0xb,0xeb,0xb4,0,3);
  do {
    iVar3 = (int)(uVar16 << 0x18) >> 0x18;
    iVar6 = param_1 + (uVar16 & 3) * 0x32;
    iVar7 = iVar6 + 0x14;
    iVar10 = param_2 + ((int)(uVar16 << 0x18) >> 0x1a) * 0x28;
    iVar11 = iVar10 + 0x14;
    iVar17 = *(int *)(iVar15 + DAT_0004be2c);
    pcVar8 = *(char **)(iVar15 + DAT_0004be30);
    if ((**(char **)(iVar15 + DAT_0004be28) == '\x02') &&
       (pcVar13 = *(char **)(iVar15 + DAT_0004be34), *pcVar13 == iVar3)) {
      GRP_SetScale(3);
      GRP_DrawImageEX(*(undefined4 *)(iVar17 + 0x90),iVar7,iVar11,4,0,0);
      drawGameUIActiveBox(iVar7,iVar11,0x24,0x24,4,0xc);
      if ((iVar3 < *pcVar8) && (**(int **)(iVar15 + DAT_0004be38) != 1)) {
        pcVar19 = *(char **)(iVar15 + DAT_0004be3c);
        iVar12 = (((int)*pcVar19 - (int)*pcVar13) + uVar16) * 0x6a;
        iVar17 = *(int *)(iVar15 + DAT_0004be40);
        if (-1 < *(short *)(iVar17 + iVar12)) {
          __dest = *(char **)(iVar15 + DAT_0004be44);
          if (*(char *)(iVar17 + iVar12 + 0xc) < '\x01') {
            iVar12 = checkPackageItem();
            iVar2 = ((int)*pcVar19 - (int)*pcVar13) + uVar16;
            if (iVar12 == 0) {
              pcVar1 = (char *)(iVar17 + iVar2 * 0x6a + 0x2a);
            }
            else {
              pcVar1 = (char *)(*(short *)(iVar17 + iVar2 * 0x6a) * 0x2d +
                               *(int *)(iVar15 + DAT_0004be4c));
            }
            strcpy(__dest,pcVar1);
          }
          else {
            pcVar1 = (char *)getLocalizedString(iVar17 + iVar12 + 0x2a);
            sprintf(__dest,(char *)(DAT_0004be48 + 0x4bd32),
                    (int)*(char *)(iVar17 + (((int)*pcVar19 - (int)*pcVar13) + uVar16) * 0x6a + 0xc)
                    ,pcVar1);
          }
          iVar2 = getImageStringLength(__dest);
          iVar4 = (iVar2 + 4) / 2;
          iVar12 = -iVar4;
          local_4c = iVar7;
          if (iVar7 + iVar12 < 0) {
            local_4c = iVar4;
          }
          if (**(int **)(iVar15 + DAT_0004be50) < local_4c + (iVar2 + 4) / 2) {
            local_4c = **(int **)(iVar15 + DAT_0004be50) + iVar12;
          }
          GRP_SetColor(0);
          GRP_SetAlpha(100);
          GRP_FillBox(local_4c,iVar10 + -0x11,iVar2 + 8,0x10,1,1);
          getItemStrColor((int)*(char *)(iVar17 + (((int)*pcVar19 - (int)*pcVar13) + uVar16) * 0x6a
                                        + 0x12));
          GRP_SetColor();
          GL_DrawString(__dest,local_4c,iVar10 + -0xf,1);
        }
      }
    }
    else {
      GRP_SetScale(3);
      GRP_DrawImageEX(*(undefined4 *)(iVar17 + 0x8c),iVar7,iVar11,4,0,0);
    }
    if (iVar3 < *pcVar8) {
      iVar3 = *(int *)(iVar15 + DAT_0004c0b0);
      pcVar19 = *(char **)(iVar15 + DAT_0004c0b4);
      pcVar13 = *(char **)(iVar15 + DAT_0004c0b8);
      if (-1 < *(short *)((((int)*pcVar19 - (int)*pcVar13) + uVar16) * 0x6a + iVar3)) {
        GRP_SetScale(3);
        iVar17 = *(int *)(iVar15 + DAT_0004c0bc) +
                 *(short *)(iVar3 + (((int)*pcVar19 - (int)*pcVar13) + uVar16) * 0x6a) * 9;
        GRP_DrawSubImageEX(iVar7,iVar11,0x12,0x12,
                           *(undefined4 *)
                            (*(char *)(iVar17 + 8) * 4 + *(int *)(iVar15 + DAT_0004c0c0)),
                           *(char *)(iVar17 + 3) * 0x12,0,4,0,0);
      }
      iVar3 = (int)*(short *)(iVar3 + (((int)*pcVar19 - (int)*pcVar13) + uVar16) * 0x6a + 2);
      if (1 < iVar3) {
        GRP_SetColor(DAT_0004c0c4);
        drawImageNumber(iVar3,iVar6 + 0x23,iVar10 + 0x19,2,1,0,0,1);
      }
    }
    uVar16 = uVar16 + 1;
  } while (uVar16 != 0x10);
  iVar3 = **(int **)(iVar15 + DAT_0004c0c8);
  GRP_SetColor(DAT_0004c0cc);
  pcVar13 = *(char **)(iVar15 + DAT_0004c0d0);
  pcVar19 = *(char **)(iVar15 + DAT_0004c0d8);
  sprintf(pcVar13,(char *)(DAT_0004c0d4 + 0x4bf56),(int)*pcVar8,(int)*pcVar19);
  GL_DrawString(pcVar13,0xd7,iVar3 + 0x72,2);
  uVar5 = (uint)*pcVar8;
  uVar16 = (uint)*pcVar19;
  sVar9 = (short)((int)(((uint)((int)uVar5 >> 0x1f) >> 0x1c) + uVar5) >> 4);
  uVar20 = (int)(((uint)((int)uVar16 >> 0x1f) >> 0x1c) + uVar16) >> 4 & 0xffff;
  uVar5 = uVar5 & DAT_0004c0dc;
  if ((int)uVar5 < 0) {
    uVar5 = (uVar5 - 1 | 0xfffffff0) + 1;
  }
  if (0 < (int)uVar5) {
    sVar9 = sVar9 + 1;
  }
  uVar16 = DAT_0004c0dc & uVar16;
  if ((int)uVar16 < 0) {
    uVar16 = (uVar16 - 1 | 0xfffffff0) + 1;
  }
  if (0 < (int)uVar16) {
    uVar20 = uVar20 + 1 & 0xffff;
  }
  sVar18 = (short)uVar20;
  if (uVar20 == 0) {
    sVar18 = 1;
  }
  iVar6 = 0x82 - (sVar18 * 10 >> 1);
  iVar7 = *(int *)(iVar15 + DAT_0004c0e0);
  local_48 = iVar6;
  for (iVar10 = 0; (int)(short)iVar10 < (int)sVar18; iVar10 = iVar10 + 1) {
    iVar11 = local_48;
    if ((int)(short)iVar10 < (int)sVar9) {
      if ((int)(((uint)((int)**(char **)(iVar15 + DAT_0004c0b4) >> 0x1f) >> 0x1c) +
               (int)**(char **)(iVar15 + DAT_0004c0b4)) >> 4 == iVar10) {
        uVar14 = *(undefined4 *)(iVar7 + 0x10);
        uVar21 = 0;
        iVar11 = iVar6 + iVar10 * 10;
      }
      else {
        uVar14 = *(undefined4 *)(iVar7 + 0x10);
        uVar21 = 6;
      }
    }
    else {
      uVar14 = *(undefined4 *)(iVar7 + 0x10);
      uVar21 = 0xc;
    }
    GRP_DrawSubImage(iVar11,iVar3 + 0x75,6,6,uVar14,uVar21,0,0,1);
    local_48 = local_48 + 10;
  }
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x98),0x1e,iVar3 + 0x78,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x9c),0xe6,iVar3 + 0x78,4,1);
  drawGold(0xf0,**(int **)(iVar15 + DAT_0004c0e4) + -0x19,**(undefined4 **)(iVar15 + DAT_0004c0e8));
  return;
}

