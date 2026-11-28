// GRP_DrawImageEX @ 00079736

undefined8
GRP_DrawImageEX(int param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
               char param_6)

{
  undefined4 local_18;
  uint local_14;
  
  if (param_1 == 0) {
    GRP_SetScale(0);
    GRP_SetAlpha(0xff);
    GRP_SetFlipType(0);
    local_18 = 0;
    local_14 = param_2;
  }
  else {
    local_18 = param_5;
    local_14 = (uint)(param_6 != '\0');
    GL_DrawImageEX(param_1);
  }
  return CONCAT44(local_14,local_18);
}

