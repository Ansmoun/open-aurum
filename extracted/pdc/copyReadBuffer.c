// copyReadBuffer @ 0007b1d0

void copyReadBuffer(void *param_1,size_t param_2)

{
  int iVar1;
  
  if (0 < (int)param_2) {
    iVar1 = *(int *)(DAT_0007b1fc + 0x7b1e6);
    memcpy((void *)(iVar1 + 0x410),param_1,param_2);
    *(size_t *)(iVar1 + 0x810) = param_2 + *(int *)(iVar1 + 0x810);
  }
  return;
}

