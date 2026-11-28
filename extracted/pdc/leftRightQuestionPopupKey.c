// leftRightQuestionPopupKey @ 0003b050

void leftRightQuestionPopupKey(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar4 = DAT_0003b0ec + 0x3b05a;
  if (**(char **)(iVar4 + DAT_0003b0f0) == '\0') {
    return;
  }
  iVar2 = **(int **)(iVar4 + DAT_0003b0f4);
  if (iVar2 < -2) {
    if (-5 < iVar2) {
LAB_0003b08e:
      **(byte **)(iVar4 + DAT_0003b0f8) = **(byte **)(iVar4 + DAT_0003b0f8) ^ 1;
      return;
    }
    if (iVar2 == -0x10) goto LAB_0003b0e4;
    if (iVar2 != -5) {
      return;
    }
  }
  else {
    if (iVar2 == 0x34) goto LAB_0003b08e;
    if (iVar2 < 0x35) {
      if (iVar2 != 0x30) {
        return;
      }
      goto LAB_0003b0e4;
    }
    if (iVar2 != 0x35) {
      if (iVar2 != 0x36) {
        return;
      }
      goto LAB_0003b08e;
    }
  }
  if (**(char **)(iVar4 + DAT_0003b0f8) == '\0') {
    uVar5 = **(undefined4 **)(iVar4 + DAT_0003b0fc);
    cVar1 = getSortIndex((int)**(char **)(iVar4 + DAT_0003b100));
    uVar3 = 3;
  }
  else {
    if (**(char **)(iVar4 + DAT_0003b0f8) != '\x01') goto LAB_0003b0e4;
    uVar5 = **(undefined4 **)(iVar4 + DAT_0003b0fc);
    cVar1 = getSortIndex((int)**(char **)(iVar4 + DAT_0003b100));
    uVar3 = 4;
  }
  wearItem(uVar5,(int)cVar1,uVar3);
LAB_0003b0e4:
  setPopupType(0);
  return;
}

