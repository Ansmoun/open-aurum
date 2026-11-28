// drawControlCustom @ 0005ff78

void drawControlCustom(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  
  iVar7 = DAT_00060204;
  GRP_SetScale(3);
  iVar7 = iVar7 + 0x5ff8a;
  GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar7 + DAT_00060208) + 0xc4),
                  **(undefined4 **)(iVar7 + DAT_0006020c),**(undefined4 **)(iVar7 + DAT_00060210),4,
                  0,1);
  puVar3 = *(undefined4 **)(iVar7 + DAT_00060214);
  GRP_SetScale(puVar3[2]);
  iVar2 = *(int *)(iVar7 + DAT_00060218);
  GRP_DrawImageEX(*(undefined4 *)(iVar2 + 0x11c),*puVar3,puVar3[1],4,0,1);
  pcVar8 = *(char **)(iVar7 + DAT_0006021c);
  if (*pcVar8 == '\0') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  puVar5 = *(undefined4 **)(iVar7 + DAT_00060228);
  GRP_DrawBox(*puVar3,puVar3[1],*puVar5,puVar5[1],4,0);
  GRP_SetScale(puVar3[5]);
  GRP_DrawImageEX(*(undefined4 *)(iVar2 + 0x78),puVar3[3],puVar3[4],4,0,1);
  if (*pcVar8 == '\x01') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  GRP_DrawBox(puVar3[3],puVar3[4],puVar5[2],puVar5[3],4,0);
  if (*pcVar8 == '\x02') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  GRP_DrawBox(puVar3[6],puVar3[7],puVar5[4],puVar5[5],0,0);
  drawQuickSlot(0,0);
  if (*pcVar8 == '\x03') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  GRP_DrawBox(puVar3[9],puVar3[10],puVar5[6],puVar5[7],0,0);
  if (*pcVar8 == '\x04') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  GRP_DrawBox(puVar3[0xc],puVar3[0xd],puVar5[8],puVar5[9],0,0);
  if (*pcVar8 == '\x05') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  GRP_DrawBox(puVar3[0xf],puVar3[0x10],puVar5[10],puVar5[0xb],0,0);
  if (*pcVar8 == '\x06') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  GRP_DrawBox(puVar3[0x12],puVar3[0x13],puVar5[0xc],puVar5[0xd],0,0);
  if (*pcVar8 == '\a') {
    uVar1 = DAT_00060220;
  }
  else {
    uVar1 = DAT_00060224;
  }
  GRP_SetColor(uVar1);
  GRP_DrawBox(puVar3[0x15],puVar3[0x16],puVar5[0xe],puVar5[0xf],0,0);
  drawGameUIBox(0x14,0x14,0x104,100,0,0);
  drawGameUIWidthBox(0x55,0x28,0x6e,4,0x10);
  GRP_SetColor(DAT_0006022c);
  GL_DrawString(DAT_00060230 + 0x60164,0x55,0x28,4);
  drawGameUIWidthBox(0xd7,0x28,0x6e,4,0x10);
  if (**(char **)(iVar7 + DAT_00060234) == '\0') {
    uVar1 = DAT_00060224;
  }
  else {
    uVar1 = DAT_0006022c;
  }
  GRP_SetColor(uVar1);
  GL_DrawString(DAT_00060238 + 0x60196,0xd7,0x28,4);
  GRP_SetColor(DAT_0006023c);
  GL_DrawString(DAT_00060240 + 0x601a8,0x3c,0x46,4);
  iVar4 = 0;
  iVar6 = 0x32;
  do {
    GRP_SetScale(iVar4 + -7);
    GRP_DrawImageEX(*(undefined4 *)(iVar2 + 0x80),iVar6,0x5f,4,0,1);
    if ((char)iVar4 == **(char **)(iVar7 + DAT_00060244)) {
      drawGameUIActiveBox(iVar6,0x5f,0x24,0x24,4,0xc);
    }
    iVar4 = iVar4 + 1;
    iVar6 = iVar6 + 0x28;
  } while (iVar4 != 6);
  drawCancelButton();
  return;
}

