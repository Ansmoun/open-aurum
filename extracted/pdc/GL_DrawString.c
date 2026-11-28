// GL_DrawString @ 0007c414

void GL_DrawString(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  char *__s2;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char *__s1;
  int iVar5;
  char *pcVar6;
  int iVar7;
  
  iVar1 = GL_GetFontType();
  __s2 = (char *)getLocalizedString(param_1);
  if (*__s2 != '\0') {
    iVar5 = *(int *)(DAT_0007c4ec + 0x7c43e);
    iVar7 = iVar1 * 0x80c;
    __s1 = (char *)(iVar5 + iVar7 + 0xc);
    iVar2 = strcmp(__s1,__s2);
    pcVar6 = *(char **)(DAT_0007c4f0 + 0x7c458);
    if (iVar2 != 0) {
      strcpy(__s1,__s2);
      GL_DestroyTexture(*(undefined4 *)(iVar7 + iVar5));
      GL_CreateTextTexture
                (iVar5 + iVar7,__s2,*(int *)(iVar5 + iVar7 + 8) * (2 - (uint)(*pcVar6 == '\0')));
    }
    iVar1 = iVar1 * 0x80c;
    uVar3 = GL_GetImageWidth(*(undefined4 *)(iVar5 + iVar1));
    uVar4 = GL_GetImageHeight(*(undefined4 *)(iVar5 + iVar1));
    if (*pcVar6 == '\0') {
      GL_DrawSubImage(param_2,param_3,uVar3,uVar4,*(undefined4 *)(iVar5 + iVar1),0,0,param_4,1);
    }
    else {
      GL_SetScale(0x3f000000);
      GL_DrawSubImageEX(param_2,param_3,uVar3,uVar4,*(undefined4 *)(iVar5 + iVar1),0,0,param_4,0,1);
    }
  }
  return;
}

