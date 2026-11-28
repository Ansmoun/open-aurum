// drawCraftCrystalPopup @ 0003f684

void drawCraftCrystalPopup(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  
  iVar1 = getPopupArea();
  iVar9 = DAT_0003f820;
  drawGameUIBox(*(undefined4 *)(iVar1 + 8),*(undefined4 *)(iVar1 + 0xc),0xf0,0xb4,0,1);
  iVar9 = iVar9 + 0x3f6aa;
  piVar5 = *(int **)(iVar9 + DAT_0003f824);
  drawGameUIWidthBox(*piVar5 + -0x4b,*(int *)(iVar1 + 0xc) + 0x96,0x3e,0,0x10);
  drawGameUIWidthBox(*piVar5 + 0xe,*(int *)(iVar1 + 0xc) + 0x96,0x3e,0,0x10);
  drawImageAlphabet(DAT_0003f828 + 0x3f6e0,*piVar5 + -0x2c,*(int *)(iVar1 + 0xc) + 0x9b,1,0,1,0,0);
  drawImageAlphabet(DAT_0003f82c + 0x3f6fa,*piVar5 + 0x2d,*(int *)(iVar1 + 0xc) + 0x9b,1,0,1,0,0);
  iVar1 = *(int *)(iVar9 + DAT_0003f830);
  pcVar10 = *(char **)(iVar9 + DAT_0003f834);
  piVar7 = *(int **)(iVar9 + DAT_0003f838);
  drawItemSimpleInfoUsingItemIdForCraft
            ((int)*(short *)(*pcVar10 * 0xe + iVar1),*piVar5 + -0x5a,*piVar7 + -0x3c);
  iVar8 = *piVar7;
  iVar3 = *piVar5;
  iVar11 = (int)*(short *)(iVar1 + *pcVar10 * 0xe + 2);
  iVar1 = getItemTotalCount(*(undefined4 *)(iVar9 + DAT_0003f83c),
                            (int)**(char **)(iVar9 + DAT_0003f840),iVar11);
  if (iVar1 < 3) {
    uVar2 = DAT_0003f848;
  }
  else {
    uVar2 = DAT_0003f844;
  }
  GRP_SetColor(uVar2);
  pcVar10 = *(char **)(iVar9 + DAT_0003f84c);
  strcpy(pcVar10,(char *)(iVar11 * 0x2d + *(int *)(iVar9 + DAT_0003f850)));
  GL_DrawString(pcVar10,iVar3 + -0x46,iVar8 + 0x23,0);
  sprintf(pcVar10,(char *)(DAT_0003f854 + 0x3f7a2),iVar1,3);
  GL_DrawString(pcVar10,*piVar5,iVar8 + 10,1);
  iVar6 = 0;
  iVar12 = *(int *)(iVar9 + DAT_0003f858);
  iVar3 = iVar3 + -0x28;
  do {
    GRP_DrawImage(*(undefined4 *)(iVar12 + 0xc4),iVar3,iVar8 + -0xf,4,0);
    if ((short)iVar6 < iVar1) {
      iVar4 = *(int *)(iVar9 + DAT_0003f860) + iVar11 * 9;
      GRP_DrawSubImage(iVar3,iVar8 + -0xf,0x12,0x12,
                       *(undefined4 *)(*(char *)(iVar4 + 8) * 4 + *(int *)(iVar9 + DAT_0003f85c)),
                       *(char *)(iVar4 + 3) * 0x12,0,4,0);
    }
    iVar6 = iVar6 + 1;
    iVar3 = iVar3 + 0x28;
  } while (iVar6 != 3);
  return;
}

