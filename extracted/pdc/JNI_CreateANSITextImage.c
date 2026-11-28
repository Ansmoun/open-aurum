// JNI_CreateANSITextImage @ 0002ba5c

int JNI_CreateANSITextImage(char *param_1,uint param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 *puVar6;
  int local_2c;
  
  iVar1 = DAT_0002bb20;
  piVar5 = *(int **)(DAT_0002bb20 + 0x2ba68);
  if (piVar5 == (int *)0x0) {
    __android_log_print(4,DAT_0002bb24 + 0x2ba7a,DAT_0002bb28 + 0x2ba7c,param_1);
    local_2c = 0;
  }
  else {
    puVar6 = *(undefined4 **)(DAT_0002bb2c + 0x2ba8e);
    (**(code **)(*piVar5 + 0x10))(piVar5,puVar6,0);
    local_2c = *(int *)(iVar1 + 0x2ba6c);
    if (local_2c != 0) {
      iVar2 = (**(code **)(*(int *)*puVar6 + 0x1c4))
                        ((int *)*puVar6,local_2c,DAT_0002bb30 + 0x2bab0,DAT_0002bb34 + 0x2bab2);
      piVar5 = *(int **)(DAT_0002bb38 + 0x2baba);
      *piVar5 = iVar2;
      if (iVar2 != 0) {
        sVar3 = strlen(param_1);
        uVar4 = (**(code **)(*(int *)*puVar6 + 0x2c0))((int *)*puVar6,sVar3);
        (**(code **)(*(int *)*puVar6 + 0x340))((int *)*puVar6,uVar4,0,sVar3,param_1);
        local_2c = (**(code **)(*(int *)*puVar6 + 0x1c8))
                             ((int *)*puVar6,*(undefined4 *)(iVar1 + 0x2ba6c),*piVar5,uVar4,
                              param_2 | 0xff000000,param_3);
        (**(code **)(*(int *)*puVar6 + 0x5c))((int *)*puVar6,uVar4);
      }
    }
  }
  return local_2c;
}

