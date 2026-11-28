// createPackageItemStruct @ 0002fb48

void createPackageItemStruct(void)

{
  void *pvVar1;
  
  freePackageItemStruct();
  pvVar1 = malloc(0x5a0);
  **(undefined4 **)(DAT_0002fb60 + 0x2fb5c) = pvVar1;
  return;
}

