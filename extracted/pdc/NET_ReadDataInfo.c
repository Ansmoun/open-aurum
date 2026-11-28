// NET_ReadDataInfo @ 0007e704

undefined8 NET_ReadDataInfo(int param_1,int param_2,size_t param_3)

{
  int iVar1;
  int iVar2;
  size_t local_1c;
  
  iVar2 = getNetworkP();
  iVar1 = DAT_0007e73c;
  if ((int)param_3 < 1) {
    local_1c = 0;
  }
  else {
    memcpy((void *)(param_1 + param_2),(void *)(iVar2 + *(int *)(iVar2 + DAT_0007e73c) + 0x418),
           param_3);
    *(size_t *)(iVar2 + iVar1) = *(int *)(iVar2 + iVar1) + param_3;
    local_1c = param_3;
  }
  return CONCAT44(param_1,local_1c);
}

