// drawObjectAnimation @ 00055f58

void drawObjectAnimation(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,
                        undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined1 param_8)

{
  int extraout_r1;
  
  __aeabi_idivmod(**(int **)(DAT_00055fa4 + 0x55f70) + **(int **)(DAT_00055fa0 + 0x55f6e),param_6,
                  *(int **)(DAT_00055fa4 + 0x55f70),**(int **)(DAT_00055fa0 + 0x55f6e),param_1);
  GRP_DrawSubImageEX(param_2,param_3,param_4,param_5,param_1,param_4 * extraout_r1,0,0,param_7,
                     param_8);
  return;
}

