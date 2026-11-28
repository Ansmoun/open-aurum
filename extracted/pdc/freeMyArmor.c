// freeMyArmor @ 00069140

void freeMyArmor(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (-1 < param_1[0xc]) {
    pcVar2 = *(char **)(DAT_00069180 + 0x69156);
    pcVar1 = pcVar2 + 0x4b00;
    do {
      if ((*pcVar2 != *param_1) && (pcVar2[0xc] == param_1[0xc])) goto LAB_0006917a;
      pcVar2 = pcVar2 + 0x1e0;
    } while (pcVar2 != pcVar1);
    checkAndFreeArmor();
LAB_0006917a:
    param_1[0xc] = -1;
  }
  return;
}

