// NET_ReadStirngInfo @ 0007e774

ulonglong NET_ReadStirngInfo(int param_1,int param_2,size_t param_3)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint local_20;
  
  iVar3 = getNetworkP();
  iVar2 = DAT_0007e7b8;
  bVar1 = 0 < (int)param_3;
  if (bVar1) {
    memcpy((void *)(param_1 + param_2),(void *)(iVar3 + *(int *)(iVar3 + DAT_0007e7b8) + 0x418),
           param_3);
    *(undefined1 *)(param_1 + param_3) = 0;
    *(size_t *)(iVar3 + iVar2) = *(int *)(iVar3 + iVar2) + param_3;
  }
  local_20 = (uint)bVar1;
  return (ulonglong)CONCAT14(bVar1,local_20);
}

