// makeDataPacket1 @ 0007b4a8

bool makeDataPacket1(int param_1,int param_2)

{
  int iVar1;
  char *__s;
  size_t sVar2;
  char *__s1;
  int iVar3;
  char *__s2;
  char *__s1_00;
  void *__s_00;
  undefined4 local_1c [2];
  
  iVar1 = getNetworkP();
  __s_00 = (void *)(iVar1 + 0x14);
  local_1c[0] = 0;
  memset(__s_00,0,0x400);
  intToByte(param_1,__s_00,local_1c);
  intToByte(param_2,__s_00,local_1c);
  intToByte(0,__s_00,local_1c);
  intToByte(0,__s_00,local_1c);
  intToByte(1,__s_00,local_1c);
  *(undefined4 *)(iVar1 + DAT_0007b654) = 0x14;
  if ((param_1 == 0) && (param_2 == 0)) {
    __s = (char *)getMachineInfoP();
    sVar2 = strlen(__s);
    iVar3 = NET_WriteIntInfo();
    if (iVar3 == 0) {
      return false;
    }
    iVar3 = NET_WriteStringInfo(__s,0,sVar2);
    if (iVar3 == 0) {
      return false;
    }
    __s1_00 = __s + 0x10;
    __s2 = (char *)(DAT_0007b658 + 0x7b540);
    iVar3 = strcmp(__s1_00,__s2);
    if (iVar3 == 0) {
      __s1 = (char *)getPhoneNumber2();
      iVar3 = strcmp(__s1,__s2);
      if (iVar3 != 0) {
        strcpy(__s1_00,__s1);
        free(__s1);
      }
    }
    sVar2 = strlen(__s1_00);
    iVar3 = NET_WriteIntInfo();
    if (iVar3 == 0) {
      return false;
    }
    iVar3 = NET_WriteStringInfo(__s1_00,0,sVar2);
    if (iVar3 == 0) {
      return false;
    }
    sVar2 = strlen(__s + 0x20);
    iVar3 = NET_WriteIntInfo();
    if (iVar3 == 0) {
      return false;
    }
    iVar3 = NET_WriteStringInfo(__s + 0x20,0,sVar2);
    if (iVar3 == 0) {
      return false;
    }
    sVar2 = strlen(__s + 0x40);
    iVar3 = NET_WriteIntInfo();
    if (iVar3 == 0) {
      return false;
    }
    iVar3 = NET_WriteStringInfo(__s + 0x40,0,sVar2);
    if (iVar3 == 0) {
      return false;
    }
    sVar2 = strlen(__s + 0x80);
    iVar3 = NET_WriteIntInfo();
    if (iVar3 == 0) {
      return false;
    }
    iVar3 = NET_WriteStringInfo(__s + 0x80,0,sVar2);
    if (iVar3 == 0) {
      return false;
    }
    sVar2 = strlen(__s + 0x90);
    iVar3 = NET_WriteIntInfo();
    if (iVar3 == 0) {
      return false;
    }
    iVar3 = NET_WriteStringInfo(__s + 0x90,0,sVar2);
    if (iVar3 == 0) {
      return false;
    }
    sVar2 = strlen(__s + 0xa0);
    iVar3 = NET_WriteIntInfo();
    if (iVar3 == 0) {
      return false;
    }
    iVar3 = NET_WriteStringInfo(__s + 0xa0,0,sVar2);
    if (iVar3 == 0) {
      return false;
    }
  }
  iVar3 = *(int *)(iVar1 + DAT_0007b654);
  if (0x13 < iVar3) {
    local_1c[0] = 8;
    intToByte(iVar3 + -0x14,__s_00,local_1c);
    *(undefined1 *)(iVar1 + 4) = 2;
  }
  return 0x13 < iVar3;
}

