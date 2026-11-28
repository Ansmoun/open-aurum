// drawInGameMenuCharInfo @ 0003fc08

void drawInGameMenuCharInfo(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int extraout_r1;
  undefined4 uVar15;
  int iVar16;
  int iVar17;
  int *piVar18;
  char *__dest;
  char *param1;
  int iVar19;
  int iVar20;
  undefined1 *puVar21;
  int iVar22;
  short *psVar23;
  int iVar24;
  int *piVar25;
  int local_4c;
  int local_48;
  int local_3c;
  
  iVar2 = DAT_0003ff4c + 0x3fc14;
  piVar25 = *(int **)(iVar2 + DAT_0003ff50);
  iVar24 = *piVar25;
  drawGameUIBox(0,0,**(undefined4 **)(iVar2 + DAT_0003ff54),**(undefined4 **)(iVar2 + DAT_0003ff58),
                0,2);
  iVar3 = getDeviceType();
  iVar17 = *(int *)(iVar2 + DAT_0003ff5c);
  piVar18 = *(int **)(iVar2 + DAT_0003ff60);
  if (iVar3 == 0) {
    GRP_DrawImage(*(undefined4 *)(iVar17 + 0x118),6,0x1f,0,0);
    GRP_DrawImage(*(undefined4 *)(iVar17 + 0x124),*piVar18,0x1f,0,0);
  }
  else {
    iVar3 = isPad();
    if (iVar3 == 0) {
      iVar3 = GL_GetImageWidth(*(undefined4 *)(iVar17 + 0x118));
      iVar14 = GL_GetImageHeight(*(undefined4 *)(iVar17 + 0x118));
      GRP_DrawSubImage(6,0x1f,iVar3 + -1,iVar14 + -1,*(undefined4 *)(iVar17 + 0x118),0,0,0,0);
      iVar6 = *piVar18;
      iVar3 = GL_GetImageWidth(*(undefined4 *)(iVar17 + 0x124));
      iVar14 = GL_GetImageHeight(*(undefined4 *)(iVar17 + 0x124));
      uVar4 = *(undefined4 *)(iVar17 + 0x124);
      uVar15 = 0x1f;
    }
    else {
      iVar3 = GL_GetImageWidth(*(undefined4 *)(iVar17 + 0x118));
      iVar14 = GL_GetImageHeight(*(undefined4 *)(iVar17 + 0x118));
      GRP_DrawSubImage(0x10,0x29,iVar3 + -1,iVar14 + -1,*(undefined4 *)(iVar17 + 0x118),0,0,0,0);
      iVar6 = *piVar18 + 10;
      iVar3 = GL_GetImageWidth(*(undefined4 *)(iVar17 + 0x124));
      iVar14 = GL_GetImageHeight(*(undefined4 *)(iVar17 + 0x124));
      uVar4 = *(undefined4 *)(iVar17 + 0x124);
      uVar15 = 0x29;
    }
    GRP_DrawSubImage(iVar6,uVar15,iVar3 + -1,iVar14 + -1,uVar4,0,0,0,0);
  }
  drawGameUIWidthBox(4,4,0x72,0,0x11);
  GRP_SetColor(DAT_0003ff64);
  GL_SetFontType(2);
  drawThickString(DAT_0003ff68 + 0x3fd54,0x3d,0xe,4);
  GL_SetFontType(1);
  iVar3 = isPad();
  if (iVar3 == 0) {
    iVar3 = 0x37;
    local_48 = 0xe;
  }
  else {
    iVar3 = 0x41;
    local_48 = 0x18;
  }
  __dest = *(char **)(iVar2 + DAT_0003ff6c);
  strcpy(__dest,(char *)(**(char **)(iVar2 + DAT_0003ff70) * 0x10 + *(int *)(iVar2 + DAT_0003ff74)))
  ;
  GRP_SetColor(DAT_0003ff78);
  GL_DrawString(__dest,local_48 + 0xa1,iVar3 + 10,4);
  GRP_SetColor(DAT_0003ff7c);
  sprintf(__dest,(char *)(DAT_0003ff80 + 0x3fdbe),(int)*(short *)(iVar24 + 0x90));
  GL_DrawString(__dest,local_48 + 0x28,iVar3 + 0x38,3);
  drawUnit(iVar24,local_48 + 0x23,iVar3 + 0x28,0);
  GRP_SetColor(DAT_0003ff84);
  iVar14 = local_48 + 0x74;
  GRP_FillBox(iVar14,iVar3 + 0x1d,0x5a,4,0,1);
  GRP_FillBox(iVar14,iVar3 + 0x2f,0x5a,4,0,1);
  GRP_FillBox(iVar14,iVar3 + 0x41,0x5a,4,0,1);
  GRP_SetColor(DAT_0003ff88);
  iVar14 = local_48 + 0x75;
  uVar4 = __divsi3(*(int *)(iVar24 + 0x1c) * 0x58,*(undefined4 *)(iVar24 + 0x20));
  GRP_FillBox(iVar14,iVar3 + 0x1e,uVar4,2,0,0);
  GRP_SetColor(DAT_0003ff8c);
  uVar4 = __divsi3(*(int *)(iVar24 + 0x24) * 0x58,*(undefined4 *)(iVar24 + 0x28));
  GRP_FillBox(iVar14,iVar3 + 0x30,uVar4,2,0,0);
  GRP_SetColor(DAT_0003ff90);
  uVar4 = __divsi3(*(int *)(iVar24 + 0x88) * 0x58,*(int *)(iVar24 + 0x8c));
  GRP_FillBox(iVar14,iVar3 + 0x42,uVar4,2,0,0);
  GRP_SetColor(DAT_0003ff94);
  GL_SetFontType(0);
  param1 = (char *)(DAT_0003ff98 + 0x3feca);
  pcVar5 = (char *)(DAT_0003ff9c + 0x3fed0);
  sprintf(__dest,param1,*(int *)(iVar24 + 0x1c),pcVar5,*(int *)(iVar24 + 0x20));
  local_48 = local_48 + 0xcd;
  GL_DrawString(__dest,local_48,iVar3 + 0x11,2);
  sprintf(__dest,param1,*(int *)(iVar24 + 0x24),pcVar5,*(int *)(iVar24 + 0x28));
  GL_DrawString(__dest,local_48,iVar3 + 0x23,2);
  sprintf(__dest,param1,*(int *)(iVar24 + 0x88),pcVar5,*(int *)(iVar24 + 0x8c));
  GL_DrawString(__dest,local_48,iVar3 + 0x33,2);
  puVar21 = *(undefined1 **)(iVar2 + DAT_0003ffa0);
  *puVar21 = 0;
  iVar3 = isPad();
  if (iVar3 == 0) {
    iVar3 = 0xa5;
    local_4c = 4;
  }
  else {
    iVar3 = 0xaf;
    local_4c = 0xe;
  }
  GL_SetFontType(1);
  GL_SetFontType(0);
  GRP_SetColor(DAT_000400f8);
  sprintf(__dest,(char *)(DAT_000400fc + 0x3ffca),*(undefined4 *)(*piVar25 + 0xc0));
  GL_DrawString(__dest,local_4c + 0xa0,iVar3 + 0x7d,4);
  if ((0 < *(int *)(*piVar25 + 0xc0)) &&
     (__aeabi_idivmod(**(undefined4 **)(iVar2 + DAT_00040100),6), 2 < extraout_r1)) {
    GRP_DrawImage(*(undefined4 *)(iVar17 + 0x88),local_4c + 0x19,iVar3 + 0x76,0,0);
  }
  GRP_SetColor(DAT_00040104);
  if (**(short **)(iVar2 + DAT_00040108) < 1) {
    if (**(short **)(iVar2 + DAT_00040108) == 0) {
      uVar4 = DAT_00040110;
      goto LAB_0004002e;
    }
  }
  else {
    uVar4 = DAT_0004010c;
LAB_0004002e:
    GRP_SetColor(uVar4);
  }
  sprintf(__dest,(char *)(DAT_00040118 + 0x4003e),(int)**(short **)(iVar2 + DAT_00040114));
  iVar17 = local_4c + 0x68;
  GL_DrawString(__dest,iVar17,iVar3 + 0x18,2);
  if (**(short **)(iVar2 + DAT_0004011c) < 1) {
    if (**(short **)(iVar2 + DAT_0004011c) == 0) {
      uVar4 = DAT_00040110;
      goto LAB_00040074;
    }
  }
  else {
    uVar4 = DAT_0004010c;
LAB_00040074:
    GRP_SetColor(uVar4);
  }
  sprintf(__dest,(char *)(DAT_00040124 + 0x40084),(int)**(short **)(iVar2 + DAT_00040120));
  GL_DrawString(__dest,iVar17,iVar3 + 0x30,2);
  if (**(short **)(iVar2 + DAT_00040128) < 1) {
    if (**(short **)(iVar2 + DAT_00040128) == 0) {
      uVar4 = DAT_00040110;
      goto LAB_000400b8;
    }
  }
  else {
    uVar4 = DAT_0004010c;
LAB_000400b8:
    GRP_SetColor(uVar4);
  }
  sprintf(__dest,(char *)(DAT_00040130 + 0x400c8),(int)**(short **)(iVar2 + DAT_0004012c));
  iVar14 = iVar3 + 0x48;
  GL_DrawString(__dest,iVar17,iVar14,2);
  if (**(short **)(iVar2 + DAT_00040134) < 1) {
    if (**(short **)(iVar2 + DAT_00040134) != 0) goto LAB_00040142;
    uVar4 = DAT_00040454;
  }
  else {
    uVar4 = DAT_0004010c;
  }
  GRP_SetColor(uVar4);
LAB_00040142:
  iVar22 = iVar3 + 0x60;
  sprintf(__dest,(char *)(DAT_0004045c + 0x40150),(int)**(short **)(iVar2 + DAT_00040458));
  GL_DrawString(__dest,iVar17,iVar22,2);
  GRP_SetColor(DAT_00040460);
  GRP_SetColor(DAT_00040454);
  iVar17 = getPlusAbilityByBuf(*piVar25,0x2f);
  iVar6 = __divsi3(iVar17 * *(int *)(iVar24 + 0x34),100);
  iVar7 = __divsi3(iVar17 * *(int *)(iVar24 + 0x38),100);
  iVar17 = getPlusAbilityByBuf(*piVar25,0x31);
  iVar8 = __divsi3(iVar17 * *(int *)(iVar24 + 0x34),100);
  iVar9 = __divsi3(iVar17 * *(int *)(iVar24 + 0x38),100);
  iVar17 = getPlusAbilityByBuf(*piVar25,0x35);
  iVar10 = __divsi3(iVar17 * *(int *)(iVar24 + 0x34),100);
  iVar11 = __divsi3(iVar17 * *(int *)(iVar24 + 0x38),100);
  iVar17 = DAT_00040464;
  iVar12 = getPlusAbilityByBuf(*piVar25,0x51);
  iVar16 = *(int *)(iVar24 + 0x34);
  iVar19 = *(int *)(iVar24 + 0x38);
  iVar13 = __divsi3(iVar16 * iVar12,100);
  iVar12 = __divsi3(iVar19 * iVar12,100);
  sprintf(__dest,(char *)(iVar17 + 0x40228),iVar16 + iVar6 + iVar8 + iVar10 + iVar13,
          iVar19 + iVar7 + iVar9 + iVar11 + iVar12);
  iVar19 = local_4c + 0xe4;
  GL_DrawString(__dest,iVar19,iVar3 + 0x18,2);
  iVar6 = getPlusAbilityByBuf(*piVar25,0x2f);
  iVar7 = __divsi3(iVar6 * *(int *)(iVar24 + 0x3c),100);
  iVar6 = __divsi3(iVar6 * *(int *)(iVar24 + 0x40),100);
  iVar8 = getPlusAbilityByBuf(*piVar25,0x31);
  iVar9 = __divsi3(iVar8 * *(int *)(iVar24 + 0x3c),100);
  iVar8 = __divsi3(iVar8 * *(int *)(iVar24 + 0x40),100);
  iVar10 = getPlusAbilityByBuf(*piVar25,0x35);
  iVar11 = __divsi3(iVar10 * *(int *)(iVar24 + 0x3c),100);
  iVar10 = __divsi3(iVar10 * *(int *)(iVar24 + 0x40),100);
  iVar12 = getPlusAbilityByBuf(*piVar25,0x51);
  iVar16 = *(int *)(iVar24 + 0x3c);
  iVar20 = *(int *)(iVar24 + 0x40);
  iVar13 = __divsi3(iVar16 * iVar12,100);
  iVar12 = __divsi3(iVar20 * iVar12,100);
  sprintf(__dest,(char *)(iVar17 + 0x40228),iVar16 + iVar7 + iVar9 + iVar11 + iVar13,
          iVar20 + iVar6 + iVar8 + iVar10 + iVar12);
  GL_DrawString(__dest,iVar19,iVar3 + 0x30,2);
  iVar3 = getPlusAbilityByBuf(*piVar25,0x2c);
  iVar17 = getBladeSkill(0);
  if (0 < iVar17) {
    iVar3 = iVar3 + iVar17;
  }
  iVar3 = *(short *)(iVar24 + 0x7c) + iVar3;
  if (0x5f < iVar3) {
    iVar3 = 0x5f;
  }
  sprintf(__dest,(char *)(DAT_00040468 + 0x40342),iVar3);
  GL_DrawString(__dest,local_4c + 0xab,iVar14,2);
  sprintf(__dest,(char *)(DAT_0004046c + 0x4036e),(int)*(short *)(iVar24 + 0x7e),
          DAT_00040470 + 0x40370);
  GL_DrawString(__dest,local_4c + 0xe7,iVar14,2);
  iVar3 = getPlusAbilityByBuf(*piVar25,0x32);
  psVar23 = (short *)(iVar24 + 0x70);
  iVar17 = __divsi3(*psVar23 * iVar3,100);
  iVar3 = getPlusAbilityByBuf(*piVar25,0x52);
  iVar14 = __divsi3(*psVar23 * iVar3,100);
  iVar6 = getPlusAbilityByBuf(*piVar25,0x30);
  iVar3 = DAT_00040474;
  sVar1 = *psVar23;
  iVar6 = __divsi3(sVar1 * iVar6,100);
  sprintf(__dest,(char *)(iVar3 + 0x403d2),(int)sVar1 + iVar17 + iVar14 + iVar6);
  GL_DrawString(__dest,local_4c + 0xab,iVar22,2);
  sprintf(__dest,(char *)(iVar3 + 0x403d2),(int)*(short *)(iVar24 + 0x78));
  GL_DrawString(__dest,iVar19,iVar22,2);
  if (0 < *(int *)(*piVar25 + 0xc0)) {
    iVar3 = isPad();
    if (iVar3 == 0) {
      uVar4 = 6;
      uVar15 = 0xb6;
    }
    else {
      uVar4 = 0x10;
      uVar15 = 0xc0;
    }
    drawGameUIActiveBox(uVar4,uVar15,0x78,100,0,0xc);
  }
  *puVar21 = 1;
  local_3c = *piVar18;
  iVar3 = isPad();
  if (iVar3 == 0) {
    local_3c = local_3c + 4;
    local_4c = 0x28;
  }
  else {
    local_3c = local_3c + 0xe;
    local_4c = 0x32;
  }
  GRP_SetColor(DAT_0004070c);
  GL_SetFontType(1);
  GL_SetFontType(0);
  GRP_SetColor(DAT_0004070c);
  GRP_SetColor(DAT_00040710);
  pcVar5 = (char *)(DAT_00040718 + 0x404aa);
  sprintf(__dest,pcVar5,(int)**(short **)(iVar2 + DAT_00040714));
  iVar17 = local_3c + 0x77;
  GL_DrawString(__dest,iVar17,local_4c + 0x13,2);
  sprintf(__dest,pcVar5,(int)*(char *)(iVar24 + 0x2c));
  GL_DrawString(__dest,iVar17,local_4c + 0x2b,2);
  sprintf(__dest,pcVar5,(int)**(short **)(iVar2 + DAT_0004071c));
  GL_DrawString(__dest,iVar17,local_4c + 0x43,2);
  iVar3 = getPlusAbilityByBuf(*piVar25,0x53);
  sVar1 = **(short **)(iVar2 + DAT_00040720);
  iVar3 = __divsi3(sVar1 * iVar3,100);
  sprintf(__dest,pcVar5,sVar1 + iVar3);
  GL_DrawString(__dest,iVar17,local_4c + 0x5b,2);
  GRP_SetColor(DAT_0004070c);
  GRP_SetColor(DAT_00040710);
  sprintf(__dest,pcVar5,(int)**(short **)(iVar2 + DAT_00040724));
  local_3c = local_3c + 0xdb;
  GL_DrawString(__dest,local_3c,local_4c + 0x13,2);
  sprintf(__dest,pcVar5,(int)*(char *)(iVar24 + 0x2d));
  GL_DrawString(__dest,local_3c,local_4c + 0x2b,2);
  sprintf(__dest,pcVar5,(int)**(short **)(iVar2 + DAT_00040728));
  GL_DrawString(__dest,local_3c,local_4c + 0x43,2);
  sprintf(__dest,pcVar5,(int)*(short *)(iVar24 + 0x80));
  GL_DrawString(__dest,local_3c,local_4c + 0x5b,2);
  *puVar21 = 2;
  local_48 = *piVar18;
  iVar17 = isPad();
  iVar3 = DAT_0004072c;
  if (iVar17 == 0) {
    local_48 = local_48 + 4;
    iVar17 = 0xa5;
  }
  else {
    local_48 = local_48 + 0xe;
    iVar17 = 0xaf;
  }
  GRP_SetColor(DAT_0004070c);
  GL_SetFontType(1);
  GL_SetFontType(0);
  pcVar5 = (char *)(iVar3 + 0x405f6);
  GRP_SetColor(DAT_00040710);
  sprintf(__dest,pcVar5,*(int *)(iVar24 + 0x4c),*(int *)(iVar24 + 0x5c));
  iVar14 = local_48 + 0x77;
  GL_DrawString(__dest,iVar14,iVar17 + 0x17,2);
  sprintf(__dest,pcVar5,*(int *)(iVar24 + 0x50),*(int *)(iVar24 + 0x60));
  GL_DrawString(__dest,iVar14,iVar17 + 0x2f,2);
  sprintf(__dest,pcVar5,*(int *)(iVar24 + 0x48),*(int *)(iVar24 + 0x58));
  GL_DrawString(__dest,iVar14,iVar17 + 0x47,2);
  sprintf(__dest,pcVar5,*(int *)(iVar24 + 0x44),*(int *)(iVar24 + 0x54));
  iVar3 = DAT_00040730;
  GL_DrawString(__dest,iVar14,iVar17 + 0x5f,2);
  GRP_SetColor(DAT_00040710);
  pcVar5 = (char *)(iVar3 + 0x40682);
  sprintf(__dest,pcVar5,(int)*(short *)(iVar24 + 0x68));
  local_48 = local_48 + 0xdb;
  GL_DrawString(__dest,local_48,iVar17 + 0x17,2);
  sprintf(__dest,pcVar5,(int)*(short *)(iVar24 + 0x6a));
  GL_DrawString(__dest,local_48,iVar17 + 0x2f,2);
  sprintf(__dest,pcVar5,(int)*(short *)(iVar24 + 0x66));
  GL_DrawString(__dest,local_48,iVar17 + 0x47,2);
  sprintf(__dest,pcVar5,(int)*(short *)(iVar24 + 100));
  GL_DrawString(__dest,local_48,iVar17 + 0x5f,2);
  GL_SetFontType(2);
  if (**(int **)(iVar2 + DAT_00040734) == 0) {
    drawCancelButton();
  }
  return;
}

