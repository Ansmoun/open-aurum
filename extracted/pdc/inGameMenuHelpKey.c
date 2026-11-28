// inGameMenuHelpKey @ 00046194

void inGameMenuHelpKey(void)

{
  int iVar1;
  char cVar2;
  undefined4 in_r3;
  int iVar3;
  char *pcVar4;
  
  iVar3 = DAT_00046208 + 0x4619e;
  if (**(char **)(iVar3 + DAT_0004620c) == '\0') {
    return;
  }
  iVar1 = **(int **)(iVar3 + DAT_00046210);
  if (iVar1 == -3) {
LAB_000461cc:
    pcVar4 = *(char **)(iVar3 + DAT_00046214);
    cVar2 = '$';
    if (*pcVar4 != '\0') {
      cVar2 = *pcVar4 + -1;
    }
  }
  else {
    if (iVar1 < -2) {
      if (iVar1 == -0x10) {
LAB_000461f6:
        changeInGameMenu(7,0,iVar1,iVar3,in_r3);
        play(0x1c,0);
        return;
      }
      if (iVar1 != -4) {
        return;
      }
    }
    else {
      if (iVar1 == 0x34) goto LAB_000461cc;
      if (iVar1 != 0x36) {
        if (iVar1 != 0x30) {
          return;
        }
        goto LAB_000461f6;
      }
    }
    pcVar4 = *(char **)(iVar3 + DAT_00046214);
    cVar2 = '\0';
    if (*pcVar4 != '$') {
      cVar2 = *pcVar4 + '\x01';
    }
  }
  *pcVar4 = cVar2;
  return;
}

