// drawInGameMenuSelect @ 00050534

void drawInGameMenuSelect(void)

{
  char cVar1;
  char *pcVar2;
  char extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  char *param0;
  int iVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int local_34;
  
  iVar9 = DAT_00050798;
  drawDarkBackground();
  iVar9 = iVar9 + 0x50544;
  piVar6 = *(int **)(iVar9 + DAT_0005079c);
  piVar10 = *(int **)(iVar9 + DAT_000507a0);
  drawGameUIBox(*piVar6 + -0xa0,*piVar10 + -0x78,0x140,0xf0,0,0);
  iVar7 = *piVar6;
  iVar8 = *piVar10;
  GRP_SetColor(DAT_000507a4);
  GL_SetFontType(1);
  local_34 = 0;
  iVar3 = *(int *)(iVar9 + DAT_000507a8);
  do {
    iVar4 = (int)(char)local_34;
    __aeabi_idivmod(iVar4,3);
    iVar12 = iVar7 + -0x6e + extraout_r1 * 0x6e;
    cVar1 = __divsi3(iVar4,3);
    iVar11 = cVar1 * 0x46;
    GRP_DrawSubImage(iVar12,iVar8 + -0x50 + iVar11,0x24,0x24,*(undefined4 *)(iVar3 + 0xb0),
                     extraout_r1 * 0x24,cVar1 * 0x24,4,0);
    if (iVar4 == 7) {
      pcVar2 = (char *)getCashDungeonPlayStruct();
      if (*pcVar2 == '\0') {
        if (**(short **)(iVar9 + DAT_000507e8) != 2) goto LAB_0005077c;
        iVar4 = DAT_000507b0 + 0x5060c;
      }
      else {
        iVar4 = DAT_000507ac + 0x50606;
      }
    }
    else if ((iVar4 == 6) && (iVar4 = canISave(), iVar4 == 0)) {
      iVar4 = DAT_000507b4 + 0x5061c;
    }
    else {
LAB_0005077c:
      iVar4 = local_34 * 0x10 + *(int *)(iVar9 + DAT_000507e4);
    }
    GL_DrawString(iVar4,iVar12,iVar8 + -0x3c + iVar11,1);
    local_34 = local_34 + 1;
  } while (local_34 != 9);
  if (**(char **)(iVar9 + DAT_000507b8) == '\x01') {
    puVar5 = (undefined4 *)(iVar3 + 0xb4);
  }
  else {
    if (**(char **)(iVar9 + DAT_000507b8) != '\x02') goto LAB_0005065e;
    puVar5 = (undefined4 *)(iVar3 + 0xb8);
  }
  GRP_DrawImage(*puVar5,iVar7 + -0x6e,iVar8 + -0x50,4,0);
LAB_0005065e:
  piVar6 = *(int **)(iVar9 + DAT_000507bc);
  if ((0 < *(int *)(*piVar6 + 0xc0)) &&
     (__aeabi_idivmod(**(undefined4 **)(iVar9 + DAT_000507c0),6), extraout_r1_00 < 3)) {
    GRP_DrawSubImage(iVar7 + -0x5c,iVar8 + -0x60,8,8,*(undefined4 *)(iVar3 + 0xfc),0x1e,0,0,0);
  }
  if ((0 < *(int *)(*piVar6 + 0xc4)) &&
     (__aeabi_idivmod(**(undefined4 **)(iVar9 + DAT_000507c0),6), extraout_r1_01 < 3)) {
    GRP_DrawSubImage(iVar7 + -0x5c,iVar8 + -0x1a,8,8,*(undefined4 *)(iVar3 + 0xfc),0x1e,8,0,0);
  }
  iVar7 = **(int **)(iVar9 + DAT_000507c4);
  GRP_SetAlpha(0x96);
  GRP_SetColor(DAT_000507c8);
  GRP_FillBox(5,iVar7 + -0x1e,0x96,0x1a,0,2);
  GRP_SetAlpha(0x96);
  GRP_SetColor(DAT_000507cc);
  GRP_DrawBox(5,iVar7 + -0x1e,0x96,0x1a,0,2);
  pcVar2 = (char *)getLocalizedString(DAT_000507d0 + 0x5072c);
  param0 = *(char **)(iVar9 + DAT_000507d4);
  sprintf(param0,(char *)(DAT_000507d8 + 0x5073c),pcVar2,**(int **)(iVar9 + DAT_000507dc));
  GRP_DrawImage(*(undefined4 *)(iVar3 + 0x114),10,iVar7 + -0x1b,0,0);
  GRP_SetColor(DAT_000507e0);
  GL_DrawString(param0,0x23,iVar7 + -0x19,0);
  drawCancelButton();
  return;
}

