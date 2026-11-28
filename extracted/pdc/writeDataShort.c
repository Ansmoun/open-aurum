// writeDataShort @ 00059428

void writeDataShort(undefined4 param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = *(int **)(DAT_00059454 + 0x59434);
  piVar1 = *(int **)(DAT_00059450 + 0x59432);
  *(char *)(*piVar1 + *piVar2) = (char)param_1;
  *(char *)(*piVar1 + *piVar2 + 1) = (char)((uint)param_1 >> 8);
  *piVar2 = *piVar2 + 2;
  return;
}

