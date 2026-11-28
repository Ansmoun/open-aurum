// JNI_StartBGMSound @ 0002c470

undefined8 JNI_StartBGMSound(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  iVar1 = DAT_0002c4cc;
  piVar2 = *(int **)(DAT_0002c4cc + 0x2c47a);
  uVar5 = param_1;
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c4d0 + 0x2c488);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0);
    iVar3 = *(int *)(iVar1 + 0x2c47e);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c4d4 + 0x2c4a2,DAT_0002c4d8 + 0x2c4ac,param_1,
                         uVar5,param_3);
      **(int **)(DAT_0002c4dc + 0x2c4b4) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c47e),iVar3,uVar5);
      }
    }
  }
  return CONCAT44(uVar5,param_1);
}

