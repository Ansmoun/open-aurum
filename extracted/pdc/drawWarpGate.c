// drawWarpGate @ 000507ec

void drawWarpGate(void)

{
  char cVar1;
  int iVar2;
  char extraout_r1;
  short sVar3;
  int iVar4;
  char *pcVar5;
  undefined4 uVar6;
  int iVar7;
  int *piVar8;
  char *__dest;
  int iVar9;
  int iVar10;
  int *piVar11;
  short sVar12;
  int iVar13;
  undefined4 uVar14;
  int local_44;
  int local_40;
  char *local_30;
  
  iVar10 = DAT_00050a94 + 0x507f8;
  pcVar5 = *(char **)(iVar10 + DAT_00050a98);
  iVar7 = (int)*pcVar5;
  cVar1 = __divsi3(iVar7,5);
  __aeabi_idivmod(iVar7,5);
  piVar11 = *(int **)(iVar10 + DAT_00050a9c);
  iVar13 = *piVar11;
  piVar8 = *(int **)(iVar10 + DAT_00050aa0);
  iVar7 = *piVar8;
  drawDarkBackground();
  drawGameUIBox(iVar13 + -0x8c,iVar7 + -0x7c,0x118,0x10e,0,2);
  drawGameUIWidthBox(iVar13 + -0x88,iVar7 + -0x78,100,0,0x11);
  GRP_SetColor(DAT_00050aa4);
  GL_SetFontType(2);
  drawThickString(DAT_00050aa8 + 0x50888,iVar13 + -0x55,iVar7 + -0x6e,4);
  GL_SetFontType(1);
  iVar7 = *piVar11;
  iVar13 = (int)(short)(cVar1 * 5);
  local_40 = 0;
  local_30 = (char *)(iVar13 * 3 + *(int *)(iVar10 + DAT_00050aac));
  local_44 = *piVar8 + -0x44;
  do {
    GRP_SetColor(DAT_00050ab0);
    GRP_FillBox(iVar7 + -0x78,local_44 + -3,0xf0,0x15,0,2);
    sVar3 = (short)local_40;
    sVar12 = (short)extraout_r1;
    if (sVar3 == sVar12) {
      GRP_SetColor(DAT_00050ab4);
      GRP_FillBox(iVar7 + -0x78,local_44 + -3,0xf0,0x15,0,2);
    }
    if (local_40 + iVar13 < 9) {
      iVar4 = *(int *)(iVar10 + DAT_00050abc);
      if (*(char *)(*(int *)(iVar10 + DAT_00050ab8) + iVar13 + local_40) == '\0') {
        GRP_DrawImage(*(undefined4 *)(*(int *)(iVar10 + DAT_00050acc) + 0xcc),iVar7 + -0x73,
                      local_44 + -2,0,0);
        if (sVar12 == sVar3) {
          uVar6 = DAT_00050ac4;
        }
        else {
          uVar6 = DAT_00050ad4;
        }
        GRP_SetColor(uVar6);
        __dest = (char *)(iVar4 + *local_30 * 0x31);
      }
      else {
        if ((int)**(short **)(iVar10 + DAT_00050ac0) == (int)*local_30) {
          if (sVar12 == sVar3) {
            uVar6 = DAT_00050ac4;
          }
          else {
            uVar6 = DAT_00050ac8;
          }
          GRP_SetColor(uVar6);
          GRP_DrawSubImage(iVar7 + -0x73,local_44 + -2,0x10,0x10,
                           *(undefined4 *)(*(int *)(iVar10 + DAT_00050acc) + 0xe8),0,0,0,1);
        }
        else {
          if (sVar12 == sVar3) {
            uVar6 = DAT_00050ac4;
          }
          else {
            uVar6 = DAT_00050ac8;
          }
          GRP_SetColor(uVar6);
        }
        __dest = *(char **)(iVar10 + DAT_00050ad0);
        strcpy(__dest,(char *)(iVar4 + *local_30 * 0x31));
      }
      GL_DrawString(__dest,iVar7 + 10,local_44,1);
    }
    local_40 = local_40 + 1;
    local_30 = local_30 + 3;
    local_44 = local_44 + 0x1f;
  } while (local_40 != 5);
  iVar4 = 0;
  iVar7 = *piVar8;
  iVar13 = *piVar11;
  local_44 = iVar13 + -8;
  do {
    iVar2 = __divsi3((int)*pcVar5,5);
    iVar9 = *(int *)(iVar10 + DAT_00050ad8);
    if (iVar2 == iVar4) {
      uVar6 = *(undefined4 *)(iVar9 + 0x10);
      uVar14 = 0;
      iVar2 = iVar13 + -8 + iVar4 * 10;
    }
    else {
      uVar6 = *(undefined4 *)(iVar9 + 0x10);
      uVar14 = 6;
      iVar2 = local_44;
    }
    GRP_DrawSubImage(iVar2,iVar7 + 0x72,6,6,uVar6,uVar14,0,0,1);
    iVar4 = iVar4 + 1;
    local_44 = local_44 + 10;
  } while (iVar4 != 2);
  iVar7 = iVar7 + 0x75;
  GRP_DrawImage(*(undefined4 *)(iVar9 + 0x98),*piVar11 + -0x5a,iVar7,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar9 + 0x9c),*piVar11 + 0x5a,iVar7,4,1);
  return;
}

