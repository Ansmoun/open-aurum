// inGameMenuLostMemoryTouch @ 0004d1b4

void inGameMenuLostMemoryTouch(void)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  char *pcVar6;
  
  puVar2 = (undefined4 *)getTouchEvent();
  pcVar6 = *(char **)(DAT_0004d2ac + 0x4d1c4);
  cVar1 = *pcVar6;
  iVar3 = readyTouchPress();
  if (iVar3 != 0) {
    return;
  }
  iVar3 = closePointToRect(*puVar2,puVar2[1],10,0x10a,0x28,0x28);
  if (iVar3 == 0) {
    iVar3 = closePointToRect(*puVar2,puVar2[1],0xd7,0x10a,0x28,0x28);
    if (iVar3 == 0) {
      iVar3 = 0x36;
      cVar5 = '\0';
      do {
        iVar4 = closePointToRect(*puVar2,puVar2[1],0x14,iVar3,0xdc,0x21);
        if (iVar4 != 0) {
          **(char **)(DAT_0004d2b0 + 0x4d242) = cVar5;
          cVar1 = __divsi3((int)cVar1,6);
          *pcVar6 = cVar5 + cVar1 * '\x06';
          play(0x1b,0);
          return;
        }
        cVar5 = cVar5 + '\x01';
        iVar3 = iVar3 + 0x25;
      } while (cVar5 != '\x06');
      iVar3 = closePointToRect(*puVar2,puVar2[1],**(int **)(DAT_0004d2b4 + 0x4d27a) + -0x28,0,0x28,
                               0x28);
      if (iVar3 == 0) {
        return;
      }
      setGamePlayStatus(2);
      play(0x1b,0);
      **(undefined1 **)(DAT_0004d2b8 + 0x4d2a4) = 2;
      return;
    }
    if ('\x17' < *pcVar6) {
      return;
    }
    cVar1 = *pcVar6 + '\x06';
  }
  else {
    cVar1 = *pcVar6 + -6;
    if (*pcVar6 < '\x06') {
      return;
    }
  }
  *pcVar6 = cVar1;
  return;
}

