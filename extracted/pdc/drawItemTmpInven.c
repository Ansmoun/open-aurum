// drawItemTmpInven @ 00041f3c

void drawItemTmpInven(int param_1,int param_2,int param_3,int param_4,char param_5)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  char extraout_r1;
  int iVar4;
  int iVar5;
  int iVar6;
  int extraout_r1_00;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  int iVar14;
  undefined4 uVar15;
  uint local_4c;
  
  iVar10 = DAT_000421f4 + 0x41f56;
  iVar11 = 0x17;
  cVar2 = **(char **)(iVar10 + DAT_000421f8);
  bVar1 = **(byte **)(iVar10 + DAT_000421fc);
  if (param_5 == '\0') {
    iVar11 = 0x2d;
  }
  iVar3 = __divsi3(param_4,5);
  local_4c = (uint)(iVar3 * 0x5000000) >> 0x18;
  iVar14 = 0;
  do {
    __aeabi_idivmod((int)(char)iVar14,5);
    iVar4 = param_2 + iVar11 * extraout_r1;
    iVar5 = iVar4 + 10;
    iVar6 = param_3 + 10;
    iVar8 = (int)(char)bVar1;
    iVar12 = (int)(char)local_4c;
    if (iVar12 < cVar2) {
      if ((iVar12 == param_4) && (((int)((uint)bVar1 << 0x18) >> 0x1f) - iVar8 < 0)) {
        GRP_SetScale(3);
        GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar10 + DAT_00042200) + 0x90),iVar5,iVar6,4,0,0);
        drawGameUIActiveBox(iVar5,iVar6,0x24,0x24,4,0xc);
      }
      else if (param_5 == '\0') {
        GRP_SetScale(3);
        GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar10 + DAT_00042200) + 0x8c),iVar5,iVar6,4,0,0);
      }
      else {
        drawCharInfoBox(iVar4,param_3,0x14,0x14);
      }
    }
    if (iVar12 < iVar8) {
      piVar13 = *(int **)(iVar10 + DAT_00042208);
      iVar12 = **(int **)(iVar10 + DAT_00042204);
      iVar7 = iVar14 + (char)((uint)(iVar3 * 0x5000000) >> 0x18);
      *piVar13 = iVar12;
      iVar12 = checkWearItemInven(param_1 + *(char *)(iVar12 + iVar7) * 0x6a,0xffffffff);
      if (iVar12 == 0) {
        GRP_SetAlpha(0x50);
        GRP_SetColor(0xff0000);
        GRP_FillBox(iVar5,iVar6,0x19,0x18,4,0);
      }
      GRP_SetScale(3);
      iVar12 = *(int *)(iVar10 + DAT_0004220c) +
               *(short *)(*(char *)(*piVar13 + iVar7) * 0x6a + param_1) * 9;
      GRP_DrawSubImageEX(iVar5,iVar6,0x12,0x12,
                         *(undefined4 *)
                          (*(char *)(iVar12 + 8) * 4 + *(int *)(iVar10 + DAT_00042210)),
                         *(char *)(iVar12 + 3) * 0x12,0,4,0,0);
      iVar5 = (int)*(short *)(param_1 + *(char *)(*piVar13 + iVar7) * 0x6a + 2);
      if (1 < iVar5) {
        drawImageNumber(iVar5,iVar4 + 0x19,param_3 + 0xf,2,0,0,0,1);
      }
    }
    iVar14 = iVar14 + 1;
    local_4c = local_4c + 1 & 0xff;
  } while (iVar14 != 5);
  cVar2 = __divsi3(iVar8,5);
  __aeabi_idivmod(iVar8,5);
  if (0 < extraout_r1_00) {
    cVar2 = cVar2 + '\x01';
  }
  piVar13 = *(int **)(iVar10 + DAT_00042214);
  iVar4 = *piVar13 - (cVar2 * 10 >> 1);
  iVar11 = iVar4 + iVar3 * 10;
  iVar10 = *(int *)(iVar10 + DAT_00042218);
  for (iVar14 = 0; (int)(char)iVar14 < (int)cVar2; iVar14 = iVar14 + 1) {
    if (iVar3 == iVar14) {
      uVar9 = *(undefined4 *)(iVar10 + 0x10);
      uVar15 = 0;
      iVar5 = iVar11;
    }
    else {
      uVar9 = *(undefined4 *)(iVar10 + 0x10);
      uVar15 = 6;
      iVar5 = iVar4;
    }
    GRP_DrawSubImage(iVar5,param_3 + 0x1f,6,6,uVar9,uVar15,0,0,1);
    iVar4 = iVar4 + 10;
  }
  GRP_DrawSubImage(*piVar13 + -0x7d,param_3 + 0x1c,0xf,0xd,*(undefined4 *)(iVar10 + 0x14),0,0,1,1);
  GRP_DrawSubImage(*piVar13 + 0x7d,param_3 + 0x1c,0xf,0xc,*(undefined4 *)(iVar10 + 0x14),0xf,0,1,1);
  return;
}

