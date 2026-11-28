// releaseAllParticleObjects @ 00077c28

void releaseAllParticleObjects(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = *(undefined4 **)(DAT_00077c6c + 0x77c38);
  puVar1 = (undefined4 *)(*(int *)(DAT_00077c68 + 0x77c34) + 0xc);
  puVar3 = (undefined4 *)(*(int *)(DAT_00077c68 + 0x77c34) + DAT_00077c70);
  do {
    *(undefined1 *)(puVar1 + 3) = 0;
    *puVar1 = 0xffffffff;
    puVar1 = puVar1 + 0x198;
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  } while (puVar1 != puVar3);
  **(undefined4 **)(DAT_00077c74 + 0x77c5c) = 0;
  **(undefined1 **)(DAT_00077c78 + 0x77c64) = 0;
  return;
}

