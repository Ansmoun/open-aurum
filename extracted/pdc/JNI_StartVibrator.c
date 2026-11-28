// JNI_StartVibrator @ 0002c968

undefined8 JNI_StartVibrator(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  iVar1 = DAT_0002c9c4;
  piVar2 = *(int **)(DAT_0002c9c4 + 0x2c972);
  uVar5 = param_1;
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c9c8 + 0x2c980);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0);
    iVar3 = *(int *)(iVar1 + 0x2c976);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c9cc + 0x2c99a,DAT_0002c9d0 + 0x2c9a4,param_1,
                         uVar5,param_3);
      **(int **)(DAT_0002c9d4 + 0x2c9ac) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c976),iVar3,uVar5);
      }
    }
  }
  return CONCAT44(uVar5,param_1);
}

