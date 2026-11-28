// drawCriticalPrint @ 00058c50

void drawCriticalPrint(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char *pcVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  
  pcVar7 = *(char **)(DAT_00058d24 + 0x58c5a);
  pcVar5 = pcVar7 + 0x78;
  do {
    if (-1 < *pcVar7) {
      uVar1 = *(ushort *)(pcVar7 + 4);
      uVar2 = *(ushort *)(pcVar7 + 2);
      uVar3 = *(ushort *)(*(int *)(DAT_00058d28 + 0x58c72) + DAT_00058d2c);
      uVar4 = *(ushort *)(*(int *)(DAT_00058d28 + 0x58c72) + DAT_00058d30);
      if (*pcVar7 == '\0') {
        if (pcVar7[6] == '\t') {
          setShake(7,5);
          createParticleObject((int)*(short *)(pcVar7 + 2),(int)*(short *)(pcVar7 + 4),1,0,0);
        }
        iVar8 = 10 - pcVar7[6];
        GRP_SetScale(iVar8);
        if (6 < iVar8) {
          GRP_SetAlpha(0x96);
        }
        iVar6 = ((int)(((uint)uVar1 - (uint)uVar4) * 0x10000) >> 0x10) + -0x2d;
        iVar9 = (int)(((uint)uVar2 - (uint)uVar3) * 0x10000) >> 0x10;
        GRP_DrawImageEX(**(undefined4 **)(DAT_00058d34 + 0x58cd8),iVar9,iVar6 + iVar8 * -6,4,0,0);
        GRP_SetScale(5);
        if (6 < iVar8) {
          GRP_SetAlpha(0x96);
        }
        drawImageNumber(*(undefined4 *)(pcVar7 + 8),iVar9,iVar6,4,0,0,3,0);
      }
    }
    pcVar7 = pcVar7 + 0xc;
  } while (pcVar7 != pcVar5);
  return;
}

