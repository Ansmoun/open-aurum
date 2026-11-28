// NET_TCPConnect @ 0007e544

void NET_TCPConnect(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  undefined4 uVar5;
  sockaddr local_2c;
  int local_1c;
  
  uVar5 = 0;
  piVar4 = *(int **)(DAT_0007e600 + 0x7e550);
  local_1c = *piVar4;
  piVar1 = (int *)getNetworkP();
  if (*piVar1 < 0) {
    memset(&local_2c,0,0x10);
    piVar1[2] = -1;
    piVar1[3] = -1;
    piVar1[4] = -1;
    *(undefined1 *)((int)piVar1 + 5) = 1;
    iVar2 = socket(2,1,0);
    *piVar1 = iVar2;
    if (-1 < iVar2) {
      local_2c.sa_family = 2;
      local_2c.sa_data._2_4_ = inet_addr((char *)(DAT_0007e604 + 0x7e596));
      local_2c.sa_data._0_2_ = SUB42(DAT_0007e608,0);
      iVar2 = connect_nonb(*piVar1,&local_2c,0x10,4);
      if (-1 < iVar2) {
        __android_log_print(6,DAT_0007e614 + 0x7e5cc,DAT_0007e618 + 0x7e5ce);
        uVar3 = fcntl(*piVar1,3,0);
        fcntl(*piVar1,4,uVar3 | 0x800);
        uVar5 = 1;
        goto LAB_0007e5ec;
      }
      __android_log_print(6,DAT_0007e60c + 0x7e5b8,DAT_0007e610 + 0x7e5ba);
    }
    NET_CloseSocket();
  }
LAB_0007e5ec:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}

