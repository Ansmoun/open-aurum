// JNI_SaveData @ 0002c0bc

undefined4 JNI_SaveData(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int *piVar6;
  int iVar7;
  
  iVar1 = DAT_0002c17c;
  piVar6 = *(int **)(DAT_0002c17c + 0x2c0c8);
  uVar4 = 0;
  if (piVar6 != (int *)0x0) {
    puVar5 = *(undefined4 **)(DAT_0002c180 + 0x2c0dc);
    (**(code **)(*piVar6 + 0x10))(piVar6,puVar5,0);
    iVar7 = *(int *)(iVar1 + 0x2c0cc);
    uVar4 = 0;
    if (iVar7 != 0) {
      iVar7 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar7,DAT_0002c184 + 0x2c0fc,DAT_0002c188 + 0x2c100);
      piVar6 = *(int **)(DAT_0002c18c + 0x2c108);
      *piVar6 = iVar7;
      uVar4 = 0;
      if (iVar7 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,param_1);
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x2c0))((int *)*puVar5,param_3);
        (**(code **)(*(int *)*puVar5 + 0x340))((int *)*puVar5,uVar3,0,param_3,param_2);
        uVar4 = (**(code **)(*(int *)*puVar5 + 0x1d4))
                          ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2c0cc),*piVar6,uVar2,uVar3,
                           param_3);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar2);
      }
    }
  }
  return uVar4;
}

