// JNI_LoadData @ 0002c190

void JNI_LoadData(undefined4 param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  void *__src;
  size_t __n;
  int iVar4;
  undefined4 *puVar5;
  undefined4 unaff_r7;
  
  iVar1 = DAT_0002c258;
  piVar2 = *(int **)(DAT_0002c258 + 0x2c19c);
  if (piVar2 != (int *)0x0) {
    puVar5 = *(undefined4 **)(DAT_0002c25c + 0x2c1ac);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar5,0);
    iVar4 = *(int *)(iVar1 + 0x2c1a0);
    if (iVar4 != 0) {
      iVar4 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar4,DAT_0002c260 + 0x2c1c8,DAT_0002c264 + 0x2c1d2);
      piVar2 = *(int **)(DAT_0002c268 + 0x2c1da);
      *piVar2 = iVar4;
      if (iVar4 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,param_1);
        unaff_r7 = (**(code **)(*(int *)*puVar5 + 0x1c8))
                             ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2c1a0),*piVar2,uVar3);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
      }
      __src = (void *)(**(code **)(*(int *)*puVar5 + 0x2e0))((int *)*puVar5,unaff_r7,0);
      __n = (**(code **)(*(int *)*puVar5 + 0x2ac))((int *)*puVar5,unaff_r7);
      memcpy(param_2,__src,__n);
      (**(code **)(*(int *)*puVar5 + 0x300))((int *)*puVar5,unaff_r7,__src,2);
      (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,unaff_r7);
    }
  }
  return;
}

