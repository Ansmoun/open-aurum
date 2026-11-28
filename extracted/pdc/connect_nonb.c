// connect_nonb @ 0007e424

/* connect_nonb(int, sockaddr const*, int, int) */

undefined4 connect_nonb(int param_1,sockaddr *param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  timeval *__timeout;
  int local_128 [2];
  timeval local_120;
  fd_set fStack_118;
  fd_set fStack_98;
  
  uVar1 = fcntl(param_1,3,0);
  fcntl(param_1,4,uVar1 | 0x800);
  local_128[0] = 0;
  iVar2 = connect(param_1,param_2,param_3);
  if (iVar2 < 0) {
    piVar3 = (int *)__errno();
    if (*piVar3 != 0x73) {
      return 0xffffffff;
    }
LAB_0007e46a:
    memset(&fStack_118,0,0x80);
    iVar2 = param_1 >> 5;
    uVar5 = 1 << (param_1 & 0x1fU);
    fStack_118.fds_bits[iVar2] = uVar5;
    memcpy(&fStack_98,&fStack_118,0x80);
    local_120.tv_usec = 0;
    __timeout = (timeval *)0x0;
    if (param_4 != 0) {
      __timeout = &local_120;
    }
    local_120.tv_sec = param_4;
    iVar4 = select(param_1 + 1,&fStack_118,&fStack_98,(fd_set *)0x0,__timeout);
    if (iVar4 == 0) {
      piVar3 = (int *)__errno();
      local_128[0] = 0x6e;
      goto LAB_0007e4fe;
    }
    if (((fStack_118.fds_bits[iVar2] & uVar5) == 0) && ((fStack_98.fds_bits[iVar2] & uVar5) == 0))
    goto LAB_0007e4e8;
    local_128[1] = 4;
    iVar2 = getsockopt(param_1,1,4,local_128,(socklen_t *)(local_128 + 1));
    if (iVar2 < 0) {
      return 0xffffffff;
    }
  }
  else {
    if (iVar2 != 0) goto LAB_0007e46a;
LAB_0007e4e8:
    fcntl(param_1,4,uVar1);
  }
  if (local_128[0] == 0) {
    return 0;
  }
  piVar3 = (int *)__errno();
LAB_0007e4fe:
  *piVar3 = local_128[0];
  return 0xffffffff;
}

