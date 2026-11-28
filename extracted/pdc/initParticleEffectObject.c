// initParticleEffectObject @ 00077a5c

void initParticleEffectObject(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  void *__s;
  undefined4 *puVar4;
  
  iVar3 = DAT_00077ab4 + 0x77a68;
  puVar2 = *(undefined4 **)(iVar3 + DAT_00077ab8);
  puVar1 = puVar2 + 0x25;
  do {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  } while (puVar2 != puVar1);
  __s = *(void **)(iVar3 + DAT_00077abc);
  memset(__s,0,0x9900);
  puVar2 = (undefined4 *)((int)__s + 0xc);
  puVar1 = *(undefined4 **)(iVar3 + DAT_00077ac0);
  puVar4 = (undefined4 *)((int)__s + DAT_00077ac4);
  do {
    *(undefined1 *)(puVar2 + 3) = 0;
    *puVar2 = 0xffffffff;
    puVar2 = puVar2 + 0x198;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  } while (puVar2 != puVar4);
  **(undefined4 **)(iVar3 + DAT_00077ac8) = 0;
  **(undefined1 **)(iVar3 + DAT_00077acc) = 0;
  return;
}

