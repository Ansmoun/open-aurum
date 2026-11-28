// writeDataBoolean @ 000598ec

void writeDataBoolean(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_00059910 + 0x598f6);
  *(bool *)(**(int **)(DAT_0005990c + 0x598f4) + *piVar1) = param_1 == 1;
  *piVar1 = *piVar1 + 1;
  return;
}

