// getResFileName @ 0007c178

/* getResFileName(char const*) */

void getResFileName(char *param_1)

{
  int *piVar1;
  char acStack_54 [64];
  int local_14;
  
  piVar1 = *(int **)(DAT_0007c1b4 + 0x7c184);
  local_14 = *piVar1;
  memset(acStack_54,0,0x40);
  strcpy(acStack_54,param_1);
  strtok(acStack_54,(char *)(DAT_0007c1b8 + 0x7c1a2));
  if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

