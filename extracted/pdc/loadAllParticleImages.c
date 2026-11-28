// loadAllParticleImages @ 00077c7c

void loadAllParticleImages(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int param2;
  char acStack_5c [64];
  int local_1c;
  
  iVar1 = DAT_00077cd8;
  piVar2 = *(int **)(DAT_00077cd4 + 0x77c88);
  local_1c = *piVar2;
  param2 = 0;
  memset(acStack_5c,0,0x40);
  do {
    piVar3 = (int *)(param2 * 4 + *(int *)(DAT_00077cdc + 0x77ca4));
    if (*piVar3 == 0) {
      sprintf(acStack_5c,(char *)(iVar1 + 0x77c9e),param2);
      createImage(piVar3,acStack_5c);
    }
    param2 = param2 + 1;
  } while (param2 != 0x25);
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

