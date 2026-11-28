// GL_CreateMultiTextTexture @ 0007cb9c

void GL_CreateMultiTextTexture
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  undefined4 uVar1;
  
  uVar1 = getColotInt(**(undefined4 **)(DAT_0007cbe0 + 0x7cbaa),
                      **(undefined4 **)(DAT_0007cbe4 + 0x7cbb4),
                      **(undefined4 **)(DAT_0007cbe8 + 0x7cbbc),
                      *(undefined4 **)(DAT_0007cbe8 + 0x7cbbc),param_1,param_2,param_3);
  uVar1 = JNI_CreateUTFMultiTextImage(param_2,uVar1,param_3,param_4,3,param_5);
  GL_MakeTexture(param_1,uVar1);
  return;
}

