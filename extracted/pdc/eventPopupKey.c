// eventPopupKey @ 0005b440

void eventPopupKey(void)

{
  int iVar1;
  
  if (**(char **)(DAT_0005b488 + 0x5b448) != '\0') {
    if (((**(int **)(DAT_0005b48c + 0x5b454) == -5) || (**(int **)(DAT_0005b48c + 0x5b454) == 0x35))
       && (iVar1 = nextAlert(), iVar1 != 0)) {
      setPopupType(0);
      setGameStatusGamePlaying(1);
      if (**(short **)(DAT_0005b490 + 0x5b478) < 0) {
        **(short **)(DAT_0005b490 + 0x5b478) = 0x14;
      }
    }
  }
  return;
}

