// initNetData @ 0007b3b8

undefined4 initNetData(void)

{
  void *__s;
  char *__dest;
  char *pcVar1;
  
  __s = (void *)getStartDataP();
  __dest = (char *)getMachineInfoP();
  memset(__s,0,0x8c);
  memset(__dest,0,0xb0);
  if (**(char **)(DAT_0007b480 + 0x7b3e0) == '\x01') {
    pcVar1 = (char *)(DAT_0007b484 + 0x7b3f2);
  }
  else if (**(char **)(DAT_0007b480 + 0x7b3e0) == '\x02') {
    pcVar1 = (char *)(DAT_0007b488 + 0x7b3f8);
  }
  else {
    pcVar1 = (char *)(DAT_0007b48c + 0x7b3fe);
  }
  strcpy(__dest,pcVar1);
  pcVar1 = (char *)getPhoneNumber2();
  if (pcVar1 != (char *)0x0) {
    strcpy(__dest + 0x10,pcVar1);
    free(pcVar1);
  }
  pcVar1 = (char *)getPhoneModel2();
  if (pcVar1 != (char *)0x0) {
    strcpy(__dest + 0x20,pcVar1);
    free(pcVar1);
  }
  pcVar1 = (char *)getDeviceID();
  if (pcVar1 != (char *)0x0) {
    strcpy(__dest + 0x40,pcVar1);
    free(pcVar1);
  }
  strcpy(__dest + 0x80,(char *)(DAT_0007b490 + 0x7b454));
  pcVar1 = (char *)getPlatformVersion();
  if (pcVar1 != (char *)0x0) {
    strcpy(__dest + 0x90,pcVar1);
    free(pcVar1);
  }
  strcpy(__dest + 0xa0,*(char **)(DAT_0007b494 + 0x7b478));
  return 1;
}

