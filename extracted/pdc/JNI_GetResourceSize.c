// JNI_GetResourceSize @ 0002c008

undefined8 JNI_GetResourceSize(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 unaff_r7;
  int iVar6;
  
  iVar1 = DAT_0002c0a0;
  piVar2 = *(int **)(DAT_0002c0a0 + 0x2c012);
  if (piVar2 == (int *)0x0) {
    __android_log_print(6,DAT_0002c0a4 + 0x2c020,DAT_0002c0a8 + 0x2c022,param_1,param_1,param_1,
                        param_3);
  }
  else {
    puVar5 = *(undefined4 **)(DAT_0002c0ac + 0x2c032);
    iVar6 = param_1;
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar5,0);
    param_1 = *(int *)(iVar1 + 0x2c016);
    if (param_1 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,param_1,DAT_0002c0b0 + 0x2c04e,DAT_0002c0b4 + 0x2c058);
      piVar2 = *(int **)(DAT_0002c0b8 + 0x2c060);
      *piVar2 = iVar3;
      if (iVar3 != 0) {
        uVar4 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,iVar6);
        unaff_r7 = (**(code **)(*(int *)*puVar5 + 0x204))
                             ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2c016),*piVar2,uVar4);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar4);
      }
      goto LAB_0002c09a;
    }
  }
  unaff_r7 = 0xffffffff;
LAB_0002c09a:
  return CONCAT44(param_1,unaff_r7);
}

