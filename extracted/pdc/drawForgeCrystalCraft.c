// drawForgeCrystalCraft @ 000482ec

void drawForgeCrystalCraft(void)

{
  short sVar1;
  char cVar2;
  undefined4 uVar3;
  char extraout_r1;
  char *pcVar4;
  int *piVar5;
  int iVar6;
  char *__dest;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  int iVar15;
  undefined4 uVar16;
  int local_64;
  undefined4 local_38;
  undefined4 local_34;
  char local_28 [4];
  char local_24 [16];
  
  memset(&local_38,0,0x20);
  local_38 = DAT_00048640;
  iVar8 = DAT_00048644 + 0x48308;
  iVar13 = 0;
  local_34 = DAT_00048648;
  local_28[0] = s_Alchemy_0004864c[0];
  local_28[1] = s_Alchemy_0004864c[1];
  local_28[2] = s_Alchemy_0004864c[2];
  local_28[3] = s_Alchemy_0004864c[3];
  local_24[0] = s_Alchemy_0004864c[4];
  local_24[1] = s_Alchemy_0004864c[5];
  local_24[2] = s_Alchemy_0004864c[6];
  local_24[3] = s_Alchemy_0004864c[7];
  pcVar4 = *(char **)(iVar8 + DAT_00048654);
  iVar9 = (int)*pcVar4;
  cVar2 = __divsi3(iVar9,6);
  __aeabi_idivmod(iVar9);
  piVar14 = *(int **)(iVar8 + DAT_00048658);
  piVar10 = *(int **)(iVar8 + DAT_0004865c);
  drawGameUIBox(0,0,*piVar14,*piVar10,0,2);
  drawGameUIWidthBox(4,4,0x5a,0,0x11);
  GRP_SetColor(DAT_00048660);
  GL_SetFontType(2);
  drawThickString(DAT_00048664 + 0x48384,0x31,0xe,4);
  GL_SetFontType(1);
  drawGameUIWidthBox(0x73,0x14,0x3c,0,0x10);
  GRP_SetColor(DAT_00048668);
  GL_DrawString(&local_38,0x91,0x1f,4);
  drawGameUIWidthBox(0xb4,0x14,0x3c,0,0x10);
  GRP_SetColor(DAT_0004866c);
  GL_DrawString(local_28,0xd2,0x1f,4);
  piVar5 = *(int **)(iVar8 + DAT_00048670);
  iVar9 = *piVar5;
  GRP_SetColor(DAT_00048674);
  GRP_FillBox(iVar9 + 10,0x28,(*piVar14 >> 1) + -0x14,*piVar10 + -0x41,0,2);
  local_64 = 0x37;
  do {
    iVar15 = (int)(short)(cVar2 * 6);
    iVar11 = *(int *)(iVar8 + DAT_00048678);
    sVar1 = *(short *)(iVar15 * 0xe + iVar11 + iVar13 * 0xe);
    GRP_SetColor(DAT_0004867c);
    GRP_FillBox(0x14,local_64,0xdc,0x15,0,2);
    iVar9 = (int)(short)extraout_r1;
    if ((short)iVar13 == iVar9) {
      GRP_SetColor(DAT_00048680);
      GRP_FillBox(0x14,local_64,0xdc,0x15,0,2);
    }
    if (iVar13 + iVar15 < 0x30) {
      iVar12 = (int)sVar1;
      iVar6 = *(int *)(iVar8 + DAT_00048688) + iVar12 * 9;
      GRP_DrawSubImage(0x18,local_64 + 2,0x12,0x12,
                       *(undefined4 *)(*(char *)(iVar6 + 8) * 4 + *(int *)(iVar8 + DAT_00048684)),
                       *(char *)(iVar6 + 3) * 0x12,0,0,0);
      if ((short)iVar13 == iVar9) {
        uVar3 = DAT_0004868c;
      }
      else {
        uVar3 = DAT_00048690;
      }
      GRP_SetColor(uVar3);
      iVar6 = getCheckCraftCrystal((int)(((uint)(ushort)(cVar2 * 6) + iVar13) * 0x10000) >> 0x10);
      if (iVar6 == 0) {
        GRP_SetColor(DAT_00048694);
      }
      __dest = *(char **)(iVar8 + DAT_00048698);
      strcpy(__dest,(char *)(iVar12 * 0x2d + *(int *)(iVar8 + DAT_0004869c)));
      GL_DrawString(__dest,0x8c,local_64 + 3,1);
    }
    iVar13 = iVar13 + 1;
    local_64 = local_64 + 0x25;
  } while (iVar13 != 6);
  if (iVar15 + iVar9 < 0x30) {
    iVar6 = 0;
    iVar12 = (int)*(short *)(iVar11 + (iVar15 + iVar9) * 0xe);
    GL_SetFontType(1);
    iVar15 = *piVar5;
    iVar9 = *(int *)(iVar8 + DAT_000486a0);
    GRP_DrawImage(*(undefined4 *)(iVar9 + 0x8c),iVar15 + 0x16,0x34,0,0);
    iVar13 = *(int *)(iVar8 + DAT_00048688);
    iVar11 = iVar13 + iVar12 * 9;
    GRP_DrawSubImage(iVar15 + 0x19,0x36,0x12,0x12,
                     *(undefined4 *)(*(char *)(iVar11 + 8) * 4 + *(int *)(iVar8 + DAT_00048684)),
                     *(char *)(iVar11 + 3) * 0x12,0,0,0);
    GL_DrawString(iVar12 * 0x2d + *(int *)(iVar8 + DAT_0004869c),iVar15 + 0x37,0x37,0);
    GRP_SetColor(DAT_000486a4);
    GL_SetFontType(1);
    GL_DrawString(*(char *)(iVar12 * 9 + iVar13) * 0x1d + *(int *)(iVar8 + DAT_000486a8),
                  iVar15 + 0xd2,0x5a,2);
    if (DAT_000486ac < iVar12) {
      iVar6 = iVar12 + DAT_000486b0;
    }
    drawSimpleText(iVar6 * 0x99 + *(int *)(iVar8 + DAT_000486b4),iVar15 + 0x1e,0x6e,0xb4,5,0,
                   DAT_000486b8);
    GRP_DrawImage(*(undefined4 *)(iVar9 + 0xc0),iVar15 + 0x78,*piVar10 + -0x3c,1,0);
    GRP_SetColor(DAT_000486bc);
    GL_DrawString(DAT_000486c0 + 0x48604,iVar15 + 0x78,*piVar10 + -0x30,4);
  }
  iVar13 = 0x62;
  iVar9 = 0;
  do {
    iVar11 = __divsi3((int)*pcVar4,6);
    iVar15 = *(int *)(iVar8 + DAT_000486c4);
    if (iVar11 == iVar9) {
      uVar7 = *(undefined4 *)(iVar15 + 0x10);
      uVar16 = 0;
      iVar11 = iVar9 * 10 + 0x62;
      uVar3 = DAT_000486c8;
    }
    else {
      uVar7 = *(undefined4 *)(iVar15 + 0x10);
      uVar16 = 6;
      iVar11 = iVar13;
      uVar3 = DAT_0004871c;
    }
    iVar9 = iVar9 + 1;
    GRP_DrawSubImage(iVar11,uVar3,6,6,uVar7,uVar16,0,0,1);
    iVar13 = iVar13 + 10;
  } while (iVar9 != 8);
  GRP_DrawImage(*(undefined4 *)(iVar15 + 0x98),0x1e,0x11e,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar15 + 0x9c),0xeb,0x11e,4,1);
  return;
}

