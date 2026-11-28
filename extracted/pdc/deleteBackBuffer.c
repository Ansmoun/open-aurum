// deleteBackBuffer @ 0007e180

void deleteBackBuffer(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = DAT_0007e1b0;
  if (param_1 != 0) {
    GL_DestroyTexture();
    puVar2 = *(undefined4 **)(iVar1 + 0x7e190);
    glDeleteRenderbuffersOES(1,puVar2);
    *puVar2 = 0;
    puVar2 = *(undefined4 **)(DAT_0007e1b4 + 0x7e1a4);
    glDeleteFramebuffersOES(1,puVar2);
    *puVar2 = 0;
  }
  return;
}

