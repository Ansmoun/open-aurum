// networkMenuKey @ 0002db04

undefined8 networkMenuKey(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar1 = getSelectIndex();
  local_10 = param_1;
  local_c = param_2;
  if (**(char **)(DAT_0002dbb8 + 0x2db12) == '\0') goto LAB_0002dbb4;
  setNetNoTouchTime();
  iVar3 = **(int **)(DAT_0002dbbc + 0x2db22);
  if (iVar3 == -1) {
LAB_0002db50:
    iVar3 = 2;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
LAB_0002db62:
    setSelectIndex(iVar3);
    goto LAB_0002dbb4;
  }
  if (iVar3 < 0) {
    if (iVar3 == -5) goto LAB_0002db68;
    if (iVar3 == -2) {
LAB_0002db5a:
      iVar3 = 0;
      if (iVar1 != 2) {
        iVar3 = iVar1 + 1;
      }
      goto LAB_0002db62;
    }
    if (iVar3 != -0x10) goto LAB_0002dbb4;
LAB_0002db88:
    setPopupNextStepType(0xb);
    local_c = 4;
    local_10 = 0xffffffff;
    setPopupInfo(0,0xffffffff,DAT_0002dbc0 + 0x2dba0,DAT_0002dbc4);
    uVar2 = 0x1c;
    **(undefined1 **)(DAT_0002dbc8 + 0x2dbae) = 0;
  }
  else {
    if (iVar3 == 0x32) goto LAB_0002db50;
    if (iVar3 < 0x33) {
      if (iVar3 != 0x30) goto LAB_0002dbb4;
      goto LAB_0002db88;
    }
    if (iVar3 != 0x35) {
      if (iVar3 != 0x38) goto LAB_0002dbb4;
      goto LAB_0002db5a;
    }
LAB_0002db68:
    if (iVar1 == 1) {
      uVar2 = 0x15;
LAB_0002db7e:
      setGameStatusGameMenu(uVar2);
    }
    else {
      if (iVar1 == 2) {
        uVar2 = 0x16;
        goto LAB_0002db7e;
      }
      uVar2 = 0x13;
      if (iVar1 == 0) goto LAB_0002db7e;
    }
    uVar2 = 0x1b;
  }
  play(uVar2,0);
LAB_0002dbb4:
  return CONCAT44(local_c,local_10);
}

