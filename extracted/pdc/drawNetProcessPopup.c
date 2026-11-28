// drawNetProcessPopup @ 0002d1c8

void drawNetProcessPopup(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  char *__src;
  char *__dest;
  int iVar4;
  int iVar5;
  longlong lVar6;
  
  iVar2 = getNetworkStruct();
  cVar1 = *(char *)(iVar2 + 1);
  iVar2 = DAT_0002d274 + 0x2d1d8;
  __dest = *(char **)(iVar2 + DAT_0002d278);
  if (cVar1 == '\x01') {
    __src = (char *)(DAT_0002d27c + 0x2d1f0);
  }
  else {
    if ((cVar1 < '\x01') || ('\x03' < cVar1)) {
      strcpy(__dest,(char *)(DAT_0002d288 + 0x2d21a));
      goto LAB_0002d21c;
    }
    __src = (char *)(DAT_0002d280 + 0x2d1f6);
  }
  strcpy(__dest,__src);
  lVar6 = getDeadServerTime();
  if ((0xffffffff < lVar6) ||
     (((int)((ulonglong)lVar6 >> 0x20) == 0 && (DAT_0002d284 < (uint)lVar6)))) {
    NET_CloseSocket1(0);
  }
LAB_0002d21c:
  cVar1 = getPopupNextStepType();
  if ((byte)(cVar1 - 0xeU) < 2) {
    drawProcessingPopup(__dest,0);
    if (0 < **(int **)(iVar2 + DAT_0002d28c)) {
      iVar4 = **(int **)(iVar2 + DAT_0002d290);
      iVar5 = **(int **)(iVar2 + DAT_0002d294);
      uVar3 = __divsi3(**(int **)(iVar2 + DAT_0002d298) * 0x4c);
      drawGage(iVar4 + -0x28,iVar5 + 0x19,0x50,uVar3);
    }
  }
  else {
    drawProcessingPopup(__dest,1);
  }
  return;
}

