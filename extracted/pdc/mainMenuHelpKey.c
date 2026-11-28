// mainMenuHelpKey @ 0003a1ac

void mainMenuHelpKey(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  
  iVar4 = DAT_0003a228 + 0x3a1b6;
  if (**(char **)(iVar4 + DAT_0003a22c) == '\0') {
    return;
  }
  iVar2 = **(int **)(iVar4 + DAT_0003a230);
  if (iVar2 == -3) {
LAB_0003a1e4:
    pcVar3 = *(char **)(iVar4 + DAT_0003a234);
    cVar1 = '$';
    if (*pcVar3 != '\0') {
      cVar1 = *pcVar3 + -1;
    }
  }
  else {
    if (iVar2 < -2) {
      if (iVar2 == -0x10) {
LAB_0003a20e:
        setGameStatusGameMenu(7);
        **(undefined1 **)(iVar4 + DAT_0003a234) = 3;
        play(0x1c,0);
        return;
      }
      if (iVar2 != -4) {
        return;
      }
    }
    else {
      if (iVar2 == 0x34) goto LAB_0003a1e4;
      if (iVar2 != 0x36) {
        if (iVar2 != 0x30) {
          return;
        }
        goto LAB_0003a20e;
      }
    }
    pcVar3 = *(char **)(iVar4 + DAT_0003a234);
    cVar1 = '\0';
    if (*pcVar3 != '$') {
      cVar1 = *pcVar3 + '\x01';
    }
  }
  *pcVar3 = cVar1;
  return;
}

