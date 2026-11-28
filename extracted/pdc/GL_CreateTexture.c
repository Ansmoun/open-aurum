// GL_CreateTexture @ 0007ca80

void GL_CreateTexture(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = JNI_CreateImage(param_2);
  GL_MakeTexture(param_1,uVar1);
  return;
}

