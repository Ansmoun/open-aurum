// setPopupType @ 00039e14

void setPopupType(int param_1)

{
  undefined1 uVar1;
  
  **(int **)(DAT_00039e98 + 0x39e20) = param_1;
  uVar1 = 0xb4;
  if (param_1 - 0x17U < 4) {
    uVar1 = *(undefined1 *)(DAT_00039e9c + 0x39e58 + (param_1 - 0x17U));
  }
  setPopupPos(uVar1);
  if (param_1 != 0xb) {
    if (param_1 < 0xc) {
      if (param_1 == 6) {
        setDeadServerTime();
        return;
      }
      if (param_1 != 9) {
        if (param_1 == 0) {
          **(undefined1 **)(DAT_00039ea8 + 0x39e94) = 0;
          return;
        }
        return;
      }
    }
    else {
      if (param_1 < 0x11) {
        return;
      }
      if (0x13 < param_1) {
        if (param_1 == 0x1a) {
          checkStringLineNum(*(int *)(DAT_00039ea4 + 0x39e72) + 0x88,
                             *(int *)(*(int *)(DAT_00039ea0 + 0x39e6e) + 0x10) + -0x14);
          setNoticeTotalLineCount();
          setNoticeIndex(0);
          return;
        }
        return;
      }
    }
  }
  setButtonInfoIndex(0);
  setDrawItemInfoStartY(0x3e);
  return;
}

