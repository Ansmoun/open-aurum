// NET_ReadData2 @ 0007e8ac

undefined4 NET_ReadData2(undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  size_t __n;
  uint uVar6;
  int iVar7;
  void *__buf;
  undefined8 uVar8;
  undefined4 local_1c [2];
  
  piVar3 = (int *)getNetworkP();
  local_1c[0] = 8;
  uVar4 = 0;
  if (-1 < *piVar3) {
    uVar8 = getCurrentMilliseconds();
    uVar6 = *(uint *)((int)piVar3 + DAT_0007e964);
    uVar1 = (int)((ulonglong)uVar8 >> 0x20) - ((uint *)((int)piVar3 + DAT_0007e964))[1];
    uVar2 = (uint)((uint)uVar8 < uVar6);
    if (((int)(uVar1 - uVar2) < 1) && ((uVar1 != uVar2 || ((uint)uVar8 - uVar6 <= DAT_0007e968)))) {
      __buf = (void *)((int)piVar3 + DAT_0007e978);
      __n = recv(*piVar3,__buf,0x400,0x100);
      if (0 < (int)__n) {
        __android_log_print(6,DAT_0007e96c + 0x7e8ec,DAT_0007e970 + 0x7e8ee,__n);
        iVar5 = getNetworkP();
        memcpy((void *)(iVar5 + 0x418),__buf,__n);
        iVar7 = __n + *(int *)(iVar5 + DAT_0007e974);
        *(int *)(iVar5 + DAT_0007e974) = iVar7;
        if (iVar7 == 0x400) {
          uVar4 = byteToInt(piVar3 + 0x106,local_1c);
          decodeDataWithKey(piVar3 + 0x106,0x14,uVar4,param_1);
          *(undefined1 *)(piVar3 + 1) = 0;
        }
        uVar8 = getCurrentMilliseconds();
        *(undefined8 *)((int)piVar3 + DAT_0007e964) = uVar8;
      }
      uVar4 = 1;
    }
    else {
      uVar4 = 0;
    }
  }
  return uVar4;
}

