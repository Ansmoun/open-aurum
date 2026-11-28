// NET_WriteByteInfo @ 0007e61c

undefined4 NET_WriteByteInfo(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = getNetworkP();
  writeByte(param_1,iVar1 + 0x14,iVar1 + DAT_0007e638);
  return 1;
}

