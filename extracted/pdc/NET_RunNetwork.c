// NET_RunNetwork @ 0007b2dc

/* WARNING: Removing unreachable block (ram,0x0007b314) */
/* WARNING: Removing unreachable block (ram,0x0007b384) */
/* WARNING: Removing unreachable block (ram,0x0007b33a) */

undefined8 NET_RunNetwork(undefined4 param_1)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  
  lVar6 = getNetDelayTime();
  lVar7 = getNetNoTouchTime();
  iVar3 = (int)((ulonglong)lVar7 >> 0x20);
  uVar2 = (uint)lVar7;
  lVar8 = getNetEmptyPacketSendTime();
  iVar4 = (int)((ulonglong)lVar8 >> 0x20);
  cVar1 = **(char **)(DAT_0007b390 + 0x7b2f8);
  if (cVar1 == '\x01') {
    if (lVar6 < 0x65) goto LAB_0007b38c;
    if ((lVar7 < 0x100000000) && ((iVar3 != 0 || (uVar2 <= DAT_0007b394)))) {
      if ((0xffffffff < lVar8) || ((iVar4 == 0 && (DAT_0007b398 < (uint)lVar8)))) {
        pcVar5 = *(char **)(DAT_0007b390 + 0x7b2f8) + 0x10;
        UTIL_IntToByte(DAT_0007b39c,pcVar5,0);
        UTIL_IntToByte(DAT_0007b39c,pcVar5,4);
LAB_0007b378:
        setNetEmptyPacketSendTime();
        goto LAB_0007b38c;
      }
    }
    else {
LAB_0007b34c:
      NET_CloseSocket1(0);
    }
  }
  else if (cVar1 == '\x02') {
    if (lVar6 < 0x65) goto LAB_0007b38c;
  }
  else {
    if ((cVar1 != '\0') || (lVar6 < 0x65)) goto LAB_0007b38c;
    if ((0xffffffff < lVar7) || ((iVar3 == 0 && (DAT_0007b394 < uVar2)))) goto LAB_0007b34c;
    if ((0xffffffff < lVar8) || ((iVar4 == 0 && (DAT_0007b398 < (uint)lVar8)))) goto LAB_0007b378;
  }
  setNetDelayTime();
LAB_0007b38c:
  return CONCAT44(uVar2,param_1);
}

