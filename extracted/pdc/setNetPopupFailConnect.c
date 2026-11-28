// setNetPopupFailConnect @ 0002d29c

undefined8 setNetPopupFailConnect(void)

{
  int iVar1;
  char *__dest;
  
  iVar1 = DAT_0002d2d4;
  setPopupNextStepType(0xc);
  __dest = *(char **)(iVar1 + 0x2d2aa);
  strcpy(__dest,(char *)(DAT_0002d2d8 + 0x2d2b2));
  setPopupInfo(0,0xffffffff,__dest,DAT_0002d2dc);
  **(undefined1 **)(DAT_0002d2e0 + 0x2d2d0) = 0;
  return 0x4ffffffff;
}

