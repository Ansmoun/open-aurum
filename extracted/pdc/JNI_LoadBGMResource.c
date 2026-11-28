// JNI_LoadBGMResource @ 0002c398

undefined8 JNI_LoadBGMResource(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  iVar1 = DAT_0002c3f4;
  piVar2 = *(int **)(DAT_0002c3f4 + 0x2c3a2);
  uVar5 = param_1;
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c3f8 + 0x2c3b0);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0);
    iVar3 = *(int *)(iVar1 + 0x2c3a6);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c3fc + 0x2c3ca,DAT_0002c400 + 0x2c3d4,param_1,
                         uVar5,param_3);
      **(int **)(DAT_0002c404 + 0x2c3dc) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c3a6),iVar3,uVar5);
      }
    }
  }
  return CONCAT44(uVar5,param_1);
}

