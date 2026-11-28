// createDetailMiniMap @ 000494e0

void createDetailMiniMap(int param_1)

{
  char cVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  short extraout_r1;
  short extraout_r1_00;
  int iVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  int *piVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  int *piVar20;
  int iVar21;
  int iVar22;
  undefined4 *puVar23;
  short *psVar24;
  int iVar25;
  int local_5c;
  int local_54;
  int local_50;
  int local_4c;
  int local_40;
  
  iVar16 = DAT_00049820 + 0x494ec;
  iVar4 = (param_1 == 0) + 8;
  iVar17 = iVar4 * 0x12;
  iVar5 = __divsi3(iVar17,0xfffffff6);
  iVar5 = iVar5 + 0x12;
  iVar25 = *(int *)(iVar16 + DAT_00049824);
  iVar18 = *(char *)(iVar25 + DAT_00049828) * iVar5;
  iVar19 = *(char *)(iVar25 + DAT_0004982c) * iVar5;
  if (param_1 == 0) {
    piVar20 = *(int **)(iVar16 + DAT_00049834);
    if (*piVar20 != 0) {
      GL_DestroyTexture();
      *piVar20 = 0;
    }
  }
  else {
    piVar20 = *(int **)(iVar16 + DAT_00049830);
    if (*piVar20 != 0) {
      GL_DestroyTexture();
      *piVar20 = 0;
    }
  }
  GRP_SetColor(0);
  puVar23 = *(undefined4 **)(iVar16 + DAT_00049838);
  piVar20 = *(int **)(iVar16 + DAT_0004983c);
  iVar21 = 0;
  GRP_FillBox(0,0,*puVar23,*piVar20,0,0);
  if (param_1 == 0) {
    GL_Init(*puVar23,*piVar20);
    local_4c = -2;
    for (local_5c = 0; local_5c < *(char *)(iVar25 + DAT_00049a74); local_5c = local_5c + 1) {
      local_40 = 0;
      local_54 = -2;
      for (local_50 = 0; local_50 < *(char *)(iVar25 + DAT_00049a70); local_50 = local_50 + 1) {
        iVar4 = iVar25 + local_5c + local_40;
        if (*(char *)(iVar4 + 0xd) == '\0') {
          GRP_SetColor(DAT_00049a78);
          GRP_FillBox(local_54 + 2,local_4c + 2,iVar5,iVar5,0,0);
        }
        iVar4 = (int)*(char *)(iVar4 + DAT_00049a7c);
        if (((iVar4 != 0x7f) && (-1 < iVar4)) &&
           (*(short *)(*(int *)(iVar16 + DAT_00049a80) + iVar4 * 0x1e0 + 0xa6) == 2)) {
          iVar4 = isThisPortalUnit();
          if (iVar4 == 0) {
            uVar8 = DAT_00049a88;
          }
          else {
            uVar8 = DAT_00049a84;
          }
          GRP_SetColor(uVar8);
          GRP_FillBox(local_54,local_4c,4,4,0,0);
        }
        if (*(short *)(iVar25 + local_5c * 2 + local_40 * 2 + DAT_00049a6c) == 200) {
          GRP_SetColor(0xff0000);
          GRP_FillBox(local_54,local_4c,4,4,0,0);
        }
        local_54 = local_54 + iVar5;
        local_40 = local_40 + 0x33;
      }
      local_4c = local_4c + iVar5;
    }
  }
  else {
    uVar8 = *puVar23;
    iVar10 = *piVar20;
    cVar1 = *(char *)(iVar25 + DAT_0004982c);
    cVar2 = *(char *)(iVar25 + DAT_00049828);
    GL_SetCurrentBuffer(1,900,900);
    GRP_FillBox(0,0,900,900,0,0);
    GL_SetCurrentBuffer(1,cVar2 * 0x12,cVar1 * 0x12);
    for (; iVar21 < *(char *)(iVar25 + DAT_0004982c); iVar21 = iVar21 + 1) {
      psVar24 = (short *)(iVar25 + (iVar21 + DAT_00049844) * 2);
      for (local_5c = 0; local_5c < *(char *)(iVar25 + DAT_00049828); local_5c = local_5c + 1) {
        iVar22 = *piVar20;
        GRP_SetFlipType(2);
        uVar6 = *(undefined4 *)(iVar25 + 4);
        iVar9 = (int)*(short *)((int)psVar24 + DAT_00049840);
        __aeabi_idivmod(iVar9,10,uVar6,iVar9,uVar6);
        iVar11 = extraout_r1 * 0x12;
        sVar3 = __divsi3(iVar9,10);
        GRP_DrawMapRectImage
                  (local_5c * 0x12,iVar22 + -0x12 + iVar21 * -0x12,0x12,0x12,uVar6,iVar11,
                   sVar3 * 0x12,0);
        if (*psVar24 != -1) {
          iVar22 = *piVar20;
          GRP_SetFlipType(2);
          uVar6 = *(undefined4 *)(iVar25 + 8);
          iVar9 = (int)*psVar24;
          __aeabi_idivmod(iVar9,10,uVar6,iVar9,uVar6);
          iVar11 = extraout_r1_00 * 0x12;
          sVar3 = __divsi3(iVar9,10);
          GRP_DrawMapImage(local_5c * 0x12,iVar22 + -0x12 + iVar21 * -0x12,0x12,0x12,uVar6,iVar11,
                           sVar3 * 0x12,0);
        }
        psVar24 = psVar24 + 0x33;
      }
    }
    local_50 = iVar25;
    for (local_5c = 0; local_5c < *(char *)(iVar25 + DAT_0004982c); local_5c = local_5c + 1) {
      for (iVar21 = 0; iVar21 < *(char *)(iVar25 + DAT_00049828); iVar21 = iVar21 + 1) {
        iVar11 = (int)*(short *)(local_50 + iVar21 * 0x66 + DAT_00049848);
        if ((-1 < iVar11) && (iVar11 < 0x91)) {
          iVar22 = iVar11 * 0x10 + *(int *)(iVar16 + DAT_0004984c);
          if (*(int *)(iVar22 + 4) != 0) {
            if (iVar11 < 0x31) {
              if ((iVar11 < 0x2e) && (iVar11 != 0x15)) {
                if (0x14 < iVar11) {
                  uVar12 = iVar11 - 0x18;
                  goto LAB_000496f6;
                }
                goto LAB_000496fa;
              }
            }
            else {
              uVar12 = iVar11 - 0x84;
LAB_000496f6:
              if (1 < uVar12) {
LAB_000496fa:
                iVar9 = *piVar20;
                iVar11 = MC_grpGetImageProperty(*(int *)(iVar22 + 4),1);
                iVar13 = *(int *)(iVar22 + 0xc);
                GRP_SetFlipType(2);
                iVar14 = *(int *)(iVar22 + 8);
                uVar6 = MC_grpGetImageProperty(*(undefined4 *)(iVar22 + 4),0);
                uVar7 = MC_grpGetImageProperty(*(undefined4 *)(iVar22 + 4),1);
                GRP_DrawMapImage(iVar21 * 0x12 + iVar14,
                                 (iVar9 - iVar11) + (local_5c * -0x12 - iVar13),uVar6,uVar7,
                                 *(undefined4 *)(iVar22 + 4),0,0,0);
              }
            }
          }
        }
      }
      local_50 = local_50 + 2;
    }
    GL_SetCurrentBuffer(0,uVar8,iVar10);
    GL_Init(*puVar23,*piVar20);
    GRP_DrawMapScaleImage
              (0,0,*(char *)(iVar25 + DAT_00049828) * 0x12,*(char *)(iVar25 + DAT_0004982c) * 0x12,
               **(undefined4 **)(iVar16 + DAT_00049850),0,0,0,-iVar4);
    iVar10 = *(char *)(iVar25 + DAT_00049828) * 0x12;
    piVar15 = *(int **)(iVar16 + DAT_00049854);
    iVar21 = __divsi3(iVar10 * iVar4,0xfffffff6);
    *piVar15 = iVar10 + iVar21;
    iVar21 = *(char *)(iVar25 + DAT_0004982c) * 0x12;
    piVar15 = *(int **)(iVar16 + DAT_00049858);
    iVar4 = __divsi3(iVar21 * iVar4,0xfffffff6);
    *piVar15 = iVar21 + iVar4;
    GRP_SetColor(0xff0000);
    local_4c = 0;
    local_54 = iVar25;
    for (local_5c = 0; local_5c < *(char *)(iVar25 + DAT_00049a74); local_5c = local_5c + 1) {
      iVar4 = __divsi3(local_4c,0xfffffff6);
      iVar10 = 0;
      for (iVar21 = 0; iVar21 < *(char *)(iVar25 + DAT_00049a70); iVar21 = iVar21 + 1) {
        sVar3 = *(short *)(local_54 + iVar21 * 0x66 + DAT_00049a6c);
        if ((sVar3 == 0x90) || (sVar3 == 200)) {
          iVar11 = __divsi3(iVar10,0xfffffff6);
          GRP_FillBox(iVar21 * 0x12 + iVar11,local_5c * 0x12 + iVar4,4,4,0,0);
        }
        iVar10 = iVar10 + iVar17;
      }
      local_4c = local_4c + iVar17;
      local_54 = local_54 + 2;
    }
  }
  GL_Init(*puVar23,*piVar20,**(undefined4 **)(iVar16 + DAT_00049a8c),
          **(undefined4 **)(iVar16 + DAT_00049a90));
  if (param_1 == 0) {
    uVar8 = GL_CopyScreen(0,0,iVar18,iVar19);
    **(undefined4 **)(iVar16 + DAT_00049a9c) = uVar8;
    iVar4 = *(int *)(iVar25 + 4);
    **(int **)(iVar16 + DAT_00049aa0) = iVar5;
    if (iVar4 != 0) {
      GL_DestroyTexture();
      *(undefined4 *)(iVar25 + 4) = 0;
    }
    if (*(int *)(iVar25 + 8) != 0) {
      GL_DestroyTexture();
      *(undefined4 *)(iVar25 + 8) = 0;
    }
  }
  else {
    uVar8 = GL_CopyScreen(0,0,iVar18,iVar19);
    **(undefined4 **)(iVar16 + DAT_00049a94) = uVar8;
    **(int **)(iVar16 + DAT_00049a98) = iVar5;
  }
  return;
}

