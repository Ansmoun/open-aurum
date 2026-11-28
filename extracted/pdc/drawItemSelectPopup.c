// drawItemSelectPopup @ 0004221c

void drawItemSelectPopup(int param_1)

{
  int iVar1;
  short *psVar2;
  char *pcVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  
  iVar4 = DAT_000422bc + 0x42228;
  piVar5 = *(int **)(iVar4 + DAT_000422c0);
  iVar1 = *piVar5;
  piVar6 = *(int **)(iVar4 + DAT_000422c4);
  iVar7 = *piVar6;
  drawInvenPopup(iVar1 + -0x8c,iVar7 + -0x8c,0x118,0x5a);
  pcVar3 = *(char **)(iVar4 + DAT_000422c8);
  drawItemTmpInven(param_1,*piVar5 + -100,iVar7 + -0x62,(int)*pcVar3,0);
  GRP_SetColor(DAT_000422cc);
  GL_DrawString(*(undefined4 *)(iVar4 + DAT_000422d0),iVar1,iVar7 + -0x82,1);
  if (**(int **)(iVar4 + DAT_000422d4) != 0) {
    iVar1 = **(int **)(iVar4 + DAT_000422d8);
    **(int **)(iVar4 + DAT_000422d4) = iVar1;
    iVar1 = (int)*(char *)(iVar1 + *pcVar3);
    if ((-1 < iVar1) && (psVar2 = (short *)(param_1 + iVar1 * 0x6a), -1 < *psVar2)) {
      drawItemSimpleInfo(psVar2,*piVar5 + -0x8c,*piVar6 + -0x34,0);
    }
  }
  return;
}

