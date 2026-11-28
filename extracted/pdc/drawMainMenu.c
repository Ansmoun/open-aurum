// drawMainMenu @ 00039338

void drawMainMenu(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 local_b8 [3];
  undefined1 auStack_ac [20];
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined1 auStack_8c [20];
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 auStack_6c [20];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 auStack_4c [20];
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined1 auStack_2c [24];
  
  uVar3 = DAT_00039434;
  uVar2 = DAT_00039430;
  memset(local_b8,0,0xa0);
  local_b8[0] = uVar2;
  local_b8[1] = uVar3;
  local_b8[2] = 0x30;
  memset(auStack_ac,0,0x14);
  local_98 = uVar2;
  local_94 = uVar3;
  local_90 = 0x31;
  memset(auStack_8c,0,0x14);
  local_78 = uVar2;
  local_74 = uVar3;
  local_70 = 0x32;
  memset(auStack_6c,0,0x14);
  local_58 = uVar2;
  local_54 = uVar3;
  local_50 = 0x33;
  memset(auStack_4c,0,0x14);
  local_30 = 0x34;
  local_38 = uVar2;
  local_34 = uVar3;
  memset(auStack_2c,0,0x14);
  iVar4 = isThisTouchPhone();
  iVar6 = 0;
  iVar7 = **(int **)(DAT_00039438 + 0x393b2);
  iVar5 = **(int **)(DAT_0003943c + 0x393c4);
  GL_SetFontType(3);
  iVar5 = iVar5 + -0x5b;
  do {
    drawGameUIWidthBox(iVar7 + -0xe2,iVar5,200,0,0xf);
    GRP_SetColor(DAT_00039440);
    iVar1 = iVar6 * 8;
    iVar6 = iVar6 + 1;
    GL_DrawString(local_b8 + iVar1,iVar7 + -0x7e,iVar5 + 0x10,4);
    iVar5 = iVar5 + 0x32;
  } while (iVar6 != 4);
  GL_SetFontType(1);
  if (iVar4 != 0) {
    drawCancelButton();
  }
  GRP_DrawImage(*(undefined4 *)(*(int *)(DAT_00039444 + 0x39414) + 0x18),0x28,
                **(int **)(DAT_00039448 + 0x3941c) + -0x28,4,0);
  return;
}

