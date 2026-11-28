// buttonInfoWindowKey @ 000450f4

undefined1 buttonInfoWindowKey(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar1 = getButtonInfoIndex();
  iVar2 = getItemInfoTotalLine();
  iVar3 = getDrawItemInfoStartY();
  iVar8 = DAT_000451e8 + 0x45110;
  if (**(char **)(iVar8 + DAT_000451ec) == '\0') {
    return 0;
  }
  iVar4 = getActionPopupType();
  if (iVar4 < 0) {
    return 0;
  }
  iVar6 = *(int *)(iVar8 + DAT_000451f0);
  iVar5 = (int)*(char *)(iVar4 * 4 + iVar6);
  if (iVar5 < 1) {
    return 0;
  }
  iVar7 = **(int **)(iVar8 + DAT_000451f4);
  if (iVar7 == -1) {
LAB_00045178:
    if (iVar2 < 7) {
      return 0;
    }
    iVar1 = iVar3 + 0x14;
    if (0x3e < iVar1) {
      iVar1 = 0x3e;
    }
LAB_000451a2:
    setDrawItemInfoStartY(iVar1);
    return 1;
  }
  if (iVar7 < 0) {
    if (iVar7 != -4) {
      if (iVar7 < -3) {
        if (iVar7 != -0x10) {
          if (iVar7 != -5) {
            return 1;
          }
LAB_000451c2:
          **(undefined4 **)(iVar8 + DAT_000451f8) = 2;
          handlePressButton((int)*(char *)(iVar4 * 4 + iVar6 + iVar1 + 1));
          return 1;
        }
LAB_000451da:
        **(undefined4 **)(iVar8 + DAT_000451f8) = 2;
        return 1;
      }
      if (iVar7 != -3) {
        if (iVar7 != -2) {
          return 1;
        }
LAB_0004518a:
        if (iVar2 < 7) {
          return 0;
        }
        iVar1 = iVar2 * -0x14 + 0xb6;
        if (iVar1 < iVar3 + -0x14) {
          iVar1 = iVar3 + -0x14;
        }
        goto LAB_000451a2;
      }
LAB_000451a8:
      iVar2 = iVar1 + -1;
      if (iVar1 == 0) {
        iVar2 = iVar5 + -1;
      }
      goto LAB_000451bc;
    }
  }
  else {
    if (iVar7 == 0x34) goto LAB_000451a8;
    if (iVar7 < 0x35) {
      if (iVar7 == 0x30) goto LAB_000451da;
      if (iVar7 != 0x32) {
        return 1;
      }
      goto LAB_00045178;
    }
    if (iVar7 != 0x36) {
      if (iVar7 < 0x36) goto LAB_000451c2;
      if (iVar7 != 0x38) {
        return 1;
      }
      goto LAB_0004518a;
    }
  }
  iVar2 = 0;
  if (iVar1 != iVar5 + -1) {
    iVar2 = iVar1 + 1;
  }
LAB_000451bc:
  setButtonInfoIndex(iVar2);
  return 1;
}

