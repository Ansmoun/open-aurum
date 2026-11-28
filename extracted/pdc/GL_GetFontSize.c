// GL_GetFontSize @ 0007c348

undefined4 GL_GetFontSize(int param_1)

{
  return *(undefined4 *)(*(int *)(DAT_0007c360 + 0x7c352) + param_1 * 0x80c + 8);
}

