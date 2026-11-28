// checkQuickSlotItem @ 000399a4

undefined4 checkQuickSlotItem(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  pcVar1 = *(char **)(DAT_000399e4 + 0x399ac);
  pcVar2 = pcVar1 + 0x50;
  do {
    if (*pcVar1 == '\0') {
      if (*(short *)(pcVar1 + 2) == param_1) {
        return 1;
      }
    }
    else if ((*pcVar1 == '\x01') && (*(short *)(pcVar1 + 2) == param_1)) {
      return 1;
    }
    pcVar1 = pcVar1 + 10;
    if (pcVar1 == pcVar2) {
      return 0;
    }
  } while( true );
}

