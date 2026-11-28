// setNetPopupDisConnect @ 0002d2e4

undefined8 setNetPopupDisConnect(void)

{
  int iVar1;
  char *__dest;
  
  iVar1 = DAT_0002d31c;
  setPopupNextStepType(0xd);
  __dest = *(char **)(iVar1 + 0x2d2f2);
  strcpy(__dest,(char *)(DAT_0002d320 + 0x2d2fa));
  setPopupInfo(0,0xffffffff,__dest,DAT_0002d324);
  **(undefined1 **)(DAT_0002d328 + 0x2d318) = 0;
  return 0x4ffffffff;
}

