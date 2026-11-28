// PNG_WritePalette @ 0007bf7a

void PNG_WritePalette(int param_1,int param_2,int param_3,int param_4,void *param_5)

{
  memcpy((void *)(param_1 + param_2 + 8 + param_3 * 3),param_5,param_4 * 3);
  return;
}

