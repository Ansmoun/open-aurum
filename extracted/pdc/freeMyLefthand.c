// freeMyLefthand @ 000691e8

void freeMyLefthand(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (-1 < param_1[0xe]) {
    pcVar2 = *(char **)(DAT_00069228 + 0x691fe);
    pcVar1 = pcVar2 + 0x4b00;
    do {
      if ((*pcVar2 != *param_1) && (pcVar2[0xe] == param_1[0xe])) goto LAB_00069222;
      pcVar2 = pcVar2 + 0x1e0;
    } while (pcVar2 != pcVar1);
    checkAndFreeLefthand();
LAB_00069222:
    param_1[0xe] = -1;
  }
  return;
}

