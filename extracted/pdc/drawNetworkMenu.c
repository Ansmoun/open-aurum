// drawNetworkMenu @ 0002d984

void drawNetworkMenu(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_60 [13];
  undefined1 auStack_53 [11];
  undefined1 auStack_48 [23];
  undefined1 local_31;
  undefined1 auStack_30 [23];
  undefined1 local_19;
  
  puVar1 = (undefined4 *)getBoxUIInfo();
  puVar2 = (undefined4 *)getButtonUIInfo();
  iVar3 = DAT_0002da80;
  memset(auStack_60,0,0x48);
  memcpy(auStack_60,(void *)(iVar3 + 0x2d9bc),0xd);
  memset(auStack_53,0,0xb);
  memcpy(auStack_48,(void *)(iVar3 + 0x2d9d4),0x17);
  local_31 = 0;
  memcpy(auStack_30,(void *)(iVar3 + 0x2d9ec),0x17);
  local_19 = 0;
  iVar3 = getSelectIndex();
  drawGameUIWidthBox(0,puVar1[3] + -0x23,0x8d,0,0x11);
  GRP_SetColor(DAT_0002da84);
  drawThickString(DAT_0002da88 + 0x2da0a,0x46,puVar1[3] + -0x19,4);
  drawGameUIBox(puVar1[2],puVar1[3],*puVar1,puVar1[1],0,0);
  iVar7 = 0;
  do {
    drawGameUIWidthBox(puVar2[3],iVar7 * puVar2[8] + puVar2[4],*puVar2,0,0xf);
    if (iVar7 == iVar3) {
      uVar4 = DAT_0002da8c;
    }
    else {
      uVar4 = DAT_0002da90;
    }
    GRP_SetColor(uVar4);
    iVar5 = iVar7 * 0x18;
    iVar6 = iVar7 * puVar2[8];
    iVar7 = iVar7 + 1;
    GL_DrawString(auStack_60 + iVar5,puVar2[5],puVar2[4] + puVar2[2] + iVar6,4);
  } while (iVar7 != 3);
  drawUDCursor(puVar2[3],puVar2[4],*puVar2,puVar2[1],puVar2[7],iVar3);
  drawCancelButton();
  return;
}

