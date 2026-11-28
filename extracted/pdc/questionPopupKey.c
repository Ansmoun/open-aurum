// questionPopupKey @ 0003b1f8

undefined1 questionPopupKey(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = DAT_0003b264 + 0x3b202;
  if (**(char **)(iVar2 + DAT_0003b268) == '\0') {
    return 0;
  }
  piVar3 = *(int **)(iVar2 + DAT_0003b26c);
  iVar1 = *piVar3;
  if (iVar1 < -2) {
    if (iVar1 < -4) {
      if ((iVar1 != -0x10) && (iVar1 != -5)) {
        return 0;
      }
      goto LAB_0003b244;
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
      goto LAB_0003b236;
    }
LAB_0003b244:
    setPopupType(0);
    iVar1 = *piVar3;
    if ((iVar1 == 0x30) || (iVar1 == -0x10)) {
      **(undefined1 **)(iVar2 + DAT_0003b270) = 1;
      return 1;
    }
    return 1;
  }
LAB_0003b236:
  **(byte **)(iVar2 + DAT_0003b270) = **(byte **)(iVar2 + DAT_0003b270) ^ 1;
  return 0;
}

