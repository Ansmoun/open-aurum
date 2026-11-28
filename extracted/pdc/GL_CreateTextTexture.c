// GL_CreateTextTexture @ 0007cb58

void GL_CreateTextTexture(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = getColotInt(**(undefined4 **)(DAT_0007cb90 + 0x7cb64),
                      **(undefined4 **)(DAT_0007cb94 + 0x7cb6e),
                      **(undefined4 **)(DAT_0007cb98 + 0x7cb76));
  uVar1 = JNI_CreateUTFTextImage(param_2,uVar1,param_3);
  GL_MakeTexture(param_1,uVar1);
  return;
}

