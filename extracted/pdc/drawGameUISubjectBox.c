// drawGameUISubjectBox @ 00071aec

void drawGameUISubjectBox(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  GRP_SetAlpha(param_5);
  GRP_SetColor(DAT_00071c30);
  GRP_FillBox(param_1,param_2,param_3,0x13,0,2);
  GRP_SetAlpha(param_5);
  GRP_FillBox(param_1,param_2 + 0x11,1,1,0,0);
  GRP_SetAlpha(param_5);
  GRP_FillBox(param_1,param_2 + 0x12,2,1,0,0);
  GRP_SetAlpha(param_5);
  iVar2 = param_1 + param_3 + -1;
  iVar3 = param_1 + param_3 + -2;
  GRP_FillBox(iVar2,param_2 + 0x11,1,1,0,0);
  GRP_SetAlpha(param_5);
  GRP_FillBox(iVar3,param_2 + 0x12,2,1,0,0);
  GRP_SetAlpha(param_5);
  GRP_SetColor(DAT_00071c34);
  iVar4 = param_2 + 0x13;
  GRP_FillBox(param_1,iVar4,param_3,param_4 + -0x13,0,2);
  GRP_SetAlpha(param_5);
  GRP_FillBox(param_1,iVar4,2,1,0,0);
  GRP_SetAlpha(param_5);
  GRP_FillBox(param_1,param_2 + 0x14,1,1,0,0);
  GRP_SetAlpha(param_5);
  GRP_FillBox(iVar3,iVar4,2,1,0,0);
  GRP_SetAlpha(param_5);
  uVar1 = DAT_00071c38;
  GRP_FillBox(iVar2,param_2 + 0x14,1,1,0,0);
  GRP_FillBorderBox(param_1 + 0xb,param_2 + 0x1a,param_3 + -0x16,param_4 + -0x1f,uVar1,DAT_00071c3c,
                    0,1);
  return;
}

