// GRP_DrawSubImageEX @ 00079668

void GRP_DrawSubImageEX(void)

{
  int in_stack_00000000;
  
  if (in_stack_00000000 == 0) {
    GRP_SetScale(0);
    GRP_SetAlpha(0xff);
  }
  else {
    GL_DrawSubImageEX();
    GRP_SetScale(0);
    GRP_SetAlpha(0xff);
  }
  GRP_SetFlipType(0);
  return;
}

