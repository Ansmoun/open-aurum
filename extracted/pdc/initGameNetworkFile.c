// initGameNetworkFile @ 0007b498

void initGameNetworkFile(void)

{
  int iVar1;
  
  iVar1 = initLIB_NetworkFile();
  if (iVar1 != 0) {
    initNetData();
  }
  return;
}

