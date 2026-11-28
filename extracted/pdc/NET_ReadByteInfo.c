// NET_ReadByteInfo @ 0007e63c

void NET_ReadByteInfo(void)

{
  int iVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  
  iVar1 = getNetworkP();
  readByte(iVar1 + 0x418,iVar1 + DAT_0007e654,extraout_r2,DAT_0007e654,in_r3);
  return;
}

