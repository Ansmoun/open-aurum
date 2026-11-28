// drawItemTmpInven2 @ 000422dc

void drawItemTmpInven2(int param_1,int param_2,int param_3,int param_4,char param_5)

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
  int iVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int iVar13;
  undefined4 uVar14;
  uint local_4c;
  
  iVar9 = DAT_00042584 + 0x422f6;
  iVar10 = 0x17;
  cVar2 = **(char **)(iVar9 + DAT_00042588);
  bVar1 = **(byte **)(iVar9 + DAT_0004258c);
  if (param_5 == '\0') {
    iVar10 = 0x2d;
  }
  iVar3 = __divsi3(param_4,5);
  local_4c = (uint)(iVar3 * 0x5000000) >> 0x18;
  iVar13 = 0;
  do {
    __aeabi_idivmod((int)(char)iVar13,5);
    iVar4 = param_2 + iVar10 * extraout_r1;
    iVar5 = iVar4 + 10;
    iVar6 = param_3 + 10;
    iVar8 = (int)(char)bVar1;
    iVar11 = (int)(char)local_4c;
    if (iVar11 < cVar2) {
      if ((iVar11 == param_4) && (((int)((uint)bVar1 << 0x18) >> 0x1f) - iVar8 < 0)) {
        GRP_SetScale(3);
        GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar9 + DAT_00042590) + 0x90),iVar5,iVar6,4,0,0);
        drawGameUIActiveBox(iVar5,iVar6,0x24,0x24,4,0xc);
      }
      else if (param_5 == '\0') {
        GRP_SetScale(3);
        GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar9 + DAT_00042590) + 0x8c),iVar5,iVar6,4,0,0);
      }
      else {
        drawCharInfoBox(iVar4,param_3,0x14,0x14);
      }
    }
    if (iVar11 < iVar8) {
      piVar12 = *(int **)(iVar9 + DAT_00042598);
      iVar11 = **(int **)(iVar9 + DAT_00042594);
      iVar7 = iVar13 + (char)((uint)(iVar3 * 0x5000000) >> 0x18);
      *piVar12 = iVar11;
      iVar11 = checkWearItemInven(param_1 + *(char *)(iVar11 + iVar7) * 0x6a,0xffffffff);
      if (iVar11 == 0) {
        GRP_SetAlpha(0x50);
        GRP_SetColor(0xff0000);
        GRP_FillBox(iVar5,iVar6,0x19,0x18,4,0);
      }
      GRP_SetScale(3);
      iVar11 = *(int *)(iVar9 + DAT_0004259c) +
               *(short *)(*(char *)(*piVar12 + iVar7) * 0x6a + param_1) * 9;
      GRP_DrawSubImageEX(iVar5,iVar6,0x12,0x12,
                         *(undefined4 *)(*(char *)(iVar11 + 8) * 4 + *(int *)(iVar9 + DAT_000425a0))
                         ,*(char *)(iVar11 + 3) * 0x12,0,4,0,0);
      iVar5 = (int)*(short *)(param_1 + *(char *)(*piVar12 + iVar7) * 0x6a + 2);
      if (1 < iVar5) {
        drawImageNumber(iVar5,iVar4 + 0x19,param_3 + 0xf,2,0,0,0,1);
      }
    }
    iVar13 = iVar13 + 1;
    local_4c = local_4c + 1 & 0xff;
  } while (iVar13 != 5);
  cVar2 = __divsi3(iVar8,5);
  __aeabi_idivmod(iVar8,5);
  if (0 < extraout_r1_00) {
    cVar2 = cVar2 + '\x01';
  }
  iVar4 = 0x82 - (cVar2 * 10 >> 1);
  iVar10 = iVar4 + iVar3 * 10;
  iVar9 = *(int *)(iVar9 + DAT_000425a4);
  for (iVar13 = 0; (int)(char)iVar13 < (int)cVar2; iVar13 = iVar13 + 1) {
    if (iVar3 == iVar13) {
      uVar14 = 0;
      iVar5 = iVar10;
    }
    else {
      uVar14 = 6;
      iVar5 = iVar4;
    }
    GRP_DrawSubImage(iVar5,param_3 + 0x23,6,6,*(undefined4 *)(iVar9 + 0x10),uVar14,0,0,1);
    iVar4 = iVar4 + 10;
  }
  GRP_DrawSubImage(0xf,param_3 + 0x20,0xf,0xd,*(undefined4 *)(iVar9 + 0x14),0,0,1,1);
  GRP_DrawSubImage(0xf5,param_3 + 0x20,0xf,0xc,*(undefined4 *)(iVar9 + 0x14),0xf,0,1,1);
  return;
}

