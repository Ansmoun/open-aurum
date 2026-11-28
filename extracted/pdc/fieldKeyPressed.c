// fieldKeyPressed @ 0005f5b8

undefined8 fieldKeyPressed(int param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int local_20;
  undefined4 local_1c;
  
  iVar2 = isAlert();
  iVar4 = DAT_0005f734 + 0x5f5c8;
  local_20 = param_1;
  local_1c = param_2;
  if (iVar2 != 0) goto LAB_0005f730;
  piVar5 = *(int **)(iVar4 + DAT_0005f738);
  iVar2 = *piVar5;
  if (*(char *)(iVar2 + 0x96) == '\v') goto LAB_0005f730;
  if (param_1 == 0x30) {
    iVar3 = 0x80;
    bVar1 = **(byte **)(iVar4 + DAT_0005f73c);
LAB_0005f64c:
    iVar4 = (uint)bVar1 * 0x4000000 + iVar3 * 0x40000;
LAB_0005f626:
    iVar4 = iVar4 >> 0x18;
  }
  else {
    if (param_1 < 0x31) {
      if (param_1 == -5) goto LAB_0005f652;
      if (param_1 < -4) {
        if (param_1 == -0x10) {
          stop();
          stopVib();
          if (**(short **)(iVar4 + DAT_0005f744) != 1) {
            iVar2 = *piVar5;
            **(undefined1 **)(iVar4 + DAT_0005f748) = 0xff;
            setUnitStatus(iVar2,0);
            **(undefined1 **)(iVar4 + DAT_0005f74c) = 0;
            setGamePlayStatus(4);
            changeInGameMenu(0x1c,1);
            play(0x1c,0);
          }
        }
        else if (param_1 == -10) {
          stop();
          stopVib();
          play(0x1c,0);
          setGamePlayStatus(4);
          changeInGameMenu(0x14,1);
          local_1c = 4;
          local_20 = -1;
          setPopupInfo(0,0xffffffff,DAT_0005f750 + 0x5f6dc,DAT_0005f754);
          **(undefined1 **)(iVar4 + DAT_0005f758) = 0;
        }
        goto LAB_0005f730;
      }
      if (param_1 != 0x23) {
        if (param_1 != 0x2a) goto LAB_0005f730;
        iVar4 = (uint)**(byte **)(iVar4 + DAT_0005f73c) * 0x4000000 + 0x1000000;
        goto LAB_0005f626;
      }
      iVar3 = 0xc0;
      bVar1 = **(byte **)(iVar4 + DAT_0005f73c);
      goto LAB_0005f64c;
    }
    if (param_1 == 0x35) {
LAB_0005f652:
      if (**(char **)(iVar4 + DAT_0005f740) != '\0') {
        **(char **)(iVar4 + DAT_0005f740) = '\0';
        iVar2 = checkAndDo();
        if (iVar2 == 0) {
          warKeyFire();
        }
      }
      goto LAB_0005f730;
    }
    if (param_1 < 0x36) {
      if (param_1 == 0x31) {
        **(byte **)(iVar4 + DAT_0005f73c) = **(byte **)(iVar4 + DAT_0005f73c) ^ 1;
      }
      else if (param_1 == 0x33) {
        stop();
        stopVib();
        play(0x1b,0);
        setGamePlayStatus(4);
        changeInGameMenu(0x17,1);
      }
      goto LAB_0005f730;
    }
    if (param_1 == 0x37) {
      iVar4 = (uint)**(byte **)(iVar4 + DAT_0005f73c) << 0x1a;
      goto LAB_0005f626;
    }
    if (param_1 != 0x39) goto LAB_0005f730;
    iVar4 = 9;
  }
  useSlot(iVar2,iVar4);
LAB_0005f730:
  return CONCAT44(local_1c,local_20);
}

