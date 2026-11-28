// shopItemSet @ 00075f80

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00076014) */
/* WARNING: Removing unreachable block (ram,0x00076014) */

void shopItemSet(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  undefined1 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  bool bVar12;
  short *psVar13;
  short *psVar14;
  char cVar15;
  char cVar16;
  char *pcVar17;
  char cVar18;
  int iVar19;
  undefined4 uVar20;
  
  iVar9 = getRandom(2);
  cVar1 = getfluctuantNumber(1);
  cVar2 = getfluctuantNumber(1);
  cVar3 = getfluctuantNumber(1);
  cVar4 = getfluctuantNumber(1);
  cVar5 = getfluctuantNumber(1);
  cVar6 = getfluctuantNumber(1);
  cVar7 = getfluctuantNumber(1);
  shopItemReset();
  uVar20 = 0;
  iVar19 = DAT_00076314 + 0x76000;
  cVar18 = '\0';
  for (cVar16 = '\0'; cVar16 < (char)(cVar1 + '\x04'); cVar16 = cVar16 + '\x01') {
    uVar8 = getRandom(4);
    switch(uVar8) {
    case 0:
      uVar20 = 0;
      break;
    case 1:
      uVar20 = 1;
      break;
    case 2:
      uVar20 = 2;
      break;
    case 3:
      uVar20 = 3;
    }
    iVar10 = getItemIdInShop(uVar20,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_00076318);
      psVar13 = *(short **)(iVar19 + DAT_0007631c);
      psVar14 = psVar13;
      for (cVar15 = '\0'; cVar15 < *pcVar17; cVar15 = cVar15 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar15 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar15 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar18;
        cVar18 = cVar18 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar15);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  for (cVar16 = '\0'; cVar16 < (char)(cVar2 + '\x04'); cVar16 = cVar16 + '\x01') {
    cVar1 = getRandom(3);
    if (cVar1 == '\x01') {
      uVar20 = 5;
    }
    else if (cVar1 == '\x02') {
      uVar20 = 6;
    }
    else if (cVar1 == '\0') {
      uVar20 = 4;
    }
    iVar10 = getItemIdInShop(uVar20,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_00076318);
      psVar13 = *(short **)(iVar19 + DAT_0007631c);
      psVar14 = psVar13;
      for (cVar1 = '\0'; cVar1 < *pcVar17; cVar1 = cVar1 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar1 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar1 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar18;
        cVar18 = cVar18 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar1);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  for (cVar16 = '\0'; cVar16 < (char)(cVar3 + '\x04'); cVar16 = cVar16 + '\x01') {
    cVar1 = getRandom(2);
    if (cVar1 == '\0') {
      uVar20 = 7;
    }
    else if (cVar1 == '\x01') {
      uVar20 = 8;
    }
    iVar10 = getItemIdInShop(uVar20,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_00076318);
      psVar13 = *(short **)(iVar19 + DAT_0007631c);
      psVar14 = psVar13;
      for (cVar1 = '\0'; cVar1 < *pcVar17; cVar1 = cVar1 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar1 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar1 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar18;
        cVar18 = cVar18 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar1);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  iVar9 = getRandom(2);
  cVar16 = '\0';
  for (cVar1 = '\0'; cVar1 < (char)(cVar4 + '\x03'); cVar1 = cVar1 + '\x01') {
    iVar10 = getItemIdInShop(9,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_00076320);
      psVar13 = *(short **)(iVar19 + DAT_00076324);
      psVar14 = psVar13;
      for (cVar2 = '\0'; cVar2 < *pcVar17; cVar2 = cVar2 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar2 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar2 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar16;
        cVar16 = cVar16 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar2);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  for (cVar1 = '\0'; cVar1 < (char)(cVar5 + '\x03'); cVar1 = cVar1 + '\x01') {
    iVar10 = getItemIdInShop(10,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_00076320);
      psVar13 = *(short **)(iVar19 + DAT_00076324);
      psVar14 = psVar13;
      for (cVar2 = '\0'; cVar2 < *pcVar17; cVar2 = cVar2 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar2 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar2 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar16;
        cVar16 = cVar16 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar2);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  for (cVar1 = '\0'; cVar1 < (char)(cVar6 + '\x03'); cVar1 = cVar1 + '\x01') {
    iVar10 = getItemIdInShop(0xb,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_000765d8);
      psVar13 = *(short **)(iVar19 + DAT_000765dc);
      psVar14 = psVar13;
      for (cVar2 = '\0'; cVar2 < *pcVar17; cVar2 = cVar2 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar2 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar2 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar16;
        cVar16 = cVar16 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar2);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  for (cVar1 = '\0'; cVar1 < (char)(cVar7 + '\x03'); cVar1 = cVar1 + '\x01') {
    iVar10 = getItemIdInShop(0xc,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_000765d8);
      psVar13 = *(short **)(iVar19 + DAT_000765dc);
      psVar14 = psVar13;
      for (cVar2 = '\0'; cVar2 < *pcVar17; cVar2 = cVar2 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar2 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar2 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar16;
        cVar16 = cVar16 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar2);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  for (cVar1 = '\0'; cVar1 < (char)(cVar7 + '\x03'); cVar1 = cVar1 + '\x01') {
    iVar10 = getItemIdInShop(0xd,0);
    if (-1 < iVar10) {
      bVar12 = false;
      pcVar17 = *(char **)(iVar19 + DAT_000765d8);
      psVar13 = *(short **)(iVar19 + DAT_000765dc);
      psVar14 = psVar13;
      for (cVar2 = '\0'; cVar2 < *pcVar17; cVar2 = cVar2 + '\x01') {
        if (*psVar14 == iVar10) {
          bVar12 = true;
        }
        psVar14 = psVar14 + 0x35;
      }
      if (!bVar12) {
        if ((iVar9 < 1) || (iVar11 = decideRunByRandomRate(0x50), iVar11 != 0)) {
          cVar2 = '\0';
        }
        else {
          iVar11 = decideRunByRandomRate(0x50);
          cVar2 = (iVar11 == 0) + '\x01';
          iVar9 = iVar9 + -1;
        }
        iVar11 = (int)cVar16;
        cVar16 = cVar16 + '\x01';
        setItem(psVar13 + iVar11 * 0x35,iVar10,cVar2);
        *pcVar17 = *pcVar17 + '\x01';
      }
    }
  }
  return;
}

