// PNG_ReadPalette @ 0007bf60

void PNG_ReadPalette(int param_1,int param_2,int param_3,int param_4,void *param_5)

{
  memcpy(param_5,(void *)(param_1 + param_2 + 8 + param_3 * 3),param_4 * 3);
  return;
}

