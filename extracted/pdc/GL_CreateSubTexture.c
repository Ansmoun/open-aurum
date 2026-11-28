// GL_CreateSubTexture @ 0007ca94

void GL_CreateSubTexture(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        ,undefined4 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  
  uVar1 = JNI_CreateSubImage(param_2,param_3,param_4,param_5,param_6,param_2);
  GL_MakeTexture(param_1,uVar1);
  return;
}

