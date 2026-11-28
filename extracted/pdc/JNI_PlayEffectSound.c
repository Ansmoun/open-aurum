// JNI_PlayEffectSound @ 0002c62c

undefined8 JNI_PlayEffectSound(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  iVar1 = DAT_0002c688;
  piVar2 = *(int **)(DAT_0002c688 + 0x2c636);
  uVar5 = param_1;
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c68c + 0x2c644);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0);
    iVar3 = *(int *)(iVar1 + 0x2c63a);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c690 + 0x2c65e,DAT_0002c694 + 0x2c668,param_1,
                         uVar5,param_3);
      **(int **)(DAT_0002c698 + 0x2c670) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c63a),iVar3,uVar5);
      }
    }
  }
  return CONCAT44(uVar5,param_1);
}

