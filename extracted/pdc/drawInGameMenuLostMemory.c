// drawInGameMenuLostMemory @ 0004cd6c

void drawInGameMenuLostMemory(void)

{
  char cVar1;
  char cVar2;
  int iVar3;
  char extraout_r1;
  short sVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  int *piVar8;
  undefined4 uVar9;
  int *piVar10;
  char *__dest;
  int iVar11;
  int iVar12;
  int *piVar13;
  short sVar14;
  int *piVar15;
  undefined4 uVar16;
  int local_44;
  int local_40;
  
  iVar12 = DAT_0004d03c + 0x4cd78;
  pcVar7 = *(char **)(iVar12 + DAT_0004d040);
  cVar1 = *pcVar7;
  cVar2 = __divsi3((int)cVar1,6);
  __aeabi_idivmod((int)cVar1);
  piVar10 = *(int **)(iVar12 + DAT_0004d044);
  piVar13 = *(int **)(iVar12 + DAT_0004d048);
  iVar3 = *piVar13;
  piVar15 = *(int **)(iVar12 + DAT_0004d04c);
  iVar5 = *piVar15 - (*piVar10 >> 1);
  piVar8 = *(int **)(iVar12 + DAT_0004d050);
  iVar6 = *piVar8 - (iVar3 >> 1);
  drawGameUIBox(iVar5,iVar6,*piVar10,iVar3,0,2);
  drawGameUIWidthBox(iVar5 + 4,iVar6 + 4,0x8c,0,0x11);
  GRP_SetColor(DAT_0004d054);
  GL_SetFontType(2);
  drawThickString(DAT_0004d058 + 0x4ce0e,iVar5 + 0x4a,iVar6 + 0xe,4);
  GL_SetFontType(1);
  local_40 = 0x3a;
  local_44 = 0;
  do {
    GRP_SetColor(DAT_0004d05c);
    GRP_FillBox(0x14,local_40 + -3,0xdc,0x15,0,2);
    sVar4 = (short)extraout_r1;
    sVar14 = (short)local_44;
    if (sVar14 == sVar4) {
      GRP_SetColor(DAT_0004d060);
      GRP_FillBox(0x14,local_40 + -3,0xdc,0x15,0,2);
    }
    iVar3 = *(int *)(iVar12 + DAT_0004d064);
    if (*(char *)((short)(cVar2 * 6) + iVar3 + local_44) == '\0') {
      if (sVar14 == sVar4) {
        uVar9 = DAT_0004d068;
      }
      else {
        uVar9 = DAT_0004d078;
      }
      GRP_SetColor(uVar9);
      GL_DrawString(DAT_0004d07c + 0x4ceda,0x8c,local_40,1);
      GRP_DrawImage(*(undefined4 *)(*(int *)(iVar12 + DAT_0004d080) + 0xcc),0x18,local_40 + -2,0,0);
    }
    else {
      if (sVar14 == sVar4) {
        uVar9 = DAT_0004d068;
      }
      else {
        uVar9 = DAT_0004d06c;
      }
      GRP_SetColor(uVar9);
      __dest = *(char **)(iVar12 + DAT_0004d070);
      strcpy(__dest,(char *)((local_44 + (short)(cVar2 * 6)) * 0x29 +
                            *(int *)(iVar12 + DAT_0004d074)));
      GL_DrawString(__dest,0x82,local_40,1);
    }
    local_44 = local_44 + 1;
    local_40 = local_40 + 0x25;
  } while (local_44 != 6);
  iVar5 = *piVar15;
  GRP_SetColor(DAT_0004d084);
  GRP_FillBox(iVar5 + 10,0x28,(*piVar10 >> 1) + -0x14,*piVar13 + -0x41,0,2);
  iVar5 = (int)*pcVar7;
  if (iVar5 < 0x1e) {
    if (*(char *)(iVar3 + iVar5) == '\x01') {
      iVar3 = *piVar15 + (*piVar15 >> 1);
      iVar6 = (*piVar10 >> 1) + -0x50;
      drawSimpleText(iVar5 * 0x29 + *(int *)(iVar12 + DAT_0004d074),iVar3,0x3c,iVar6,5,1,
                     DAT_0004d068);
      drawSimpleText(*pcVar7 * 0x1b1 + *(int *)(iVar12 + DAT_0004d088),iVar3,100,iVar6,5,1,
                     DAT_0004d08c);
    }
    else {
      GRP_SetColor(DAT_0004d08c);
      GL_DrawString(DAT_0004d090 + 0x4cfac,*piVar15 + (*piVar15 >> 1),*piVar8,1);
    }
  }
  iVar5 = 0x6e;
  iVar3 = 0;
  do {
    iVar6 = __divsi3((int)*pcVar7,6);
    iVar11 = *(int *)(iVar12 + DAT_0004d094);
    if (iVar6 == iVar3) {
      uVar9 = *(undefined4 *)(iVar11 + 0x10);
      uVar16 = 0;
      iVar6 = iVar3 * 10 + 0x6e;
    }
    else {
      uVar9 = *(undefined4 *)(iVar11 + 0x10);
      uVar16 = 6;
      iVar6 = iVar5;
    }
    iVar3 = iVar3 + 1;
    GRP_DrawSubImage(iVar6,DAT_0004d098,6,6,uVar9,uVar16,0,0,1);
    iVar5 = iVar5 + 10;
  } while (iVar3 != 5);
  GRP_DrawImage(*(undefined4 *)(iVar11 + 0x98),0x1e,0x11e,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar11 + 0x9c),0xeb,0x11e,4,1);
  drawCancelButton();
  return;
}

