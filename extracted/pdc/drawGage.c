// drawGage @ 00049d50

void drawGage(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  uVar3 = 0;
  uVar4 = 1;
  GRP_FillBorderBox();
  GRP_SetColor(DAT_00049e20);
  iVar2 = param_1 + 2;
  GRP_FillBox(iVar2,param_2 + 1,param_4,1,0,0,uVar3,uVar4);
  GRP_SetColor(DAT_00049e20);
  iVar1 = param_2 + 2;
  GRP_FillBox(iVar2,iVar1,param_4,1,0,0);
  GRP_FillBox(iVar2,param_2 + 4,param_4,1,0,0);
  GRP_FillBox(param_1 + 1,iVar1,1,1,0,0);
  param_2 = param_2 + 3;
  GRP_FillBox(iVar2 + param_4,iVar1,1,1,0,0);
  GRP_SetColor(DAT_00049e20);
  GRP_FillBox(iVar2,param_2,param_4,1,0,0);
  GRP_FillBox(param_1 + 1,param_2,1,1,0,0);
  GRP_FillBox(iVar2 + param_4,param_2,1,1,0,0);
  return;
}

