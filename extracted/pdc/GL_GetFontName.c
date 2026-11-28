// GL_GetFontName @ 0007c320

int GL_GetFontName(int param_1)

{
  return *(int *)(*(int *)(DAT_0007c340 + 0x7c32a) + param_1 * 0x80c + 4) * 0x10 +
         *(int *)(DAT_0007c344 + 0x7c33c);
}

