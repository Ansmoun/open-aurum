// GL_CreateDataTextTexture @ 0007cbec

void GL_CreateDataTextTexture(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = getColotInt(**(undefined4 **)(DAT_0007cc24 + 0x7cbf8),
                      **(undefined4 **)(DAT_0007cc28 + 0x7cc02),
                      **(undefined4 **)(DAT_0007cc2c + 0x7cc0a));
  uVar1 = JNI_CreateANSITextImage(param_2,uVar1,param_3);
  GL_MakeTexture(param_1,uVar1);
  return;
}

