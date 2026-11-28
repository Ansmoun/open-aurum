// drawGameUIMapBox @ 00071a98

undefined8 drawGameUIMapBox(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = param_3;
  GRP_SetColor(DAT_00071ae4);
  GRP_SetAlpha(param_5);
  GRP_FillBox(param_1,param_2,param_3,param_4,0,2,iVar3);
  GRP_SetColor(DAT_00071ae8);
  GRP_SetAlpha(param_5);
  uVar1 = 0;
  uVar2 = 1;
  GRP_DrawBox(param_1 + 1,param_2 + 1,param_3 + -2,param_4 + -2);
  return CONCAT44(uVar2,uVar1);
}

