// writeDataByte @ 00059404

void writeDataByte(undefined1 param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_00059424 + 0x59412);
  *(undefined1 *)(**(int **)(writeDataByte + DAT_00059420 + 6) + *piVar1) = param_1;
  *piVar1 = *piVar1 + 1;
  return;
}

