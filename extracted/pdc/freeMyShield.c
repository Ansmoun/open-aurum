// freeMyShield @ 00069084

void freeMyShield(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (-1 < param_1[0xb]) {
    pcVar2 = *(char **)(DAT_000690c4 + 0x6909a);
    pcVar1 = pcVar2 + 0x4b00;
    do {
      if ((*pcVar2 != *param_1) && (pcVar2[0xb] == param_1[0xb])) goto LAB_000690be;
      pcVar2 = pcVar2 + 0x1e0;
    } while (pcVar2 != pcVar1);
    checkAndFreeShield();
  }
LAB_000690be:
  param_1[0xb] = -1;
  return;
}

