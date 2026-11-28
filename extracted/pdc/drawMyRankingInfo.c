// drawMyRankingInfo @ 0002df74

void drawMyRankingInfo(void)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  char *__s;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *local_d4;
  undefined4 *local_d0;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8 [3];
  undefined1 auStack_9c [24];
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 auStack_78 [24];
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 auStack_54 [24];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 auStack_30 [28];
  
  piVar1 = (int *)getBoxUIInfo();
  piVar2 = (int *)getButtonUIInfo();
  memset(local_a8,0,0x90);
  uVar3 = DAT_0002e1b8;
  local_a8[1] = DAT_0002e1b4;
  local_a8[0] = DAT_0002e1b8;
  local_a8[2] = DAT_0002e1bc;
  memset(auStack_9c,0,0x18);
  local_80 = DAT_0002e1b4;
  local_84 = uVar3;
  local_7c = DAT_0002e1c0;
  memset(auStack_78,0,0x18);
  local_5c = DAT_0002e1b4;
  local_60 = uVar3;
  local_58 = DAT_0002e1c4;
  memset(auStack_54,0,0x18);
  local_38 = DAT_0002e1b4;
  local_3c = uVar3;
  local_34 = DAT_0002e1c8;
  memset(auStack_30,0,0x18);
  memset(&local_c8,0,0x10);
  memset(&local_b8,0,0x10);
  drawGameUIWidthBox(0,piVar1[3] + -0x23,0x8d,0,0x11);
  GRP_SetColor(DAT_0002e1cc);
  drawThickString(DAT_0002e1d0 + 0x2e018,0x46,piVar1[3] + -0x19,4);
  drawGameUIBox(piVar1[2],piVar1[3],*piVar1,piVar1[1],0,0);
  GRP_SetColor(DAT_0002e1d4);
  iVar5 = DAT_0002e1dc;
  drawThickString(DAT_0002e1d8 + 0x2e042,piVar1[4],piVar1[3] + 0x19,4);
  iVar5 = iVar5 + 0x2e04c;
  local_d4 = &local_b8;
  local_c8 = **(undefined4 **)(iVar5 + DAT_0002e1e0);
  local_c4 = **(undefined4 **)(iVar5 + DAT_0002e1e4);
  local_c0 = **(undefined4 **)(iVar5 + DAT_0002e1e8);
  local_bc = **(undefined4 **)(iVar5 + DAT_0002e1ec);
  local_b8 = **(int **)(iVar5 + DAT_0002e1f0);
  local_b4 = **(undefined4 **)(iVar5 + DAT_0002e1f4);
  local_b0 = **(undefined4 **)(iVar5 + DAT_0002e1f8);
  local_ac = **(undefined4 **)(iVar5 + DAT_0002e1fc);
  local_d0 = &local_c8;
  for (iVar7 = 0; iVar7 < piVar2[6]; iVar7 = iVar7 + 1) {
    GRP_SetAlpha(0x7d);
    GRP_SetColor(0);
    GRP_FillBox(piVar2[3],iVar7 * piVar2[8] + piVar2[4],*piVar2,piVar2[1],0,1);
    iVar4 = *local_d4;
    local_d4 = local_d4 + 1;
    GRP_DrawSubImage(piVar2[3] + 3,piVar2[4] + piVar2[2] + iVar7 * piVar2[8],0xd,0xe,
                     *(undefined4 *)(*(int *)(iVar5 + DAT_0002e200) + 100),iVar4 * 0xd,0,3,0);
    GRP_SetColor(DAT_0002e204);
    GL_DrawString(local_a8 + iVar7 * 9,piVar2[3] + 0x14,piVar2[4] + piVar2[2] + iVar7 * piVar2[8],3)
    ;
    GRP_SetColor(DAT_0002e208);
    uVar3 = *local_d0;
    local_d0 = local_d0 + 1;
    __s = *(char **)(iVar5 + DAT_0002e210);
    sprintf(__s,(char *)(DAT_0002e20c + 0x2e126),uVar3);
    GL_DrawString(__s,piVar2[3] + *piVar2 + -5,piVar2[4] + piVar2[2] + iVar7 * piVar2[8],5);
  }
  iVar6 = piVar1[2] + *piVar1;
  iVar7 = piVar1[3] + piVar1[1];
  drawGameUIWidthBox(iVar6 + -0x4d,iVar7 + -0x1f,0x43,0,0x10);
  iVar5 = isThisTouchPhone();
  iVar4 = iVar6 + -0x25;
  if (iVar5 != 0) {
    iVar4 = iVar6 + -0x2c;
  }
  drawKeyInfo(0x23,iVar4 + -0x23,iVar7 + -0x19);
  GRP_SetColor(DAT_0002e214);
  GL_DrawString(DAT_0002e218 + 0x2e1a6,iVar4,iVar7 + -0x14,4);
  drawCancelButton();
  return;
}

