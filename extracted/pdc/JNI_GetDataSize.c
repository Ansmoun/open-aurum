// JNI_GetDataSize @ 0002c304

undefined8 JNI_GetDataSize(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  
  iVar1 = DAT_0002c384;
  piVar2 = *(int **)(DAT_0002c384 + 0x2c30e);
  if (piVar2 != (int *)0x0) {
    puVar6 = *(undefined4 **)(DAT_0002c388 + 0x2c31c);
    uVar3 = param_1;
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar6,0);
    iVar5 = *(int *)(iVar1 + 0x2c312);
    if (iVar5 != 0) {
      iVar5 = (**(code **)(*(int *)*puVar6 + 0x1c4))
                        ((int *)*puVar6,iVar5,DAT_0002c38c + 0x2c33a,DAT_0002c390 + 0x2c33c,param_1,
                         uVar3,param_3);
      piVar2 = *(int **)(DAT_0002c394 + 0x2c344);
      *piVar2 = iVar5;
      uVar4 = 0;
      if (iVar5 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar6 + 0x29c))((int *)*puVar6,uVar3);
        uVar4 = (**(code **)(*(int *)*puVar6 + 0x204))
                          ((int *)*puVar6,*(undefined4 *)(iVar1 + 0x2c312),*piVar2,uVar3);
        (**(code **)(*(int *)*puVar6 + 0x5c))((int *)*puVar6,uVar3);
      }
      goto LAB_0002c37e;
    }
  }
  uVar4 = 0xffffffff;
LAB_0002c37e:
  return CONCAT44(param_1,uVar4);
}

