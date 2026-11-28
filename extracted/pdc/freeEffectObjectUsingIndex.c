// freeEffectObjectUsingIndex @ 00076b68

void freeEffectObjectUsingIndex(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_00076b7c + 0x76b72) + param_1 * 0x2c;
  *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x28) + -1;
  return;
}

