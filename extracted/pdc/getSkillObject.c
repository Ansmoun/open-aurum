// getSkillObject @ 0007b88c

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* getSkillObject() */

int * getSkillObject(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  
  iVar1 = 0;
  piVar2 = *(int **)(DAT_0007b8b4 + 0x7b894);
  piVar3 = piVar2;
  do {
    if (*piVar3 < 0) {
      piVar2[iVar1 * 0x17] = iVar1;
      return piVar2 + iVar1 * 0x17;
    }
    iVar1 = iVar1 + 1;
    piVar3 = piVar3 + 0x17;
  } while (iVar1 != 0x32);
  return (int *)0x0;
}

