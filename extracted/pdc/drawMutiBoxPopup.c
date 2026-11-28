// drawMutiBoxPopup @ 00037910

void drawMutiBoxPopup(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar1 = (int *)getPopupInfo();
  puVar2 = (undefined4 *)getPopupArea();
  piVar4 = piVar1 + 0x22;
  if (piVar4 != (int *)0x0) {
    drawSimpleBaseBGPopup(puVar2,DAT_00037978 + 0x3792e);
    if (*piVar1 != -1) {
      GRP_SetColor();
      GL_DrawString(piVar1 + 1,*puVar2,puVar2[3] + 0xc,1);
    }
    iVar5 = puVar2[4];
    iVar3 = getStrHalfHeight(piVar4,iVar5 + -0xf);
    drawSimpleText(piVar4,*puVar2,(puVar2[1] - iVar3) + -0x1e,iVar5 + -0x1e,3,1,piVar1[0x21]);
  }
  return;
}

