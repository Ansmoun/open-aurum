// drawGameUIBaseWidthBox @ 00071208

void drawGameUIBaseWidthBox
               (int param_1,undefined4 param_2,int param_3,undefined4 param_4,int *param_5)

{
  int extraout_r1;
  int iVar1;
  int iVar2;
  
  iVar2 = param_5[4];
  GRP_SetAlpha(param_5[9]);
  GRP_DrawSubImage(param_1,param_2,param_5[4],param_5[5],param_4,*param_5,param_5[1],0,
                   (char)param_5[8]);
  GRP_SetAlpha(param_5[9]);
  iVar1 = param_5[4];
  GRP_DrawSubImage((param_1 + param_3) - iVar1,param_2,iVar1,param_5[5],param_4,
                   (*param_5 + param_5[2]) - iVar1,param_5[1],0,(char)param_5[8]);
  param_3 = param_3 + iVar2 * -2;
  iVar1 = __divsi3(param_3,param_5[6]);
  for (iVar2 = 0; iVar2 < iVar1; iVar2 = iVar2 + 1) {
    GRP_SetAlpha(param_5[9]);
    GRP_DrawSubImage(param_1 + param_5[4] + iVar2 * param_5[6],param_2,param_5[6],param_5[5],param_4
                     ,param_5[4] + *param_5,param_5[1],0,(char)param_5[8]);
  }
  __aeabi_idivmod(param_3,param_5[6]);
  for (iVar2 = 0; iVar2 < extraout_r1; iVar2 = iVar2 + 1) {
    GRP_SetAlpha(param_5[9]);
    GRP_DrawSubImage(param_1 + param_5[4] + iVar1 * param_5[6] + iVar2,param_2,1,param_5[5],param_4,
                     param_5[4] + *param_5,param_5[1],0,(char)param_5[8]);
  }
  return;
}

