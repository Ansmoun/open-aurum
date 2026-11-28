// callWebView @ 0002ce58

undefined4 callWebView(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  
  iVar1 = DAT_0002cedc;
  piVar5 = *(int **)(DAT_0002cedc + 0x2ce64);
  uVar3 = 0;
  if (piVar5 != (int *)0x0) {
    puVar6 = *(undefined4 **)(DAT_0002cee0 + 0x2ce74);
    (**(code **)(*piVar5 + 0x10))(piVar5,puVar6,0);
    iVar4 = *(int *)(iVar1 + 0x2ce68);
    uVar3 = 0;
    if (iVar4 != 0) {
      iVar4 = (**(code **)(*(int *)*puVar6 + 0x1c4))
                        ((int *)*puVar6,iVar4,DAT_0002cee4 + 0x2ce92,DAT_0002cee8 + 0x2ce94);
      piVar5 = *(int **)(DAT_0002ceec + 0x2ce9c);
      *piVar5 = iVar4;
      uVar3 = 0;
      if (iVar4 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar6 + 0x29c))((int *)*puVar6,param_2);
        uVar3 = (**(code **)(*(int *)*puVar6 + 0x1d4))
                          ((int *)*puVar6,*(undefined4 *)(iVar1 + 0x2ce68),*piVar5,param_1,uVar2);
        (**(code **)(*(int *)*puVar6 + 0x5c))((int *)*puVar6,uVar2);
      }
    }
  }
  return uVar3;
}

