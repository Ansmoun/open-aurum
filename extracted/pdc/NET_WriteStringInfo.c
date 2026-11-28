// NET_WriteStringInfo @ 0007e740

undefined8 NET_WriteStringInfo(int param_1,int param_2,size_t param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = getNetworkP();
  iVar1 = DAT_0007e770;
  if (0 < (int)param_3) {
    memcpy((void *)(iVar2 + *(int *)(iVar2 + DAT_0007e770) + 0x14),(void *)(param_1 + param_2),
           param_3);
    *(size_t *)(iVar2 + iVar1) = *(int *)(iVar2 + iVar1) + param_3;
  }
  return CONCAT44(param_1,1);
}

