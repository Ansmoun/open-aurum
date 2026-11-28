// GL_DrawDataMultiString @ 0007c6b4

void GL_DrawDataMultiString
               (char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char *__s1;
  int iVar5;
  char *pcVar6;
  int iVar7;
  
  iVar1 = GL_GetFontType();
  if (*param_1 != '\0') {
    iVar5 = *(int *)(DAT_0007c78c + 0x7c6d8);
    iVar7 = iVar1 * 0x80c;
    __s1 = (char *)(iVar5 + iVar7 + 0xc);
    iVar2 = strcmp(__s1,param_1);
    pcVar6 = *(char **)(DAT_0007c790 + 0x7c6f0);
    if (iVar2 != 0) {
      strcpy(__s1,param_1);
      GL_DestroyTexture(*(undefined4 *)(iVar7 + iVar5));
      iVar2 = 2 - (uint)(*pcVar6 == '\0');
      GL_CreateDataMultiTextTexture
                (iVar5 + iVar7,param_1,*(int *)(iVar5 + iVar7 + 8) * iVar2,param_5 * iVar2,param_4);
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

