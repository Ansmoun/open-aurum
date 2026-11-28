// forgeMeltingKey @ 00049130

void forgeMeltingKey(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  
  iVar4 = DAT_000491e0 + 0x4913a;
  if (**(char **)(iVar4 + DAT_000491e4) == '\0') {
    return;
  }
  iVar2 = **(int **)(iVar4 + DAT_000491e8);
  if (iVar2 == -1) {
LAB_00049172:
    iVar2 = DAT_000491ec;
LAB_000491b0:
    puVar3 = *(undefined1 **)(iVar4 + iVar2);
    uVar1 = 0;
  }
  else {
    if (iVar2 < 0) {
      if (iVar2 == -5) {
LAB_00049188:
        if (**(char **)(iVar4 + DAT_000491ec) != '\x01') {
          getItemList(0xd);
          setPopupType(0x13);
          return;
        }
        if (0x7f < **(byte **)(iVar4 + DAT_000491f0)) {
          return;
        }
        setPopupType(0x14);
        **(undefined2 **)(iVar4 + DAT_000491f4) = 0x8a;
        iVar2 = DAT_000491f8;
        goto LAB_000491b0;
      }
      if (iVar2 != -2) {
        if (iVar2 != -0x10) {
          return;
        }
LAB_000491c6:
        setGamePlayStatus(4);
        changeInGameMenu(2,1);
        play(0x1c,0);
        return;
      }
    }
    else {
      if (iVar2 == 0x32) goto LAB_00049172;
      if (iVar2 < 0x33) {
        if (iVar2 != 0x30) {
          return;
        }
        goto LAB_000491c6;
      }
      if (iVar2 == 0x35) goto LAB_00049188;
      if (iVar2 != 0x38) {
        return;
      }
    }
    if (0x7f < **(byte **)(iVar4 + DAT_000491f0)) {
      return;
    }
    uVar1 = 1;
    puVar3 = *(undefined1 **)(iVar4 + DAT_000491ec);
  }
  *puVar3 = uVar1;
  return;
}

