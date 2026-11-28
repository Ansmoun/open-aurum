// setDropItemForEquip @ 0005e284

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005e404) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005e364) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005e548) */
/* WARNING: Removing unreachable block (ram,0x0005e404) */
/* WARNING: Removing unreachable block (ram,0x0005e364) */
/* WARNING: Removing unreachable block (ram,0x0005e548) */

void setDropItemForEquip(undefined4 param_1,int param_2,int param_3,int param_4,short param_5,
                        short param_6,short param_7,short param_8)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  int iVar10;
  short *psVar11;
  int iVar12;
  short *psVar13;
  int iVar14;
  int iVar15;
  uint uVar16;
  char *param0;
  int local_3c;
  char *local_34;
  
  iVar3 = (int)param_5;
  iVar14 = DAT_0005e57c + 0x5e2ae;
  iVar4 = getRandom(0x65);
  if (-1 < param_2) {
    local_3c = 0;
    psVar11 = *(short **)(iVar14 + DAT_0005e580);
    psVar13 = psVar11;
    while (*psVar13 != -1) {
      local_3c = local_3c + 1;
      psVar13 = psVar13 + 0x2a;
      if (local_3c == 0xf) {
        return;
      }
    }
    psVar11[local_3c * 0x2a] = (short)param_2;
    cPtO((int)param_6);
    uVar5 = cOtP();
    *(undefined4 *)(psVar11 + local_3c * 0x2a + 2) = uVar5;
    cPtO((int)param_7);
    uVar5 = cOtP();
    *(undefined4 *)(psVar11 + local_3c * 0x2a + 4) = uVar5;
    *(int *)(psVar11 + local_3c * 0x2a + 6) = (int)param_8;
    (psVar11 + local_3c * 0x2a + 0xc)[0] = 0xf0;
    (psVar11 + local_3c * 0x2a + 0xc)[1] = 0;
    (psVar11 + local_3c * 0x2a + 10)[0] = 0x19;
    (psVar11 + local_3c * 0x2a + 10)[1] = 0;
    *(undefined1 *)(psVar11 + local_3c * 0x2a + 8) =
         *(undefined1 *)(*(int *)(iVar14 + DAT_0005e584) + param_2 * 9 + 1);
    psVar11[local_3c * 0x2a + 0x10] =
         *(short *)(*(int *)(iVar14 + DAT_0005e588) + param_2 * 0x1a + 6);
    strncpy((char *)(psVar11 + local_3c * 0x2a + 0x11),
            (char *)(param_2 * 0x2d + *(int *)(iVar14 + DAT_0005e58c)),0x32);
    *(undefined1 *)((int)psVar11 + local_3c * 0x54 + 0x53) = 0;
LAB_0005e6a6:
    dropValidCheck(param_1,local_3c);
    **(undefined1 **)(iVar14 + DAT_0005e6e8) = 1;
    return;
  }
  iVar10 = 0;
  iVar12 = 0;
  iVar15 = 0;
LAB_0005e35c:
  switch(param_3) {
  case 0:
    if (-1 < param_4) {
      iVar6 = DAT_0005e594;
      break;
    }
    goto switchD_0005e364_caseD_4;
  case 1:
    iVar6 = DAT_0005e590;
    break;
  case 2:
    iVar6 = DAT_0005e598;
    break;
  case 3:
    iVar6 = DAT_0005e59c;
    break;
  default:
    goto switchD_0005e364_caseD_4;
  case 5:
    iVar6 = DAT_0005e5a0;
  }
  iVar12 = iVar12 + *(short *)(param_4 * 10 + *(int *)(iVar14 + iVar6) + iVar10);
switchD_0005e364_caseD_4:
  if (iVar12 < iVar4) goto LAB_0005e3a0;
  bVar1 = *(byte *)(*(int *)(iVar14 + DAT_0005e5a4) + iVar15);
  if ((int)((uint)bVar1 << 0x18) < 0) {
    return;
  }
  if ((param_3 == 5) && (**(char **)(iVar14 + DAT_0005e5a8) == '\0')) {
    **(char **)(iVar14 + DAT_0005e5a8) = '\x01';
    bVar1 = 3;
  }
  sVar2 = *(short *)(*(int *)(iVar14 + DAT_0005e5b0) + **(short **)(iVar14 + DAT_0005e5ac) * 0x24 +
                    0xc);
  uVar16 = (uint)(char)bVar1;
  if (sVar2 < 0) {
    sVar2 = getEquipItemWithEnemyLevel(iVar3,uVar16);
  }
  else {
    if ((**(char **)(iVar14 + DAT_0005e5b4) != '\0') && ((ushort)(sVar2 - 1U) < 0x12)) {
      sVar2 = 0x12;
    }
    if (4 < uVar16) {
      return;
    }
    switch(bVar1) {
    default:
      uVar5 = 0;
      break;
    case 3:
      uVar5 = 3;
      break;
    case 4:
      uVar5 = 4;
    }
    sVar2 = getEquipGroupItemId(uVar5,(int)sVar2);
  }
  iVar4 = (int)sVar2;
  if (iVar4 < 0) {
    return;
  }
  psVar11 = *(short **)(iVar14 + DAT_0005e580);
  local_3c = 0;
  psVar13 = psVar11;
  while (*psVar13 != -1) {
    psVar13 = psVar13 + 0x2a;
    local_3c = local_3c + 1;
    if (local_3c == 0xf) {
      return;
    }
  }
  psVar11[local_3c * 0x2a] = sVar2;
  cPtO((int)param_6);
  uVar5 = cOtP();
  *(undefined4 *)(psVar11 + local_3c * 0x2a + 2) = uVar5;
  cPtO((int)param_7);
  uVar5 = cOtP();
  *(undefined4 *)(psVar11 + local_3c * 0x2a + 4) = uVar5;
  *(int *)(psVar11 + local_3c * 0x2a + 6) = (int)param_8;
  (psVar11 + local_3c * 0x2a + 0xc)[0] = 0xf0;
  (psVar11 + local_3c * 0x2a + 0xc)[1] = 0;
  (psVar11 + local_3c * 0x2a + 10)[0] = 0x19;
  iVar10 = DAT_0005e588;
  (psVar11 + local_3c * 0x2a + 10)[1] = 0;
  *(byte *)(psVar11 + local_3c * 0x2a + 8) = bVar1;
  sVar2 = *(short *)(*(int *)(iVar14 + iVar10) + iVar4 * 0x1a + 6);
  psVar11[local_3c * 0x2a + 0x10] = sVar2;
  if (iVar3 < 100) {
    if ((0x54 < iVar3) && (sVar2 < 0x1e)) goto LAB_0005e4a8;
  }
  else if (sVar2 < 100) {
LAB_0005e4a8:
    psVar11[local_3c * 0x2a + 0x10] = sVar2 + 100;
    if ((iVar3 < 0x82) && (0x32 < sVar2)) {
      psVar11[local_3c * 0x2a + 0x10] = sVar2;
    }
  }
  if (psVar11[local_3c * 0x2a + 0x10] < 100) {
    pcVar9 = (char *)(iVar4 * 0x2d + *(int *)(iVar14 + DAT_0005e6cc));
LAB_0005e694:
    strncpy((char *)(psVar11 + local_3c * 0x2a + 0x11),pcVar9,0x32);
    *(undefined1 *)((int)psVar11 + local_3c * 0x54 + 0x53) = 0;
    goto switchD_0005e548_caseD_4;
  }
  if (uVar16 == 3) {
    local_34 = (char *)getLocalizedString(DAT_0005e5b8 + 0x5e4e4);
    pcVar7 = (char *)getLocalizedString(iVar4 * 0x2d + *(int *)(iVar14 + DAT_0005e58c));
    pcVar9 = *(char **)(iVar14 + DAT_0005e5bc);
    pcVar8 = (char *)(DAT_0005e5c0 + 0x5e504);
LAB_0005e52c:
    sprintf(pcVar9,pcVar8,local_34,pcVar7);
    goto LAB_0005e694;
  }
  if (uVar16 == 4) {
    local_34 = (char *)getLocalizedString(DAT_0005e5c4 + 0x5e50e);
    pcVar7 = (char *)getLocalizedString(iVar4 * 0x2d + *(int *)(iVar14 + DAT_0005e58c));
    pcVar9 = *(char **)(iVar14 + DAT_0005e5bc);
    pcVar8 = (char *)(DAT_0005e5c8 + 0x5e52e);
    goto LAB_0005e52c;
  }
  switch(param_3) {
  case 0:
    pcVar9 = (char *)getLocalizedString(uVar16 * 0x10 + *(int *)(iVar14 + DAT_0005e6c8));
    pcVar7 = (char *)getLocalizedString(iVar4 * 0x2d + *(int *)(iVar14 + DAT_0005e6cc));
    param0 = *(char **)(iVar14 + DAT_0005e6d0);
    pcVar8 = (char *)(DAT_0005e6d4 + 0x5e5fe);
    break;
  case 1:
    pcVar9 = (char *)getLocalizedString(uVar16 * 0x10 + *(int *)(iVar14 + DAT_0005e5cc));
    pcVar7 = (char *)getLocalizedString(iVar4 * 0x2d + *(int *)(iVar14 + DAT_0005e58c));
    param0 = *(char **)(iVar14 + DAT_0005e5bc);
    pcVar8 = (char *)((int)&DAT_0005e57c + DAT_0005e5d0);
    goto LAB_0005e626;
  case 2:
    pcVar9 = (char *)getLocalizedString(uVar16 * 0x10 + *(int *)(iVar14 + DAT_0005e6d8));
    pcVar7 = (char *)getLocalizedString(iVar4 * 0x2d + *(int *)(iVar14 + DAT_0005e6cc));
    param0 = *(char **)(iVar14 + DAT_0005e6d0);
    pcVar8 = (char *)(DAT_0005e6dc + 0x5e628);
LAB_0005e626:
    sprintf(param0,pcVar8,pcVar9,pcVar7);
    goto LAB_0005e66c;
  case 3:
  case 5:
    pcVar9 = (char *)getLocalizedString(uVar16 * 0x10 + *(int *)(iVar14 + DAT_0005e6e0));
    pcVar7 = (char *)getLocalizedString(iVar4 * 0x2d + *(int *)(iVar14 + DAT_0005e6cc));
    param0 = *(char **)(iVar14 + DAT_0005e6d0);
    pcVar8 = (char *)(DAT_0005e6e4 + 0x5e660);
    break;
  default:
    goto switchD_0005e548_caseD_4;
  }
  sprintf(param0,pcVar8,pcVar9,pcVar7);
LAB_0005e66c:
  strncpy((char *)(psVar11 + local_3c * 0x2a + 0x11),param0,0x32);
  *(undefined1 *)((int)psVar11 + local_3c * 0x54 + 0x53) = 0;
switchD_0005e548_caseD_4:
  goto LAB_0005e6a6;
LAB_0005e3a0:
  iVar15 = iVar15 + 1;
  iVar10 = iVar10 + 2;
  if (iVar15 == 5) {
    return;
  }
  goto LAB_0005e35c;
}

