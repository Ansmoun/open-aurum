// runNetwork @ 0007b7d4

void runNetwork(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = getNetworkP();
  if (*(char *)(iVar1 + 5) != '\0') {
    if (*(char *)(iVar1 + 4) == '\x01') {
      iVar2 = NET_ReadData2(**(undefined4 **)(DAT_0007b830 + 0x7b7fa));
      if (iVar2 != 0) {
        if (*(char *)(iVar1 + 4) == '\0') {
          handleReadData1();
          return;
        }
        return;
      }
    }
    else {
      if (*(char *)(iVar1 + 4) != '\x02') {
        return;
      }
      iVar1 = NET_WriteData2(**(undefined4 **)(DAT_0007b834 + 0x7b81c));
      if (iVar1 != 0) {
        return;
      }
    }
    netCloseSocket(1);
  }
  return;
}

