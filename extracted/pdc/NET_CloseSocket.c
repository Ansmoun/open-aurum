// NET_CloseSocket @ 0007e508

bool NET_CloseSocket(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int __fd;
  undefined4 in_r3;
  
  piVar3 = (int *)getNetworkP();
  __fd = *piVar3;
  if (-1 < __fd) {
    close(__fd);
    iVar2 = DAT_0007e540;
    iVar1 = DAT_0007e53c;
    *piVar3 = -1;
    __android_log_print(6,iVar1 + 0x7e52a,iVar2 + 0x7e52c,0xffffffff,in_r3);
    *(undefined1 *)(piVar3 + 1) = 0;
    *(undefined1 *)((int)piVar3 + 6) = 0;
  }
  return -1 < __fd;
}

