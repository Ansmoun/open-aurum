// drawMiniMap @ 00051098

void drawMiniMap(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  short *psVar5;
  int iVar6;
  
  iVar3 = DAT_00051184 + 0x510a4;
  piVar2 = *(int **)(iVar3 + DAT_00051188);
  iVar1 = *piVar2;
  piVar4 = *(int **)(iVar3 + DAT_0005118c);
  iVar6 = *piVar4;
  drawDarkBackground();
  drawGameUIBox(*piVar2,*piVar4,200,200,4,8);
  drawDetailMiniMap2(*piVar2 - (**(int **)(iVar3 + DAT_00051190) >> 1),
                     *piVar4 - (**(int **)(iVar3 + DAT_00051194) >> 1));
  drawGameUIWidthBox(*piVar2,iVar6 + -0x82,0xdc,1,0x13);
  GRP_SetColor(DAT_00051198);
  psVar5 = *(short **)(iVar3 + DAT_0005119c);
  GL_DrawString(*psVar5 * 0x31 + *(int *)(iVar3 + DAT_000511a0),*piVar2,iVar6 + -0x78,4);
  if (0 < *(short *)(*(int *)(iVar3 + DAT_000511a4) + *psVar5 * 0x24 + 0x1c)) {
    GRP_SetColor(0);
    GRP_SetAlpha(0x7d);
    GRP_FillBox(iVar1 + -0x1e,iVar6 + 0x73,0x96,0x14,0,0);
    GRP_SetColor(DAT_000511a8);
    if (**(char **)(iVar3 + DAT_000511ac) == '\x01') {
      iVar3 = DAT_000511b0 + 0x51172;
    }
    else {
      iVar3 = DAT_000511b4 + 0x5117a;
    }
    GL_DrawString(iVar3,iVar1 + 0x2d,iVar6 + 0x75,1);
  }
  drawCancelButton();
  return;
}

