// newGameKey @ 0003b668

undefined8 newGameKey(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar6 = DAT_0003b730 + 0x3b672;
  local_10 = param_1;
  local_c = param_2;
  if (**(char **)(iVar6 + DAT_0003b734) == '\0') goto LAB_0003b72e;
  iVar4 = **(int **)(iVar6 + DAT_0003b738);
  if (iVar4 == -1) {
LAB_0003b6aa:
    pcVar5 = *(char **)(iVar6 + DAT_0003b73c);
    cVar3 = '\x02';
    if (*pcVar5 != '\0') {
      cVar3 = *pcVar5 + -1;
    }
LAB_0003b6d0:
    *pcVar5 = cVar3;
  }
  else {
    if (iVar4 < 0) {
      if (iVar4 != -5) {
        if (iVar4 != -2) {
          if (iVar4 != -0x10) goto LAB_0003b72e;
          goto LAB_0003b71a;
        }
LAB_0003b6bc:
        pcVar5 = *(char **)(iVar6 + DAT_0003b73c);
        cVar3 = '\0';
        if (*pcVar5 != '\x02') {
          cVar3 = *pcVar5 + '\x01';
        }
        goto LAB_0003b6d0;
      }
LAB_0003b6d4:
      bVar1 = **(byte **)(iVar6 + DAT_0003b73c);
      **(byte **)(iVar6 + DAT_0003b740) = bVar1;
      if (*(short *)(((int)((uint)bVar1 << 0x18) >> 0x17) + *(int *)(iVar6 + DAT_0003b744)) == -1) {
        setGameStatusGameMenu(0x17);
      }
      else {
        local_c = 4;
        local_10 = 0xffffffff;
        setPopupInfo(0,0xffffffff,DAT_0003b748 + 0x3b702,DAT_0003b74c);
        **(undefined1 **)(iVar6 + DAT_0003b750) = 1;
      }
      uVar2 = 0x1b;
    }
    else {
      if (iVar4 == 0x32) goto LAB_0003b6aa;
      if (0x32 < iVar4) {
        if (iVar4 != 0x35) {
          if (iVar4 != 0x38) goto LAB_0003b72e;
          goto LAB_0003b6bc;
        }
        goto LAB_0003b6d4;
      }
      if (iVar4 != 0x30) goto LAB_0003b72e;
LAB_0003b71a:
      setGameStatusGameMenu(7);
      uVar2 = 0x1c;
      **(undefined1 **)(iVar6 + DAT_0003b73c) = 0;
    }
    play(uVar2,0);
  }
LAB_0003b72e:
  return CONCAT44(local_c,local_10);
}

