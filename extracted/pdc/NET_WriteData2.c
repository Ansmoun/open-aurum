// NET_WriteData2 @ 0007e7f0

undefined4
NET_WriteData2(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  ssize_t sVar2;
  undefined4 uVar3;
  int *__buf;
  undefined8 uVar4;
  
  piVar1 = (int *)getNetworkP();
  uVar3 = 0;
  if (-1 < *piVar1) {
    __buf = piVar1 + 5;
    encodeDataWithKey(__buf,0x14,*(int *)((int)piVar1 + DAT_0007e864) + -0x14,param_1,param_4);
    sVar2 = send(*piVar1,__buf,0x400,0);
    if (0 < sVar2) {
      __android_log_print(6,DAT_0007e868 + 0x7e834,DAT_0007e86c + 0x7e836,sVar2);
      *(undefined1 *)(piVar1 + 1) = 1;
      uVar4 = getCurrentMilliseconds();
      *(undefined8 *)((int)piVar1 + DAT_0007e870) = uVar4;
      *(undefined1 *)((int)piVar1 + 5) = 3;
      *(undefined4 *)((int)piVar1 + DAT_0007e874) = 0;
      memset(__buf,0,0x400);
      uVar3 = 1;
    }
  }
  return uVar3;
}

