// netInputPhoneNumberPopupKey @ 0003b1a0

void netInputPhoneNumberPopupKey(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 in_r3;
  int iVar4;
  
  if (**(char **)(DAT_0003b1ec + 0x3b1a8) == '\0') {
    return;
  }
  iVar4 = **(int **)(DAT_0003b1f0 + 0x3b1b4);
  uVar3 = iVar4 - 0x30;
  if (uVar3 < 10) {
    uVar2 = 1;
    iVar4 = DAT_0003b1f4 + 0x3b1fc;
    uVar1 = *(undefined1 *)(iVar4 + uVar3);
LAB_0003b1dc:
    setSendGiftPhoneNumber(uVar1,uVar2,uVar3,iVar4,in_r3);
  }
  else {
    if (iVar4 != -5) {
      if (iVar4 == 0x23) {
        uVar1 = 0;
        uVar2 = 0;
        iVar4 = 0x23;
        uVar3 = 0x28;
        goto LAB_0003b1dc;
      }
      if (iVar4 != -0x10) {
        return;
      }
    }
    setPopupType(0);
  }
  return;
}

