// GL_ReleaseFont @ 0007c248

void GL_ReleaseFont(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = *(int *)(DAT_0007c26c + 0x7c254);
  do {
    puVar2 = (undefined4 *)(iVar4 + iVar3);
    GL_DestroyTexture(*puVar2);
    iVar1 = DAT_0007c270;
    *puVar2 = 0;
    iVar4 = iVar4 + iVar1;
  } while (iVar4 != DAT_0007c274);
  return;
}

