// freeMyBoots @ 0006923c

void freeMyBoots(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (-1 < param_1[0xf]) {
    pcVar2 = *(char **)(DAT_0006927c + 0x69252);
    pcVar1 = pcVar2 + 0x4b00;
    do {
      if ((*pcVar2 != *param_1) && (pcVar2[0xf] == param_1[0xf])) goto LAB_00069276;
      pcVar2 = pcVar2 + 0x1e0;
    } while (pcVar2 != pcVar1);
    checkAndFreeBoots();
LAB_00069276:
    param_1[0xf] = -1;
  }
  return;
}

