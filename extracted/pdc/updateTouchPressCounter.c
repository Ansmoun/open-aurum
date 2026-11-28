// updateTouchPressCounter @ 00032e30

void updateTouchPressCounter(void)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(updateTouchPressCounter + DAT_00032e4c + 6) + 0x14);
  if (-1 < iVar1) {
    if (iVar1 < 10) {
      iVar1 = iVar1 + 1;
    }
    else {
      iVar1 = -1;
    }
    *(int *)(*(int *)(updateTouchPressCounter + DAT_00032e4c + 6) + 0x14) = iVar1;
  }
  return;
}

