// connectNetwork @ 0007b67a

void connectNetwork(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = checkNetworkStatus();
  if ((iVar1 != 3) && (iVar1 = NET_TCPConnect(0), iVar1 != 0)) {
    successConnectNetwork1(param_1);
  }
  return;
}

