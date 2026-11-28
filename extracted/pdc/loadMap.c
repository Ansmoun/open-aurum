// loadMap @ 00035b6c

void loadMap(int param_1,int param_2,int param_3)

{
  char cVar1;
  undefined1 uVar2;
  char cVar3;
  short sVar4;
  undefined2 uVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  short sVar10;
  int iVar11;
  int iVar12;
  short *psVar13;
  short *psVar14;
  int extraout_r1;
  short sVar15;
  uint uVar16;
  undefined4 uVar17;
  char *pcVar18;
  undefined4 uVar19;
  int iVar20;
  int *piVar21;
  undefined4 *puVar22;
  short *psVar23;
  int local_78;
  int local_74;
  int local_6c;
  short local_58;
  undefined4 local_40;
  char acStack_3c [32];
  int local_1c;
  
  iVar20 = DAT_00035e70 + 0x35b7c;
  piVar21 = *(int **)(iVar20 + DAT_00035e74);
  local_1c = *piVar21;
  local_40 = 0;
  memset(acStack_3c,0,0x20);
  iVar6 = getMapParticleIndex();
  if (-1 < iVar6) {
    freeParticleObjectUsingIndex();
    setMapParticleIndex(0xffffffff);
  }
  iVar6 = *(int *)(iVar20 + DAT_00035e78);
  sVar4 = *(short *)(iVar6 + param_2 * 0x24 + 0x1a);
  if (sVar4 == 0) {
    uVar7 = **(undefined4 **)(iVar20 + DAT_00035e7c);
    iVar11 = **(int **)(iVar20 + DAT_00035e80);
    uVar17 = 4;
LAB_00035bd2:
    createParticleObject(uVar7,iVar11,1,uVar17,1);
    setMapParticleIndex();
  }
  else if (sVar4 == 1) {
    uVar7 = **(undefined4 **)(iVar20 + DAT_00035e7c);
    uVar17 = 6;
    iVar11 = **(int **)(iVar20 + DAT_00035e80) >> 1;
    goto LAB_00035bd2;
  }
  iVar11 = 0;
  do {
    iVar12 = param_1 + iVar11;
    iVar11 = iVar11 + 1;
    *(undefined1 *)(iVar12 + DAT_00035e84) = 0;
    iVar9 = DAT_00035e90;
    iVar12 = DAT_00035e8c;
  } while (iVar11 != 0x91);
  *(undefined1 *)(param_1 + DAT_00035e88) = 0;
  puVar22 = *(undefined4 **)(iVar20 + iVar12);
  *puVar22 = 0;
  sprintf(acStack_3c,(char *)(iVar9 + 0x35c14),param_2);
  FILE_GetResourceData(acStack_3c,&local_40);
  *puVar22 = local_40;
  **(undefined4 **)(iVar20 + DAT_00035e94) = 0;
  uVar2 = readDataByte();
  *(undefined1 *)(param_1 + 0xc) = uVar2;
  uVar2 = readDataByte();
  iVar11 = DAT_00035e98;
  *(undefined1 *)(param_1 + DAT_00035e98) = uVar2;
  uVar7 = readDataByte();
  *(char *)(param_1 + DAT_00035e9c) = (char)uVar7;
  resetMapBoard(param_1,(int)*(char *)(param_1 + iVar11),uVar7);
  readDataByte();
  readDataByte();
  readDataByte();
  sVar4 = readDataByte();
  iVar11 = DAT_00035ea0;
  *(short *)(param_1 + DAT_00035ea0) = sVar4;
  if (sVar4 < 0) {
    *(short *)(param_1 + iVar11) = sVar4 + 0x100;
  }
  local_74 = param_1;
  for (sVar4 = 0; (int)sVar4 < (int)*(char *)(param_1 + DAT_00035e98); sVar4 = sVar4 + 1) {
    for (iVar11 = 0; (int)(short)iVar11 < (int)*(char *)(param_1 + DAT_00035e9c);
        iVar11 = iVar11 + 1) {
      sVar15 = readDataByte();
      psVar23 = (short *)(local_74 + iVar11 * 2 + DAT_00035ea4);
      *psVar23 = sVar15;
      if (sVar15 < 0) {
        *psVar23 = sVar15 + 0x100;
      }
    }
    local_74 = local_74 + 0x66;
  }
  readDataByte();
  readDataByte();
  readDataByte();
  sVar4 = readDataByte();
  iVar11 = DAT_00035ea8;
  *(short *)(param_1 + DAT_00035ea8) = sVar4;
  if (sVar4 < 0) {
    *(short *)(param_1 + iVar11) = sVar4 + 0x100;
  }
  local_74 = param_1;
  for (sVar4 = 0; cVar3 = *(char *)(param_1 + DAT_00035e98), (int)sVar4 < (int)cVar3;
      sVar4 = sVar4 + 1) {
    for (iVar11 = 0; (int)(short)iVar11 < (int)*(char *)(param_1 + DAT_00035e9c);
        iVar11 = iVar11 + 1) {
      uVar5 = readDataByte();
      *(undefined2 *)(local_74 + iVar11 * 2 + DAT_00035eac) = uVar5;
    }
    local_74 = local_74 + 0x66;
  }
  local_78 = param_1;
  for (sVar4 = 0; (int)sVar4 < (int)cVar3; sVar4 = sVar4 + 1) {
    cVar1 = *(char *)(param_1 + DAT_00035e9c);
    for (iVar11 = 0; (int)(short)iVar11 < (int)cVar1; iVar11 = iVar11 + 1) {
      *(undefined1 *)(local_78 + iVar11 + 0xd) = 0;
    }
    local_78 = local_78 + 0x33;
  }
  readDataByte();
  readDataByte();
  readDataByte();
  iVar11 = 0;
  pcVar18 = *(char **)(iVar20 + DAT_00035eb0);
  *pcVar18 = '\0';
  while( true ) {
    sVar4 = (short)iVar11;
    if ((int)*(char *)(param_1 + DAT_00036180) <= (int)sVar4) break;
    psVar23 = (short *)(param_1 + iVar11 * 0x66 + DAT_00036184);
    local_6c = 0;
    while( true ) {
      sVar15 = (short)local_6c;
      if ((int)*(char *)(param_1 + DAT_0003617c) <= (int)sVar15) break;
      *puVar22 = local_40;
      uVar8 = readDataShort();
      *psVar23 = (short)uVar8;
      if ((uVar8 & 0xffff) < 0x91) {
        if (*(char *)(*(int *)(iVar20 + DAT_00035eb4) + uVar8 * 5 + 4) == '\0') {
          cVar3 = *(char *)(uVar8 * 5 + *(int *)(iVar20 + DAT_00035eb4));
          iVar12 = (int)(short)cVar3;
          uVar8 = iVar12 >> 1 & 0xffff;
          if (-1 < (int)cVar3 << 0x1f) {
            uVar8 = uVar8 - 1 & 0xffff;
          }
          uVar16 = iVar11 - uVar8;
          sVar10 = (short)uVar16;
          for (iVar9 = 0; iVar9 + sVar10 < (iVar11 + iVar12) - (int)(short)uVar8; iVar9 = iVar9 + 1)
          {
            if ((-1 < (short)uVar16) &&
               ((int)(short)uVar16 < (int)*(char *)(param_1 + DAT_00035e98))) {
              *(undefined1 *)(param_1 + sVar10 * 0x33 + local_6c + iVar9 * 0x33 + 0xd) = 2;
            }
            uVar16 = (uVar16 & 0xffff) + 1;
          }
        }
      }
      iVar12 = (int)*psVar23;
      if (iVar12 != -1) {
        local_58 = (short)(char)iVar11;
        if (iVar12 == 0xb5) {
          cVar3 = *(char *)(param_1 + DAT_00036158);
          iVar12 = param_1 + cVar3 * 10;
          *(short *)(iVar12 + DAT_00036158 + 2) = local_58;
          *(short *)(DAT_0003615c + param_1 + *(char *)(param_1 + DAT_00036158) * 10 + 2) = sVar15;
          *(undefined2 *)(iVar12 + DAT_00036160 + 2) = 0;
          *(undefined2 *)(iVar12 + DAT_00036164 + 2) = 2;
          *(char *)(param_1 + DAT_00036158) = cVar3 + '\x01';
LAB_00035f18:
          *psVar23 = -1;
        }
        else if (iVar12 == 0xb7) {
          cVar3 = *pcVar18;
          *(short *)(cVar3 * 2 + *(int *)(iVar20 + DAT_00036168)) = sVar4;
          *(short *)(*pcVar18 * 2 + *(int *)(iVar20 + DAT_0003616c)) = sVar15;
          if (cVar3 < 0x13) {
            *pcVar18 = cVar3 + '\x01';
          }
        }
        else {
          if (iVar12 == 0xb4) {
            cVar3 = *(char *)(param_1 + DAT_00035e88);
            iVar12 = param_1 + cVar3 * 10;
            *(short *)(DAT_00035e88 + iVar12 + 2) = local_58;
            *(short *)(DAT_00035eb8 + iVar12 + 2) = sVar15;
            *(undefined2 *)(iVar12 + DAT_00035ebc + 2) = 0;
            *(undefined2 *)(iVar12 + DAT_00035ec0 + 2) = 1;
            *(char *)(param_1 + DAT_00035e88) = cVar3 + '\x01';
            goto LAB_00035f18;
          }
          if (iVar12 < 0x91) {
            *(undefined1 *)(param_1 + iVar12 + DAT_00036178 + 7) = 1;
          }
          else {
            if (param_3 == 0) {
LAB_00035fb4:
              *puVar22 = local_40;
              goto LAB_00035f18;
            }
            psVar13 = *(short **)(iVar20 + DAT_00036170);
            iVar9 = 0;
            psVar14 = psVar13;
            do {
              if (*psVar14 == iVar12) {
                if (-1 < psVar13[iVar9 * 3 + 1]) {
                  uVar7 = addNewUnit((int)psVar13[iVar9 * 3 + 1],(int)(char)psVar13[iVar9 * 3 + 2]);
                  setUnitObjPosition(uVar7,(int)sVar4,(int)sVar15);
                  goto LAB_00035fb4;
                }
                break;
              }
              iVar9 = iVar9 + 1;
              psVar14 = psVar14 + 3;
            } while (iVar9 != DAT_00036174);
          }
        }
      }
      psVar23 = psVar23 + 1;
      local_6c = local_6c + 1;
    }
    iVar11 = iVar11 + 1;
  }
  iVar11 = checkCashDugeonMap(param_2);
  if (iVar11 != 0) {
    iVar11 = getCashDungeonMonsterTotalCount(param_2);
    getCurrentTime();
    iVar12 = getCashDungeonMapIndex(param_2);
    iVar9 = *(int *)(iVar20 + DAT_00036188);
    __aeabi_idivmod(*(undefined4 *)(*(int *)(iVar20 + DAT_0003618c) + 8),10);
    sVar4 = *(short *)((iVar12 * 0xc + extraout_r1 + 2) * 2 + iVar9);
    if (*(short *)(iVar6 + param_2 * 0x24 + 0x16) == 5) {
      cVar3 = getRandom(4);
      **(char **)(iVar20 + DAT_00036190) = cVar3 + '\x01';
    }
    for (iVar6 = 0; iVar6 < iVar11; iVar6 = iVar6 + 1) {
      pcVar18 = (char *)addNewUnit((int)sVar4,1);
      iVar12 = getEnemyType();
      if ((iVar12 == 1) || (iVar12 == 4)) {
        pcVar18[0xcc] = '\n';
        pcVar18[0xcd] = '\0';
        pcVar18[0xce] = '\0';
        pcVar18[0xcf] = '\0';
      }
      dropUnit(param_1,(int)*(short *)(*(int *)(iVar20 + DAT_00036168) + iVar6 * 2),
               (int)*(short *)(*(int *)(iVar20 + DAT_0003616c) + iVar6 * 2),(int)*pcVar18,1);
    }
  }
  pcVar18 = *(char **)(iVar20 + DAT_00036194);
  if (*pcVar18 == '\x01') {
    *pcVar18 = '\x03';
    uVar17 = **(undefined4 **)(iVar20 + DAT_00036198);
    uVar19 = **(undefined4 **)(iVar20 + DAT_0003619c);
    uVar7 = 1;
  }
  else {
    if (*pcVar18 != '\x02') goto LAB_00036116;
    *pcVar18 = '\0';
    uVar17 = **(undefined4 **)(iVar20 + DAT_00036198);
    uVar19 = **(undefined4 **)(iVar20 + DAT_0003619c);
    uVar7 = 0;
  }
  GRP_SetBufferEffect(0,0,uVar17,uVar19,uVar7,1,0xffffffff,0xffffffff,0xffffffff);
LAB_00036116:
  readDataByte();
  readDataByte();
  readDataByte();
  *puVar22 = local_40;
  loadEvent(param_1);
  MC_knlFree(local_40);
  **(undefined1 **)(iVar20 + DAT_000361a0) = 0;
  **(undefined1 **)(iVar20 + DAT_000361a4) = 0;
  if (local_1c != *piVar21) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(1);
  }
  return;
}

