// checkSaveFile @ 000706d4

void checkSaveFile(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int param2;
  char acStack_28 [12];
  int local_1c;
  
  iVar1 = DAT_0007072c;
  piVar4 = *(int **)(DAT_00070728 + 0x706e0);
  local_1c = *piVar4;
  memset(acStack_28,0,10);
  param2 = 0;
  do {
    sprintf(acStack_28,(char *)(iVar1 + 0x706f6),param2);
    iVar2 = MC_fsIsExist(acStack_28,1);
    if (iVar2 == 0) {
      uVar3 = 1;
      goto LAB_00070716;
    }
    param2 = param2 + 1;
  } while (param2 != 3);
  uVar3 = 0;
LAB_00070716:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}

