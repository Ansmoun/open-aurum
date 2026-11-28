// JNI_GetPhoneNumber @ 0002ca40

undefined8 JNI_GetPhoneNumber(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  char *__src;
  size_t __n;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  int *__dest;
  
  iVar1 = DAT_0002caf8;
  __dest = *(int **)(DAT_0002caf8 + 0x2ca48);
  if (__dest != (int *)0x0) {
    puVar5 = *(undefined4 **)(DAT_0002cafc + 0x2ca56);
    (**(code **)(*__dest + 0x10))
              (__dest,puVar5,0,*(code **)(*__dest + 0x10),param_1,param_2,param_3);
    iVar4 = *(int *)(iVar1 + 0x2ca4c);
    if (iVar4 == 0) {
      __dest = (int *)0x0;
    }
    else {
      iVar4 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar4,DAT_0002cb00 + 0x2ca74,DAT_0002cb04 + 0x2ca7e);
      **(int **)(DAT_0002cb08 + 0x2ca88) = iVar4;
      if (iVar4 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar5 + 0x1c8))
                          ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2ca4c),iVar4);
        __src = (char *)(**(code **)(*(int *)*puVar5 + 0x2e0))((int *)*puVar5,uVar2,0);
        __n = (**(code **)(*(int *)*puVar5 + 0x2ac))((int *)*puVar5,uVar2);
        __dest = malloc(__n + 1);
        strncpy((char *)__dest,__src,__n);
        piVar3 = (int *)*puVar5;
        *(char *)((int)__dest + __n) = '\0';
        (**(code **)(*piVar3 + 0x300))(piVar3,uVar2,__src,2);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar2);
      }
    }
  }
  return CONCAT44(param_1,__dest);
}

