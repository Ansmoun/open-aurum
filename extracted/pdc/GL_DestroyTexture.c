// GL_DestroyTexture @ 0007cc84

void GL_DestroyTexture(void *param_1)

{
  if (param_1 != (void *)0x0) {
    glDeleteTextures(1,param_1);
    free(param_1);
  }
  return;
}

