// JNI_CreateSubImage @ 0002b53c

int JNI_CreateSubImage(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                      undefined4 param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  
  iVar1 = DAT_0002b5e4;
  piVar4 = *(int **)(DAT_0002b5e4 + 0x2b548);
  if (piVar4 == (int *)0x0) {
    __android_log_print(6,DAT_0002b5e8 + 0x2b55c,DAT_0002b5ec + 0x2b55e,param_1);
    iVar6 = 0;
  }
  else {
    puVar5 = *(undefined4 **)(DAT_0002b5f0 + 0x2b570);
    (**(code **)(*piVar4 + 0x10))(piVar4,puVar5,0);
    iVar6 = *(int *)(iVar1 + 0x2b54c);
    if (iVar6 != 0) {
      iVar2 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar6,DAT_0002b5f4 + 0x2b590,DAT_0002b5f8 + 0x2b592);
      piVar4 = *(int **)(DAT_0002b5fc + 0x2b59a);
      *piVar4 = iVar2;
      if (iVar2 != 0) {
        uVar3 = (**(code **)(*(int *)*puVar5 + 0x29c))((int *)*puVar5,param_1);
        iVar6 = (**(code **)(*(int *)*puVar5 + 0x1c8))
                          ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2b54c),*piVar4,uVar3,param_2,
                           param_3,param_4,param_5);
        (**(code **)(*(int *)*puVar5 + 0x5c))((int *)*puVar5,uVar3);
      }
    }
  }
  return iVar6;
}

