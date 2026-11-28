// drawGetGiftBox @ 00071c40

void drawGetGiftBox(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  GRP_SetColor(DAT_00071c90);
  GRP_FillBox(param_1,param_2 + 1,param_3,param_4 + -2,0,0);
  GRP_SetColor(DAT_00071c94);
  GRP_FillBox(param_1,param_2,param_3,1,0,0);
  GRP_FillBox(param_1,param_2 + param_4 + -1,param_3,1,0,0);
  return;
}

