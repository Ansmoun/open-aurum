// writeDataNumberToString @ 0005961c

undefined8 writeDataNumberToString(int param_1,char *param_2)

{
  int iVar1;
  char extraout_r1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int local_20;
  char *local_1c;
  
  iVar3 = DAT_000596ac + 0x59626;
  if (param_1 == 0) {
    piVar2 = *(int **)(iVar3 + DAT_000596b4);
    *(undefined1 *)(**(int **)(iVar3 + DAT_000596b0) + *piVar2) = 0x30;
    *piVar2 = *piVar2 + 1;
    local_20 = 0;
    local_1c = param_2;
  }
  else {
    if (param_1 < 0) {
      param_1 = -param_1;
      piVar2 = *(int **)(iVar3 + DAT_000596b4);
      *(undefined1 *)(**(int **)(iVar3 + DAT_000596b0) + *piVar2) = 0x2d;
      *piVar2 = *piVar2 + 1;
    }
    iVar5 = 0;
    iVar1 = param_1;
    do {
      iVar1 = __divsi3(iVar1,10);
      iVar5 = iVar5 + 1;
    } while (iVar1 != 0);
    piVar4 = *(int **)(iVar3 + DAT_000596b4);
    piVar2 = *(int **)(iVar3 + DAT_000596b0);
    iVar3 = 0;
    local_20 = param_1;
    do {
      local_1c = (char *)(*piVar2 + ((iVar5 + *piVar4) - iVar3) + -1);
      __aeabi_idivmod(local_20,10);
      *local_1c = extraout_r1 + '0';
      local_20 = __divsi3(local_20,10);
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar5);
    *piVar4 = *piVar4 + iVar5;
  }
  return CONCAT44(local_1c,local_20);
}

