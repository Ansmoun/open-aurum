// drawBuyMultiItemPopup @ 0003884c

void drawBuyMultiItemPopup(void)

{
  short sVar1;
  int iVar2;
  char *__format;
  int iVar3;
  int iVar4;
  char *__dest;
  int iVar5;
  short *psVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = DAT_00038a84 + 0x38858;
  piVar7 = *(int **)(iVar8 + DAT_00038a88);
  iVar2 = *piVar7;
  iVar3 = **(int **)(iVar8 + DAT_00038a8c);
  iVar4 = **(int **)(iVar8 + DAT_00038a94);
  **(int **)(iVar8 + DAT_00038a90) = iVar4;
  sVar1 = *(short *)(**(char **)(iVar8 + DAT_00038a98) * 2 + iVar4);
  drawOkPopupBox(iVar2 + -0x78,iVar3 + -0x5a);
  GRP_DrawImage(*(undefined4 *)(*(int *)(iVar8 + DAT_00038a9c) + 0x44),iVar2 + 0x5f,iVar3 + -0x52,0,
                1);
  GRP_SetColor(DAT_00038aa0);
  iVar4 = (int)sVar1;
  __dest = *(char **)(iVar8 + DAT_00038aa4);
  strcpy(__dest,(char *)(iVar4 * 0x2d + *(int *)(iVar8 + DAT_00038aa8)));
  GL_DrawString(__dest,iVar2,iVar3 + -0x53,1);
  iVar9 = *(int *)(iVar8 + DAT_00038aac);
  GRP_DrawImage(*(undefined4 *)(iVar9 + 0x8c),*piVar7,iVar3 + -0x41,1,0);
  iVar5 = *(int *)(iVar8 + DAT_00038ab4) + iVar4 * 9;
  GRP_DrawSubImage(*piVar7,iVar3 + -0x3c,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar5 + 8) * 4 + *(int *)(iVar8 + DAT_00038ab0)),
                   *(char *)(iVar5 + 3) * 0x12,0,1,0);
  GRP_SetColor(DAT_00038aa0);
  GL_DrawString(*(undefined4 *)(iVar8 + DAT_00038ab8),iVar2,iVar3 + -0x19,1);
  GRP_SetColor(0);
  GRP_FillBox(*piVar7,iVar3,0x32,0xe,1,2);
  GRP_SetColor(DAT_00038aa0);
  __format = (char *)(DAT_00038abc + 0x38962);
  psVar6 = *(short **)(iVar8 + DAT_00038ac0);
  sprintf(__dest,__format,(int)*psVar6);
  GL_DrawString(__dest,iVar2,iVar3 + 6,4);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar7 + -0x32,iVar3,0x23,0x2e,*(undefined4 *)(iVar9 + 0x70),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar7 + 0x32,iVar3,0x23,0x2e,*(undefined4 *)(iVar9 + 0x74),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar7,iVar3 + -0xc,0x2e,0x23,*(undefined4 *)(iVar9 + 0x68),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar7,iVar3 + 0xe,0x2e,0x23,*(undefined4 *)(iVar9 + 0x6c),0,0,1,7,1);
  GRP_SetColor(DAT_00038ac4);
  iVar3 = iVar3 + 0x1a;
  GRP_FillBox(*piVar7,iVar3,0x8c,0xe,1,2);
  GRP_SetColor(DAT_00038ac8);
  GL_DrawString(DAT_00038acc + 0x38a50,iVar2 + -0x3c,iVar3,0);
  GRP_SetColor(DAT_00038ad0);
  sprintf(__dest,__format,(int)*psVar6 * *(int *)(iVar4 * 4 + *(int *)(iVar8 + DAT_00038ad4)));
  GL_DrawString(__dest,iVar2 + 0x3c,iVar3,2);
  return;
}

