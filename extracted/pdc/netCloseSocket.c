// netCloseSocket @ 0007b69a

undefined4 netCloseSocket(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = getNetworkP();
  iVar2 = NET_CloseSocket();
  uVar3 = 0;
  if (iVar2 != 0) {
    if (param_1 == 0) {
      *(undefined1 *)(iVar1 + 5) = 0;
    }
    else {
      *(undefined1 *)(iVar1 + 5) = 0;
    }
    uVar3 = 1;
  }
  return uVar3;
}

