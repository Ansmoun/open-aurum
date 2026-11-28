// JNI_GetResourceData @ 0002bf04

size_t JNI_GetResourceData(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  void *__src;
  size_t __size;
  void *__dest;
  int iVar4;
  undefined4 *puVar5;
  undefined4 local_20;
  
  iVar1 = DAT_0002bfec;
  piVar2 = *(int **)(DAT_0002bfec + 0x2bf10);
  if (piVar2 == (int *)0x0) {
    __android_log_print(6,DAT_0002bff0 + 180000,DAT_0002bff4 + 0x2bf22,param_1);
  }
  else {
    puVar5 = *(undefined4 **)(DAT_0002bff8 + 0x2bf32);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar5,0);
    iVar4 = *(int *)(iVar1 + 0x2bf14);
    if (iVar4 != 0) {
      iVar4 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar4,DAT_0002bffc + 0x2bf4c,DAT_0002c000 + 0x2bf56);
      piVar2 = *(int **)(DAT_0002c004 + 0x2bf5c);
      *piVar2 = iVar4;
      if (iVar4 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,param_1);
        local_20 = (**(code **)(*(int *)*puVar5 + 0x1c8))
                             ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2bf14),*piVar2,uVar3);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
      }
      __src = (void *)(**(code **)(*(int *)*puVar5 + 0x2e0))((int *)*puVar5,local_20,0);
      __size = (**(code **)(*(int *)*puVar5 + 0x2ac))((int *)*puVar5,local_20);
      __dest = malloc(__size);
      *param_2 = __dest;
      memcpy(__dest,__src,__size);
      (**(code **)(*(int *)*puVar5 + 0x300))((int *)*puVar5,local_20,__src,2);
      (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,local_20);
      return __size;
    }
  }
  return 0xffffffff;
}

