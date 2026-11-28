// GL_SetFontInfo @ 0007c298

void GL_SetFontInfo(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_0007c2b4 + 0x7c2a4) + param_1 * 0x80c;
  *(undefined4 *)(iVar1 + 4) = param_2;
  *(undefined4 *)(iVar1 + 8) = param_3;
  return;
}

