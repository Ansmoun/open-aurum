// setSecurityKey @ 0002c778

void setSecurityKey(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 in_r3;
  undefined4 *puVar4;
  int *piVar5;
  
  iVar1 = DAT_0002c804;
  piVar5 = (int *)(DAT_0002c804 + 0x2c78a);
  __android_log_print(6,DAT_0002c7fc + 0x2c784,DAT_0002c800 + 0x2c786,in_r3,in_r3);
  piVar5 = (int *)*piVar5;
  if (piVar5 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c808 + 0x2c79c);
    (**(code **)(*piVar5 + 0x10))(piVar5,puVar4,0);
    iVar3 = *(int *)(iVar1 + 0x2c78e);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c80c + 0x2c7ba,DAT_0002c810 + 0x2c7bc);
      piVar5 = *(int **)(DAT_0002c814 + 0x2c7c2);
      *piVar5 = iVar3;
      if (iVar3 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar4 + 0x29c))((int *)*puVar4,DAT_0002c818 + 0x2c7d6);
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c78e),*piVar5,uVar2);
        (**(code **)(*(int *)*puVar4 + 0x5c))((int *)*puVar4,uVar2);
      }
    }
  }
  return;
}

