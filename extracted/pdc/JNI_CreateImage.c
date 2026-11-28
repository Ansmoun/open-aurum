// JNI_CreateImage @ 0002b490

undefined8 JNI_CreateImage(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  
  iVar1 = DAT_0002b520;
  piVar4 = *(int **)(DAT_0002b520 + 0x2b49a);
  if (piVar4 == (int *)0x0) {
    __android_log_print(6,DAT_0002b524 + 0x2b4a8,DAT_0002b528 + 0x2b4aa,param_1,param_1,param_1,
                        param_3);
    iVar6 = 0;
  }
  else {
    puVar5 = *(undefined4 **)(DAT_0002b52c + 0x2b4bc);
    uVar3 = param_1;
    (**(code **)(*piVar4 + 0x10))(piVar4,puVar5,0);
    iVar6 = *(int *)(iVar1 + 0x2b49e);
    if (iVar6 != 0) {
      iVar2 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar6,DAT_0002b530 + 0x2b4dc,DAT_0002b534 + 0x2b4de);
      piVar4 = *(int **)(DAT_0002b538 + 0x2b4e6);
      *piVar4 = iVar2;
      if (iVar2 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,uVar3);
        iVar6 = (**(code **)(*(int *)*puVar5 + 0x1c8))
                          ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2b49e),*piVar4,uVar3);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
      }
    }
  }
  return CONCAT44(param_1,iVar6);
}

