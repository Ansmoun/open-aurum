// GL_GetStringWidth @ 0007c364

void GL_GetStringWidth(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  
  uVar1 = GL_GetFontSize(param_2);
  if (param_3 == 0) {
    JNI_GetUTFTextWidth(param_1,uVar1);
  }
  else {
    JNI_GetANSITextWidth();
  }
  return;
}

