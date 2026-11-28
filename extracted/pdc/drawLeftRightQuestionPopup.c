// drawLeftRightQuestionPopup @ 00037f50

void drawLeftRightQuestionPopup(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  
  iVar1 = getPopupInfo();
  puVar2 = (undefined4 *)getPopupArea();
  iVar4 = iVar1 + 0x88;
  if (iVar4 != 0) {
    piVar6 = (int *)(DAT_00038064 + 0x37f80);
    drawGameUIBox(puVar2[2],puVar2[3],puVar2[4],puVar2[5],0,1);
    iVar7 = *piVar6;
    GRP_DrawImage(*(undefined4 *)(iVar7 + 0x44),puVar2[2] + puVar2[4] + -0x19,puVar2[3] + 8,0,1);
    iVar5 = puVar2[4];
    iVar3 = getStrHalfHeight(iVar4,iVar5 + -0x14);
    drawSimpleText(iVar4,*puVar2,(puVar2[1] - ((int)puVar2[5] >> 3)) - iVar3,iVar5 + -0x28,3,1,
                   *(undefined4 *)(iVar1 + 0x84));
    drawGameUIWidthBox(puVar2[8],puVar2[9],puVar2[0xc],0,0x10);
    drawGameUIWidthBox(puVar2[10],puVar2[0xb],puVar2[0xc],0,0x10);
    GRP_SetColor(DAT_00038068);
    GL_DrawString(DAT_0003806c + 0x38004,((int)puVar2[0xc] >> 1) + puVar2[8],
                  ((int)puVar2[0xd] >> 1) + puVar2[9],4);
    GL_DrawString(DAT_00038070 + 0x3801e,((int)puVar2[0xc] >> 1) + puVar2[10],
                  ((int)puVar2[0xd] >> 1) + puVar2[0xb],4);
    if (**(char **)(DAT_00038074 + 0x3802e) == '\0') {
      iVar1 = puVar2[8];
      iVar4 = puVar2[9];
    }
    else {
      iVar1 = puVar2[10];
      iVar4 = puVar2[0xb];
    }
    GRP_DrawImage(*(undefined4 *)(iVar7 + 0x18),iVar1 + puVar2[0xc] + -0x14,
                  iVar4 + puVar2[0xd] + -10,0,0);
  }
  return;
}

