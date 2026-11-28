// initSkillObject @ 0007b838

void initSkillObject(void)

{
  size_t sVar1;
  size_t sVar2;
  undefined4 *puVar3;
  void *__s;
  
  __s = *(void **)(DAT_0007b878 + 0x7b844);
  memset(__s,0,DAT_0007b87c);
  sVar1 = DAT_0007b87c;
  sVar2 = 0;
  puVar3 = *(undefined4 **)(DAT_0007b880 + 0x7b858);
  do {
    *(undefined4 *)((int)__s + sVar2) = 0xffffffff;
    sVar2 = sVar2 + 0x5c;
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  } while (sVar2 != sVar1);
  **(undefined4 **)(DAT_0007b884 + 0x7b86c) = 0;
  **(undefined1 **)(DAT_0007b888 + 0x7b874) = 0;
  return;
}

