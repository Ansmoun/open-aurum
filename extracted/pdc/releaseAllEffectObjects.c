// releaseAllEffectObjects @ 00076b80

void releaseAllEffectObjects(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar3 = 0;
  puVar4 = *(undefined4 **)(DAT_00076bbc + 0x76b8c);
  iVar2 = *(int *)(DAT_00076bc0 + 0x76b8e);
  do {
    iVar1 = iVar3 + iVar2;
    iVar3 = iVar3 + 0x2c;
    *(undefined4 *)(iVar1 + 8) = 0xffffffff;
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  } while (iVar3 != 0x580);
  **(undefined4 **)(DAT_00076bc4 + 0x76bae) = 0;
  **(undefined1 **)(DAT_00076bc8 + 0x76bb6) = 0;
  return;
}

