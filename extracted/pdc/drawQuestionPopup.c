// drawQuestionPopup @ 00037ab0

void drawQuestionPopup(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = getPopupInfo();
  puVar2 = (undefined4 *)getPopupArea();
  iVar5 = iVar1 + 0x88;
  if (iVar5 != 0) {
    GRP_SetScale(0);
    drawGameUIBox(puVar2[2],puVar2[3],puVar2[4],puVar2[5],0,1);
    iVar4 = puVar2[4];
    iVar3 = getStrHalfHeight(iVar5,iVar4 + -0x14);
    drawSimpleText(iVar5,*puVar2,((puVar2[1] - ((int)puVar2[5] >> 3)) - iVar3) + -5,iVar4 + -0x28,3,
                   1,*(undefined4 *)(iVar1 + 0x84));
    drawGameUIWidthBox(puVar2[8],puVar2[9],puVar2[0xc],0,0x10);
    drawGameUIWidthBox(puVar2[10],puVar2[0xb],puVar2[0xc],0,0x10);
    drawImageAlphabet(DAT_00037b7c + 0x37b48,((int)puVar2[0xc] >> 1) + puVar2[8],
                      ((int)puVar2[0xd] >> 1) + puVar2[9],4,0,1,0,0);
    drawImageAlphabet(DAT_00037b80 + 0x37b6a,((int)puVar2[0xc] >> 1) + puVar2[10],
                      ((int)puVar2[0xd] >> 1) + puVar2[0xb],4,0,1,0,0);
  }
  return;
}

