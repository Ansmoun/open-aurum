// drawDownloadSaveData @ 0002ea0c

void drawDownloadSaveData(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int extraout_r1;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  puVar1 = (undefined4 *)getBoxUIInfo();
  puVar2 = (undefined4 *)getButtonUIInfo();
  drawGameUIWidthBox(0,puVar1[3] + -0x23,0x8d,0,0x11);
  GRP_SetColor(DAT_0002eb74);
  drawThickString(DAT_0002eb78 + 0x2ea40,0x46,puVar1[3] + -0x19,4);
  drawGameUIBox(puVar1[2],puVar1[3],*puVar1,puVar1[1],0,0);
  drawGameUISubjectBox(puVar2[3],puVar2[4],*puVar2,puVar2[1],0xcc);
  drawGameUISubjectBox(puVar2[3],puVar2[4] + puVar2[8],*puVar2,puVar2[1],0xcc);
  drawGameUIWidthBox(puVar1[4],puVar1[5],0x58,4,0x10);
  drawImageAlphabet(DAT_0002eb7c + 0x2ea94,puVar1[4],puVar1[5],4,0,1,1,0);
  iVar6 = *(int *)(DAT_0002eb84 + 0x2eaae);
  __aeabi_idivmod(**(undefined4 **)(DAT_0002eb80 + 0x2eaaa),0xc);
  iVar6 = puVar1[5] + -1 + *(int *)((extraout_r1 >> 1) * 4 + iVar6);
  drawDownArrow(puVar1[4] + -0x20,iVar6,4);
  drawDownArrow(puVar1[4] + 0x20,iVar6,4);
  GRP_SetColor(DAT_0002eb88);
  GL_DrawString(DAT_0002eb8c + 0x2eaee,puVar2[3] + 6,puVar2[4] + 10,3);
  GRP_SetColor(DAT_0002eb90);
  iVar4 = puVar2[1];
  iVar3 = puVar2[4];
  iVar6 = getNothingServerSaveData();
  if (iVar6 == 0) {
    iVar6 = DAT_0002eb98 + 0x2eb18;
  }
  else {
    iVar6 = DAT_0002eb94 + 0x2eb12;
  }
  GL_DrawString(iVar6,puVar2[5],iVar3 + 0x14 + (iVar4 + -0x13 >> 1),4);
  GRP_SetColor(DAT_0002eb9c);
  GL_DrawString(DAT_0002eba0 + 0x2eb38,puVar2[3] + 6,puVar2[4] + puVar2[8] + 10,3);
  GRP_SetColor(DAT_0002eba4);
  iVar3 = puVar2[1];
  iVar5 = puVar2[4];
  iVar4 = puVar2[8];
  iVar6 = checkSaveFile();
  if (iVar6 == 0) {
    iVar6 = DAT_0002ebac + 0x2eb66;
  }
  else {
    iVar6 = DAT_0002eba8 + 0x2eb60;
  }
  GL_DrawString(iVar6,puVar2[5],iVar5 + 0x14 + (iVar3 + -0x13 >> 1) + iVar4,4);
  drawCancelButton();
  return;
}

