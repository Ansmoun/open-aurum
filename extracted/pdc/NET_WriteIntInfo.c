// NET_WriteIntInfo @ 0007e694

undefined4 NET_WriteIntInfo(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = getNetworkP();
  intToByte(param_1,iVar1 + 0x14,iVar1 + DAT_0007e6b0);
  return 1;
}

