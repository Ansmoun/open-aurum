// JNI_CreateBitmapImage @ 0002cbd8

int * JNI_CreateBitmapImage(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  iVar1 = DAT_0002cc4c;
  piVar4 = *(int **)(DAT_0002cc4c + 0x2cbe4);
  if (piVar4 != (int *)0x0) {
    puVar3 = *(undefined4 **)(DAT_0002cc50 + 0x2cbf4);
    (**(code **)(*piVar4 + 0x10))(piVar4,puVar3,0);
    iVar2 = *(int *)(iVar1 + 0x2cbe8);
    if (iVar2 == 0) {
      piVar4 = (int *)0x0;
    }
    else {
      iVar2 = (**(code **)(*(int *)*puVar3 + 0x1c4))
                        ((int *)*puVar3,iVar2,DAT_0002cc54 + 0x2cc12,DAT_0002cc58 + 0x2cc1c);
      **(int **)(DAT_0002cc5c + 0x2cc26) = iVar2;
      if (iVar2 != 0) {
        piVar4 = (int *)(**(code **)(*(int *)*puVar3 + 0x1c8))
                                  ((int *)*puVar3,*(undefined4 *)(iVar1 + 0x2cbe8),iVar2,param_1,
                                   param_2);
      }
    }
  }
  return piVar4;
}

