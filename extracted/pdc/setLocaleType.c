// setLocaleType @ 0002cdb8

void setLocaleType(void)

{
  char *__s1;
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  
  __s1 = (char *)getLanguageCode();
  iVar2 = DAT_0002ce14;
  iVar1 = strcmp(__s1,(char *)(DAT_0002ce10 + 0x2cdc8));
  puVar4 = *(undefined1 **)(iVar2 + 0x2cdce);
  if ((iVar1 == 0) || (iVar2 = strcmp(__s1,(char *)(DAT_0002ce18 + 0x2cdda)), iVar2 == 0)) {
    uVar3 = 1;
  }
  else {
    iVar2 = strcmp(__s1,(char *)(DAT_0002ce1c + 0x2cdec));
    if (iVar2 != 0) {
      iVar2 = strcmp(__s1,(char *)(DAT_0002ce20 + 0x2cdfa));
      uVar3 = 0;
      if (iVar2 != 0) goto LAB_0002ce04;
    }
    uVar3 = 2;
  }
LAB_0002ce04:
  *puVar4 = uVar3;
  free(__s1);
  return;
}

