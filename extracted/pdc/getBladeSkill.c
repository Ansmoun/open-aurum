// getBladeSkill @ 00068608

int getBladeSkill(int param_1)

{
  short sVar1;
  short *psVar2;
  char cVar3;
  char cVar4;
  
  cVar3 = '\0';
  sVar1 = 0;
  if ('\x01' < **(char **)(DAT_00068670 + 0x68614)) {
    cVar4 = -1;
    psVar2 = (short *)(*(int *)(DAT_00068678 + 0x68632) + 2);
    do {
      if (*psVar2 == *(short *)(*(int *)(*(int *)(DAT_00068674 + 0x68626) + 4) + 2)) {
        cVar4 = cVar3;
      }
      cVar3 = cVar3 + '\x01';
      psVar2 = psVar2 + 5;
    } while (cVar3 != '\x06');
    sVar1 = 0;
    if (cVar4 != -1) {
      if (*(short *)(*(int *)(DAT_00068678 + 0x68632) + cVar4 * 10 + 8) == param_1) {
        sVar1 = getBladeSkillValue();
      }
    }
  }
  return (int)sVar1;
}

