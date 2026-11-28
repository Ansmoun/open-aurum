// drawEquipDetail @ 00041180

void drawEquipDetail(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int iVar13;
  char *param0;
  short *psVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  char *param1;
  
  piVar12 = *(int **)(DAT_000414e8 + 0x4118c);
  iVar11 = *piVar12;
  drawGameUIBox(param_1 + 0xe,param_2 + 0x73,0xd4,0x4e,0,3);
  iVar13 = param_2 + 0x76;
  do {
    GRP_SetColor(DAT_000414ec);
    GRP_FillBox(param_1 + 0x1e,iVar13,0xb4,0x10,0,1);
    iVar13 = iVar13 + 0x13;
  } while (iVar13 != param_2 + 0xc2);
  GRP_SetColor(DAT_000414f0);
  iVar13 = param_1 + 0x46;
  GL_DrawString(DAT_000414f4 + 0x411f6,iVar13,param_2 + 0x78,0);
  GL_DrawString(DAT_000414f8 + 0x41208,iVar13,param_2 + 0x8b,0);
  iVar2 = param_2 + 0x9e;
  GL_DrawString(DAT_000414fc + 0x4121e,iVar13,iVar2,0);
  GL_DrawString(DAT_00041500 + 0x41232,param_1 + 0x7d,iVar2,0);
  iVar15 = param_2 + 0xb1;
  GL_DrawString(DAT_00041504 + 0x41242,iVar13,iVar15,0);
  GL_DrawString(DAT_00041508 + 0x41254,param_1 + 0x7d,iVar15,0);
  GRP_SetColor(DAT_0004150c);
  iVar13 = getPlusAbilityByBuf(*piVar12,0x2f);
  iVar3 = __divsi3(iVar13 * *(int *)(iVar11 + 0x34),100);
  iVar4 = __divsi3(iVar13 * *(int *)(iVar11 + 0x38),100);
  iVar13 = getPlusAbilityByBuf(*piVar12,0x31);
  iVar5 = __divsi3(iVar13 * *(int *)(iVar11 + 0x34),100);
  iVar6 = __divsi3(iVar13 * *(int *)(iVar11 + 0x38),100);
  iVar13 = getPlusAbilityByBuf(*piVar12,0x35);
  iVar7 = __divsi3(iVar13 * *(int *)(iVar11 + 0x34),100);
  iVar8 = __divsi3(iVar13 * *(int *)(iVar11 + 0x38),100);
  iVar9 = getPlusAbilityByBuf(*piVar12,0x51);
  iVar16 = *(int *)(iVar11 + 0x34);
  iVar17 = *(int *)(iVar11 + 0x38);
  iVar10 = __divsi3(iVar16 * iVar9,100);
  iVar13 = DAT_00041510;
  iVar9 = __divsi3(iVar17 * iVar9,100);
  param0 = *(char **)(iVar13 + 0x4130c);
  param1 = (char *)(DAT_00041514 + 0x41316);
  sprintf(param0,param1,iVar16 + iVar3 + iVar5 + iVar7 + iVar10,
          iVar17 + iVar4 + iVar6 + iVar8 + iVar9);
  iVar16 = param_1 + 0xb4;
  GL_DrawString(param0,iVar16,param_2 + 0x78,2);
  iVar13 = getPlusAbilityByBuf(*piVar12,0x2f);
  iVar3 = __divsi3(iVar13 * *(int *)(iVar11 + 0x3c),100);
  iVar13 = __divsi3(iVar13 * *(int *)(iVar11 + 0x40),100);
  iVar4 = getPlusAbilityByBuf(*piVar12,0x31);
  iVar5 = __divsi3(iVar4 * *(int *)(iVar11 + 0x3c),100);
  iVar4 = __divsi3(iVar4 * *(int *)(iVar11 + 0x40),100);
  iVar6 = getPlusAbilityByBuf(*piVar12,0x35);
  iVar7 = __divsi3(iVar6 * *(int *)(iVar11 + 0x3c),100);
  iVar6 = __divsi3(iVar6 * *(int *)(iVar11 + 0x40),100);
  iVar8 = getPlusAbilityByBuf(*piVar12,0x51);
  iVar17 = *(int *)(iVar11 + 0x3c);
  iVar9 = *(int *)(iVar11 + 0x40);
  iVar10 = __divsi3(iVar17 * iVar8,100);
  iVar8 = __divsi3(iVar9 * iVar8,100);
  sprintf(param0,param1,iVar17 + iVar3 + iVar5 + iVar7 + iVar10,
          iVar9 + iVar13 + iVar4 + iVar6 + iVar8);
  GL_DrawString(param0,iVar16,param_2 + 0x8b,2);
  iVar13 = getPlusAbilityByBuf(*piVar12,0x2c);
  iVar13 = *(short *)(iVar11 + 0x7c) + iVar13;
  if (0x5f < iVar13) {
    iVar13 = 0x5f;
  }
  sprintf(param0,(char *)(DAT_00041518 + 0x41422),iVar13);
  GL_DrawString(param0,param_1 + 0x76,iVar2,2);
  sprintf(param0,(char *)(DAT_0004151c + 0x41450),(int)*(short *)(iVar11 + 0x7e),
          DAT_00041520 + 0x41452);
  GL_DrawString(param0,param_1 + 0xb9,iVar2,2);
  iVar13 = getPlusAbilityByBuf(*piVar12,0x32);
  psVar14 = (short *)(iVar11 + 0x70);
  iVar2 = __divsi3(*psVar14 * iVar13,100);
  iVar13 = getPlusAbilityByBuf(*piVar12,0x52);
  iVar3 = __divsi3(*psVar14 * iVar13,100);
  iVar4 = getPlusAbilityByBuf(*piVar12,0x30);
  iVar13 = DAT_00041524;
  sVar1 = *psVar14;
  iVar4 = __divsi3(sVar1 * iVar4,100);
  sprintf(param0,(char *)(iVar13 + 0x414b4),(int)sVar1 + iVar2 + iVar3 + iVar4);
  GL_DrawString(param0,param_1 + 0x76,iVar15,2);
  sprintf(param0,(char *)(iVar13 + 0x414b4),(int)*(short *)(iVar11 + 0x78));
  GL_DrawString(param0,iVar16,iVar15,2);
  return;
}

