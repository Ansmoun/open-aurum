// Java_com_oddyarts_AurumBladeEXNative_Natives_nativeStart @ 0002c81c

void Java_com_oddyarts_AurumBladeEXNative_Natives_nativeStart
               (int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = DAT_0002c8a4;
  (**(code **)(*param_1 + 0x36c))(param_1,DAT_0002c8a4 + 0x2c82e);
  uVar2 = (**(code **)(*param_1 + 0x18))(param_1,DAT_0002c8a8 + 0x2c842);
  uVar3 = (**(code **)(*param_1 + 0x54))(param_1,uVar2);
  iVar4 = *param_1;
  *(undefined4 *)(iVar1 + 0x2c832) = uVar3;
  (**(code **)(iVar4 + 0x5c))(param_1,uVar2);
  if (*(int *)(iVar1 + 0x2c832) == 0) {
    __android_log_print(6,DAT_0002c8ac + 0x2c86a,DAT_0002c8b0 + 0x2c86c);
  }
  else {
    initScreenSize(param_3,param_4,0);
    setSecurityKey();
    __android_log_print(4,DAT_0002c8bc + 0x2c894,DAT_0002c8c0 + 0x2c896,
                        **(undefined4 **)(DAT_0002c8b8 + 0x2c88c),
                        **(undefined4 **)(DAT_0002c8b4 + 0x2c888));
  }
  return;
}

