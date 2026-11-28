// drawThickString @ 00071e82

void drawThickString(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  GL_DrawString(param_1,param_2 + 1,param_3,param_4,param_4);
  GL_DrawString(param_1,param_2,param_3,param_4);
  return;
}

