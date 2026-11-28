// NET_ReadIntInfo @ 0007e6b4

void NET_ReadIntInfo(void)

{
  int iVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  
  iVar1 = getNetworkP();
  byteToInt(iVar1 + 0x418,iVar1 + DAT_0007e6cc,extraout_r2,DAT_0007e6cc,in_r3);
  return;
}

