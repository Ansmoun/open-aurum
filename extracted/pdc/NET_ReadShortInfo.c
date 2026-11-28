// NET_ReadShortInfo @ 0007e678

void NET_ReadShortInfo(void)

{
  int iVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  
  iVar1 = getNetworkP();
  byteToShort(iVar1 + 0x418,iVar1 + DAT_0007e690,extraout_r2,DAT_0007e690,in_r3);
  return;
}

