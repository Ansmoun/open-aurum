// cashItemPayquestionPopupKey @ 0003042c

undefined1 cashItemPayquestionPopupKey(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = DAT_0003049c + 0x30436;
  if (**(char **)(iVar2 + DAT_000304a0) == '\0') {
    return 0;
  }
  setNetNoTouchTime();
  piVar3 = *(int **)(iVar2 + DAT_000304a4);
  iVar1 = *piVar3;
  if (iVar1 < -2) {
    if (iVar1 < -4) {
      if ((iVar1 != -0x10) && (iVar1 != -5)) {
        return 0;
      }
      goto LAB_0003047c;
    }
  }
  else if (iVar1 != 0x34) {
    if (iVar1 < 0x35) {
      if (iVar1 != 0x30) {
        return 0;
      }
    }
    else if (iVar1 != 0x35) {
      if (iVar1 != 0x36) {
        return 0;
      }
      goto LAB_0003046e;
    }
LAB_0003047c:
    setPopupType(0);
    iVar1 = *piVar3;
    if ((iVar1 == 0x30) || (iVar1 == -0x10)) {
      **(undefined1 **)(iVar2 + DAT_000304a8) = 1;
      return 1;
    }
    return 1;
  }
LAB_0003046e:
  **(byte **)(iVar2 + DAT_000304a8) = **(byte **)(iVar2 + DAT_000304a8) ^ 1;
  return 0;
}

