// drawUploadSaveData @ 0002e760

void drawUploadSaveData(void)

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
  drawImageAlphabet(DAT_0002e8cc + 0x2e78e,0x46,puVar1[3] + -0x19,4,0,1,0,0);
  drawGameUIBox(puVar1[2],puVar1[3],*puVar1,puVar1[1],0,0);
  drawGameUISubjectBox(puVar2[3],puVar2[4],*puVar2,puVar2[1],0xcc);
  drawGameUISubjectBox(puVar2[3],puVar2[4] + puVar2[8],*puVar2,puVar2[1],0xcc);
  drawGameUIWidthBox(puVar1[4],puVar1[5],0x42,4,0x10);
  drawImageAlphabet(DAT_0002e8d0 + 0x2e7ec,puVar1[4],puVar1[5],4,0,1,0,0);
  iVar6 = *(int *)(DAT_0002e8d8 + 0x2e806);
  __aeabi_idivmod(**(undefined4 **)(DAT_0002e8d4 + 0x2e802),0xc);
  iVar6 = puVar1[5] + -2 + *(int *)((extraout_r1 >> 1) * 4 + iVar6);
  drawUpArrow(puVar1[4] + -0x16,iVar6,4);
  drawUpArrow(puVar1[4] + 0x16,iVar6,4);
  GRP_SetColor(DAT_0002e8dc);
  GL_DrawString(DAT_0002e8e0 + 0x2e846,puVar2[3] + 6,puVar2[4] + 10,3);
  GRP_SetColor(DAT_0002e8e4);
  iVar4 = puVar2[1];
  iVar3 = puVar2[4];
  iVar6 = getNothingServerSaveData();
  if (iVar6 == 0) {
    iVar6 = DAT_0002e8ec + 0x2e870;
  }
  else {
    iVar6 = DAT_0002e8e8 + 0x2e86a;
  }
  GL_DrawString(iVar6,puVar2[5],iVar3 + 0x14 + (iVar4 + -0x13 >> 1),4);
  GRP_SetColor(DAT_0002e8f0);
  GL_DrawString(DAT_0002e8f4 + 0x2e890,puVar2[3] + 6,puVar2[4] + puVar2[8] + 10,3);
  GRP_SetColor(DAT_0002e8f8);
  iVar3 = puVar2[1];
  iVar5 = puVar2[4];
  iVar4 = puVar2[8];
  iVar6 = checkSaveFile();
  if (iVar6 == 0) {
    iVar6 = DAT_0002e900 + 0x2e8be;
  }
  else {
    iVar6 = DAT_0002e8fc + 0x2e8b8;
  }
  GL_DrawString(iVar6,puVar2[5],iVar5 + 0x14 + (iVar3 + -0x13 >> 1) + iVar4,4);
  drawCancelButton();
  return;
}

