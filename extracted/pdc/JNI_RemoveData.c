// JNI_RemoveData @ 0002c26c

undefined8 JNI_RemoveData(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piVar6;
  int iVar7;
  
  iVar1 = DAT_0002c2f0;
  piVar6 = *(int **)(DAT_0002c2f0 + 0x2c276);
  if (piVar6 != (int *)0x0) {
    puVar5 = *(undefined4 **)(DAT_0002c2f4 + 0x2c284);
    iVar7 = param_1;
    (**(code **)(*piVar6 + 0x10))(piVar6,puVar5,0);
    param_1 = *(int *)(iVar1 + 0x2c27a);
    if (param_1 == 0) {
      piVar6 = (int *)0x0;
    }
    else {
      iVar2 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,param_1,DAT_0002c2f8 + 0x2c2a2,DAT_0002c2fc + 0x2c2ac,
                         param_1,iVar7,param_3);
      piVar4 = *(int **)(DAT_0002c300 + 0x2c2b4);
      *piVar4 = iVar2;
      if (iVar2 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,iVar7);
        piVar6 = (int *)(**(code **)(*(int *)*puVar5 + 0x1d4))
                                  ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2c27a),*piVar4,uVar3);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
      }
    }
  }
  return CONCAT44(param_1,piVar6);
}

