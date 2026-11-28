// drawItemSelectPopup2 @ 000425a8

void drawItemSelectPopup2(int param_1)

{
  short *psVar1;
  char *pcVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  iVar3 = DAT_0004263c + 0x425b4;
  piVar4 = *(int **)(iVar3 + DAT_00042640);
  iVar5 = *piVar4;
  drawInvenPopup(0,iVar5 + -0x96,0x104,100);
  pcVar2 = *(char **)(iVar3 + DAT_00042644);
  drawItemTmpInven2(param_1,0x1e,iVar5 + -0x6c,(int)*pcVar2,0);
  GRP_SetColor(DAT_00042648);
  GL_DrawString(*(undefined4 *)(iVar3 + DAT_0004264c),0x78,iVar5 + -0x8c,1);
  if (**(int **)(iVar3 + DAT_00042650) != 0) {
    iVar5 = **(int **)(iVar3 + DAT_00042654);
    **(int **)(iVar3 + DAT_00042650) = iVar5;
    iVar3 = (int)*(char *)(iVar5 + *pcVar2);
    if ((-1 < iVar3) && (psVar1 = (short *)(param_1 + iVar3 * 0x6a), -1 < *psVar1)) {
      drawItemSimpleInfo(psVar1,0,*piVar4 + -0x34,0);
    }
  }
  return;
}

