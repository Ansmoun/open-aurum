// drawGameTitle @ 00038ee0

void drawGameTitle(void)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int extraout_r1;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  undefined4 *puVar9;
  short sVar10;
  char *__dest;
  int *piVar11;
  int *piVar12;
  
  iVar3 = DAT_00039254 + 0x38eec;
  GRP_SetColor(0);
  sVar10 = 0;
  piVar5 = *(int **)(iVar3 + DAT_00039258);
  piVar6 = *(int **)(iVar3 + DAT_0003925c);
  GRP_FillBox(0,0,*piVar5,*piVar6,0,0);
  piVar7 = *(int **)(iVar3 + DAT_00039260);
  iVar8 = *piVar7;
  puVar9 = *(undefined4 **)(iVar3 + DAT_00039264);
  piVar11 = *(int **)(iVar3 + DAT_00039268);
  piVar12 = *(int **)(iVar3 + DAT_0003926c);
  if (iVar8 < 0x14) {
    GRP_SetScale(3);
    GRP_DrawImageEX(*puVar9,*piVar11,*piVar12,4,0,0);
    GRP_SetColor(0);
    GRP_SetAlpha(*piVar7 * -0x14 + 0xff);
    GRP_FillBox(0,0,*piVar5,*piVar6,0,0);
    sVar1 = **(short **)(iVar3 + DAT_00039270);
    if (0xf < sVar1) {
      sVar10 = sVar1 + -0xf;
    }
    **(short **)(iVar3 + DAT_00039270) = sVar10;
  }
  else {
    if (iVar8 < 0x1c) {
      if (iVar8 - 0x18U < 2) {
        GRP_SetScale(0x1b - iVar8);
        uVar2 = *puVar9;
        iVar8 = *piVar11 + -4;
        iVar4 = *piVar12 + -4;
      }
      else {
        GRP_SetScale(3);
        uVar2 = *puVar9;
        iVar8 = *piVar11;
        iVar4 = *piVar12;
      }
      GRP_DrawImageEX(uVar2,iVar8,iVar4,4,0,0);
      if (0x18 < *piVar7) {
        GRP_SetScale(3);
        GRP_DrawImageEX(puVar9[1],*piVar11 + 0x31,*piVar12 + -2,4,0,0);
        GRP_SetScaleType(**(char **)(iVar3 + DAT_00039274) == '\0');
        return;
      }
      GRP_SetAlpha(*piVar7 * -0x28 + 1000);
      GRP_SetScale(*piVar7 * -5 + 0x96);
      iVar3 = *piVar11;
      iVar8 = *piVar12;
      uVar2 = puVar9[1];
    }
    else {
      if (0x22 < iVar8) {
        if (0x2c < iVar8) {
          GRP_SetScale(3);
          GRP_DrawImageEX(*puVar9,*piVar11,*piVar12,4,0,0);
          GRP_SetScale(3);
          GRP_DrawImageEX(puVar9[1],*piVar11 + 0x31,*piVar12 + -2,4,0,0);
          if (DAT_0003927c < *piVar5) {
            GRP_SetScale(3);
            GRP_DrawImageEX(puVar9[2],*piVar11,*piVar12 + 5,1,0,0);
          }
          else {
            GRP_SetScale(3);
            GRP_DrawSubImageEX(*piVar11,*piVar12 + 5,0x98,0x28,puVar9[2],0,0,1,0,0);
            GRP_SetScale(3);
            GRP_DrawSubImageEX(*piVar11,*piVar12 + 5,0x82,0x28,puVar9[2],0xa3,0,1,0,0);
          }
          __dest = *(char **)(iVar3 + DAT_00039280);
          strcpy(__dest,*(char **)(iVar3 + DAT_00039284));
          GRP_SetColor(DAT_00039288);
          GL_DrawString(__dest,5,5,0);
          GRP_SetScale(3);
          GRP_DrawImageEX(puVar9[5],*piVar11,*piVar6 + -0x14,4,0,0);
          __aeabi_idivmod(**(undefined4 **)(iVar3 + DAT_0003928c),10);
          if (7 < extraout_r1) {
            return;
          }
          iVar3 = isThisTouchPhone();
          if (iVar3 == 0) {
            GRP_DrawSubImage(*piVar11,*piVar6 + -0x34,0x7c,0xb,puVar9[4],0,0xd,1,0);
            return;
          }
          GRP_SetScale(3);
          GRP_DrawSubImageEX(*piVar11,*piVar6 + -0x34,0x9d,0xc,puVar9[4],0,0,1,0,0);
          return;
        }
        GRP_SetScale(3);
        GRP_DrawImageEX(*puVar9,*piVar11,*piVar12,4,0,0);
        GRP_SetScale(3);
        GRP_DrawImageEX(puVar9[1],*piVar11 + 0x31,*piVar12 + -2,4,0,0);
        GRP_SetAlpha(*piVar7 * 0x14 + DAT_00039278);
        if (DAT_0003927c < *piVar5) {
          GRP_SetScale(3);
          GRP_DrawImageEX(puVar9[2],*piVar11,*piVar12 + 5,1,0,0);
        }
        else {
          GRP_SetScale(3);
          GRP_DrawSubImageEX(*piVar11,*piVar12 + 5,0x98,0x28,puVar9[2],0,0,1,0,0);
          GRP_SetAlpha(*piVar7 * 0x14 + DAT_00039278);
          GRP_SetScale(3);
          GRP_DrawSubImageEX(*piVar11,*piVar12 + 5,0x82,0x28,puVar9[2],0xa3,0,1,0,0);
        }
        if (*piVar7 == 0x2c) {
          setProcessTime();
          return;
        }
        return;
      }
      GRP_SetScale(3);
      GRP_DrawImageEX(*puVar9,*piVar11,*piVar12,4,0,0);
      GRP_SetScale(3);
      iVar3 = *piVar11;
      iVar8 = *piVar12;
      uVar2 = puVar9[1];
    }
    GRP_DrawImageEX(uVar2,iVar3 + 0x31,iVar8 + -2,4,0,0);
  }
  return;
}

