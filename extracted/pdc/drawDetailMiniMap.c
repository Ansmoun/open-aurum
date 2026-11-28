// drawDetailMiniMap @ 0004d30c

void drawDetailMiniMap(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_38;
  int local_34;
  int local_30;
  
  iVar4 = DAT_0004d4b4 + 0x4d318;
  iVar2 = **(int **)(iVar4 + DAT_0004d4b8);
  if (param_3 == 0) {
    iVar1 = *(int *)(iVar4 + DAT_0004d4d0);
    iVar5 = **(int **)(iVar4 + DAT_0004d4c8) * (int)*(char *)(iVar1 + DAT_0004d4cc);
    iVar7 = **(int **)(iVar4 + DAT_0004d4c8) * (int)*(char *)(iVar1 + DAT_0004d4d4);
    local_38 = iVar5;
    if (0x2c < iVar5) {
      local_38 = 0x2d;
    }
    local_34 = iVar7;
    if (0x2c < iVar7) {
      local_34 = 0x2d;
    }
    GRP_SetAlpha(0xcc);
    drawGameUIBox(param_1 + -3,param_2 + -3,local_38 + 6,local_34 + 6,0,8);
    GRP_SetAlpha(0x7d);
    iVar8 = 0;
    if (local_38 < iVar5) {
      iVar6 = __divsi3(iVar5 * *(short *)(iVar1 + DAT_0004d4d8),
                       (int)*(short *)(iVar1 + DAT_0004d4dc));
      iVar8 = iVar5 - local_38;
      if (iVar6 < iVar5 - local_38) {
        iVar8 = iVar6;
      }
    }
    local_30 = 0;
    if (local_34 < iVar7) {
      iVar1 = __divsi3(iVar7 * *(short *)(iVar1 + DAT_0004d4e0),
                       (int)*(short *)(iVar1 + DAT_0004d4e4));
      local_30 = iVar7 - local_34;
      if (iVar1 < iVar7 - local_34) {
        local_30 = iVar1;
      }
    }
    uVar3 = **(undefined4 **)(iVar4 + DAT_0004d4e8);
  }
  else {
    iVar8 = 0;
    iVar5 = **(int **)(iVar4 + DAT_0004d4bc);
    iVar7 = **(int **)(iVar4 + DAT_0004d4c0);
    uVar3 = **(undefined4 **)(iVar4 + DAT_0004d4c4);
    local_30 = 0;
    local_38 = iVar5;
    local_34 = iVar7;
  }
  GRP_DrawSubImageEX(param_1,param_2,local_38,local_34,uVar3,iVar8,local_30,0,0,0);
  if ((**(uint **)(iVar4 + DAT_0004d4ec) & 4) == 0) {
    if (param_3 != 0) {
      return;
    }
  }
  else {
    iVar6 = *(int *)(iVar4 + DAT_0004d4d0);
    iVar1 = __divsi3(iVar5 * *(short *)(iVar2 + 0x92),(int)*(short *)(iVar6 + DAT_0004d4dc));
    iVar8 = (param_1 + iVar1) - iVar8;
    iVar2 = __divsi3(iVar7 * *(short *)(iVar2 + 0x94),(int)*(short *)(iVar6 + DAT_0004d4e4));
    local_30 = (param_2 + iVar2) - local_30;
    if (param_3 != 0) {
      GRP_DrawSubImage(iVar8,local_30,0xd,0xe,*(undefined4 *)(*(int *)(iVar4 + DAT_0004d4f0) + 100),
                       **(char **)(iVar4 + DAT_0004d4f4) * 0xd,0,4,0);
      return;
    }
    GRP_SetColor(0xff0000);
    GRP_SetAlpha(0x7d);
    GRP_FillBox(iVar8,local_30,4,4,4,0);
  }
  drawKeyInfo(0x33,param_1,param_2);
  return;
}

