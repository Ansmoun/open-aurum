// JNI_GetUTFMultiTextHeight @ 0002b994

undefined4
JNI_GetUTFMultiTextHeight
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 local_2c;
  
  iVar1 = DAT_0002ba40;
  piVar2 = *(int **)(DAT_0002ba40 + 0x2b9a0);
  if (piVar2 == (int *)0x0) {
    __android_log_print(4,DAT_0002ba44 + 0x2b9b4,DAT_0002ba48 + 0x2b9b6,param_1);
  }
  else {
    puVar6 = *(undefined4 **)(DAT_0002ba4c + 0x2b9c6);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar6,0);
    iVar5 = *(int *)(iVar1 + 0x2b9a4);
    if (iVar5 != 0) {
      iVar5 = (**(code **)(*(int *)*puVar6 + 0x1c4))
                        ((int *)*puVar6,iVar5,DAT_0002ba50 + 0x2b9e0,DAT_0002ba54 + 0x2b9ea);
      piVar2 = *(int **)(DAT_0002ba58 + 0x2b9f0);
      *piVar2 = iVar5;
      if (iVar5 == 0) {
        return local_2c;
      }
      uVar3 = (**(code **)(*(int *)*puVar6 + 0x29c))((int *)*puVar6,param_1);
      uVar4 = (**(code **)(*(int *)*puVar6 + 0x204))
                        ((int *)*puVar6,*(undefined4 *)(iVar1 + 0x2b9a4),*piVar2,uVar3,param_2,
                         param_3,param_4);
      (**(code **)(*(int *)*puVar6 + 0x5c))((int *)*puVar6,uVar3);
      return uVar4;
    }
  }
  return 0xffffffff;
}

