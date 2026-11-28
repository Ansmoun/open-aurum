// JNI_loadEffectSound @ 0002c5bc

undefined8 JNI_loadEffectSound(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  iVar1 = DAT_0002c618;
  piVar2 = *(int **)(DAT_0002c618 + 0x2c5c6);
  uVar5 = param_1;
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c61c + 0x2c5d4);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0);
    iVar3 = *(int *)(iVar1 + 0x2c5ca);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c620 + 0x2c5ee,DAT_0002c624 + 0x2c5f8,param_1,
                         uVar5,param_3);
      **(int **)(DAT_0002c628 + 0x2c600) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c5ca),iVar3,uVar5);
      }
    }
  }
  return CONCAT44(uVar5,param_1);
}

