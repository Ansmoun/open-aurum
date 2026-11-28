// getPassiveSkillDetailDataIndex @ 000669e0

int getPassiveSkillDetailDataIndex(int param_1)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = 0;
  pcVar2 = *(char **)(DAT_00066a00 + 0x669ea);
  do {
    if (*pcVar2 == param_1) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 5;
  } while (iVar1 != 0x23);
  return -1;
}

