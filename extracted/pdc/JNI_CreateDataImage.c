// JNI_CreateDataImage @ 0002b698

int * JNI_CreateDataImage(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *local_28;
  
  iVar1 = DAT_0002b734;
  local_28 = *(int **)(DAT_0002b734 + 0x2b6a4);
  if (local_28 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002b738 + 0x2b6b6);
    (**(code **)(*local_28 + 0x10))(local_28,puVar4,0);
    iVar3 = *(int *)(iVar1 + 0x2b6a8);
    if (iVar3 == 0) {
      local_28 = (int *)0x0;
    }
    else {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002b73c + 0x2b6d6,DAT_0002b740 + 0x2b6d8);
      piVar5 = *(int **)(DAT_0002b744 + 0x2b6de);
      *piVar5 = iVar3;
      if (iVar3 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar4 + 0x2c0))((int *)*puVar4,param_2);
        (**(code **)(*(int *)*puVar4 + 0x340))((int *)*puVar4,uVar2,0,param_2,param_1);
        local_28 = (int *)(**(code **)(*(int *)*puVar4 + 0x1c8))
                                    ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2b6a8),*piVar5,uVar2);
        (**(code **)(*(int *)*puVar4 + 0x5c))((int *)*puVar4,uVar2);
      }
    }
  }
  return local_28;
}

