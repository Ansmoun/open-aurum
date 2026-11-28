// mainMenuKey @ 0003a324

void mainMenuKey(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  
  iVar4 = DAT_0003a3bc + 0x3a32e;
  if (**(char **)(iVar4 + DAT_0003a3c0) == '\0') {
    return;
  }
  iVar2 = **(int **)(iVar4 + DAT_0003a3c4);
  if (iVar2 == -1) {
LAB_0003a366:
    pcVar3 = *(char **)(iVar4 + DAT_0003a3c8);
    cVar1 = '\x03';
    if (*pcVar3 != '\0') {
      cVar1 = *pcVar3 + -1;
    }
LAB_0003a38c:
    *pcVar3 = cVar1;
    return;
  }
  if (iVar2 < 0) {
    if (iVar2 != -5) {
      if (iVar2 == -2) {
LAB_0003a378:
        pcVar3 = *(char **)(iVar4 + DAT_0003a3c8);
        cVar1 = '\0';
        if (*pcVar3 != '\x03') {
          cVar1 = *pcVar3 + '\x01';
        }
        goto LAB_0003a38c;
      }
      if (iVar2 != -0x10) {
        return;
      }
LAB_0003a3b2:
      iVar4 = 6;
      goto LAB_0003a3b4;
    }
  }
  else {
    if (iVar2 == 0x32) goto LAB_0003a366;
    if (iVar2 < 0x33) {
      if (iVar2 != 0x30) {
        return;
      }
      goto LAB_0003a3b2;
    }
    if (iVar2 != 0x35) {
      if (iVar2 != 0x38) {
        return;
      }
      goto LAB_0003a378;
    }
  }
  play(0x1b,0);
  cVar1 = '\0';
  if (**(byte **)(iVar4 + DAT_0003a3c8) < 5) {
    cVar1 = *(char *)(DAT_0003a3cc + 0x3a3d6 + (uint)**(byte **)(iVar4 + DAT_0003a3c8));
  }
  iVar4 = (int)cVar1;
LAB_0003a3b4:
  setGameStatusGameMenu(iVar4);
  return;
}

