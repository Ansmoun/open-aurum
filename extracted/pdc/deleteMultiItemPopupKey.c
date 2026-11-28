// deleteMultiItemPopupKey @ 0003c5e0

undefined8 deleteMultiItemPopupKey(undefined4 param_1,undefined4 param_2)

{
  short sVar1;
  char cVar2;
  short sVar3;
  undefined4 uVar4;
  short *psVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar8 = DAT_0003c744 + 0x3c5ea;
  local_18 = param_1;
  local_14 = param_2;
  if (**(char **)(iVar8 + DAT_0003c748) == '\0') goto LAB_0003c740;
  psVar5 = (short *)**(undefined4 **)(iVar8 + DAT_0003c74c);
  sVar6 = 0;
  if (psVar5 != (short *)0x0) {
    sVar6 = psVar5[1];
  }
  iVar7 = **(int **)(iVar8 + DAT_0003c750);
  if (iVar7 == -1) {
LAB_0003c652:
    psVar5 = *(short **)(iVar8 + DAT_0003c754);
    sVar1 = *psVar5;
    if ((DAT_0003c758 < sVar1) || ((int)sVar6 <= sVar1 + 9)) {
      *psVar5 = sVar6;
    }
    else {
      *psVar5 = sVar1 + 10;
    }
    goto LAB_0003c740;
  }
  if (iVar7 < 0) {
    if (iVar7 == -4) goto LAB_0003c6a8;
    if (iVar7 < -3) {
      if (iVar7 == -0x10) {
LAB_0003c732:
        setPopupType(0);
        uVar4 = 0x1c;
      }
      else {
        if (iVar7 != -5) goto LAB_0003c740;
LAB_0003c6ca:
        sVar1 = *psVar5;
        sVar6 = **(short **)(iVar8 + DAT_0003c754);
        iVar7 = getItemInvenType((int)sVar1);
        if (iVar7 == 0) {
          cVar2 = getSortIndex((int)**(char **)(iVar8 + DAT_0003c75c));
        }
        else {
          cVar2 = **(char **)(iVar8 + DAT_0003c760);
        }
        iVar7 = removeItemFromInvenUseIdx((int)sVar1,(int)sVar6,(int)cVar2);
        if (iVar7 != 0) {
          if (**(char **)(iVar8 + DAT_0003c764) != '\0') {
            sortInventory(0);
          }
          local_14 = 1;
          local_18 = 0xffffffff;
          setPopupInfo(0,0xffffffff,DAT_0003c768 + 0x3c726,DAT_0003c76c);
        }
        uVar4 = 0x1b;
      }
      play(uVar4,0);
      goto LAB_0003c740;
    }
    if (iVar7 != -3) {
      if (iVar7 != -2) goto LAB_0003c740;
LAB_0003c678:
      psVar5 = *(short **)(iVar8 + DAT_0003c754);
      if (*psVar5 < 0xb) {
        *psVar5 = 1;
      }
      else {
        *psVar5 = *psVar5 + -10;
      }
      goto LAB_0003c740;
    }
LAB_0003c692:
    psVar5 = *(short **)(iVar8 + DAT_0003c754);
    sVar1 = *psVar5;
    sVar3 = sVar1 + -1;
    if (sVar1 < 2) {
      if (sVar1 == 1) {
        *psVar5 = sVar6;
      }
      goto LAB_0003c740;
    }
  }
  else {
    if (iVar7 == 0x34) goto LAB_0003c692;
    if (iVar7 < 0x35) {
      if (iVar7 == 0x30) goto LAB_0003c732;
      if (iVar7 != 0x32) goto LAB_0003c740;
      goto LAB_0003c652;
    }
    if (iVar7 != 0x36) {
      if (iVar7 < 0x36) goto LAB_0003c6ca;
      if (iVar7 != 0x38) goto LAB_0003c740;
      goto LAB_0003c678;
    }
LAB_0003c6a8:
    psVar5 = *(short **)(iVar8 + DAT_0003c754);
    sVar3 = *psVar5;
    if (sVar6 <= sVar3) {
      if (sVar3 == sVar6) {
        *psVar5 = 1;
      }
      goto LAB_0003c740;
    }
    sVar3 = sVar3 + 1;
  }
  *psVar5 = sVar3;
LAB_0003c740:
  return CONCAT44(local_14,local_18);
}

