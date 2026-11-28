// getResFileExt @ 0007c1bc

/* getResFileExt(char const*) */

void getResFileExt(char *param_1)

{
  int iVar1;
  int *piVar2;
  char acStack_54 [64];
  int local_14;
  
  piVar2 = *(int **)(DAT_0007c204 + 0x7c1c8);
  local_14 = *piVar2;
  memset(acStack_54,0,0x40);
  iVar1 = DAT_0007c208;
  strcpy(acStack_54,param_1);
  strtok(acStack_54,(char *)(iVar1 + 0x7c1e4));
  strtok((char *)0x0,(char *)(iVar1 + 0x7c1e4));
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

