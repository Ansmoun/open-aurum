// drawGameUIBaseDialogueBox @ 0007131c

void drawGameUIBaseDialogueBox
               (int param_1,int param_2,int param_3,int param_4,undefined4 param_5,int *param_6,
               undefined4 param_7,int param_8)

{
  int iVar1;
  int iVar2;
  int extraout_r1;
  int extraout_r1_00;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = param_6[4];
  iVar4 = param_6[5];
  GRP_SetAlpha(param_6[9]);
  GRP_DrawSubImage(param_1,param_2,param_6[4],param_6[5],param_5,*param_6,param_6[1],0,
                   (char)param_6[8]);
  GRP_SetAlpha(param_6[9]);
  iVar3 = param_1 + param_3;
  GRP_DrawSubImage(iVar3,param_2,param_6[4],param_6[5],param_5,(*param_6 + param_6[2]) - param_6[4],
                   param_6[1],2,(char)param_6[8]);
  GRP_SetAlpha(param_6[9]);
  iVar2 = param_2 + param_4;
  GRP_DrawSubImage(param_1,iVar2,param_6[4],param_6[5],param_5,*param_6,
                   (param_6[1] + param_6[3]) - param_6[5],6,(char)param_6[8]);
  GRP_SetAlpha(param_6[9]);
  GRP_DrawSubImage(iVar3,iVar2,param_6[4],param_6[5],param_5,(*param_6 + param_6[2]) - param_6[4],
                   (param_6[1] + param_6[3]) - param_6[5],8,(char)param_6[8]);
  param_3 = param_3 + iVar1 * -2;
  param_4 = param_4 + iVar4 * -2;
  if ((char)param_6[8] == '\0') {
    GRP_SetColor(param_6[10]);
    GRP_SetAlpha(param_6[9]);
    GRP_FillBox(param_1 + param_6[4],param_2 + param_6[5],param_3,param_4,0,0);
    if (0 < param_8) {
      GRP_SetColor(DAT_0007166c);
      GRP_SetAlpha(param_6[9]);
      GRP_FillBox(param_7,iVar2 - param_6[5],0x17,0x14,0,0);
    }
  }
  iVar4 = __divsi3(param_3,param_6[6]);
  for (iVar5 = 0; iVar5 < iVar4; iVar5 = iVar5 + 1) {
    GRP_SetAlpha(param_6[9]);
    GRP_DrawSubImage(param_1 + param_6[4] + iVar5 * param_6[6],param_2,param_6[6],param_6[5],param_5
                     ,param_6[4] + *param_6,param_6[1],0,(char)param_6[8]);
  }
  __aeabi_idivmod(param_3,param_6[6]);
  for (iVar5 = 0; iVar5 < extraout_r1; iVar5 = iVar5 + 1) {
    GRP_SetAlpha(param_6[9]);
    GRP_DrawSubImage(param_1 + param_6[4] + iVar4 * param_6[6] + iVar5,param_2,1,param_6[5],param_5,
                     param_6[4] + *param_6,param_6[1],0,(char)param_6[8]);
  }
  for (iVar4 = 0; iVar4 < param_3; iVar4 = iVar4 + 1) {
    GRP_SetAlpha(param_6[9]);
    iVar5 = param_6[5];
    GRP_DrawSubImage(iVar4 + param_1 + iVar1,iVar2 - iVar5,1,iVar5,param_5,param_6[4] + *param_6,
                     (param_6[3] + param_6[1]) - iVar5,0,(char)param_6[8]);
  }
  iVar1 = __divsi3(param_4,param_6[7]);
  for (iVar2 = 0; iVar2 < iVar1; iVar2 = iVar2 + 1) {
    GRP_SetAlpha(param_6[9]);
    GRP_DrawSubImage(param_1,param_2 + param_6[5] + iVar2 * param_6[7],param_6[4],param_6[7],param_5
                     ,*param_6,param_6[5] + param_6[1],0,(char)param_6[8]);
    GRP_SetAlpha(param_6[9]);
    iVar4 = param_6[4];
    GRP_DrawSubImage(iVar3 - iVar4,iVar2 * param_6[7] + param_6[5] + param_2,iVar4,param_6[7],
                     param_5,(param_6[2] + *param_6) - iVar4,param_6[1] + param_6[5],0,
                     (char)param_6[8]);
  }
  __aeabi_idivmod(param_4,param_6[7]);
  for (iVar2 = 0; iVar2 < extraout_r1_00; iVar2 = iVar2 + 1) {
    GRP_SetAlpha(param_6[9]);
    GRP_DrawSubImage(param_1,param_2 + param_6[5] + iVar1 * param_6[7] + iVar2,param_6[4],1,param_5,
                     *param_6,param_6[5] + param_6[1],0,(char)param_6[8]);
    GRP_SetAlpha(param_6[9]);
    iVar4 = param_6[4];
    GRP_DrawSubImage(iVar3 - iVar4,param_2 + param_6[5] + iVar1 * param_6[7] + iVar2,iVar4,1,param_5
                     ,(param_6[2] + *param_6) - iVar4,param_6[1] + param_6[5],0,(char)param_6[8]);
  }
  return;
}

