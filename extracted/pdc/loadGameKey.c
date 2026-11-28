// loadGameKey @ 0003b580

undefined8 loadGameKey(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar6 = DAT_0003b644 + 0x3b58a;
  local_10 = param_1;
  local_c = param_2;
  if (**(char **)(iVar6 + DAT_0003b648) == '\0') goto LAB_0003b642;
  iVar4 = **(int **)(iVar6 + DAT_0003b64c);
  if (iVar4 == -1) {
LAB_0003b5c2:
    pcVar5 = *(char **)(iVar6 + DAT_0003b650);
    cVar3 = '\x02';
    if (*pcVar5 != '\0') {
      cVar3 = *pcVar5 + -1;
    }
LAB_0003b5e8:
    *pcVar5 = cVar3;
  }
  else {
    if (iVar4 < 0) {
      if (iVar4 != -5) {
        if (iVar4 != -2) {
          if (iVar4 != -0x10) goto LAB_0003b642;
          goto LAB_0003b62c;
        }
LAB_0003b5d4:
        pcVar5 = *(char **)(iVar6 + DAT_0003b650);
        cVar3 = '\0';
        if (*pcVar5 != '\x02') {
          cVar3 = *pcVar5 + '\x01';
        }
        goto LAB_0003b5e8;
      }
LAB_0003b5ec:
      bVar1 = **(byte **)(iVar6 + DAT_0003b650);
      **(byte **)(iVar6 + DAT_0003b654) = bVar1;
      if (*(short *)(((int)((uint)bVar1 << 0x18) >> 0x17) + *(int *)(iVar6 + DAT_0003b658)) == -1) {
        local_c = 4;
        setPopupInfo(0,0xffffffff,DAT_0003b65c + 0x3b610,DAT_0003b660);
        **(undefined1 **)(iVar6 + DAT_0003b664) = 0;
        local_10 = 0xffffffff;
      }
      else {
        setLoadType(2);
      }
      uVar2 = 0x1b;
    }
    else {
      if (iVar4 == 0x32) goto LAB_0003b5c2;
      if (0x32 < iVar4) {
        if (iVar4 != 0x35) {
          if (iVar4 != 0x38) goto LAB_0003b642;
          goto LAB_0003b5d4;
        }
        goto LAB_0003b5ec;
      }
      if (iVar4 != 0x30) goto LAB_0003b642;
LAB_0003b62c:
      setGameStatusGameMenu(7);
      uVar2 = 0x1c;
      **(undefined1 **)(iVar6 + DAT_0003b650) = 1;
    }
    play(uVar2,0);
  }
LAB_0003b642:
  return CONCAT44(local_c,local_10);
}

