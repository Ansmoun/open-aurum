// drawCharInfoBox @ 0003fa9c

void drawCharInfoBox(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  GRP_SetColor(DAT_0003fbe8);
  iVar1 = param_2 + 2;
  iVar4 = param_1 + 2;
  GRP_FillBox(iVar4,iVar1,param_3 + -2,param_4 + -3,0,0);
  GRP_FillBox(iVar4,iVar1 + param_4 + -3,param_3 + -3,1,0,0);
  GRP_SetColor(DAT_0003fbec);
  GRP_FillBox(iVar4,iVar1,1,1,0,0);
  GRP_SetColor(DAT_0003fbf0);
  iVar3 = param_1 + 1;
  GRP_FillBox(iVar3,param_2,1,1,0,0);
  iVar2 = param_2 + 1;
  GRP_FillBox(param_1,iVar2,1,1,0,0);
  GRP_SetColor(DAT_0003fbf4);
  GRP_FillBox(iVar4,param_2,1,1,0,0);
  GRP_FillBox(param_1,iVar1,1,1,0,0);
  GRP_SetColor(DAT_0003fbf8);
  GRP_FillBox(iVar3,iVar2,1,1,0,0);
  GRP_SetColor(DAT_0003fbfc);
  GRP_FillBox(iVar4,iVar2,1,1,0,0);
  GRP_FillBox(iVar3,iVar1,1,1,0,0);
  GRP_SetColor(DAT_0003fc00);
  GRP_FillBox(param_1 + 3,param_2,param_3 + -4,1,0,0);
  GRP_FillBox(param_1,param_2 + 3,1,param_4 + -4,0,0);
  GRP_SetColor(DAT_0003fc04);
  GRP_FillBox(param_1 + 3,iVar2,param_3 + -3,1,0,0);
  GRP_FillBox(iVar3,param_2 + 3,1,param_4 + -3,0,0);
  return;
}

