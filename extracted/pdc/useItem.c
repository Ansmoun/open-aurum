// useItem @ 00073150

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007320e) */
/* WARNING: Removing unreachable block (ram,0x0007320e) */

void useItem(int param_1,int param_2,uint param_3)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  bool bVar9;
  undefined2 uVar10;
  int iVar11;
  int iVar12;
  char *pcVar13;
  char *pcVar14;
  int iVar15;
  short *psVar16;
  short *psVar17;
  int *piVar18;
  short *psVar19;
  int *piVar20;
  int iVar21;
  char cVar22;
  int iVar23;
  undefined4 uVar24;
  undefined2 *puVar25;
  int local_c0;
  uint local_bc;
  char acStack_9c [128];
  int local_1c;
  
  iVar21 = DAT_00073494 + 0x7315c;
  piVar18 = *(int **)(iVar21 + DAT_00073498);
  uVar24 = 0;
  local_1c = *piVar18;
  if (param_1 < 0) goto LAB_0007357e;
  iVar11 = getItemInvenType();
  local_bc = param_3;
  if (iVar11 == 0) {
    if ((int)param_3 < 0) {
      local_bc = getSortIndex((int)**(char **)(iVar21 + DAT_0007349c));
      local_bc = local_bc & 0xff;
    }
  }
  else if ((int)param_3 < 0) {
    local_bc = (uint)**(byte **)(iVar21 + DAT_000734a0);
  }
  iVar11 = getItemUseDataIdx(param_1);
  uVar24 = getItemUseDataType(param_1);
  iVar11 = *(int *)(iVar21 + DAT_000734a4) + iVar11 * 8;
  iVar23 = (int)*(short *)(iVar11 + 4);
  iVar11 = getRandom(*(short *)(iVar11 + 6) - iVar23);
  iVar23 = iVar23 + iVar11;
  cVar22 = '\0';
  iVar11 = *(int *)(iVar21 + DAT_000734a8);
  bVar1 = *(byte *)(iVar11 + 0x4d);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar22 = *(char *)(*(int *)(iVar21 + DAT_000734ac) + 0x4d);
    iVar12 = getPassiveSkillDetailDataIndex(0x4d);
    iVar12 = *(int *)(iVar21 + DAT_000734b0) + iVar12 * 5;
    cVar22 = *(char *)(iVar12 + 1) * (cVar22 + bVar1) + *(char *)(iVar12 + 2);
  }
  switch(uVar24) {
  case 0:
    iVar11 = __divsi3(iVar23 * cVar22,100);
    bVar9 = false;
    iVar11 = iVar23 + iVar11 + *(int *)(param_2 + 0x1c);
    *(int *)(param_2 + 0x1c) = iVar11;
    if (*(int *)(param_2 + 0x20) < iVar11) {
      *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x20);
    }
    break;
  case 1:
    iVar12 = *(int *)(param_2 + 0x20);
    iVar11 = __divsi3(iVar12 * iVar23,100);
    iVar23 = __divsi3(iVar11 * cVar22,100);
    iVar11 = iVar11 + iVar23 + *(int *)(param_2 + 0x1c);
    *(int *)(param_2 + 0x1c) = iVar11;
    bVar9 = false;
    if (iVar12 < iVar11) {
      *(int *)(param_2 + 0x1c) = iVar12;
    }
    break;
  case 2:
    iVar11 = __divsi3(iVar23 * cVar22,100);
    iVar11 = iVar23 + iVar11 + *(int *)(param_2 + 0x24);
    *(int *)(param_2 + 0x24) = iVar11;
    local_c0 = *(int *)(param_2 + 0x28);
    goto LAB_0007331a;
  case 3:
    local_c0 = *(int *)(param_2 + 0x28);
    iVar11 = __divsi3(local_c0 * iVar23,100);
    iVar23 = iVar11 * cVar22;
    goto LAB_00073308;
  case 4:
    iVar15 = *(int *)(param_2 + 0x20);
    iVar11 = __divsi3(iVar15 * iVar23,100);
    iVar12 = __divsi3(iVar11 * cVar22,100);
    iVar11 = iVar11 + iVar12 + *(int *)(param_2 + 0x1c);
    *(int *)(param_2 + 0x1c) = iVar11;
    if (iVar15 < iVar11) {
      *(int *)(param_2 + 0x1c) = iVar15;
    }
    local_c0 = *(int *)(param_2 + 0x28);
    iVar11 = __divsi3(local_c0 * iVar23,100);
    iVar23 = iVar11 * cVar22;
LAB_00073308:
    iVar23 = __divsi3(iVar23,100);
    iVar11 = iVar11 + iVar23 + *(int *)(param_2 + 0x24);
    *(int *)(param_2 + 0x24) = iVar11;
LAB_0007331a:
    bVar9 = false;
    if (local_c0 < iVar11) {
      *(int *)(param_2 + 0x24) = local_c0;
    }
    break;
  case 5:
    bVar9 = false;
    **(undefined2 **)(iVar21 + DAT_000734b8) = **(undefined2 **)(iVar21 + DAT_000734b4);
    piVar20 = *(int **)(iVar21 + DAT_000734bc);
    iVar11 = *piVar20;
    puVar25 = (undefined2 *)(iVar11 + 0x92);
    **(undefined2 **)(iVar21 + DAT_000734c0) = *puVar25;
    **(undefined2 **)(iVar21 + DAT_000734c4) = *(undefined2 *)(iVar11 + 0x94);
    **(undefined1 **)(iVar21 + DAT_000734c8) = 1;
    **(undefined2 **)(iVar21 + DAT_000734cc) = 0;
    uVar10 = cOtP(0x19);
    *puVar25 = uVar10;
    iVar11 = *piVar20;
    uVar10 = cOtP(0x1e);
    *(undefined2 *)(iVar11 + 0x94) = uVar10;
    setGamePlayStatus(2);
    setGameStatusGamePlaying(0);
    break;
  case 6:
    **(undefined1 **)(iVar21 + DAT_000734d0) = 5;
    setGamePlayStatus(4);
    changeInGameMenu(0x16,1);
    **(int **)(iVar21 + DAT_000734d8) = (int)*(short *)**(undefined4 **)(iVar21 + DAT_000734d4);
    goto LAB_0007352c;
  default:
    bVar9 = false;
    break;
  case 0xd:
    iVar11 = **(char **)(iVar21 + DAT_000734dc) * 0xc;
    sVar5 = *(short *)(iVar11 + *(int *)(iVar21 + DAT_000734e0));
    iVar11 = *(int *)(iVar21 + DAT_000734e0) + iVar11;
    sVar2 = *(short *)(iVar11 + 2);
    sVar3 = *(short *)(iVar11 + 4);
    sVar4 = *(short *)(iVar11 + 6);
    sVar6 = **(short **)(iVar21 + DAT_000734e4);
    iVar11 = *(int *)(param_2 + 0xc0);
    psVar16 = *(short **)(iVar21 + DAT_000734e8);
    sVar7 = *psVar16;
    psVar17 = *(short **)(iVar21 + DAT_000734ec);
    sVar8 = *psVar17;
    psVar19 = *(short **)(iVar21 + DAT_000734f0);
    **(short **)(iVar21 + DAT_000734e4) = sVar5;
    *(int *)(param_2 + 0xc0) =
         ((int)sVar8 - (int)sVar3) + ((int)sVar6 - (int)sVar5) + iVar11 + ((int)sVar7 - (int)sVar2)
         + ((int)*psVar19 - (int)sVar4);
    *psVar16 = sVar2;
    *psVar17 = sVar3;
    *psVar19 = sVar4;
    goto LAB_0007348c;
  case 0xe:
    iVar23 = *(int *)(param_2 + 0xc4);
    iVar12 = 0;
    do {
      pcVar13 = (char *)(iVar11 + iVar12);
      cVar22 = *pcVar13;
      iVar12 = iVar12 + 1;
      *pcVar13 = '\0';
      iVar23 = iVar23 + cVar22;
    } while (iVar12 != 0x62);
    *(int *)(param_2 + 0xc4) = iVar23;
    pcVar14 = *(char **)(iVar21 + DAT_000734f4);
    pcVar13 = pcVar14 + 0x50;
    do {
      if (*pcVar14 == '\x03') {
        *pcVar14 = '\0';
        pcVar14[2] = -1;
        pcVar14[3] = -1;
        pcVar14[6] = '\0';
        pcVar14[7] = '\0';
      }
      pcVar14 = pcVar14 + 10;
    } while (pcVar14 != pcVar13);
LAB_0007348c:
    resetMyStat(param_2);
LAB_00073506:
    bVar9 = true;
    break;
  case 0xf:
    iVar11 = DAT_00073594;
    goto LAB_000734fe;
  case 0x12:
    **(undefined1 **)(iVar21 + DAT_0007359c) = 0;
    setGamePlayStatus(4);
    changeInGameMenu(0x16,1);
    **(char **)(iVar21 + DAT_000735a0) = (char)local_bc;
LAB_0007352c:
    uVar24 = 1;
    goto LAB_0007357e;
  case 0x14:
    iVar11 = DAT_00073598;
LAB_000734fe:
    **(char **)(iVar21 + iVar11) = **(char **)(iVar21 + iVar11) + '\x10';
    goto LAB_00073506;
  }
  removeItemFromInvenUseIdx(param_1,1,(int)(char)local_bc);
  uVar24 = 1;
  if (bVar9) {
    pcVar13 = (char *)getLocalizedString(param_1 * 0x2d + *(int *)(iVar21 + DAT_000735a4));
    pcVar14 = (char *)getLocalizedString(DAT_000735a8 + 0x7355e);
    sprintf(acStack_9c,(char *)(DAT_000735ac + 0x7356a),pcVar13,pcVar14);
    setPopupInfo(0,0xffffffff,acStack_9c,DAT_000735b0,0xffffffff,1);
  }
LAB_0007357e:
  if (local_1c != *piVar18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar24);
  }
  return;
}

