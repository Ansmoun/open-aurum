// initEffectObject @ 00077ad0

void initEffectObject(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  void *__s;
  
  iVar5 = DAT_00077b34 + 0x77adc;
  puVar2 = *(undefined4 **)(iVar5 + DAT_00077b38);
  puVar1 = puVar2 + 0x18e;
  do {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  } while (puVar2 != puVar1);
  __s = *(void **)(iVar5 + DAT_00077b3c);
  memset(__s,0,0x580);
  puVar1 = *(undefined4 **)(iVar5 + DAT_00077b40);
  iVar3 = 0;
  do {
    iVar4 = iVar3 + 0x2c;
    *(undefined4 *)((int)__s + iVar3 + 8) = 0xffffffff;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
    iVar3 = iVar4;
  } while (iVar4 != 0x580);
  **(undefined4 **)(iVar5 + DAT_00077b44) = 0;
  **(undefined1 **)(iVar5 + DAT_00077b48) = 0;
  memset(*(void **)(iVar5 + DAT_00077b4c),0,0x18);
  initParticleEffectObject();
  return;
}

