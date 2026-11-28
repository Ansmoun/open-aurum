// freeMyRighthand @ 00069194

void freeMyRighthand(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (-1 < param_1[0xd]) {
    pcVar2 = *(char **)(DAT_000691d4 + 0x691aa);
    pcVar1 = pcVar2 + 0x4b00;
    do {
      if ((*pcVar2 != *param_1) && (pcVar2[0xd] == param_1[0xd])) goto LAB_000691ce;
      pcVar2 = pcVar2 + 0x1e0;
    } while (pcVar2 != pcVar1);
    checkAndFreeRighthand();
LAB_000691ce:
    param_1[0xd] = -1;
  }
  return;
}

