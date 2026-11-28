// addGem @ 00059cd0

void addGem(int param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = *(int **)(addGem + DAT_00059ce8 + 6);
  iVar1 = *piVar2;
  *piVar2 = param_1 + iVar1;
  if (1000 < param_1 + iVar1) {
    *piVar2 = 1000;
  }
  return;
}

