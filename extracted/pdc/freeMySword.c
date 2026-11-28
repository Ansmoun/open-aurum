// freeMySword @ 00069030

void freeMySword(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (-1 < param_1[10]) {
    pcVar2 = *(char **)(DAT_00069070 + 0x69046);
    pcVar1 = pcVar2 + 0x4b00;
    do {
      if ((*pcVar2 != *param_1) && (pcVar2[10] == param_1[10])) goto LAB_0006906a;
      pcVar2 = pcVar2 + 0x1e0;
    } while (pcVar2 != pcVar1);
    checkAndFreeSword();
  }
LAB_0006906a:
  param_1[10] = -1;
  return;
}

