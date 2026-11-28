// totalPopupKey @ 0003b294

undefined1 totalPopupKey(void)

{
  int iVar1;
  
  if (**(char **)(DAT_0003b2d0 + 0x3b29c) == '\0') {
    return 0;
  }
  iVar1 = **(int **)(DAT_0003b2d4 + 0x3b2a8);
  if (iVar1 != -5) {
    if (iVar1 < -4) {
      if (iVar1 != -0x10) {
        return 0;
      }
    }
    else if ((iVar1 != 0x30) && (iVar1 != 0x35)) {
      return 0;
    }
  }
  setPopupType(0);
  return 1;
}

