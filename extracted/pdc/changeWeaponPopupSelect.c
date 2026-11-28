// changeWeaponPopupSelect @ 0003c92c

void changeWeaponPopupSelect(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  undefined4 *puVar9;
  char *pcVar10;
  
  iVar2 = DAT_0003cb14;
  iVar7 = DAT_0003cb00 + 0x3c938;
  puVar9 = *(undefined4 **)(iVar7 + DAT_0003cb08);
  if ('\0' < **(char **)(iVar7 + DAT_0003cb04)) {
    piVar8 = *(int **)(iVar7 + DAT_0003cb10);
    iVar3 = **(int **)(iVar7 + DAT_0003cb0c);
    *piVar8 = iVar3;
    pcVar10 = *(char **)(iVar7 + iVar2);
    iVar2 = *(char *)(iVar3 + *pcVar10) * 0x6a;
    sVar1 = *(short *)(iVar2 + *(int *)(iVar7 + DAT_0003cb18));
    pcVar4 = *(char **)(iVar7 + DAT_0003cb1c);
    iVar2 = checkWearItem(iVar2 + *(int *)(iVar7 + DAT_0003cb18),(int)*pcVar4);
    if (iVar2 == 0) {
      resetMyStat(*puVar9);
      freeTmpItemInven();
      goto LAB_0003caf8;
    }
    if (*pcVar4 == '\x04') {
      iVar3 = *(int *)(iVar7 + DAT_0003cb20);
      iVar2 = getItemWeaponStyle((int)*(char *)(sVar1 * 9 + iVar3));
      if ((iVar2 != 3) &&
         ((iVar2 = (int)*(short *)(*(int *)(iVar7 + DAT_0003cb24) + 0x13e), iVar2 < 0 ||
          (iVar2 = getItemWeaponStyle((int)*(char *)(iVar2 * 9 + iVar3)), iVar2 == 2)))) {
        *pcVar4 = '\x03';
      }
    }
    pcVar5 = *(char **)(iVar7 + DAT_0003cb28);
    if ((((*pcVar5 == '\x01') && (*pcVar4 == '\x04')) &&
        ('\0' < *(char *)(*(int *)(iVar7 + DAT_0003cb2c) + 0x44))) &&
       (iVar2 = *(int *)(iVar7 + DAT_0003cb24), -1 < *(short *)(iVar2 + 0x13e))) {
      iVar6 = *(int *)(iVar7 + DAT_0003cb20);
      iVar3 = getItemWeaponStyle((int)*(char *)(sVar1 * 9 + iVar6));
      if (iVar3 == 0) {
        *pcVar4 = '\x03';
      }
      iVar2 = getItemWeaponStyle((int)*(char *)(iVar6 + *(short *)(iVar2 + 0x13e) * 9));
      if ((iVar2 == 0) &&
         (iVar2 = getItemWeaponStyle((int)*(char *)(iVar6 + sVar1 * 9)), iVar2 == 1)) {
        *pcVar4 = '\x03';
      }
    }
    if (((*pcVar5 == '\0') && (*pcVar4 == '\x04')) &&
       (('\0' < *(char *)(*(int *)(iVar7 + DAT_0003cb2c) + 0x42) &&
        (iVar2 = *(int *)(iVar7 + DAT_0003cb24), -1 < *(short *)(iVar2 + 0x13e))))) {
      iVar3 = *(int *)(iVar7 + DAT_0003cb20);
      iVar7 = getItemWeaponStyle((int)*(char *)(sVar1 * 9 + iVar3));
      if (iVar7 == 1) {
        *pcVar4 = '\x03';
      }
      iVar2 = getItemWeaponStyle((int)*(char *)(iVar3 + *(short *)(iVar2 + 0x13e) * 9));
      if ((iVar2 == 1) &&
         (iVar2 = getItemWeaponStyle((int)*(char *)(iVar3 + sVar1 * 9)), iVar2 == 0)) {
        *pcVar4 = '\x03';
      }
    }
    wearItem(*puVar9,(int)*(char *)(*piVar8 + (int)*pcVar10),(int)*pcVar4);
  }
  setPopupType(0);
  resetMyStat(*puVar9);
  freeTmpItemInven();
LAB_0003caf8:
  play(0x1b,0);
  return;
}

