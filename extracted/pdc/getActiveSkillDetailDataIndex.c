// getActiveSkillDetailDataIndex @ 000669b8

int getActiveSkillDetailDataIndex(int param_1)

{
  int iVar1;
  short *psVar2;
  
  iVar1 = 0;
  psVar2 = *(short **)(DAT_000669dc + 0x669c4);
  do {
    if (*psVar2 == param_1) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
    psVar2 = psVar2 + 7;
  } while (iVar1 != 0x3f);
  return -1;
}

