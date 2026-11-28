// getMovingSkillIndex @ 00066a04

int getMovingSkillIndex(int param_1)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = 0;
  pcVar2 = *(char **)(DAT_00066a24 + 0x66a0e);
  do {
    if (param_1 == *pcVar2) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 5;
  } while (iVar1 != 0x1a);
  return -1;
}

