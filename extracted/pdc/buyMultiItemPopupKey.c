// buyMultiItemPopupKey @ 0003c068

void buyMultiItemPopupKey(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  int *piVar9;
  char *pcVar10;
  int *piVar11;
  char *pcVar12;
  undefined4 uVar13;
  int local_24;
  
  iVar2 = DAT_0003c2b0;
  iVar7 = DAT_0003c2a0 + 0x3c074;
  if (**(char **)(iVar7 + DAT_0003c2a4) == '\0') {
    return;
  }
  piVar11 = *(int **)(iVar7 + DAT_0003c2a8);
  piVar9 = *(int **)(iVar7 + DAT_0003c2ac);
  iVar6 = *piVar11;
  *piVar9 = iVar6;
  pcVar12 = *(char **)(iVar7 + iVar2);
  searchItemFromInven((int)*(short *)(*pcVar12 * 2 + iVar6));
  piVar5 = *(int **)(iVar7 + DAT_0003c2b4);
  iVar6 = *(int *)(iVar7 + DAT_0003c2b8);
  iVar2 = (int)*(short *)(*piVar9 + *pcVar12 * 2);
  local_24 = __divsi3(*piVar5,*(undefined4 *)(iVar2 * 4 + iVar6));
  if (1000 < local_24) {
    local_24 = 1000;
  }
  uVar13 = *(undefined4 *)(iVar7 + DAT_0003c2bc);
  pcVar10 = *(char **)(iVar7 + DAT_0003c2c0);
  iVar3 = getItemTotalNum(uVar13,(int)*pcVar10,iVar2);
  iVar4 = getItemTotalCount(uVar13,(int)*pcVar10,(int)*(short *)(*pcVar12 * 2 + *piVar9));
  iVar2 = DAT_0003c2cc;
  iVar3 = (iVar3 * 0x32 - iVar4) + ((int)**(char **)(iVar7 + DAT_0003c2c4) - (int)*pcVar10) * 0x32;
  if (iVar3 < local_24) {
    local_24 = iVar3;
  }
  iVar3 = **(int **)(iVar7 + DAT_0003c2c8);
  if (iVar3 == -1) {
LAB_0003c178:
    psVar8 = *(short **)(iVar7 + DAT_0003c2cc);
    sVar1 = *psVar8;
    *psVar8 = sVar1 + 10;
    if ((short)(sVar1 + 10) <= local_24) {
      return;
    }
    goto LAB_0003c1e4;
  }
  if (iVar3 < 0) {
    if (iVar3 != -4) {
      if (-4 < iVar3) {
        if (iVar3 != -3) {
          if (iVar3 != -2) {
            return;
          }
LAB_0003c192:
          psVar8 = *(short **)(iVar7 + DAT_0003c2cc);
          if (*psVar8 < 0xb) {
            *psVar8 = 1;
            return;
          }
          *psVar8 = *psVar8 + -10;
          return;
        }
        goto LAB_0003c1ac;
      }
      if (iVar3 == -0x10) {
LAB_0003c28c:
        setPopupType(0);
        uVar13 = 0x1c;
        goto LAB_0003c296;
      }
      if (iVar3 != -5) {
        return;
      }
LAB_0003c1e8:
      iVar3 = *piVar11;
      *piVar9 = iVar3;
      psVar8 = *(short **)(iVar7 + iVar2);
      iVar2 = (int)*(short *)(iVar3 + *pcVar12 * 2);
      iVar7 = (int)*psVar8 * *(int *)(iVar6 + iVar2 * 4);
      if (*piVar5 < iVar7) {
        iVar2 = DAT_0003c2e4 + 0x3c27c;
LAB_0003c27a:
        uVar13 = DAT_0003c2d4;
LAB_0003c284:
        setPopupInfo(0,0xffffffff,iVar2,uVar13,0xffffffff,1);
      }
      else {
        iVar3 = checkFullInven(iVar2);
        iVar6 = DAT_0003c2d0;
        if (local_24 == 0) {
          *psVar8 = 0;
          setPopupInfo(0,0xffffffff,iVar6 + 0x3c22c,DAT_0003c2d4,0xffffffff,1);
          uVar13 = 0x1b;
          goto LAB_0003c296;
        }
        if (iVar3 == 2) {
          resetMyMoney(iVar7,1);
          putItemToInven(iVar2,(int)*psVar8,0);
          iVar2 = DAT_0003c2d8 + 0x3c25e;
          uVar13 = DAT_0003c2dc;
          goto LAB_0003c284;
        }
        if (iVar3 == 3) {
          iVar2 = DAT_0003c2e0 + 0x3c272;
          goto LAB_0003c27a;
        }
      }
      uVar13 = 0x1b;
LAB_0003c296:
      play(uVar13,0);
      return;
    }
  }
  else {
    if (iVar3 == 0x34) {
LAB_0003c1ac:
      psVar8 = *(short **)(iVar7 + DAT_0003c2cc);
      sVar1 = *psVar8;
      if (1 < sVar1) {
        *psVar8 = sVar1 + -1;
        return;
      }
      if (sVar1 != 1) {
        return;
      }
      goto LAB_0003c1e4;
    }
    if (iVar3 < 0x35) {
      if (iVar3 == 0x30) goto LAB_0003c28c;
      if (iVar3 != 0x32) {
        return;
      }
      goto LAB_0003c178;
    }
    if (iVar3 != 0x36) {
      if (0x35 < iVar3) {
        if (iVar3 != 0x38) {
          return;
        }
        goto LAB_0003c192;
      }
      goto LAB_0003c1e8;
    }
  }
  psVar8 = *(short **)(iVar7 + DAT_0003c2cc);
  sVar1 = *psVar8;
  *psVar8 = sVar1 + 1;
  if (local_24 < (short)(sVar1 + 1)) {
    *psVar8 = 1;
  }
  if (local_24 != 0) {
    return;
  }
LAB_0003c1e4:
  *psVar8 = (short)local_24;
  return;
}

