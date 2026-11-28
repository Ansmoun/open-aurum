// readDataString @ 00059c60

void readDataString(int param_1,uint param_2)

{
  int iVar1;
  int *piVar2;
  
  for (iVar1 = 0; iVar1 < (int)param_2; iVar1 = iVar1 + 1) {
    piVar2 = *(int **)(DAT_00059c98 + 0x59c74);
    *(undefined1 *)(param_1 + iVar1) = *(undefined1 *)(**(int **)(DAT_00059c94 + 0x59c6c) + *piVar2)
    ;
    *piVar2 = *piVar2 + 1;
  }
  *(undefined1 *)(param_1 + (param_2 & (int)~param_2 >> 0x1f)) = 0;
  return;
}

