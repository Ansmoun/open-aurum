// NET_WriteShortInfo @ 0007e658

undefined4 NET_WriteShortInfo(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = getNetworkP();
  shortToByte(param_1,iVar1 + 0x14,iVar1 + DAT_0007e674);
  return 1;
}

