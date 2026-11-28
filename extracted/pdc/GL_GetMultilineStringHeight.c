// GL_GetMultilineStringHeight @ 0007c3de

void GL_GetMultilineStringHeight
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  uVar1 = GL_GetFontSize(param_3);
  JNI_GetUTFMultiTextHeight(param_1,uVar1,param_2,3,param_4);
  return;
}

