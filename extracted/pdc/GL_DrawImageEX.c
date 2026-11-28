// GL_DrawImageEX @ 0007de50

void GL_DrawImageEX(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                   undefined4 param_5,undefined1 param_6)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = GL_GetImageWidth();
  uVar2 = GL_GetImageHeight(param_1);
  GL_DrawSubImageEX(param_2,param_3,uVar1,uVar2,param_1,0,0,param_4,param_5,param_6);
  return;
}

