// getCurrentMilliseconds @ 0007c050

longlong getCurrentMilliseconds(int param_1,__suseconds_t param_2,undefined4 param_3)

{
  int iVar1;
  longlong lVar2;
  timeval local_18;
  undefined4 uStack_10;
  
  local_18.tv_sec = param_1;
  local_18.tv_usec = param_2;
  uStack_10 = param_3;
  gettimeofday(&local_18,(__timezone_ptr_t)0x0);
  lVar2 = __muldi3(local_18.tv_sec,local_18.tv_sec >> 0x1f,DAT_0007c088,DAT_0007c08c);
  iVar1 = __divsi3(local_18.tv_usec,1000);
  return lVar2 + iVar1;
}

