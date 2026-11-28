// loadAllEffectImages @ 00076ce8

void loadAllEffectImages(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int param2;
  char acStack_5c [64];
  int local_1c;
  
  iVar1 = DAT_00076d48;
  piVar2 = *(int **)(DAT_00076d44 + 0x76cf4);
  local_1c = *piVar2;
  param2 = 0;
  memset(acStack_5c,0,0x40);
  do {
    piVar3 = (int *)(param2 * 4 + *(int *)(DAT_00076d4c + 0x76d10));
    if (*piVar3 == 0) {
      sprintf(acStack_5c,(char *)(iVar1 + 0x76d0a),param2);
      createImage(piVar3,acStack_5c);
    }
    param2 = param2 + 1;
  } while (param2 != 0x18e);
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

