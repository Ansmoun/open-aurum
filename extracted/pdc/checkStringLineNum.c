// checkStringLineNum @ 00072608

int checkStringLineNum(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  
  uVar2 = GL_GetFontType();
  cVar1 = GL_GetMultilineStringLineCount(param_1,param_2,uVar2);
  return (int)cVar1;
}

