// JNI_CreateUTFTextImage @ 0002b748

int JNI_CreateUTFTextImage(undefined4 param_1,uint param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  
  iVar1 = DAT_0002b7ec;
  piVar4 = *(int **)(DAT_0002b7ec + 0x2b754);
  if (piVar4 == (int *)0x0) {
    __android_log_print(4,DAT_0002b7f0 + 0x2b766,DAT_0002b7f4 + 0x2b768,param_1);
    iVar6 = 0;
  }
  else {
    puVar5 = *(undefined4 **)(DAT_0002b7f8 + 0x2b77a);
    (**(code **)(*piVar4 + 0x10))(piVar4,puVar5,0);
    iVar6 = *(int *)(iVar1 + 0x2b758);
    if (iVar6 != 0) {
      iVar2 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar6,DAT_0002b7fc + 0x2b79a,DAT_0002b800 + 0x2b79c);
      piVar4 = *(int **)(DAT_0002b804 + 0x2b7a4);
      *piVar4 = iVar2;
      if (iVar2 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,param_1);
        iVar6 = (**(code **)(*(int *)*puVar5 + 0x1c8))
                          ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2b758),*piVar4,uVar3,
                           param_2 | 0xff000000,param_3);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
      }
    }
  }
  return iVar6;
}

