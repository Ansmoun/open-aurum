// JNI_CreateANSIMultiTextImage @ 0002bb3c

int JNI_CreateANSIMultiTextImage
              (char *param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
              undefined4 param_6)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 *puVar6;
  int local_30;
  
  iVar1 = DAT_0002bc10;
  piVar5 = *(int **)(DAT_0002bc10 + 0x2bb48);
  if (piVar5 == (int *)0x0) {
    __android_log_print(4,DAT_0002bc14 + 0x2bb5c,DAT_0002bc18 + 0x2bb5e,param_1);
    local_30 = 0;
  }
  else {
    puVar6 = *(undefined4 **)(DAT_0002bc1c + 0x2bb70);
    (**(code **)(*piVar5 + 0x10))(piVar5,puVar6,0);
    local_30 = *(int *)(iVar1 + 0x2bb4c);
    if (local_30 != 0) {
      iVar2 = (**(code **)(*(int *)*puVar6 + 0x1c4))
                        ((int *)*puVar6,local_30,DAT_0002bc20 + 0x2bb92,DAT_0002bc24 + 0x2bb94);
      piVar5 = *(int **)(DAT_0002bc28 + 0x2bb9c);
      *piVar5 = iVar2;
      if (iVar2 != 0) {
        sVar3 = strlen(param_1);
        uVar4 = (**(code **)(*(int *)*puVar6 + 0x2c0))((int *)*puVar6,sVar3);
        (**(code **)(*(int *)*puVar6 + 0x340))((int *)*puVar6,uVar4,0,sVar3,param_1);
        local_30 = (**(code **)(*(int *)*puVar6 + 0x1c8))
                             ((int *)*puVar6,*(undefined4 *)(iVar1 + 0x2bb4c),*piVar5,uVar4,
                              param_2 | 0xff000000,param_3,param_4,param_5,param_6);
        (**(code **)(*(int *)*puVar6 + 0x5c))((int *)*puVar6,uVar4);
      }
    }
  }
  return local_30;
}

