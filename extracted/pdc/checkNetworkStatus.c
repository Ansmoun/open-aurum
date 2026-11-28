// checkNetworkStatus @ 0002c704

undefined4 checkNetworkStatus(void)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 in_r3;
  undefined4 *puVar5;
  
  iVar1 = DAT_0002c764;
  piVar2 = *(int **)(DAT_0002c764 + 0x2c70c);
  if (piVar2 != (int *)0x0) {
    puVar5 = *(undefined4 **)(DAT_0002c768 + 0x2c71a);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar5,0,*(code **)(*piVar2 + 0x10),in_r3);
    iVar4 = *(int *)(iVar1 + 0x2c710);
    if (iVar4 != 0) {
      iVar4 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar4,DAT_0002c76c + 0x2c736,DAT_0002c770 + 0x2c738);
      **(int **)(DAT_0002c774 + 0x2c742) = iVar4;
      if (iVar4 == 0) {
        return 0;
      }
      uVar3 = (**(code **)(*(int *)*puVar5 + 0x204))
                        ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2c710));
      return uVar3;
    }
  }
  return 0xffffffff;
}

