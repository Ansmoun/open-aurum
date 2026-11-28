// networkSendGiftKey @ 0002f484

undefined8 networkSendGiftKey(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  size_t sVar3;
  char *__s2;
  int iVar4;
  int iVar5;
  char *__s;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar1 = getSelectIndex();
  iVar5 = DAT_0002f5dc + 0x2f494;
  local_18 = param_1;
  local_14 = param_2;
  if (**(char **)(iVar5 + DAT_0002f5e0) == '\0') goto LAB_0002f5d8;
  iVar4 = **(int **)(iVar5 + DAT_0002f5e4);
  if (iVar4 == -1) {
LAB_0002f4d4:
    iVar5 = 2;
    if (iVar1 != 0) {
      iVar5 = iVar1 + -1;
    }
LAB_0002f4e6:
    setSelectIndex(iVar5);
    goto LAB_0002f5d8;
  }
  if (iVar4 < 0) {
    if (iVar4 != -5) {
      if (iVar4 != -2) {
        if (iVar4 != -0x10) goto LAB_0002f5d8;
LAB_0002f5c2:
        changeInGameMenu(0xb,0);
        setSelectIndex(0);
        play(0x1c,0);
        goto LAB_0002f5d8;
      }
LAB_0002f4de:
      iVar5 = 0;
      if (iVar1 != 2) {
        iVar5 = iVar1 + 1;
      }
      goto LAB_0002f4e6;
    }
  }
  else {
    if (iVar4 == 0x32) goto LAB_0002f4d4;
    if (iVar4 < 0x33) {
      if (iVar4 != 0x30) goto LAB_0002f5d8;
      goto LAB_0002f5c2;
    }
    if (iVar4 != 0x35) {
      if (iVar4 != 0x38) goto LAB_0002f5d8;
      goto LAB_0002f4de;
    }
  }
  if (iVar1 == 1) {
    setSendGiftInvenType(0);
    uVar2 = 8;
  }
  else {
    if (iVar1 == 2) {
      play(0x1b,0);
      iVar1 = canISave();
      if (iVar1 == 0) {
        iVar1 = DAT_0002f5e8 + 0x2f52c;
      }
      else if (**(char **)(iVar5 + DAT_0002f5ec) < '\x01') {
        iVar1 = DAT_0002f5f0 + 0x2f540;
      }
      else {
        __s = *(char **)(iVar5 + DAT_0002f5f4);
        sVar3 = strlen(__s);
        if (((sVar3 < 10) || (*__s != '0')) || (__s[1] != '1')) {
          iVar1 = DAT_0002f5f8 + 0x2f564;
        }
        else {
          __s2 = (char *)getPhoneNumber();
          iVar1 = strcmp(__s + 1,__s2);
          if (iVar1 == 0) {
            iVar1 = DAT_0002f5fc + 0x2f580;
          }
          else {
            iVar1 = getSendGiftInvenIndex();
            if (-1 < iVar1) {
              local_14 = 4;
              local_18 = 0xffffffff;
              setPopupInfo(0,0xffffffff,DAT_0002f608 + 0x2f5ae,DAT_0002f60c);
              **(undefined1 **)(iVar5 + DAT_0002f610) = 0;
              goto LAB_0002f5d8;
            }
            iVar1 = DAT_0002f600 + 0x2f594;
          }
        }
      }
      local_14 = 1;
      local_18 = 0xffffffff;
      setPopupInfo(0,0xffffffff,iVar1,DAT_0002f604);
      goto LAB_0002f5d8;
    }
    if (iVar1 != 0) goto LAB_0002f5d8;
    setPressNumberButton(0xffffffff);
    uVar2 = 7;
  }
  setPopupType(uVar2);
LAB_0002f5d8:
  return CONCAT44(local_14,local_18);
}

