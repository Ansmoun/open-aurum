// drawShopInventory @ 00046304

void drawShopInventory(int param_1,int param_2)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  char *pcVar11;
  char *pcVar12;
  int iVar13;
  int *piVar14;
  uint uVar15;
  uint local_4c;
  short *local_48;
  
  GRP_SetColor(DAT_0004664c);
  iVar13 = DAT_00046650;
  GRP_FillBox(param_1 + -0x19,param_2 + -0xb,0xeb,0xb4,0,3);
  iVar13 = iVar13 + 0x46332;
  pcVar2 = *(char **)(iVar13 + DAT_00046654);
  iVar3 = *(int *)(iVar13 + DAT_0004665c);
  if (**(char **)(iVar13 + DAT_00046658) == '\x03') {
    psVar8 = *(short **)(iVar13 + DAT_00046660);
    local_4c = 0;
    local_48 = psVar8;
    do {
      iVar4 = param_1 + (local_4c & 3) * 0x32;
      iVar5 = (int)(local_4c << 0x18) >> 0x18;
      iVar9 = iVar4 + 0x14;
      iVar6 = param_2 + ((int)(local_4c << 0x18) >> 0x1a) * 0x28;
      iVar10 = iVar6 + 0x14;
      pcVar7 = *(char **)(iVar13 + DAT_00046664);
      if ((*pcVar2 == '\x02') && (pcVar11 = *(char **)(iVar13 + DAT_00046668), *pcVar11 == iVar5)) {
        GRP_SetScale();
        GRP_DrawImageEX(*(undefined4 *)(iVar3 + 0x90),iVar9,iVar10,4,0,0);
        drawGameUIActiveBox(iVar9,iVar10,0x24,0x24,4,0xc);
        if ((iVar5 < *pcVar7) && (**(int **)(iVar13 + DAT_0004666c) != 1)) {
          pcVar12 = *(char **)(iVar13 + DAT_00046670);
          strcpy(pcVar12,(char *)(psVar8 + *pcVar11 * 0x35 + 0x15));
          iVar1 = getImageStringLength(pcVar12);
          GRP_SetColor(0);
          GRP_SetAlpha(100);
          iVar4 = (iVar4 + 0xc) - (iVar1 >> 1);
          iVar6 = iVar6 + -0x11;
          GRP_FillBox(iVar4 + -2,iVar6,iVar1 + 4,0x10,0,1);
          getItemStrColor((int)(char)psVar8[*pcVar11 * 0x35 + 9]);
          GRP_SetColor();
          GL_DrawString(pcVar12,iVar4,iVar6,0);
        }
      }
      else {
        GRP_SetScale(3);
        GRP_DrawImageEX(*(undefined4 *)(iVar3 + 0x8c),iVar9,iVar10,4,0,0);
      }
      if (iVar5 < *pcVar7) {
        iVar4 = checkWearItemInven(psVar8 + local_4c * 0x35,0xffffffff);
        if (iVar4 == 0) {
          GRP_SetAlpha(0x50);
          GRP_SetColor(0xff0000);
          GRP_FillBox(iVar9,iVar10,0x19,0x18,4,0);
        }
        GRP_SetScale(3);
        iVar4 = *(int *)(iVar13 + DAT_00046674) + *local_48 * 9;
        GRP_DrawSubImageEX(iVar9,iVar10,0x12,0x12,
                           *(undefined4 *)
                            (*(char *)(iVar4 + 8) * 4 + *(int *)(iVar13 + DAT_00046678)),
                           *(char *)(iVar4 + 3) * 0x12,0,4,0,0);
      }
      local_4c = local_4c + 1;
      local_48 = local_48 + 0x35;
    } while (local_4c != 0x10);
  }
  else {
    uVar15 = 0;
    if (**(char **)(iVar13 + DAT_00046658) == '\x04') {
      psVar8 = *(short **)(iVar13 + DAT_0004667c);
      local_4c = 0;
      local_48 = psVar8;
      do {
        iVar4 = param_1 + (local_4c & 3) * 0x32;
        iVar5 = (int)(local_4c << 0x18) >> 0x18;
        iVar9 = iVar4 + 0x14;
        iVar6 = param_2 + ((int)(local_4c << 0x18) >> 0x1a) * 0x28;
        iVar10 = iVar6 + 0x14;
        pcVar7 = *(char **)(iVar13 + DAT_00046680);
        if ((*pcVar2 == '\x02') && (pcVar11 = *(char **)(iVar13 + DAT_00046684), *pcVar11 == iVar5))
        {
          GRP_SetScale();
          GRP_DrawImageEX(*(undefined4 *)(iVar3 + 0x90),iVar9,iVar10,4,0,0);
          drawGameUIActiveBox(iVar9,iVar10,0x24,0x24,4,0xc);
          if ((iVar5 < *pcVar7) && (**(int **)(iVar13 + DAT_0004666c) != 1)) {
            pcVar12 = *(char **)(iVar13 + DAT_00046670);
            strcpy(pcVar12,(char *)(psVar8 + *pcVar11 * 0x35 + 0x15));
            iVar1 = getImageStringLength(pcVar12);
            GRP_SetColor(0);
            GRP_SetAlpha(100);
            iVar4 = (iVar4 + 0xc) - (iVar1 >> 1);
            iVar6 = iVar6 + -0x11;
            GRP_FillBox(iVar4 + -2,iVar6,iVar1 + 4,0x10,0,1);
            getItemStrColor((int)(char)psVar8[*pcVar11 * 0x35 + 9]);
            GRP_SetColor();
            GL_DrawString(pcVar12,iVar4,iVar6,0);
          }
        }
        else {
          GRP_SetScale(3);
          GRP_DrawImageEX(*(undefined4 *)(iVar3 + 0x8c),iVar9,iVar10,4,0,0);
        }
        if (iVar5 < *pcVar7) {
          iVar4 = checkWearItemInven(psVar8 + local_4c * 0x35,0xffffffff);
          if (iVar4 == 0) {
            GRP_SetAlpha(0x50);
            GRP_SetColor(0xff0000);
            GRP_FillBox(iVar9,iVar10,0x19,0x18,4,0);
          }
          GRP_SetScale(3);
          iVar4 = *(int *)(iVar13 + DAT_000468fc) + *local_48 * 9;
          GRP_DrawSubImageEX(iVar9,iVar10,0x12,0x12,
                             *(undefined4 *)
                              (*(char *)(iVar4 + 8) * 4 + *(int *)(iVar13 + DAT_00046900)),
                             *(char *)(iVar4 + 3) * 0x12,0,4,0,0);
        }
        local_4c = local_4c + 1;
        local_48 = local_48 + 0x35;
      } while (local_4c != 0x10);
    }
    else {
      do {
        iVar4 = param_1 + (uVar15 & 3) * 0x32;
        iVar5 = iVar4 + 0x14;
        iVar6 = (int)(uVar15 << 0x18) >> 0x18;
        iVar9 = param_2 + ((int)(uVar15 << 0x18) >> 0x1a) * 0x28;
        iVar10 = iVar9 + 0x14;
        pcVar7 = *(char **)(iVar13 + DAT_00046904);
        if ((*pcVar2 == '\x02') && (pcVar11 = *(char **)(iVar13 + DAT_00046908), *pcVar11 == iVar6))
        {
          GRP_SetScale(3);
          GRP_DrawImageEX(*(undefined4 *)(iVar3 + 0x90),iVar5,iVar10,4,0,0);
          drawGameUIActiveBox(iVar5,iVar10,0x24,0x24,4,0xc);
          if ((iVar6 < *pcVar7) && (**(int **)(iVar13 + DAT_0004690c) != 1)) {
            pcVar12 = *(char **)(iVar13 + DAT_00046910);
            piVar14 = *(int **)(iVar13 + DAT_00046914);
            strcpy(pcVar12,(char *)(*(short *)(*pcVar11 * 2 + *piVar14) * 0x2d +
                                   *(int *)(iVar13 + DAT_00046918)));
            iVar1 = getImageStringLength(pcVar12);
            GRP_SetColor(0);
            GRP_SetAlpha(100);
            iVar4 = (iVar4 + 0xc) - (iVar1 >> 1);
            iVar9 = iVar9 + -0x11;
            GRP_FillBox(iVar4 + -2,iVar9,iVar1 + 4,0x10,0,1);
            getItemStrColor((int)*(char *)(*(int *)(iVar13 + DAT_000468fc) +
                                           *(short *)(*pcVar11 * 2 + *piVar14) * 9 + 1));
            GRP_SetColor();
            GL_DrawString(pcVar12,iVar4,iVar9,0);
          }
        }
        else {
          GRP_SetScale(3);
          GRP_DrawImageEX(*(undefined4 *)(iVar3 + 0x8c),iVar5,iVar10,4,0,0);
        }
        if (iVar6 < *pcVar7) {
          piVar14 = *(int **)(iVar13 + DAT_00046914);
          *piVar14 = **(int **)(iVar13 + DAT_0004691c);
          GRP_SetScale(3);
          iVar4 = *(int *)(iVar13 + DAT_000468fc) + *(short *)(uVar15 * 2 + *piVar14) * 9;
          GRP_DrawSubImageEX(iVar5,iVar10,0x12,0x12,
                             *(undefined4 *)
                              (*(char *)(iVar4 + 8) * 4 + *(int *)(iVar13 + DAT_00046900)),
                             *(char *)(iVar4 + 3) * 0x12,0,4,0,0);
        }
        uVar15 = uVar15 + 1;
      } while (uVar15 != 0x10);
    }
  }
  drawGold(0xf0,**(int **)(iVar13 + DAT_00046920) + -0x19,**(undefined4 **)(iVar13 + DAT_00046924));
  return;
}

