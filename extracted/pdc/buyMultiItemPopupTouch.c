// buyMultiItemPopupTouch @ 0003c2e8

void buyMultiItemPopupTouch(void)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int *piVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  char *pcVar13;
  int *piVar14;
  undefined4 uVar15;
  int local_3c;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar11 = DAT_0003c598 + 0x3c2fa;
  iVar9 = **(int **)(iVar11 + DAT_0003c59c);
  iVar10 = **(int **)(iVar11 + DAT_0003c5a0);
  iVar3 = readyTouchPress();
  iVar4 = DAT_0003c5ac;
  if (iVar3 != 0) {
    return;
  }
  piVar14 = *(int **)(iVar11 + DAT_0003c5a4);
  piVar12 = *(int **)(iVar11 + DAT_0003c5a8);
  iVar3 = *piVar14;
  *piVar12 = iVar3;
  pcVar6 = *(char **)(iVar11 + iVar4);
  searchItemFromInven((int)*(short *)(*pcVar6 * 2 + iVar3));
  piVar7 = *(int **)(iVar11 + DAT_0003c5b0);
  iVar3 = *(int *)(iVar11 + DAT_0003c5b4);
  iVar4 = (int)*(short *)(*piVar12 + *pcVar6 * 2);
  local_3c = __divsi3(*piVar7,*(undefined4 *)(iVar4 * 4 + iVar3));
  if (1000 < local_3c) {
    local_3c = 1000;
  }
  uVar15 = *(undefined4 *)(iVar11 + DAT_0003c5b8);
  pcVar13 = *(char **)(iVar11 + DAT_0003c5bc);
  iVar4 = getItemTotalNum(uVar15,(int)*pcVar13,iVar4);
  iVar5 = getItemTotalCount(uVar15,(int)*pcVar13,(int)*(short *)(*pcVar6 * 2 + *piVar12));
  iVar4 = (iVar4 * 0x32 - iVar5) + ((int)**(char **)(iVar11 + DAT_0003c5c0) - (int)*pcVar13) * 0x32;
  if (iVar4 < local_3c) {
    local_3c = iVar4;
  }
  iVar4 = closePointToRect(*puVar2,puVar2[1],iVar9 + -0x1e,iVar10 + -0x32,0x3c,0x3c);
  if (iVar4 != 0) {
    psVar8 = *(short **)(iVar11 + DAT_0003c5c4);
    sVar1 = *psVar8;
    *psVar8 = sVar1 + 10;
    if ((short)(sVar1 + 10) <= local_3c) {
      return;
    }
LAB_0003c49c:
    *psVar8 = (short)local_3c;
    return;
  }
  iVar4 = closePointToRect(*puVar2,puVar2[1],iVar9 + -0x1e,iVar10 + 10,0x3c,0x28);
  if (iVar4 != 0) {
    psVar8 = *(short **)(iVar11 + DAT_0003c5c4);
    if (*psVar8 < 0xb) {
      *psVar8 = 1;
    }
    else {
      *psVar8 = *psVar8 + -10;
    }
    if (local_3c == 0) {
      *psVar8 = 0;
      return;
    }
    return;
  }
  iVar4 = closePointToRect(*puVar2,puVar2[1],iVar9 + -0x5a,iVar10 + -0x14,0x3c,0x3c);
  if (iVar4 != 0) {
    psVar8 = *(short **)(iVar11 + DAT_0003c5c4);
    sVar1 = *psVar8;
    if (1 < sVar1) {
      *psVar8 = sVar1 + -1;
      return;
    }
    if (sVar1 != 1) {
      return;
    }
    goto LAB_0003c49c;
  }
  iVar4 = closePointToRect(*puVar2,puVar2[1],iVar9 + 0x1e,iVar10 + -0x14,0x3c,0x3c);
  if (iVar4 != 0) {
    psVar8 = *(short **)(iVar11 + DAT_0003c5c4);
    sVar1 = *psVar8;
    *psVar8 = sVar1 + 1;
    if (local_3c < (short)(sVar1 + 1)) {
      *psVar8 = 1;
    }
    if (local_3c != 0) {
      return;
    }
    goto LAB_0003c49c;
  }
  iVar5 = closePointToRect(*puVar2,puVar2[1],iVar9 + -0x28,iVar10 + 0x36,0x50,0x23);
  iVar4 = DAT_0003c5c4;
  if (iVar5 == 0) {
    iVar4 = closePointToRect(*puVar2,puVar2[1],iVar9 + 0x5f,iVar10 + -0x5f,0x28,0x28);
    if (iVar4 == 0) {
      return;
    }
    setPopupType(0);
    uVar15 = 0x1c;
    goto LAB_0003c590;
  }
  iVar9 = *piVar14;
  *piVar12 = iVar9;
  psVar8 = *(short **)(iVar11 + iVar4);
  iVar9 = (int)*(short *)(iVar9 + *pcVar6 * 2);
  iVar4 = (int)*psVar8 * *(int *)(iVar3 + iVar9 * 4);
  if (*piVar7 < iVar4) {
    iVar4 = DAT_0003c5dc + 0x3c55c;
LAB_0003c55a:
    uVar15 = DAT_0003c5cc;
LAB_0003c564:
    setPopupInfo(0,0xffffffff,iVar4,uVar15,0xffffffff,1);
  }
  else {
    iVar10 = checkFullInven(iVar9);
    iVar3 = DAT_0003c5c8;
    if (local_3c == 0) {
      *psVar8 = 0;
      setPopupInfo(0,0xffffffff,iVar3 + 0x3c50c,DAT_0003c5cc,0xffffffff,1);
      uVar15 = 0x1b;
      goto LAB_0003c590;
    }
    if (iVar10 == 2) {
      resetMyMoney(iVar4,1);
      putItemToInven(iVar9,(int)*psVar8,0);
      iVar4 = DAT_0003c5d0 + 0x3c53e;
      uVar15 = DAT_0003c5d4;
      goto LAB_0003c564;
    }
    if (iVar10 == 3) {
      iVar4 = DAT_0003c5d8 + 0x3c552;
      goto LAB_0003c55a;
    }
  }
  uVar15 = 0x1b;
LAB_0003c590:
  play(uVar15,0);
  return;
}

