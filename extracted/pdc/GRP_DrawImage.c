// GRP_DrawImage @ 0007964a

undefined8
GRP_DrawImage(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,char param_5)

{
  uint local_18;
  
  if (param_1 == 0) {
    GRP_SetAlpha(0xff);
    local_18 = 0;
  }
  else {
    local_18 = (uint)(param_5 != '\0');
    GL_DrawImage();
  }
  return CONCAT44(param_2,local_18);
}

