// GL_DrawImage @ 0007dba8

void GL_DrawImage(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined1 param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = GL_GetImageWidth();
  uVar2 = GL_GetImageHeight(param_1);
  GL_DrawSubImage(param_2,param_3,uVar1,uVar2,param_1,0,0,param_4,param_5);
  return;
}

