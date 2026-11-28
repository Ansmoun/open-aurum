// networkCashShopKey @ 000307b8

undefined8 networkCashShopKey(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = getSelectIndex();
  iVar5 = DAT_000308ac + 0x307c8;
  if (**(char **)(iVar5 + DAT_000308b0) == '\0') goto LAB_000308a8;
  setNetNoTouchTime();
  iVar4 = **(int **)(iVar5 + DAT_000308b4);
  if (iVar4 == -1) {
LAB_0003083c:
    uVar2 = iVar1 - 2U & (int)~(iVar1 - 2U) >> 0x1f;
  }
  else if (iVar4 < 0) {
    if (iVar4 == -4) {
LAB_0003082a:
      uVar2 = 0;
      if (iVar1 != **(int **)(iVar5 + DAT_000308b8) + -1) {
        uVar2 = iVar1 + 1;
      }
    }
    else {
      if (iVar4 < -3) {
        if (iVar4 == -0x10) {
LAB_0003087c:
          param_2 = 4;
          param_1 = 0xffffffff;
          setPopupInfo(0,0xffffffff,DAT_000308c8 + 0x30888,DAT_000308c0,0xffffffff,4,param_3);
          **(undefined1 **)(iVar5 + DAT_000308c4) = 0;
          setPopupNextStepType(0xb);
          uVar3 = 0x1c;
        }
        else {
          if (iVar4 != -5) goto LAB_000308a8;
LAB_0003085a:
          param_2 = 0x18;
          param_1 = 0xffffffff;
          setPopupInfo(0,0xffffffff,*(undefined4 *)(iVar5 + DAT_000308bc),DAT_000308c0,0xffffffff,
                       0x18,param_3);
          uVar3 = 0x1b;
          **(undefined1 **)(iVar5 + DAT_000308c4) = 0;
        }
        play(uVar3,0);
        goto LAB_000308a8;
      }
      if (iVar4 == -3) goto LAB_0003081a;
      if (iVar4 != -2) goto LAB_000308a8;
LAB_00030846:
      uVar2 = iVar1 + 2;
      if (**(int **)(iVar5 + DAT_000308b8) <= (int)uVar2) {
        uVar2 = **(int **)(iVar5 + DAT_000308b8) - 1;
      }
    }
  }
  else {
    if (iVar4 != 0x34) {
      if (iVar4 < 0x35) {
        if (iVar4 == 0x30) goto LAB_0003087c;
        if (iVar4 != 0x32) goto LAB_000308a8;
        goto LAB_0003083c;
      }
      if (iVar4 != 0x36) {
        if (iVar4 < 0x36) goto LAB_0003085a;
        if (iVar4 != 0x38) goto LAB_000308a8;
        goto LAB_00030846;
      }
      goto LAB_0003082a;
    }
LAB_0003081a:
    uVar2 = iVar1 - 1;
    if (iVar1 == 0) {
      uVar2 = **(int **)(iVar5 + DAT_000308b8) - 1;
    }
  }
  setSelectIndex(uVar2);
LAB_000308a8:
  return CONCAT44(param_2,param_1);
}

