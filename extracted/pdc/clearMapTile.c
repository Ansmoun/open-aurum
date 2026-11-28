// clearMapTile @ 00033300

void clearMapTile(int *param_1)

{
  *(undefined2 *)(*param_1 + DAT_00033350) = 0xffff;
  if (param_1[1] != 0) {
    GL_DestroyTexture();
    param_1[1] = 0;
  }
  if (param_1[2] != 0) {
    GL_DestroyTexture();
    param_1[2] = 0;
  }
  GRP_SetBufferEffect(0,0,0,0,0,0,0xffffffff,0xffffffff,0xffffffff);
  **(undefined4 **)(DAT_00033354 + 0x3334c) = 0;
  return;
}

