// GL_CreateDataMultiTextTexture @ 0007cc30

void GL_CreateDataMultiTextTexture
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  undefined4 uVar1;
  
  uVar1 = getColotInt(**(undefined4 **)(DAT_0007cc74 + 0x7cc3e),
                      **(undefined4 **)(DAT_0007cc78 + 0x7cc48),
                      **(undefined4 **)(DAT_0007cc7c + 0x7cc50),
                      *(undefined4 **)(DAT_0007cc7c + 0x7cc50),param_1,param_2,param_3);
  uVar1 = JNI_CreateANSIMultiTextImage(param_2,uVar1,param_3,param_4,3,param_5);
  GL_MakeTexture(param_1,uVar1);
  return;
}

