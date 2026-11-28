// communityListKey @ 0002d8a0

undefined8 communityListKey(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = getSelectIndex();
  iVar4 = DAT_0002d964 + 0x2d8b0;
  if (**(char **)(iVar4 + DAT_0002d968) == '\0') goto LAB_0002d962;
  iVar3 = **(int **)(iVar4 + DAT_0002d96c);
  if (iVar3 == -1) {
LAB_0002d8e8:
    iVar4 = 2;
    if (iVar1 != 0) {
      iVar4 = iVar1 + -1;
    }
LAB_0002d8fa:
    setSelectIndex(iVar4);
    goto LAB_0002d962;
  }
  if (iVar3 < 0) {
    if (iVar3 == -5) goto LAB_0002d900;
    if (iVar3 == -2) {
LAB_0002d8f2:
      iVar4 = 0;
      if (iVar1 != 2) {
        iVar4 = iVar1 + 1;
      }
      goto LAB_0002d8fa;
    }
    if (iVar3 != -0x10) goto LAB_0002d962;
LAB_0002d94c:
    setGameStatusGameMenu(7);
    uVar2 = 0x1c;
    **(undefined1 **)(iVar4 + DAT_0002d980) = 4;
  }
  else {
    if (iVar3 == 0x32) goto LAB_0002d8e8;
    if (iVar3 < 0x33) {
      if (iVar3 != 0x30) goto LAB_0002d962;
      goto LAB_0002d94c;
    }
    if (iVar3 != 0x35) {
      if (iVar3 != 0x38) goto LAB_0002d962;
      goto LAB_0002d8f2;
    }
LAB_0002d900:
    if (iVar1 == 0) {
      param_2 = 4;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,DAT_0002d970 + 0x2d91a,DAT_0002d974,0xffffffff,4,param_3);
      **(undefined1 **)(iVar4 + DAT_0002d978) = 0;
    }
    else if ((-1 < iVar1) && (iVar1 < 3)) {
      param_2 = 4;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,DAT_0002d97c + 0x2d936,DAT_0002d974,0xffffffff,4,param_3);
      **(undefined1 **)(iVar4 + DAT_0002d978) = 0;
    }
    uVar2 = 0x1b;
  }
  play(uVar2,0);
LAB_0002d962:
  return CONCAT44(param_2,param_1);
}

