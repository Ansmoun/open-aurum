// GRP_BufferEffectUsingImage @ 00079994

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000799ca) */
/* WARNING: Removing unreachable block (ram,0x000799ca) */

void GRP_BufferEffectUsingImage(void)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int extraout_r2;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint extraout_r3;
  int extraout_r3_00;
  undefined1 *puVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;
  int in_stack_00000000;
  uint in_stack_00000010;
  undefined1 in_stack_00000014;
  int local_4c;
  
  iVar14 = DAT_00079cdc + 0x799a2;
  if (in_stack_00000000 != 0) {
    GRP_GetFlipType();
    puVar11 = *(undefined1 **)(iVar14 + DAT_00079ce0);
    *puVar11 = in_stack_00000014;
    iVar14 = GRP_GetAlpha();
    *(int *)(puVar11 + 4) = iVar14;
    *(int *)(puVar11 + 8) = 0x20 - iVar14;
    if (6 < in_stack_00000010) {
      FUN_0007a6d6();
    }
                    /* WARNING: Could not recover jumptable at 0x000799ca. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&UNK_000799ce + (uint)*(ushort *)(&UNK_000799ce + in_stack_00000010 * 2) * 2))();
    return;
  }
  GRP_SetScale(0);
  GRP_SetAlpha(0xff);
  FUN_0007a6e4(0);
  uVar4 = GRP_GetTransparentColor();
  uVar5 = GRP_Get16bitColor();
  uVar9 = uVar5 & DAT_00079ce4 & 0xffff;
  uVar10 = 0x7e0;
  iVar7 = 0;
  if (cRam00000000 != '\0') {
    for (; puVar3 = puRam00000030, puVar2 = puRam0000002c, iVar7 < iRam00000010; iVar7 = iVar7 + 1)
    {
      for (iVar8 = 0; iVar8 < iRam0000000c; iVar8 = iVar8 + 1) {
        if (*puRam0000002c != uVar4) {
          uVar10 = (uint)(*puRam0000002c >> 0xb);
          uVar13 = *puRam00000030 & 0x7e0;
          uVar15 = (int)((uVar5 & 0x7e0) * uVar10 + uVar13 * (0x20 - uVar10)) >> 5 & 0x7e0;
          uVar16 = *puRam00000030 & DAT_00079ce8;
          uVar10 = (int)(uVar9 * uVar10 + uVar16 * (0x20 - uVar10)) >> 5 & DAT_00079ce4;
          *puRam00000030 =
               (ushort)(iRam00000004 * (uVar15 | uVar10 & 0x7e0) + uVar13 * iRam00000008 >> 5) &
               0x7e0 | (ushort)(iRam00000004 * ((uVar15 | uVar10 & 0xffff) & DAT_00079ce8) +
                                iRam00000008 * uVar16 >> 5) & (ushort)DAT_00079ce4;
        }
        puRam0000002c = puRam0000002c + iRam0000003c;
        puRam00000030 = puRam00000030 + 1;
      }
      puRam0000002c = puVar2 + iRam00000040;
      puRam00000030 = puVar3 + **(int **)(iVar14 + DAT_00079cec);
    }
    FUN_0007a6d6();
    iVar7 = extraout_r2;
    uVar10 = extraout_r3;
    goto LAB_00079ae2;
  }
  for (iVar7 = 0; iVar7 < iRam00000010; iVar7 = iVar7 + 1) {
LAB_00079ae2:
    puVar3 = puRam00000030;
    puVar2 = puRam0000002c;
    for (iVar8 = 0; iVar8 < iRam0000000c; iVar8 = iVar8 + 1) {
      if (*puRam0000002c != uVar4) {
        *puRam00000030 =
             (ushort)((uVar5 & 0x7e0) * iRam00000004 + iRam00000008 * (*puRam00000030 & uVar10) >> 5
                     ) & (ushort)uVar10 |
             (ushort)(uVar9 * iRam00000004 + iRam00000008 * (*puRam00000030 & DAT_00079ce8) >> 5) &
             (ushort)DAT_00079ce4;
      }
      puRam0000002c = puRam0000002c + iRam0000003c;
      puRam00000030 = puRam00000030 + 1;
    }
    puRam0000002c = puVar2 + iRam00000040;
    puRam00000030 = puVar3 + **(int **)(iVar14 + DAT_00079cec);
  }
  FUN_0007a6d6();
  uVar10 = GRP_GetTransparentColor();
  iVar7 = 0;
  if (cRam00000000 != '\0') {
    for (; puVar3 = puRam00000030, puVar2 = puRam0000002c, iVar7 < iRam00000010; iVar7 = iVar7 + 1)
    {
      for (iVar8 = 0; iVar8 < iRam0000000c; iVar8 = iVar8 + 1) {
        if (*puRam0000002c != uVar10) {
          uVar5 = (uint)(*puRam0000002c >> 0xb);
          uVar4 = (uint)*puRam00000030;
          iVar6 = (uint)(*puRam00000030 >> 0xb) * 2 + ((uVar4 & 0x7e0) >> 4) + (uVar4 & 0x1f) * 2;
          uVar9 = iVar6 >> 3;
          uVar9 = (iVar6 >> 2) << 5 | (uVar9 & 0x1f) << 0xb | uVar9;
          *puRam00000030 =
               (ushort)((int)(uVar5 * (uVar9 & DAT_00079ce8) +
                             (0x20 - uVar5) * (uVar4 & DAT_00079ce8)) >> 5) & (ushort)DAT_00079ce4 |
               (ushort)((int)(uVar5 * (uVar9 & 0x7e0) + (0x20 - uVar5) * (uVar4 & 0x7e0)) >> 5) &
               0x7e0;
        }
        puRam0000002c = puRam0000002c + iRam0000003c;
        puRam00000030 = puRam00000030 + 1;
      }
      puRam0000002c = puVar2 + iRam00000040;
      puRam00000030 = puVar3 + **(int **)(iVar14 + DAT_00079cec);
    }
    FUN_0007a6d6();
    iVar7 = extraout_r3_00;
    goto LAB_00079c42;
  }
  for (iVar7 = 0; iVar7 < iRam00000010; iVar7 = iVar7 + 1) {
LAB_00079c42:
    puVar3 = puRam00000030;
    puVar2 = puRam0000002c;
    for (iVar8 = 0; iVar8 < iRam0000000c; iVar8 = iVar8 + 1) {
      if (*puRam0000002c != uVar10) {
        uVar1 = *puRam00000030;
        iVar6 = ((uVar1 & 0x7e0) >> 4) + (uint)(uVar1 >> 0xb) * 2 + (uVar1 & 0x1f) * 2;
        iVar12 = iVar6 >> 3;
        *puRam00000030 = (ushort)((iVar6 >> 2) << 5) | (ushort)(iVar12 << 0xb) | (ushort)iVar12;
      }
      puRam0000002c = puRam0000002c + iRam0000003c;
      puRam00000030 = puRam00000030 + 1;
    }
    puRam0000002c = puVar2 + iRam00000040;
    puRam00000030 = puVar3 + **(int **)(iVar14 + DAT_00079cec);
  }
  FUN_0007a6d6();
  uVar10 = GRP_GetTransparentColor();
  local_4c = 0;
  if (cRam00000000 == '\0') {
    for (iVar7 = 0; iVar7 < iRam00000010; iVar7 = iVar7 + 1) {
LAB_00079e2c:
      puVar3 = puRam00000030;
      puVar2 = puRam0000002c;
      for (iVar8 = 0; iVar8 < iRam0000000c; iVar8 = iVar8 + 1) {
        if (*puRam0000002c != uVar10) {
          uVar5 = (uint)*puRam00000030;
          uVar9 = (uint)(*puRam00000030 >> 0xb);
          iVar6 = (int)(uVar5 & 0x7e0) >> 5;
          uVar13 = uVar5 & 0x1f;
          uVar4 = (int)(uVar9 * 0x189 + iVar6 * 0x301 + uVar13 * 0xbd) >> 8;
          if (uVar4 < 0x100) {
            uVar4 = ((int)(uVar4 & (int)~uVar4 >> 0x1f) >> 3 & 0x1fU) << 0xb;
          }
          else {
            uVar4 = 0xf800;
          }
          uVar15 = (int)(uVar9 * DAT_0007a07c + iVar6 * DAT_0007a080 + uVar13 * 0xa8) >> 8;
          if ((int)uVar15 < 0x100) {
            uVar15 = ((int)((int)~uVar15 >> 0x1f & uVar15) >> 2) << 5;
          }
          else {
            uVar15 = 0x7e0;
          }
          uVar13 = (int)(uVar9 * 0x110 + DAT_0007a084 * iVar6 + uVar13 * 0x83) >> 8;
          uVar9 = 0x1f;
          if ((int)uVar13 < 0x100) {
            uVar9 = ((int)~uVar13 >> 0x1f & uVar13) >> 3;
          }
          uVar9 = uVar15 | uVar4 | uVar9;
          *puRam00000030 =
               (ushort)(iRam00000004 * (uVar9 & DAT_0007a088) +
                        iRam00000008 * (uVar5 & DAT_0007a088) >> 5) & (ushort)DAT_0007a08c |
               (ushort)(iRam00000004 * (uVar9 & 0x7e0) + iRam00000008 * (uVar5 & 0x7e0) >> 5) &
               0x7e0;
        }
        puRam0000002c = puRam0000002c + iRam0000003c;
        puRam00000030 = puRam00000030 + 1;
      }
      puRam0000002c = puVar2 + iRam00000040;
      puRam00000030 = puVar3 + **(int **)(iVar14 + DAT_0007a090);
    }
    FUN_0007a6d6();
    return;
  }
  for (; puVar3 = puRam00000030, puVar2 = puRam0000002c, local_4c < iRam00000010;
      local_4c = local_4c + 1) {
    for (iVar7 = 0; iVar7 < iRam0000000c; iVar7 = iVar7 + 1) {
      if (*puRam0000002c != uVar10) {
        uVar9 = (uint)(*puRam0000002c >> 0xb);
        uVar4 = (uint)*puRam00000030;
        uVar5 = (uint)(*puRam00000030 >> 0xb);
        iVar8 = (int)(uVar4 & 0x7e0) >> 5;
        uVar13 = uVar4 & 0x1f;
        uVar15 = (int)(uVar13 * 0xbd + uVar5 * 0x189 + iVar8 * 0x301) >> 8;
        if (uVar15 < 0x100) {
          uVar15 = ((int)(uVar15 & (int)~uVar15 >> 0x1f) >> 3 & 0x1fU) << 0xb;
        }
        else {
          uVar15 = 0xf800;
        }
        uVar16 = (int)(uVar13 * 0xa8 + uVar5 * DAT_0007a07c + iVar8 * DAT_0007a080) >> 8;
        if ((int)uVar16 < 0x100) {
          uVar16 = ((int)(uVar16 & (int)~uVar16 >> 0x1f) >> 2) << 5;
        }
        else {
          uVar16 = 0x7e0;
        }
        uVar13 = (int)(uVar5 * 0x110 + iVar8 * DAT_0007a084 + uVar13 * 0x83) >> 8;
        uVar5 = 0x1f;
        if ((int)uVar13 < 0x100) {
          uVar5 = ((int)~uVar13 >> 0x1f & uVar13) >> 3;
        }
        uVar5 = uVar16 | uVar15 | uVar5;
        *puRam00000030 =
             (ushort)((int)(uVar9 * (uVar5 & DAT_0007a088) + (0x20 - uVar9) * (uVar4 & DAT_0007a088)
                           ) >> 5) & (ushort)DAT_0007a08c |
             (ushort)((int)(uVar9 * (uVar5 & 0x7e0) + (uVar4 & 0x7e0) * (0x20 - uVar9)) >> 5) &
             0x7e0;
      }
      puRam0000002c = puRam0000002c + iRam0000003c;
      puRam00000030 = puRam00000030 + 1;
    }
    puRam0000002c = puVar2 + iRam00000040;
    puRam00000030 = puVar3 + **(int **)(iVar14 + DAT_0007a090);
  }
  iVar7 = FUN_0007a6d6();
  goto LAB_00079e2c;
}

