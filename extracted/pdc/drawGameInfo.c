// drawGameInfo @ 0004ea84

void drawGameInfo(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  GRP_SetColor(DAT_0004eb18);
  iVar2 = 0;
  GRP_FillBox(param_1 + -0x82,param_2,0x104,0x73,0,0);
  do {
    GRP_SetColor(DAT_0004eb1c);
    GRP_DrawBox(param_1 + -0x82,param_2,0x87,0x13,0,0);
    GRP_DrawBox(param_1 + 5,param_2,0x7d,0x13,0,0);
    GRP_SetColor(0);
    iVar1 = iVar2 * 0x20;
    GL_DrawString(iVar1 + *(int *)(DAT_0004eb20 + 0x4eae4),param_1 + -0x3f,param_2 + 2,1);
    iVar2 = iVar2 + 1;
    GL_DrawString(iVar1 + *(int *)(DAT_0004eb24 + 0x4eb00),param_1 + 0x43,param_2 + 2,1);
    param_2 = param_2 + 0x13;
  } while (iVar2 != 6);
  return;
}

