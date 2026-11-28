// drawForgeEquipCraft @ 000489c8

void drawForgeEquipCraft(void)

{
  char cVar1;
  short sVar2;
  char cVar3;
  char extraout_r1;
  int iVar4;
  char *pcVar5;
  int *piVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  int iVar15;
  undefined4 uVar16;
  undefined4 local_38;
  undefined4 local_34;
  char local_28 [4];
  char local_24 [16];
  
  memset(&local_38,0,0x20);
  local_38 = DAT_00048d24;
  iVar9 = DAT_00048d28 + 0x489e4;
  iVar13 = 0;
  local_34 = DAT_00048d2c;
  local_28[0] = s_Alchemy_00048d30[0];
  local_28[1] = s_Alchemy_00048d30[1];
  local_28[2] = s_Alchemy_00048d30[2];
  local_28[3] = s_Alchemy_00048d30[3];
  local_24[0] = s_Alchemy_00048d30[4];
  local_24[1] = s_Alchemy_00048d30[5];
  local_24[2] = s_Alchemy_00048d30[6];
  local_24[3] = s_Alchemy_00048d30[7];
  pcVar5 = *(char **)(iVar9 + DAT_00048d38);
  cVar1 = *pcVar5;
  cVar3 = __divsi3((int)cVar1,6);
  __aeabi_idivmod((int)cVar1);
  piVar14 = *(int **)(iVar9 + DAT_00048d3c);
  piVar10 = *(int **)(iVar9 + DAT_00048d40);
  drawGameUIBox(0,0,*piVar14,*piVar10,0,2);
  drawGameUIWidthBox(4,4,0x5a,0,0x11);
  GRP_SetColor(DAT_00048d44);
  GL_SetFontType(2);
  drawThickString(DAT_00048d48 + 0x48a60,0x31,0xe,4);
  GL_SetFontType(1);
  drawGameUIWidthBox(0x73,0x14,0x3c,0,0x10);
  GRP_SetColor(DAT_00048d4c);
  GL_DrawString(&local_38,0x91,0x1f,4);
  drawGameUIWidthBox(0xb4,0x14,0x3c,0,0x10);
  GRP_SetColor(DAT_00048d50);
  GL_DrawString(local_28,0xd2,0x1f,4);
  piVar6 = *(int **)(iVar9 + DAT_00048d54);
  iVar7 = *piVar6;
  GRP_SetColor(DAT_00048d58);
  iVar15 = 0x3a;
  GRP_FillBox(iVar7 + 10,0x28,(*piVar14 >> 1) + -0x14,*piVar10 + -0x41,0,2);
  do {
    iVar11 = (int)(short)(cVar3 * 6);
    iVar7 = *(int *)(iVar9 + DAT_00048d60);
    sVar2 = *(short *)(iVar11 * 0xe + iVar7 + iVar13 * 0xe);
    GRP_SetColor(DAT_00048d5c);
    GRP_FillBox(0x14,iVar15 + -3,0xdc,0x15,0,2);
    if ((short)iVar13 == (short)extraout_r1) {
      GRP_SetColor(DAT_00048d64);
      GRP_FillBox(0x14,iVar15 + -3,0xdc,0x15,0,2);
    }
    if (iVar13 + iVar11 < 0x22) {
      iVar4 = *(int *)(iVar9 + DAT_00048d6c);
      iVar12 = (int)sVar2;
      if (*(char *)(iVar11 + *(int *)(iVar9 + DAT_00048d68) + iVar13) == '\0') {
        GRP_DrawImage(*(undefined4 *)(*(int *)(iVar9 + DAT_00048d84) + 0xcc),0x18,iVar15 + -2,0,0);
        GRP_SetColor(DAT_00048d80);
      }
      else {
        iVar11 = *(int *)(iVar9 + DAT_00048d74) + iVar12 * 9;
        GRP_DrawSubImage(0x18,iVar15 + -1,0x12,0x12,
                         *(undefined4 *)(*(char *)(iVar11 + 8) * 4 + *(int *)(iVar9 + DAT_00048d70))
                         ,*(char *)(iVar11 + 3) * 0x12,0,0,0);
        if ((short)iVar13 == (short)extraout_r1) {
          uVar8 = DAT_00048d78;
        }
        else {
          uVar8 = DAT_00048d7c;
        }
        GRP_SetColor(uVar8);
        iVar11 = getCheckCraftAlchemy((int)(((uint)(ushort)(cVar3 * 6) + iVar13) * 0x10000) >> 0x10)
        ;
        if (iVar11 == 0) {
          GRP_SetColor(DAT_00048d80);
        }
      }
      GL_DrawString(iVar4 + iVar12 * 0x2d,0x8c,iVar15,1);
    }
    iVar13 = iVar13 + 1;
    iVar15 = iVar15 + 0x25;
  } while (iVar13 != 6);
  iVar13 = (int)*pcVar5;
  if (iVar13 < 0x22) {
    if (*(char *)(*(int *)(iVar9 + DAT_00048d68) + iVar13) == '\0') {
      GRP_SetColor(DAT_00048e48);
      iVar7 = DAT_00048e4c + 0x48db8;
      iVar13 = *piVar6 + (*piVar6 >> 1);
      iVar15 = **(int **)(iVar9 + DAT_00048e50);
    }
    else {
      iVar4 = (int)*(short *)(iVar7 + iVar13 * 0xe);
      GL_SetFontType(1);
      iVar13 = *piVar6;
      iVar15 = *(int *)(iVar9 + DAT_00048d84);
      GRP_DrawImage(*(undefined4 *)(iVar15 + 0x8c),iVar13 + 0x16,0x34,0,0);
      iVar11 = *(int *)(iVar9 + DAT_00048d74);
      iVar7 = iVar4 * 9;
      GRP_DrawSubImage(iVar13 + 0x19,0x36,0x12,0x12,
                       *(undefined4 *)
                        (*(char *)(iVar11 + iVar7 + 8) * 4 + *(int *)(iVar9 + DAT_00048d70)),
                       *(char *)(iVar11 + iVar7 + 3) * 0x12,0,0,0);
      GL_DrawString(iVar4 * 0x2d + *(int *)(iVar9 + DAT_00048d6c),iVar13 + 0x37,0x37,0);
      GRP_SetColor(DAT_00048d88);
      GL_SetFontType(1);
      GL_DrawString(*(char *)(iVar7 + iVar11) * 0x1d + *(int *)(iVar9 + DAT_00048d8c),iVar13 + 0xd2,
                    0x5a,2);
      iVar7 = checkEquipItem((int)*(char *)(iVar7 + iVar11));
      if (iVar7 == 0) {
        iVar7 = 0;
        if (DAT_00048d90 < iVar4) {
          iVar7 = iVar4 + DAT_00048d94;
        }
        drawSimpleText(iVar7 * 0x99 + *(int *)(iVar9 + DAT_00048d98),iVar13 + 0x1e,0x6e,0xb4,5,0,
                       DAT_00048d9c);
      }
      iVar13 = iVar13 + 0x78;
      GRP_DrawImage(*(undefined4 *)(iVar15 + 0xc0),iVar13,*piVar10 + -0x3c,1,0);
      GRP_SetColor(DAT_00048da0);
      iVar7 = DAT_00048da4 + 0x48d20;
      iVar15 = *piVar10 + -0x30;
    }
    GL_DrawString(iVar7,iVar13,iVar15,4);
  }
  iVar13 = 0x6a;
  iVar7 = 0;
  do {
    iVar15 = __divsi3((int)*pcVar5,6);
    iVar11 = *(int *)(iVar9 + DAT_00048e54);
    if (iVar15 == iVar7) {
      uVar8 = *(undefined4 *)(iVar11 + 0x10);
      uVar16 = 0;
      iVar15 = iVar7 * 10 + 0x6a;
    }
    else {
      uVar8 = *(undefined4 *)(iVar11 + 0x10);
      uVar16 = 6;
      iVar15 = iVar13;
    }
    iVar7 = iVar7 + 1;
    GRP_DrawSubImage(iVar15,DAT_00048e58,6,6,uVar8,uVar16,0,0,1);
    iVar13 = iVar13 + 10;
  } while (iVar7 != 6);
  GRP_DrawImage(*(undefined4 *)(iVar11 + 0x98),0x1e,0x11e,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar11 + 0x9c),0xeb,0x11e,4,1);
  return;
}

