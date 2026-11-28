// setSimpleInfo @ 0005bf24

void setSimpleInfo(char *param_1)

{
  char *__dest;
  
  __dest = *(char **)(DAT_0005bf3c + 0x5bf2e);
  strcpy(__dest,param_1);
  __dest[0x40] = '#';
  __dest[0x41] = '\0';
  __dest[0x42] = '\0';
  __dest[0x43] = '\0';
  return;
}

