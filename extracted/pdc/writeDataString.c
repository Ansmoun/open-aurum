// writeDataString @ 00059c9c

void writeDataString(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = *(int **)(DAT_00059cc8 + 0x59ca6);
  for (iVar1 = 0; iVar1 < param_2; iVar1 = iVar1 + 1) {
    *(undefined1 *)(**(int **)(DAT_00059ccc + 0x59cae) + *piVar2 + iVar1) =
         *(undefined1 *)(param_1 + iVar1);
  }
  *piVar2 = *piVar2 + param_2;
  return;
}

