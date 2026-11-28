// drawDetailMiniMap2 @ 0004d4f8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0004d5a6) */
/* WARNING: Removing unreachable block (ram,0x0004d5a6) */

void drawDetailMiniMap2(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int extraout_r1;
  int iVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  short *psVar9;
  uint uVar10;
  int iVar11;
  int *piVar12;
  uint uVar13;
  int iVar14;
  int *piVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int local_40;
  
  iVar17 = DAT_0004d7e4 + 0x4d504;
  piVar12 = *(int **)(iVar17 + DAT_0004d7e8);
  iVar7 = *piVar12;
  piVar15 = *(int **)(iVar17 + DAT_0004d7f0);
  iVar8 = *piVar15;
  GRP_SetColor(DAT_0004d7ec);
  iVar4 = *(int *)(iVar17 + DAT_0004d7f4);
  psVar9 = *(short **)(iVar17 + DAT_0004d7f8);
  sVar1 = *(short *)(iVar4 + *psVar9 * 0x24 + 0x1c);
  if ((sVar1 < 1) || (**(char **)(iVar17 + DAT_0004d7fc) == '\0')) {
    drawDetailMiniMap(*piVar12 - (**(int **)(iVar17 + DAT_0004d838) >> 1),
                      *piVar15 - (**(int **)(iVar17 + DAT_0004d83c) >> 1),1);
  }
  else {
    local_40 = 0;
    sVar6 = 0;
    do {
      iVar18 = iVar4 + local_40;
      if (*(short *)(iVar18 + 0x1c) == sVar1) {
        uVar10 = (uint)*(short *)(iVar18 + 0x1e);
        uVar13 = DAT_0004d800 & uVar10;
        if ((int)uVar13 < 0) {
          uVar13 = (uVar13 - 1 | 0xfffffffc) + 1;
        }
        iVar14 = (short)uVar13 * 0x23 + iVar7 + -0x43;
        GRP_SetColor(DAT_0004d804);
        iVar16 = ((int)(((uint)((int)uVar10 >> 0x1f) >> 0x1e) + uVar10) >> 2) * 0x23 + iVar8 + -0x3c
        ;
        switch(*(undefined2 *)(iVar18 + 0x20)) {
        case 1:
          iVar2 = iVar14 + 0xd;
          iVar11 = iVar16 + -10;
          iVar3 = iVar16;
          iVar5 = iVar2;
          break;
        case 2:
          iVar2 = iVar14 + 0xd;
          iVar11 = iVar16 + 0x24;
          iVar3 = iVar16 + 0x1a;
          iVar5 = iVar2;
          break;
        case 3:
          iVar11 = iVar16 + 0xd;
          iVar2 = iVar14 + -10;
          iVar3 = iVar11;
          iVar5 = iVar14;
          break;
        case 4:
          iVar11 = iVar16 + 0xd;
          iVar2 = iVar14 + 0x1a;
          iVar3 = iVar11;
          iVar5 = iVar14 + 0x24;
          break;
        case 5:
          iVar2 = iVar14 + 0xd;
          GRP_DrawLine(iVar2,iVar16,iVar2,iVar16 + -10);
          iVar11 = iVar16 + 0x24;
          iVar3 = iVar16 + 0x1a;
          iVar5 = iVar2;
          break;
        case 6:
          iVar11 = iVar16 + 0xd;
          GRP_DrawLine(iVar14 + -10,iVar11,iVar14,iVar11);
          iVar2 = iVar14 + 0x1a;
          iVar3 = iVar11;
          iVar5 = iVar14 + 0x24;
          break;
        case 7:
          iVar2 = iVar14 + -0xc;
          iVar11 = iVar16 + 2;
          iVar3 = iVar16 + -0xc;
          iVar5 = iVar14 + 2;
          break;
        case 8:
          iVar2 = iVar14 + -0xc;
          iVar11 = iVar16 + 0x18;
          iVar3 = iVar16 + 0x26;
          iVar5 = iVar14 + -2;
          break;
        case 9:
          iVar2 = iVar14 + 0x18;
          iVar11 = iVar16 + -0xc;
          iVar3 = iVar16 + -2;
          iVar5 = iVar14 + 0x26;
          break;
        case 10:
          iVar2 = iVar14 + 0x18;
          iVar11 = iVar16 + 0x26;
          iVar3 = iVar16 + 0x18;
          iVar5 = iVar14 + 0x26;
          break;
        default:
          goto switchD_0004d5a6_default;
        }
        GRP_DrawLine(iVar2,iVar3,iVar5,iVar11);
switchD_0004d5a6_default:
        if (sVar6 == *psVar9) {
          GRP_SetColor(DAT_0004d808);
          GRP_FillBox(iVar14 + 1,iVar16 + 1,0x18,0x18,0,1);
          GRP_SetColor(DAT_0004d80c);
          GRP_FillBox(iVar14 + 5,iVar16 + 5,0x10,0x10,0,1);
          GRP_SetColor(DAT_0004d810);
          GRP_DrawBox(iVar14,iVar16,0x1a,0x1a,0,2);
          GRP_SetColor(DAT_0004d814);
          __aeabi_idivmod(**(undefined4 **)(iVar17 + DAT_0004d818),0xc);
          if (extraout_r1 < 6) {
            iVar3 = extraout_r1 * 0x14 + 10;
          }
          else {
            iVar3 = extraout_r1 * -0x14 + 0xfa;
          }
          GRP_SetAlpha(iVar3);
          GRP_DrawBox(iVar14 + -1,iVar16 + -1,0x1c,0x1c,0,1);
          GRP_DrawSubImage(iVar14 + 0xd,iVar16 + 0xd,0xd,0xe,
                           *(undefined4 *)(*(int *)(iVar17 + DAT_0004d81c) + 100),
                           **(char **)(iVar17 + DAT_0004d820) * 0xd,0,4,0);
        }
        else {
          GRP_SetColor(DAT_0004d824);
          GRP_FillBox(iVar14 + 1,iVar16 + 1,0x18,0x18,0,1);
          GRP_SetColor(DAT_0004d828);
          GRP_FillBox(iVar14 + 5,iVar16 + 5,0x10,0x10,0,1);
          GRP_SetColor(DAT_0004d82c);
          GRP_DrawBox(iVar14,iVar16,0x1a,0x1a,0,2);
        }
        if (*(short *)(iVar18 + 0x22) == 0) {
          GRP_DrawImage(*(undefined4 *)(*(int *)(iVar17 + DAT_0004d830) + 0x10c),iVar14 + 0xd,
                        iVar16 + 0xd,4,0);
        }
      }
      sVar6 = sVar6 + 1;
      local_40 = local_40 + 0x24;
    } while (local_40 != DAT_0004d834);
  }
  return;
}

