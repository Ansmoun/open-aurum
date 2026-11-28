// drawPublishLogo @ 0003a4e8

/* WARNING: Removing unreachable block (ram,0x0003a79a) */

void drawPublishLogo(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  short sVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  int iVar14;
  int iVar15;
  int *piVar16;
  longlong lVar17;
  
  iVar12 = DAT_0003a7cc;
  GRP_SetColor(DAT_0003a7c8);
  iVar12 = iVar12 + 0x3a4fa;
  piVar13 = *(int **)(iVar12 + DAT_0003a7d0);
  piVar16 = *(int **)(iVar12 + DAT_0003a7d4);
  GRP_FillBox(0,0,*piVar13,*piVar16,0,0);
  piVar7 = *(int **)(iVar12 + DAT_0003a7d8);
  if (4 < *piVar7) {
    iVar15 = 0;
    iVar14 = *(int *)(iVar12 + DAT_0003a7dc);
    if (*piVar7 < 0x23) {
      while( true ) {
        iVar9 = 0x27;
        iVar11 = *piVar7;
        if (iVar11 < 0x19) {
          iVar9 = iVar11 * 2 + -9;
        }
        if ((int)(uint)*(byte *)(iVar14 + iVar9) <= iVar15) break;
        iVar9 = 0x26;
        if (iVar11 < 0x19) {
          iVar9 = (iVar11 + -5) * 2;
        }
        iVar9 = (uint)*(byte *)(iVar14 + iVar9) + iVar15;
        iVar8 = *(int *)(iVar12 + DAT_0003a7e0);
        iVar4 = 0x26;
        if (iVar11 < 0x19) {
          iVar4 = (iVar11 + -5) * 2;
        }
        iVar5 = (uint)*(byte *)(iVar14 + iVar4) + iVar15;
        iVar4 = 0x26;
        if (iVar11 < 0x19) {
          iVar4 = (iVar11 + -5) * 2;
        }
        iVar6 = *(int *)(iVar12 + DAT_0003a7e4);
        iVar4 = (uint)*(byte *)(iVar14 + iVar4) + iVar15;
        iVar1 = 0x26;
        if (iVar11 < 0x19) {
          iVar1 = (iVar11 + -5) * 2;
        }
        iVar1 = (uint)*(byte *)(iVar14 + iVar1) + iVar15;
        iVar2 = 0x26;
        if (iVar11 < 0x19) {
          iVar2 = (iVar11 + -5) * 2;
        }
        iVar2 = (uint)*(byte *)(iVar14 + iVar2) + iVar15;
        iVar3 = 0x26;
        if (iVar11 < 0x19) {
          iVar3 = (iVar11 + -5) * 2;
        }
        iVar11 = (uint)*(byte *)(iVar14 + iVar3) + iVar15;
        iVar15 = iVar15 + 1;
        GRP_DrawSubImage(*piVar13 / 2 + (int)*(char *)(iVar8 + iVar9 * 3 + 1),
                         *piVar16 / 2 + (int)*(char *)(iVar8 + iVar5 * 3 + 2),
                         *(undefined1 *)(*(char *)(iVar8 + iVar4 * 3) * 4 + iVar6),
                         *(undefined1 *)(iVar6 + *(char *)(iVar8 + iVar1 * 3) * 4 + 1),
                         **(undefined4 **)(iVar12 + DAT_0003a7e8),
                         *(undefined1 *)(iVar6 + *(char *)(iVar8 + iVar2 * 3) * 4 + 2),
                         *(undefined1 *)(iVar6 + *(char *)(iVar8 + iVar11 * 3) * 4 + 3),0,0);
      }
      if (iVar11 == 0x22) {
        setProcessTime();
        **(undefined2 **)(iVar12 + DAT_0003a7ec) = 0xff;
      }
    }
    else {
      while( true ) {
        iVar9 = 0x27;
        if (*piVar7 < 0x19) {
          iVar9 = *piVar7 * 2 + -9;
        }
        if ((int)(uint)*(byte *)(iVar14 + iVar9) <= iVar15) break;
        GRP_SetAlpha((int)**(short **)(iVar12 + DAT_0003a7ec));
        iVar9 = 0x26;
        iVar11 = *piVar7;
        if (iVar11 < 0x19) {
          iVar9 = (iVar11 + -5) * 2;
        }
        iVar9 = (uint)*(byte *)(iVar14 + iVar9) + iVar15;
        iVar8 = *(int *)(iVar12 + DAT_0003a7e0);
        iVar4 = 0x26;
        if (iVar11 < 0x19) {
          iVar4 = (iVar11 + -5) * 2;
        }
        iVar5 = (uint)*(byte *)(iVar14 + iVar4) + iVar15;
        iVar4 = 0x26;
        if (iVar11 < 0x19) {
          iVar4 = (iVar11 + -5) * 2;
        }
        iVar6 = *(int *)(iVar12 + DAT_0003a7e4);
        iVar4 = (uint)*(byte *)(iVar14 + iVar4) + iVar15;
        iVar1 = 0x26;
        if (iVar11 < 0x19) {
          iVar1 = (iVar11 + -5) * 2;
        }
        iVar1 = (uint)*(byte *)(iVar14 + iVar1) + iVar15;
        iVar2 = 0x26;
        if (iVar11 < 0x19) {
          iVar2 = (iVar11 + -5) * 2;
        }
        iVar2 = (uint)*(byte *)(iVar14 + iVar2) + iVar15;
        iVar3 = 0x26;
        if (iVar11 < 0x19) {
          iVar3 = (iVar11 + -5) * 2;
        }
        iVar11 = (uint)*(byte *)(iVar14 + iVar3) + iVar15;
        iVar15 = iVar15 + 1;
        GRP_DrawSubImage(*piVar13 / 2 + (int)*(char *)(iVar8 + iVar9 * 3 + 1),
                         *piVar16 / 2 + (int)*(char *)(iVar8 + iVar5 * 3 + 2),
                         *(undefined1 *)(*(char *)(iVar8 + iVar4 * 3) * 4 + iVar6),
                         *(undefined1 *)(iVar6 + *(char *)(iVar8 + iVar1 * 3) * 4 + 1),
                         **(undefined4 **)(iVar12 + DAT_0003a7e8),
                         *(undefined1 *)(iVar6 + *(char *)(iVar8 + iVar2 * 3) * 4 + 2),
                         *(undefined1 *)(iVar6 + *(char *)(iVar8 + iVar11 * 3) * 4 + 3),0,0);
      }
      lVar17 = getProcessTime();
      if ((1000 < lVar17) &&
         (sVar10 = **(short **)(iVar12 + DAT_0003a7ec) + -0xf,
         **(short **)(iVar12 + DAT_0003a7ec) = sVar10, sVar10 < 1)) {
        freeTmpImgs();
        setGameStatusGameMenu(4);
      }
    }
  }
  return;
}

