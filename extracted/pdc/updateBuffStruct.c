// updateBuffStruct @ 0007ba7a

void updateBuffStruct(char *param_1)

{
  int iVar1;
  
  if (*param_1 != '\0') {
    iVar1 = *(int *)(param_1 + 4);
    *(int *)(param_1 + 4) = iVar1 + 1;
    if (*(int *)(param_1 + 8) <= iVar1 + 1) {
      initBuffStruct();
    }
  }
  return;
}

