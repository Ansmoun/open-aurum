// drawNetworkGetGift @ 0002f660

void drawNetworkGetGift(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int extraout_r1;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  int local_34;
  
  piVar1 = (int *)getBoxUIInfo();
  puVar2 = (undefined4 *)getButtonUIInfo();
  iVar3 = getGetGiftListStruct();
  uVar4 = getSelectIndex();
  iVar6 = puVar2[4] + 0x14;
  drawGameUIBox(piVar1[2],piVar1[3],*piVar1,piVar1[1],0,2);
  drawGameUIBox(piVar1[2] + 0xe,piVar1[3] + 0x1f,*piVar1 + -0x1c,piVar1[1] + -0x2a,0,5);
  iVar5 = DAT_0002f8ec;
  drawGameUIWidthBox(piVar1[2] + 4,piVar1[3] + 4,100,0,0x11);
  GRP_SetColor(DAT_0002f8f0);
  drawThickString(iVar5 + 0x2f6d6,piVar1[2] + 0x34,piVar1[3] + 0xe,4);
  iVar7 = piVar1[3] + 0x38;
  piVar10 = (int *)(DAT_0002f8f4 + 0x2f6f6);
  drawGameUIWidthBox(piVar1[4],iVar7,0x60,4,0x11);
  iVar11 = *piVar10;
  GRP_DrawSubImage(piVar1[4] + -0x30,iVar7,0x13,0x15,*(undefined4 *)(iVar11 + 0xf8),0x16,0,4,0);
  GRP_SetColor(DAT_0002f8f8);
  GL_DrawString(iVar5 + 0x2f6d6,piVar1[4],iVar7,4);
  local_34 = 0;
  iVar5 = iVar3;
  while( true ) {
    if (*(int *)(iVar3 + 0xc) <= local_34) break;
    drawGetGiftBox(puVar2[3],iVar6 + local_34 * puVar2[8],*puVar2,puVar2[1]);
    iVar8 = iVar6 + puVar2[2] + local_34 * puVar2[8];
    GRP_SetColor(DAT_0002f8fc);
    GL_DrawString(iVar3 + local_34 * 5 + 0x10,puVar2[3] + 0x11,iVar8,4);
    GRP_DrawImage(*(undefined4 *)(iVar11 + 0xc4),puVar2[3] + 0x2b,iVar8,4,0);
    iVar7 = *(int *)(iVar5 + 0x54);
    iVar9 = *(int *)(DAT_0002f904 + 0x2f79c) + *(int *)(iVar5 + 0x40) * 9;
    GRP_DrawSubImage(puVar2[3] + 0x2b,iVar8,0x12,0x12,
                     *(undefined4 *)(*(char *)(iVar9 + 8) * 4 + *(int *)(DAT_0002f900 + 0x2f7aa)),
                     *(char *)(iVar9 + 3) * 0x12,0,4,0);
    if (1 < iVar7) {
      drawImageNumber(iVar7,puVar2[3] + 0x32,iVar8 + 2,2,0,0,0,0);
    }
    GRP_SetColor(DAT_0002f908);
    GL_DrawString(iVar3 + local_34 * 0x20 + 0x68,puVar2[3] + 0x7c,iVar8,4);
    iVar5 = iVar5 + 4;
    local_34 = local_34 + 1;
  }
  drawUDCursor(puVar2[3],iVar6,*puVar2,puVar2[1],puVar2[7],uVar4);
  uVar4 = *(undefined4 *)(iVar3 + 8);
  __aeabi_idivmod(uVar4,5);
  if (extraout_r1 == 0) {
    iVar5 = __divsi3(uVar4,5);
  }
  else {
    iVar5 = __divsi3(uVar4,5);
    iVar5 = iVar5 + 1;
  }
  iVar6 = piVar1[4] - (iVar5 * 0xc + -6 >> 1);
  for (iVar3 = 0; iVar3 < iVar5; iVar3 = iVar3 + 1) {
    iVar11 = piVar1[3];
    iVar9 = piVar1[1];
    uVar4 = *(undefined4 *)(*(int *)(DAT_0002f90c + 0x2f876) + 0x10);
    iVar7 = getGetGiftListStruct();
    GRP_DrawSubImage(iVar6,iVar11 + iVar9 + -0x19,6,6,uVar4,-(iVar3 != *(int *)(iVar7 + 4)) & 6,0,3,
                     1);
    iVar6 = iVar6 + 0xc;
  }
  if (1 < iVar5) {
    drawLeftArrow(piVar1[2] + 0x2d,piVar1[3] + piVar1[1] + -0x19,4,1);
    drawRightArrow(piVar1[2] + *piVar1 + -0x2d,piVar1[3] + piVar1[1] + -0x19,4,1);
  }
  drawCancelButton();
  return;
}

