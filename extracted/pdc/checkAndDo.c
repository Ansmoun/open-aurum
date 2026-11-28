// checkAndDo @ 0005ea18

bool checkAndDo(void)

{
  int iVar1;
  int iVar2;
  short *psVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  bool bVar9;
  
  piVar7 = (int *)(DAT_0005eb2c + 0x5ea28);
  bVar9 = false;
  iVar5 = **(int **)(DAT_0005eb28 + 0x5ea24);
  psVar3 = (short *)(iVar5 + 0x92);
  cPtO((int)*psVar3);
  psVar4 = (short *)(iVar5 + 0x94);
  cPtO((int)*psVar4);
  iVar1 = cPtO((int)*psVar3);
  iVar8 = *piVar7;
  iVar1 = iVar1 + *(char *)(*(char *)(iVar5 + 0x97) * 2 + iVar8);
  if (-1 < iVar1) {
    iVar6 = *(int *)(DAT_0005eb30 + 0x5ea6a);
    if (iVar1 < *(char *)(iVar6 + DAT_0005eb34)) {
      iVar2 = cPtO((int)*psVar4);
      iVar2 = iVar2 + *(char *)(iVar8 + *(char *)(iVar5 + 0x97) * 2 + 1);
      if ((-1 < iVar2) && (iVar2 < *(char *)(iVar6 + DAT_0005eb38))) {
        bVar9 = true;
        iVar5 = handleLootDropItem((int)*psVar3,(int)*psVar4);
        if (iVar5 == 0) {
          iVar5 = (int)*(char *)(iVar6 + iVar1 * 0x33 + iVar2 + DAT_0005eb3c + 4);
          if (((iVar5 == 0x7f) || (iVar5 == -1)) ||
             (*(short *)(*(int *)(DAT_0005eb40 + 0x5ead2) + iVar5 * 0x1e0 + 0xa6) != 2)) {
            bVar9 = false;
            if (*(short *)(iVar6 + (iVar1 * 0x33 + iVar2 + DAT_0005eb44) * 2 + 2) != -1) {
              putEvent(iVar6,2,2,iVar1,iVar2);
              iVar1 = runEvent(iVar6);
              bVar9 = iVar1 != 0;
            }
          }
          else {
            putEvent(iVar6,2,1,iVar1,iVar2);
          }
        }
      }
    }
  }
  return bVar9;
}

