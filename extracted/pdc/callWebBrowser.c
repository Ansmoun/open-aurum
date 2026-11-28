// callWebBrowser @ 0002cef0

undefined8 callWebBrowser(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  
  iVar1 = DAT_0002cf68;
  piVar5 = *(int **)(DAT_0002cf68 + 0x2cefa);
  uVar3 = 0;
  if (piVar5 != (int *)0x0) {
    puVar6 = *(undefined4 **)(DAT_0002cf6c + 0x2cf08);
    uVar2 = param_1;
    (**(code **)(*piVar5 + 0x10))(piVar5,puVar6,0);
    iVar4 = *(int *)(iVar1 + 0x2cefe);
    uVar3 = 0;
    if (iVar4 != 0) {
      iVar4 = (**(code **)(*(int *)*puVar6 + 0x1c4))
                        ((int *)*puVar6,iVar4,DAT_0002cf70 + 0x2cf26,DAT_0002cf74 + 0x2cf28,param_1,
                         uVar2,param_3);
      piVar5 = *(int **)(DAT_0002cf78 + 0x2cf30);
      *piVar5 = iVar4;
      uVar3 = 0;
      if (iVar4 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar6 + 0x29c))((int *)*puVar6,uVar2);
        uVar3 = (**(code **)(*(int *)*puVar6 + 0x1d4))
                          ((int *)*puVar6,*(undefined4 *)(iVar1 + 0x2cefe),*piVar5,uVar2);
        (**(code **)(*(int *)*puVar6 + 0x5c))((int *)*puVar6,uVar2);
      }
    }
  }
  return CONCAT44(param_1,uVar3);
}

