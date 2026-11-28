// GL_CreateSubTextureByImage @ 0007cab4

int GL_CreateSubTextureByImage
              (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
              undefined4 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = JNI_CreateSubImageByImage(param_2,param_3,param_4,param_5,param_6);
  iVar2 = GL_MakeTexture(param_1,uVar1);
  if (iVar2 == 0) {
    __android_log_print(4,DAT_0007cafc + 0x7cae8,DAT_0007cb00 + 0x7caea,param_3,param_4,param_5,
                        param_6);
  }
  return iVar2;
}

