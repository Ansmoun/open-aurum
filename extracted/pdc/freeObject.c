// freeObject @ 00057330

void freeObject(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = *(int *)(DAT_0005735c + 0x5733a);
  do {
    if (*(int *)(iVar2 * 0x10 + iVar1 + 4) != 0) {
      freeImageGameObject();
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 0x91);
  **(undefined4 **)(DAT_00057360 + 0x57356) = 0;
  return;
}

