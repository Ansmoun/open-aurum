// getStrHalfHeight @ 00072622

int getStrHalfHeight(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = GL_GetFontType();
  iVar2 = GL_GetMultilineStringHeight(param_1,param_2,uVar1);
  return iVar2 >> 1;
}

