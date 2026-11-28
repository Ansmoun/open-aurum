// netNoticePopupKey @ 0002d690

undefined1 netNoticePopupKey(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 uVar4;
  
  iVar1 = getNoticeTotalLineCount();
  iVar2 = getNoticeIndex();
  if (**(char **)(DAT_0002d714 + 0x2d6a2) == '\0') {
    return 0;
  }
  iVar3 = **(int **)(DAT_0002d718 + 0x2d6ae);
  if (iVar3 == -1) {
LAB_0002d6dc:
    uVar4 = 0;
    if (0 < iVar1) {
      setNoticeIndex(iVar2 - 1U & (int)~(iVar2 - 1U) >> 0x1f);
    }
  }
  else {
    if (iVar3 < 0) {
      if (iVar3 != -5) {
        if (iVar3 == -2) {
LAB_0002d6f0:
          if (iVar1 < 1) {
            return 0;
          }
          iVar2 = iVar2 + 1;
          if (iVar1 <= iVar2) {
            iVar2 = iVar1 + -1;
          }
          setNoticeIndex(iVar2);
          return 0;
        }
        if (iVar3 != -0x10) {
          return 0;
        }
      }
    }
    else {
      if (iVar3 == 0x32) goto LAB_0002d6dc;
      if (iVar3 < 0x33) {
        if (iVar3 != 0x30) {
          return 0;
        }
      }
      else if (iVar3 != 0x35) {
        if (iVar3 != 0x38) {
          return 0;
        }
        goto LAB_0002d6f0;
      }
    }
    setPopupType(0);
    uVar4 = 1;
  }
  return uVar4;
}

