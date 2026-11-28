// JNI_CreateUTFMultiTextImage @ 0002b808

int JNI_CreateUTFMultiTextImage
              (undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4,
              undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  
  iVar1 = DAT_0002b8bc;
  piVar4 = *(int **)(DAT_0002b8bc + 0x2b814);
  if (piVar4 == (int *)0x0) {
    __android_log_print(4,DAT_0002b8c0 + 0x2b828,DAT_0002b8c4 + 0x2b82a,param_1);
    iVar6 = 0;
  }
  else {
    puVar5 = *(undefined4 **)(DAT_0002b8c8 + 0x2b83c);
    (**(code **)(*piVar4 + 0x10))(piVar4,puVar5,0);
    iVar6 = *(int *)(iVar1 + 0x2b818);
    if (iVar6 != 0) {
      iVar2 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar6,DAT_0002b8cc + 0x2b85c,DAT_0002b8d0 + 0x2b85e);
      piVar4 = *(int **)(DAT_0002b8d4 + 0x2b866);
      *piVar4 = iVar2;
      if (iVar2 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,param_1);
        iVar6 = (**(code **)(*(int *)*puVar5 + 0x1c8))
                          ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2b818),*piVar4,uVar3,
                           param_2 | 0xff000000,param_3,param_4,param_5,param_6);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
      }
    }
  }
  return iVar6;
}

