// successConnectNetwork1 @ 0007b65c

undefined4 successConnectNetwork1(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = getNetworkP();
  *(undefined1 *)(iVar1 + 5) = 2;
  *(char *)(iVar1 + 7) = (char)param_1;
  uVar2 = 1;
  if (param_1 == 0) {
    uVar2 = makeDataPacket1(0,0);
  }
  return uVar2;
}

