// requestPurchase @ 0002c8c4

undefined4 requestPurchase(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar1 = DAT_0002c948;
  piVar4 = *(int **)(DAT_0002c948 + 0x2c8d0);
  uVar6 = 0;
  if (piVar4 != (int *)0x0) {
    puVar3 = *(undefined4 **)(DAT_0002c94c + 0x2c8e0);
    (**(code **)(*piVar4 + 0x10))(piVar4,puVar3,0);
    iVar5 = *(int *)(iVar1 + 0x2c8d4);
    uVar6 = 0;
    if (iVar5 != 0) {
      iVar5 = (**(code **)(*(int *)*puVar3 + 0x1c4))
                        ((int *)*puVar3,iVar5,DAT_0002c950 + 0x2c900,DAT_0002c954 + 0x2c904);
      uVar6 = 1;
      piVar4 = *(int **)(DAT_0002c958 + 0x2c90c);
      *piVar4 = iVar5;
      if (iVar5 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar3 + 0x29c))((int *)*puVar3,param_1);
        (**(code **)(*(int *)*puVar3 + 0x1c8))
                  ((int *)*puVar3,*(undefined4 *)(iVar1 + 0x2c8d4),*piVar4,uVar2,param_2);
        (**(code **)(*(int *)*puVar3 + 0x5c))((int *)*puVar3,uVar2);
      }
    }
  }
  return uVar6;
}

