// sellMultiItemPopupKey @ 0003bd24

undefined8 sellMultiItemPopupKey(undefined4 param_1,undefined4 param_2)

{
  short sVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  short sVar5;
  int iVar6;
  int *piVar7;
  short *psVar8;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar6 = DAT_0003be60 + 0x3bd2e;
  local_18 = param_1;
  local_14 = param_2;
  if (**(char **)(iVar6 + DAT_0003be64) == '\0') goto LAB_0003be5e;
  piVar7 = *(int **)(iVar6 + DAT_0003be68);
  iVar3 = *piVar7;
  sVar5 = 0;
  if (iVar3 != 0) {
    sVar5 = *(short *)(iVar3 + 2);
  }
  iVar3 = **(int **)(iVar6 + DAT_0003be6c);
  if (iVar3 == -1) {
LAB_0003bd90:
    psVar8 = *(short **)(iVar6 + DAT_0003be70);
    sVar1 = *psVar8;
    if ((DAT_0003be74 < sVar1) || ((int)sVar5 <= sVar1 + 9)) {
      *psVar8 = sVar5;
    }
    else {
      *psVar8 = sVar1 + 10;
    }
    goto LAB_0003be5e;
  }
  if (iVar3 < 0) {
    if (iVar3 == -4) goto LAB_0003bde6;
    if (iVar3 < -3) {
      if (iVar3 == -0x10) {
LAB_0003be50:
        setPopupType(0);
        uVar4 = 0x1c;
      }
      else {
        if (iVar3 != -5) goto LAB_0003be5e;
LAB_0003be08:
        iVar3 = getItemSellPrice();
        psVar8 = *(short **)(iVar6 + DAT_0003be70);
        resetMyMoney(*psVar8 * iVar3,0);
        iVar6 = removeItemFromInvenUseIdx
                          ((int)*(short *)*piVar7,(int)*psVar8,
                           (int)**(char **)(iVar6 + DAT_0003be78));
        if (iVar6 != 0) {
          local_14 = 1;
          local_18 = 0xffffffff;
          setPopupInfo(0,0xffffffff,DAT_0003be7c + 0x3be44,DAT_0003be80);
        }
        uVar4 = 0x1b;
      }
      play(uVar4,0);
      goto LAB_0003be5e;
    }
    if (iVar3 != -3) {
      if (iVar3 != -2) goto LAB_0003be5e;
LAB_0003bdb6:
      psVar8 = *(short **)(iVar6 + DAT_0003be70);
      if (*psVar8 < 0xb) {
        *psVar8 = 1;
      }
      else {
        *psVar8 = *psVar8 + -10;
      }
      goto LAB_0003be5e;
    }
LAB_0003bdd0:
    psVar8 = *(short **)(iVar6 + DAT_0003be70);
    sVar1 = *psVar8;
    sVar2 = sVar1 + -1;
    if (sVar1 < 2) {
      if (sVar1 == 1) {
        *psVar8 = sVar5;
      }
      goto LAB_0003be5e;
    }
  }
  else {
    if (iVar3 == 0x34) goto LAB_0003bdd0;
    if (iVar3 < 0x35) {
      if (iVar3 == 0x30) goto LAB_0003be50;
      if (iVar3 != 0x32) goto LAB_0003be5e;
      goto LAB_0003bd90;
    }
    if (iVar3 != 0x36) {
      if (iVar3 < 0x36) goto LAB_0003be08;
      if (iVar3 != 0x38) goto LAB_0003be5e;
      goto LAB_0003bdb6;
    }
LAB_0003bde6:
    psVar8 = *(short **)(iVar6 + DAT_0003be70);
    sVar2 = *psVar8;
    if (sVar5 <= sVar2) {
      if (sVar2 == sVar5) {
        *psVar8 = 1;
      }
      goto LAB_0003be5e;
    }
    sVar2 = sVar2 + 1;
  }
  *psVar8 = sVar2;
LAB_0003be5e:
  return CONCAT44(local_14,local_18);
}

