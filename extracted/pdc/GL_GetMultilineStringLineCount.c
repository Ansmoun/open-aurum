// GL_GetMultilineStringLineCount @ 0007c3f8

void GL_GetMultilineStringLineCount(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = GL_GetMultilineStringHeight();
  uVar2 = GL_GetFontSize(param_3);
  __divsi3(uVar1,uVar2);
  return;
}

