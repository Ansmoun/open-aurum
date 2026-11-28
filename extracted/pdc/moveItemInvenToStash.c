// moveItemInvenToStash @ 00075750

undefined4 moveItemInvenToStash(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  short extraout_r1;
  short sVar3;
  short *psVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char *pcVar9;
  int iVar10;
  void *__dest;
  int iVar11;
  int iVar12;
  
  psVar4 = (short *)(param_1 + param_2 * 0x6a);
  iVar11 = DAT_00075948 + 0x75764;
  piVar5 = *(int **)(iVar11 + DAT_0007594c);
  *piVar5 = (int)psVar4;
  iVar12 = (int)*psVar4;
  if (iVar12 < 0) {
    return 1;
  }
  iVar6 = (int)psVar4[1];
  iVar2 = checkFullStashInven(iVar12,iVar6);
  if (iVar2 != 2) {
    return 0;
  }
  if (*(char *)(*(int *)(iVar11 + DAT_00075950) + iVar12 * 9 + 5) == '\0') {
    psVar4 = *(short **)(iVar11 + DAT_00075954);
    sVar3 = *psVar4;
    iVar2 = searchItemFromStash(iVar12);
    if (iVar2 != 0) {
      for (sVar3 = 0; sVar3 < iVar6; sVar3 = sVar3 + 1) {
        iVar10 = *(int *)(iVar11 + DAT_00075958);
        pcVar9 = *(char **)(iVar11 + DAT_0007595c);
        iVar2 = itemCountPlusIdx(iVar10,(int)*pcVar9,iVar12);
        if (*(short *)(iVar2 * 0x6a + iVar10) < 0) {
          iVar2 = searchEmptyIdx(iVar10,(int)*pcVar9);
          setItem(iVar2 * 0x6a + iVar10,iVar12,(int)*(char *)(*piVar5 + 0x12));
          **(char **)(iVar11 + DAT_00075960) = **(char **)(iVar11 + DAT_00075960) + '\x01';
        }
        else {
          iVar10 = iVar10 + iVar2 * 0x6a;
          *(short *)(iVar10 + 2) = *(short *)(iVar10 + 2) + 1;
        }
      }
      return 1;
    }
    cVar1 = __divsi3(iVar6);
    if (0 < cVar1) {
      iVar7 = *(int *)(iVar11 + DAT_00075958);
      iVar10 = searchEmptyIdx(iVar7,(int)**(char **)(iVar11 + DAT_0007595c));
      iVar2 = 0;
      do {
        if (iVar2 + iVar10 < 0) {
          return 0;
        }
        setItem(iVar7 + (iVar2 + iVar10) * 0x6a,iVar12,(int)*(char *)(*piVar5 + 0x12));
        iVar8 = iVar2 * 0x6a;
        iVar2 = iVar2 + 1;
        *(short *)(iVar7 + iVar10 * 0x6a + iVar8 + 2) = *psVar4;
        **(char **)(iVar11 + DAT_00075960) = **(char **)(iVar11 + DAT_00075960) + '\x01';
      } while (iVar2 * 0x1000000 >> 0x18 < (int)cVar1);
    }
    __aeabi_idivmod(iVar6,(int)sVar3);
    if (extraout_r1 < 1) {
      return 1;
    }
    iVar6 = *(int *)(iVar11 + DAT_00075958);
    iVar2 = searchEmptyIdx(iVar6,(int)**(char **)(iVar11 + DAT_0007595c));
    if (iVar2 < 0) {
      return 0;
    }
    iVar6 = iVar2 * 0x6a + iVar6;
    setItem(iVar6,iVar12,(int)*(char *)(*piVar5 + 0x12));
    *(short *)(iVar6 + 2) = extraout_r1;
  }
  else {
    iVar6 = *(int *)(iVar11 + DAT_00075958);
    iVar2 = searchEmptyIdx(iVar6,(int)**(char **)(iVar11 + DAT_0007595c));
    if (iVar2 < 0) {
      return 0;
    }
    __dest = (void *)(iVar2 * 0x6a + iVar6);
    setItem(__dest,iVar12,(int)*(char *)(*piVar5 + 0x12));
    memcpy(__dest,psVar4,0x6a);
  }
  **(char **)(iVar11 + DAT_00075960) = **(char **)(iVar11 + DAT_00075960) + '\x01';
  return 1;
}

