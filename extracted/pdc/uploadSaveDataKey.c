// uploadSaveDataKey @ 0002e964

undefined8 uploadSaveDataKey(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = param_1;
  local_c = param_2;
  if (**(char **)(DAT_0002e9f4 + 0x2e96c) == '\0') goto LAB_0002e9f0;
  setNetNoTouchTime();
  iVar2 = **(int **)(DAT_0002e9f8 + 0x2e97c);
  if (iVar2 == -5) {
LAB_0002e994:
    iVar2 = checkSaveFile();
    if (iVar2 == 0) {
      local_c = 1;
      setPopupInfo(0,0xffffffff,DAT_0002ea08 + 0x2e9d0,DAT_0002ea00);
    }
    else {
      setPopupNextStepType(0xe);
      local_c = 4;
      setPopupInfo(0,0xffffffff,DAT_0002e9fc + 0x2e9b0,DAT_0002ea00);
      **(undefined1 **)(DAT_0002ea04 + 0x2e9c2) = 0;
    }
    local_10 = 0xffffffff;
    uVar1 = 0x1b;
  }
  else {
    if (iVar2 < -4) {
      if (iVar2 != -0x10) goto LAB_0002e9f0;
    }
    else if (iVar2 != 0x30) {
      if (iVar2 != 0x35) goto LAB_0002e9f0;
      goto LAB_0002e994;
    }
    setGameStatusGameMenu(0x10);
    setSelectIndex(1);
    uVar1 = 0x1c;
  }
  play(uVar1,0);
LAB_0002e9f0:
  return CONCAT44(local_c,local_10);
}

