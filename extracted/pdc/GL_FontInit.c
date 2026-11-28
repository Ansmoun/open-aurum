// GL_FontInit @ 0007c2b8

undefined8 GL_FontInit(void)

{
  void *__s;
  char *__src;
  int iVar1;
  int iVar2;
  undefined4 local_20 [4];
  
  local_20[0] = *(undefined4 *)(DAT_0007c310 + 0x7c2c4);
  local_20[1] = *(undefined4 *)(DAT_0007c310 + 0x7c2c8);
  local_20[2] = *(undefined4 *)(DAT_0007c310 + 0x7c2cc);
  local_20[3] = *(undefined4 *)(DAT_0007c310 + 0x7c2d0);
  __s = *(void **)(DAT_0007c318 + 0x7c2d0);
  memset(__s,0,DAT_0007c314);
  __src = (char *)(DAT_0007c31c + 0x7c2e2);
  iVar1 = 0;
  do {
    strcpy((char *)((int)__s + iVar1 * 0x80c + 0xc),__src);
    iVar2 = iVar1 + 1;
    GL_SetFontInfo(iVar1,0,local_20[iVar1]);
    iVar1 = iVar2;
  } while (iVar2 != 4);
  GL_SetFontType(1);
  return CONCAT44(local_20[1],local_20[0]);
}

