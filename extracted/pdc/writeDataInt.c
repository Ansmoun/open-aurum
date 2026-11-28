// writeDataInt @ 00059470

void writeDataInt(undefined4 param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = *(int **)(DAT_000594b0 + 0x5947c);
  piVar1 = *(int **)(DAT_000594ac + 0x5947a);
  *(char *)(*piVar1 + *piVar2) = (char)param_1;
  *(char *)(*piVar1 + *piVar2 + 1) = (char)((uint)param_1 >> 8);
  *(char *)(*piVar1 + *piVar2 + 2) = (char)((uint)param_1 >> 0x10);
  *(char *)(*piVar1 + *piVar2 + 3) = (char)((uint)param_1 >> 0x18);
  *piVar2 = *piVar2 + 4;
  return;
}

