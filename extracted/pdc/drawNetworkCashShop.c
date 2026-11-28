// drawNetworkCashShop @ 000304ac

void drawNetworkCashShop(undefined4 param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int extraout_r1;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int *piVar8;
  uint uVar9;
  int local_30;
  
  piVar1 = (int *)getBoxUIInfo();
  piVar2 = (int *)getButtonUIInfo();
  iVar3 = getSelectIndex();
  drawGameUIBox(piVar1[2],piVar1[3],*piVar1,piVar1[1],0,9);
  drawGameUIBox(piVar1[2] + 5,piVar1[3] + 0x2d,*piVar1 + -10,piVar1[1] + -0x49,0,10);
  drawGameUIWidthBox(piVar1[2] + 4,piVar1[3] + 4,0x8e,0,0x11);
  GRP_DrawSubImage(piVar1[2] + 0x12,piVar1[3] + 0xd,0x16,0x16,
                   *(undefined4 *)(*(int *)(DAT_00030674 + 0x30510) + 0xf8),0,0,4,1);
  GRP_SetColor(DAT_00030678);
  drawThickString(param_1,piVar1[2] + 0x55,piVar1[3] + 0xe,4);
  iVar4 = __divsi3(iVar3,6);
  uVar9 = 0;
  local_30 = iVar4 * 6;
  piVar8 = *(int **)(DAT_0003067c + 0x3055a);
  do {
    if (*piVar8 <= local_30) break;
    iVar5 = (uVar9 & 1) * (*piVar2 + (piVar2[7] >> 1)) + piVar2[3];
    iVar6 = ((int)uVar9 >> 1) * piVar2[8] + piVar2[4];
    drawGameUICashItemBox(iVar5,iVar6,*piVar2,piVar2[1],local_30);
    if (local_30 == iVar3) {
      drawGameUIActiveBox(iVar5 + -2,iVar6 + -2,*piVar2 + 4,piVar2[1] + 4,0,0xc);
    }
    uVar9 = uVar9 + 1;
    local_30 = local_30 + 1;
  } while (uVar9 != 6);
  iVar3 = *piVar8;
  __aeabi_idivmod(iVar3,6);
  if (extraout_r1 == 0) {
    iVar3 = __divsi3(iVar3,6);
  }
  else {
    iVar3 = __divsi3(iVar3,6);
    iVar3 = iVar3 + 1;
  }
  iVar6 = piVar1[4] - (iVar3 * 0xc + -6 >> 1);
  for (iVar5 = 0; iVar5 < iVar3; iVar5 = iVar5 + 1) {
    uVar7 = 0x26;
    if (iVar5 == iVar4) {
      uVar7 = 0x20;
    }
    GRP_DrawSubImage(iVar6,piVar1[3] + piVar1[1] + -0x11,6,6,
                     *(undefined4 *)(*(int *)(DAT_00030680 + 0x3060e) + 0x58),uVar7,0,3,1);
    iVar6 = iVar6 + 0xc;
  }
  if (1 < iVar3) {
    drawLeftArrow(piVar1[2] + 0x2d,piVar1[3] + piVar1[1] + -0x11,4,0);
    drawRightArrow(piVar1[2] + *piVar1 + -0x2d,piVar1[3] + piVar1[1] + -0x11,4,0);
  }
  drawCancelButton();
  return;
}

