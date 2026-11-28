// JNI_GetUTFTextWidth @ 0002b8d8

undefined4 JNI_GetUTFTextWidth(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 local_24;
  
  iVar1 = DAT_0002b978;
  piVar2 = *(int **)(DAT_0002b978 + 0x2b8e4);
  if (piVar2 == (int *)0x0) {
    __android_log_print(4,DAT_0002b97c + 0x2b8f4,DAT_0002b980 + 0x2b8f6,param_1);
  }
  else {
    puVar6 = *(undefined4 **)(DAT_0002b984 + 0x2b906);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar6,0);
    iVar5 = *(int *)(iVar1 + 0x2b8e8);
    if (iVar5 != 0) {
      iVar5 = (**(code **)(*(int *)*puVar6 + 0x1c4))
                        ((int *)*puVar6,iVar5,DAT_0002b988 + 0x2b920,DAT_0002b98c + 0x2b92a);
      piVar2 = *(int **)(DAT_0002b990 + 0x2b930);
      *piVar2 = iVar5;
      if (iVar5 == 0) {
        return local_24;
      }
      uVar3 = (**(code **)(*(int *)*puVar6 + 0x29c))((int *)*puVar6,param_1);
      uVar4 = (**(code **)(*(int *)*puVar6 + 0x204))
                        ((int *)*puVar6,*(undefined4 *)(iVar1 + 0x2b8e8),*piVar2,uVar3,param_2);
      (**(code **)(*(int *)*puVar6 + 0x5c))((int *)*puVar6,uVar3);
      return uVar4;
    }
  }
  return 0xffffffff;
}

