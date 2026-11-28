// netSendGiftSelectInvenPopupKey @ 0003b104

void netSendGiftSelectInvenPopupKey(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = getSendGiftInvenType();
  if (**(char **)(DAT_0003b198 + 0x3b110) == '\0') {
    return;
  }
  iVar4 = **(int **)(DAT_0003b19c + 0x3b11c);
  if (iVar4 == -1) {
LAB_0003b14a:
    cVar1 = '\x01';
    if (iVar2 != 0) {
      cVar1 = (char)iVar2 + -1;
    }
LAB_0003b160:
    setSendGiftInvenType((int)cVar1);
    return;
  }
  if (iVar4 < 0) {
    if (iVar4 != -5) {
      if (iVar4 == -2) {
LAB_0003b154:
        cVar1 = '\0';
        if (iVar2 != 1) {
          cVar1 = (char)iVar2 + '\x01';
        }
        goto LAB_0003b160;
      }
      if (iVar4 != -0x10) {
        return;
      }
LAB_0003b188:
      setPopupType(0);
      uVar3 = 0x1c;
      goto LAB_0003b190;
    }
  }
  else {
    if (iVar4 == 0x32) goto LAB_0003b14a;
    if (iVar4 < 0x33) {
      if (iVar4 != 0x30) {
        return;
      }
      goto LAB_0003b188;
    }
    if (iVar4 != 0x35) {
      if (iVar4 != 0x38) {
        return;
      }
      goto LAB_0003b154;
    }
  }
  if (iVar2 == 0) {
    uVar3 = 8;
LAB_0003b17a:
    getItemList(uVar3);
  }
  else if (iVar2 == 1) {
    uVar3 = 9;
    goto LAB_0003b17a;
  }
  setPopupType(9);
  uVar3 = 0x1b;
LAB_0003b190:
  play(uVar3,0);
  return;
}

