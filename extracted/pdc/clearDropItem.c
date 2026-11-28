// clearDropItem @ 0005e038

void clearDropItem(void)

{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = *(int *)(DAT_0005e06c + 0x5e044);
  do {
    puVar1 = (undefined2 *)(iVar3 + iVar2);
    *puVar1 = 0xffff;
    if (-1 < *(int *)(puVar1 + 0xe)) {
      freeParticleObjectUsingIndex();
      *(undefined4 *)(puVar1 + 0xe) = 0xffffffff;
    }
    iVar3 = iVar3 + 0x54;
  } while (iVar3 != DAT_0005e070);
  **(undefined1 **)(DAT_0005e074 + 0x5e066) = 0;
  return;
}

