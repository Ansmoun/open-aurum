// drawMyInventory @ 00041778

void drawMyInventory(int param_1,int param_2)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  int iVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short sVar11;
  uint uVar12;
  char *pcVar13;
  undefined4 uVar14;
  int iVar15;
  int iVar16;
  short sVar17;
  int iVar18;
  char *pcVar19;
  uint uVar20;
  uint uVar21;
  undefined4 uVar22;
  int local_50;
  uint local_4c;
  
  iVar15 = DAT_00041988 + 0x41784;
  cVar1 = **(char **)(iVar15 + DAT_0004198c);
  if (cVar1 == '\x01') {
    bVar2 = **(byte **)(iVar15 + DAT_0004199c);
    local_4c = (uint)**(byte **)(iVar15 + DAT_000419a0);
    iVar16 = DAT_000419a4;
  }
  else if (cVar1 == '\x02') {
    bVar2 = **(byte **)(iVar15 + DAT_000419a8);
    local_4c = (uint)**(byte **)(iVar15 + DAT_000419ac);
    iVar16 = DAT_000419b0;
  }
  else {
    if (cVar1 != '\0') {
      local_4c = 0;
      bVar2 = 0;
      iVar16 = 0;
      goto LAB_000417e0;
    }
    bVar2 = **(byte **)(iVar15 + DAT_00041990);
    local_4c = (uint)**(byte **)(iVar15 + DAT_00041994);
    iVar16 = DAT_00041998;
  }
  iVar16 = *(int *)(iVar15 + iVar16);
LAB_000417e0:
  GRP_SetColor(DAT_000419b4);
  uVar21 = 0;
  GRP_FillBox(param_1 + -0x16,param_2 + -0xb,0xeb,0xb4,0,3);
  uVar12 = (uint)(char)bVar2;
  do {
    iVar6 = param_1 + (uVar21 & 3) * 0x32;
    iVar7 = (int)(uVar21 << 0x18) >> 0x18;
    iVar18 = iVar6 + 0x14;
    iVar8 = param_2 + ((int)(uVar21 << 0x18) >> 0x1a) * 0x28;
    iVar9 = iVar8 + 0x14;
    iVar10 = *(int *)(iVar15 + DAT_000419bc);
    if ((**(char **)(iVar15 + DAT_000419b8) == '\x01') &&
       (**(char **)(iVar15 + DAT_000419c0) == iVar7)) {
      GRP_SetScale();
      GRP_DrawImageEX(*(undefined4 *)(iVar10 + 0x90),iVar18,iVar9,4,0,0);
      drawGameUIActiveBox(iVar18,iVar9,0x24,0x24,4,0xc);
      pcVar19 = *(char **)(iVar15 + DAT_000419c4);
      psVar5 = (short *)(iVar16 + *pcVar19 * 0x6a);
      if ((-1 < *psVar5) && (**(int **)(iVar15 + DAT_000419c8) != 1)) {
        sVar11 = psVar5[6];
        pcVar13 = *(char **)(iVar15 + DAT_000419cc);
        if ((char)sVar11 < 1) {
          iVar10 = checkPackageItem();
          if (iVar10 == 0) {
            pcVar3 = (char *)(iVar16 + *pcVar19 * 0x6a + 0x2a);
          }
          else {
            pcVar3 = (char *)(*(short *)(*pcVar19 * 0x6a + iVar16) * 0x2d +
                             *(int *)(iVar15 + DAT_000419d4));
          }
          strcpy(pcVar13,pcVar3);
        }
        else {
          pcVar3 = (char *)getLocalizedString(psVar5 + 0x15);
          sprintf(pcVar13,(char *)(DAT_000419d0 + 0x418d6),(int)(char)sVar11,pcVar3);
        }
        iVar4 = getImageStringLength(pcVar13);
        iVar4 = iVar4 + 4;
        iVar10 = -(iVar4 / 2);
        local_50 = iVar18;
        if (iVar18 + iVar10 < 0) {
          local_50 = iVar4 / 2;
        }
        if (**(int **)(iVar15 + DAT_000419d8) < local_50 + iVar4 / 2) {
          local_50 = **(int **)(iVar15 + DAT_000419d8) + iVar10;
        }
        GRP_SetColor(0);
        GRP_SetAlpha(100);
        GRP_FillBox(local_50,iVar8 + -0xf,iVar4,0x10,1,1);
        getItemStrColor((int)*(char *)(iVar16 + *pcVar19 * 0x6a + 0x12));
        GRP_SetColor();
        GL_DrawString(pcVar13,local_50,iVar8 + -0xf,1);
      }
    }
    else {
      GRP_SetScale(3);
      GRP_DrawImageEX(*(undefined4 *)(iVar10 + 0x8c),iVar18,iVar9,4,0,0);
    }
    if (iVar7 < (int)uVar12) {
      pcVar19 = *(char **)(iVar15 + DAT_00041c70);
      pcVar13 = *(char **)(iVar15 + DAT_00041c74);
      psVar5 = (short *)(iVar16 + (((int)*pcVar19 - (int)*pcVar13) + uVar21) * 0x6a);
      if (-1 < *psVar5) {
        iVar7 = checkWearItemInven(psVar5,0xffffffff);
        if (iVar7 == 0) {
          GRP_SetAlpha(0x50);
          GRP_SetColor(0xff0000);
          GRP_FillBox(iVar18,iVar9,0x19,0x18,4,0);
        }
        GRP_SetScale(3);
        iVar7 = *(int *)(iVar15 + DAT_00041c78) +
                *(short *)((((int)*pcVar19 - (int)*pcVar13) + uVar21) * 0x6a + iVar16) * 9;
        GRP_DrawSubImageEX(iVar18,iVar9,0x12,0x12,
                           *(undefined4 *)
                            (*(char *)(iVar7 + 8) * 4 + *(int *)(iVar15 + DAT_00041c7c)),
                           *(char *)(iVar7 + 3) * 0x12,0,4,0,0);
        iVar7 = (int)*(short *)(iVar16 + (((int)*pcVar19 - (int)*pcVar13) + uVar21) * 0x6a + 2);
        if (1 < iVar7) {
          GRP_SetColor(DAT_00041c80);
          drawImageNumber(iVar7,iVar6 + 0x23,iVar8 + 0x19,2,1,0,0,1);
        }
      }
    }
    uVar21 = uVar21 + 1;
  } while (uVar21 != 0x10);
  iVar16 = **(int **)(iVar15 + DAT_00041c84);
  GRP_SetColor(DAT_00041c88);
  pcVar19 = *(char **)(iVar15 + DAT_00041c8c);
  uVar21 = (int)(local_4c << 0x18) >> 0x18;
  sprintf(pcVar19,(char *)(DAT_00041c90 + 0x41b1a),uVar12,uVar21);
  GL_DrawString(pcVar19,0xd7,iVar16 + 0x72,2);
  sVar11 = (short)((int)(((uint)((int)((uint)bVar2 << 0x18) >> 0x1f) >> 0x1c) + uVar12) >> 4);
  uVar20 = (int)(((uint)((int)(local_4c << 0x18) >> 0x1f) >> 0x1c) + uVar21) >> 4 & 0xffff;
  uVar12 = uVar12 & DAT_00041c94;
  if ((int)uVar12 < 0) {
    uVar12 = (uVar12 - 1 | 0xfffffff0) + 1;
  }
  if (0 < (int)uVar12) {
    sVar11 = sVar11 + 1;
  }
  uVar21 = uVar21 & DAT_00041c94;
  if ((int)uVar21 < 0) {
    uVar21 = (uVar21 - 1 | 0xfffffff0) + 1;
  }
  if (0 < (int)uVar21) {
    uVar20 = uVar20 + 1 & 0xffff;
  }
  sVar17 = (short)uVar20;
  if (uVar20 == 0) {
    sVar17 = 1;
  }
  iVar6 = 0x82 - (sVar17 * 10 + -4 >> 1);
  iVar7 = *(int *)(iVar15 + DAT_00041c98);
  local_4c = iVar6;
  for (iVar8 = 0; (int)(short)iVar8 < (int)sVar17; iVar8 = iVar8 + 1) {
    uVar12 = local_4c;
    if ((int)(short)iVar8 < (int)sVar11) {
      if ((int)(((uint)((int)**(char **)(iVar15 + DAT_00041c70) >> 0x1f) >> 0x1c) +
               (int)**(char **)(iVar15 + DAT_00041c70)) >> 4 == iVar8) {
        uVar14 = *(undefined4 *)(iVar7 + 0x10);
        uVar22 = 0;
        uVar12 = iVar6 + iVar8 * 10;
      }
      else {
        uVar14 = *(undefined4 *)(iVar7 + 0x10);
        uVar22 = 6;
      }
    }
    else {
      uVar14 = *(undefined4 *)(iVar7 + 0x10);
      uVar22 = 0xc;
    }
    GRP_DrawSubImage(uVar12,iVar16 + 0x75,6,6,uVar14,uVar22,0,0,1);
    local_4c = local_4c + 10;
  }
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x98),0x1e,iVar16 + 0x78,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x9c),0xe6,iVar16 + 0x78,4,1);
  drawGold(0xf0,**(int **)(iVar15 + DAT_00041c9c) + -0x19,**(undefined4 **)(iVar15 + DAT_00041ca0));
  return;
}

