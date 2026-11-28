// downloadSaveDataKey @ 0002ec10

undefined8 downloadSaveDataKey(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  
  if (**(char **)(DAT_0002eca0 + 0x2ec18) == '\0') goto LAB_0002ec9e;
  setNetNoTouchTime();
  iVar2 = **(int **)(DAT_0002eca4 + 0x2ec28);
  if (iVar2 == -5) {
LAB_0002ec40:
    iVar2 = getNothingServerSaveData();
    if (iVar2 == 0) {
      setPopupNextStepType(0xf);
      param_2 = 4;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,DAT_0002eca8 + 0x2ec5e,DAT_0002ecac,0xffffffff,4,param_3);
      **(undefined1 **)(DAT_0002ecb0 + 0x2ec6e) = 0;
    }
    else {
      param_2 = 1;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,DAT_0002ecb4 + 0x2ec7c,DAT_0002ecac,0xffffffff,1,param_3);
    }
    uVar1 = 0x1b;
  }
  else {
    if (iVar2 < -4) {
      if (iVar2 != -0x10) goto LAB_0002ec9e;
    }
    else if (iVar2 != 0x30) {
      if (iVar2 != 0x35) goto LAB_0002ec9e;
      goto LAB_0002ec40;
    }
    setGameStatusGameMenu(0x10);
    setSelectIndex(2);
    uVar1 = 0x1c;
  }
  play(uVar1,0);
LAB_0002ec9e:
  return CONCAT44(param_2,param_1);
}

