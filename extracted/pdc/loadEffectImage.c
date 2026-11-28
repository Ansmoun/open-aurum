// loadEffectImage @ 00076be0

void loadEffectImage(int *param_1)

{
  int iVar1;
  int param2;
  int *piVar2;
  int iVar3;
  int local_68;
  char acStack_5c [64];
  int local_1c;
  
  iVar1 = DAT_00076c58;
  piVar2 = *(int **)(DAT_00076c54 + 0x76bec);
  local_1c = *piVar2;
  memset(acStack_5c,0,0x40);
  local_68 = 0;
  do {
    param2 = *(int *)((*param_1 * 8 + local_68) * 4 + *(int *)(DAT_00076c5c + 0x76c0e));
    if (param2 < 0) break;
    iVar3 = *(int *)(DAT_00076c60 + 0x76c22);
    if (*(int *)(param2 * 4 + iVar3) == 0) {
      sprintf(acStack_5c,(char *)(iVar1 + 0x76c06),param2);
      createImage(param2 * 4 + iVar3,acStack_5c);
    }
    local_68 = local_68 + 1;
  } while (local_68 != 8);
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

