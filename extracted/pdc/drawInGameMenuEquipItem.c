// drawInGameMenuEquipItem @ 00041528

void drawInGameMenuEquipItem(void)

{
  int iVar1;
  undefined4 uVar2;
  int extraout_r1;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  undefined4 local_f0 [4];
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 local_cc [4];
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 local_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 local_a8 [4];
  undefined4 local_98;
  undefined4 local_88;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_48;
  undefined1 auStack_44 [12];
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_28;
  undefined4 local_24;
  
  memset(local_a8,0,0x90);
  iVar5 = 0;
  local_a8[0] = DAT_0004171c;
  local_58 = DAT_00041720;
  local_98 = DAT_00041724;
  local_88 = DAT_00041728;
  local_78 = DAT_0004172c;
  iVar4 = DAT_00041730 + 0x4155a;
  local_74 = DAT_00041734;
  local_54 = DAT_00041734;
  local_48 = DAT_00041738;
  memset(auStack_44,0,0xc);
  local_38 = DAT_0004173c;
  local_34 = 0x54;
  local_28 = DAT_00041740;
  local_24 = 0x53;
  local_f0[0] = *(undefined4 *)(DAT_00041744 + 0x415c2);
  local_f0[1] = *(undefined4 *)(DAT_00041744 + 0x415c6);
  local_f0[2] = *(undefined4 *)(DAT_00041744 + 0x415ca);
  local_f0[3] = *(undefined4 *)(DAT_00041744 + 0x415ce);
  uStack_e0 = *(undefined4 *)(DAT_00041744 + 0x415d2);
  uStack_dc = *(undefined4 *)(DAT_00041744 + 0x415d6);
  local_d8 = *(undefined4 *)(DAT_00041744 + 0x415da);
  uStack_d4 = *(undefined4 *)(DAT_00041744 + 0x415de);
  uStack_d0 = *(undefined4 *)(DAT_00041744 + 0x415e2);
  local_cc[0] = *(undefined4 *)(DAT_00041744 + 0x415e6);
  local_cc[1] = *(undefined4 *)(DAT_00041744 + 0x415ea);
  local_cc[2] = *(undefined4 *)(DAT_00041744 + 0x415ee);
  local_cc[3] = *(undefined4 *)(DAT_00041744 + 0x415f2);
  uStack_bc = *(undefined4 *)(DAT_00041744 + 0x415f6);
  uStack_b8 = *(undefined4 *)(DAT_00041744 + 0x415fa);
  local_b4 = *(undefined4 *)(DAT_00041744 + 0x415fe);
  uStack_b0 = *(undefined4 *)(DAT_00041744 + 0x41602);
  uStack_ac = *(undefined4 *)(DAT_00041744 + 0x41606);
  piVar11 = *(int **)(iVar4 + DAT_00041748);
  iVar7 = *piVar11;
  piVar8 = *(int **)(iVar4 + DAT_0004174c);
  drawGameUIBox(0,0,*piVar8,iVar7,0,2);
  drawGameUIWidthBox(4,4,0x5a,0,0x11);
  GRP_SetColor(DAT_00041750);
  GL_SetFontType(2);
  drawThickString(DAT_00041754 + 0x415e2,0x31,0xe,4);
  GL_SetFontType(0);
  iVar10 = DAT_00041758;
  do {
    if (iVar5 != 4) {
      iVar9 = 0;
      if (iVar5 - 3U < 3) {
        iVar9 = (int)*(char *)(iVar5 + iVar10 + 0x415ff);
      }
      __aeabi_idivmod(iVar5,3);
      iVar9 = extraout_r1 * 0x29 + 0x43 + iVar9;
      iVar1 = __divsi3(iVar5,3);
      GRP_SetScale(3);
      GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar4 + DAT_0004175c) + 0x8c),iVar9 + 0xc,
                      iVar1 * 0x2c + 0x50,4,0,0);
      GRP_SetScale(0);
      uVar3 = local_f0[iVar5];
      uVar2 = getEquipPosX(iVar9,0x18,uVar3);
      uVar3 = getEquipPosY(iVar1 * 0x2c + 0x44,0x18,uVar3);
      drawImageAlphabet(local_a8 + iVar5 * 4,uVar2,uVar3,local_cc[iVar5],0,1,3,0);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 != 9);
  drawEquipDetail(10,(**(int **)(iVar4 + DAT_00041760) - (iVar7 >> 1)) + 100);
  drawCharEquip(0,0);
  piVar6 = *(int **)(iVar4 + DAT_00041764);
  iVar10 = *piVar6;
  GRP_SetColor(DAT_00041768);
  GRP_FillBox(iVar10 + 10,0x28,(*piVar8 >> 1) + -0x14,*piVar11 + -0x41,0,2);
  if (**(int **)(iVar4 + DAT_0004176c) == 1) {
    iVar10 = **(char **)(iVar4 + DAT_00041770) * 0x6a;
    if (-1 < *(short *)(iVar10 + *(int *)(iVar4 + DAT_00041774))) {
      drawItemSimpleInfo2(iVar10 + *(int *)(iVar4 + DAT_00041774),*piVar6 + 10,0x1e);
    }
  }
  GL_SetFontType(1);
  drawCancelButton();
  return;
}

