// drawNetworkGiftMenu @ 0002ecb8

void drawNetworkGiftMenu(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_38 [16];
  undefined1 auStack_28 [13];
  undefined1 auStack_1b [7];
  
  piVar1 = (int *)getBoxUIInfo();
  puVar2 = (undefined4 *)getButtonUIInfo();
  memset(auStack_38,0,0x20);
  memcpy(auStack_38,(void *)(DAT_0002edc0 + 0x2ecdc),0x10);
  memcpy(auStack_28,(void *)(DAT_0002edc4 + 0x2ed50),0xd);
  memset(auStack_1b,0,3);
  iVar3 = getSelectIndex();
  drawGameUIBox(piVar1[2],piVar1[3],*piVar1,piVar1[1],0,2);
  drawGameUIBox(piVar1[2] + 0x27,piVar1[3] + 0x29,*piVar1 + -0x4e,piVar1[1] + -0x42,0,3);
  drawGameUIWidthBox(piVar1[2] + 4,piVar1[3] + 4,100,0,0x11);
  GRP_SetColor(DAT_0002edc8);
  drawThickString(DAT_0002edcc + 0x2ed58,piVar1[2] + 0x34,piVar1[3] + 0xe,4);
  iVar7 = 0;
  do {
    drawGameUIWidthBox(puVar2[3],iVar7 * puVar2[8] + puVar2[4],*puVar2,0,0x10);
    if (iVar7 == iVar3) {
      uVar4 = DAT_0002edd0;
    }
    else {
      uVar4 = DAT_0002edd4;
    }
    GRP_SetColor(uVar4);
    iVar5 = iVar7 * 0x10;
    iVar6 = iVar7 * puVar2[8];
    iVar7 = iVar7 + 1;
    GL_DrawString(auStack_38 + iVar5,puVar2[5],puVar2[4] + puVar2[2] + iVar6,4);
  } while (iVar7 != 2);
  drawUDCursor(puVar2[3],puVar2[4],*puVar2,puVar2[1],puVar2[7],iVar3);
  drawCancelButton();
  return;
}

