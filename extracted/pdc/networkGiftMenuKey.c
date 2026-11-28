// networkGiftMenuKey @ 0002ee48

undefined8 networkGiftMenuKey(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = getSelectIndex();
  if (**(char **)(DAT_0002eef8 + 0x2ee56) == '\0') goto LAB_0002eef6;
  iVar3 = **(int **)(DAT_0002eefc + 0x2ee62);
  if (iVar3 == -1) {
LAB_0002ee90:
    iVar3 = 1;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
LAB_0002eea2:
    setSelectIndex(iVar3);
    goto LAB_0002eef6;
  }
  if (iVar3 < 0) {
    if (iVar3 == -5) goto LAB_0002eea8;
    if (iVar3 == -2) {
LAB_0002ee9a:
      iVar3 = 0;
      if (iVar1 != 1) {
        iVar3 = iVar1 + 1;
      }
      goto LAB_0002eea2;
    }
    if (iVar3 != -0x10) goto LAB_0002eef6;
LAB_0002eee0:
    changeInGameMenu(7,0);
    setSelectIndex(1);
    uVar2 = 0x1c;
  }
  else {
    if (iVar3 == 0x32) goto LAB_0002ee90;
    if (iVar3 < 0x33) {
      if (iVar3 != 0x30) goto LAB_0002eef6;
      goto LAB_0002eee0;
    }
    if (iVar3 != 0x35) {
      if (iVar3 != 0x38) goto LAB_0002eef6;
      goto LAB_0002ee9a;
    }
LAB_0002eea8:
    if (iVar1 == 0) {
      changeInGameMenu(0xc,1);
    }
    else if (iVar1 == 1) {
      param_2 = 4;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,DAT_0002ef00 + 0x2eec8,DAT_0002ef04,0xffffffff,4,param_3);
      **(undefined1 **)(DAT_0002ef08 + 0x2eeda) = 0;
    }
    uVar2 = 0x1b;
  }
  play(uVar2,0);
LAB_0002eef6:
  return CONCAT44(param_2,param_1);
}

