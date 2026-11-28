// drawMissile @ 0005b620

void drawMissile(void)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  
  piVar5 = (int *)(DAT_0005b6d8 + 0x5b62e);
  GRP_SetColor(0xff0000);
  iVar6 = *piVar5;
  iVar7 = 0;
  do {
    psVar2 = (short *)(iVar7 + iVar6);
    if (*psVar2 != -100) {
      iVar3 = *(int *)(DAT_0005b6e8 + 0x5b666);
      if (*(short *)(*(int *)(DAT_0005b6dc + 0x5b64e) + psVar2[5] * 0x1e0 + 0xa6) == 0) {
        iVar1 = (int)psVar2[1] - (int)*(short *)(iVar3 + DAT_0005b6ec);
        iVar3 = (int)psVar2[2] - (int)*(short *)(iVar3 + DAT_0005b6e0);
        uVar4 = *(undefined4 *)(*(int *)(DAT_0005b6e4 + 0x5b664) + 0xe8);
        uVar8 = 0x10;
      }
      else {
        iVar1 = (int)psVar2[1] - (int)*(short *)(iVar3 + DAT_0005b6ec);
        iVar3 = (int)psVar2[2] - (int)*(short *)(iVar3 + DAT_0005b6e0);
        uVar4 = *(undefined4 *)(*(int *)(DAT_0005b6e4 + 0x5b664) + 0xe8);
        uVar8 = 0;
      }
      GRP_DrawSubImage(iVar1,iVar3 + -0x12,0x10,0x10,uVar4,uVar8,0,1,1);
    }
    iVar7 = iVar7 + 0x14;
  } while (iVar7 != 300);
  return;
}

