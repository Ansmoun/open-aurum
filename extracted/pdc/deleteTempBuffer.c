// deleteTempBuffer @ 0007e1b8

void deleteTempBuffer(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = DAT_0007e1e8;
  if (param_1 != 0) {
    GL_DestroyTexture();
    puVar2 = *(undefined4 **)(iVar1 + 0x7e1c8);
    glDeleteRenderbuffersOES(1,puVar2);
    *puVar2 = 0;
    puVar2 = *(undefined4 **)(DAT_0007e1ec + 0x7e1dc);
    glDeleteFramebuffersOES(1,puVar2);
    *puVar2 = 0;
  }
  return;
}

