// JNI_CreateSubImageByImage @ 0002b600

int * JNI_CreateSubImageByImage
                (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  iVar1 = DAT_0002b684;
  piVar4 = *(int **)(DAT_0002b684 + 0x2b60c);
  if (piVar4 != (int *)0x0) {
    puVar3 = *(undefined4 **)(DAT_0002b688 + 0x2b620);
    (**(code **)(*piVar4 + 0x10))(piVar4,puVar3,0);
    iVar2 = *(int *)(iVar1 + 0x2b610);
    if (iVar2 == 0) {
      piVar4 = (int *)0x0;
    }
    else {
      iVar2 = (**(code **)(*(int *)*puVar3 + 0x1c4))
                        ((int *)*puVar3,iVar2,DAT_0002b68c + 0x2b63e,DAT_0002b690 + 0x2b648);
      **(int **)(DAT_0002b694 + 0x2b652) = iVar2;
      if (iVar2 != 0) {
        piVar4 = (int *)(**(code **)(*(int *)*puVar3 + 0x1c8))
                                  ((int *)*puVar3,*(undefined4 *)(iVar1 + 0x2b610),iVar2,param_1,
                                   param_2,param_3,param_4,param_5);
      }
    }
  }
  return piVar4;
}

