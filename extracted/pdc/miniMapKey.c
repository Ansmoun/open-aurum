// miniMapKey @ 00049c78

void miniMapKey(void)

{
  char cVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  
  iVar4 = DAT_00049d34 + 0x49c82;
  if (**(char **)(iVar4 + DAT_00049d38) == '\0') {
    return;
  }
  iVar2 = **(int **)(iVar4 + DAT_00049d3c);
  if (iVar2 == -3) {
LAB_00049cb0:
    if (0x7f < **(byte **)(iVar4 + DAT_00049d40)) {
      return;
    }
    cVar1 = **(char **)(iVar4 + DAT_00049d44);
    if (cVar1 == '\0') {
      cVar1 = **(char **)(iVar4 + DAT_00049d48);
    }
    **(char **)(iVar4 + DAT_00049d44) = cVar1 + -1;
    return;
  }
  if (iVar2 < -2) {
    if (iVar2 == -5) {
LAB_00049d0a:
      **(char **)(iVar4 + DAT_00049d4c) = '\x01' - (**(char **)(iVar4 + DAT_00049d4c) == '\x01');
      return;
    }
    if (iVar2 < -4) {
      if (iVar2 == -0x10) {
        setGameStatusGamePlaying(1);
        setGamePlayStatus(2);
        play(0x1c,0);
        return;
      }
      return;
    }
  }
  else {
    if (iVar2 == 0x35) goto LAB_00049d0a;
    if (iVar2 != 0x36) {
      if (iVar2 != 0x34) {
        return;
      }
      goto LAB_00049cb0;
    }
  }
  if (**(byte **)(iVar4 + DAT_00049d40) < 0x80) {
    cVar1 = **(char **)(iVar4 + DAT_00049d44);
    cVar3 = '\0';
    if ((int)cVar1 != **(char **)(iVar4 + DAT_00049d48) + -1) {
      cVar3 = cVar1 + '\x01';
    }
    **(char **)(iVar4 + DAT_00049d44) = cVar3;
  }
  return;
}

