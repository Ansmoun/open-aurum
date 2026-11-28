// drawMapBox @ 000492ec

undefined8 drawMapBox(int param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = param_3;
  GRP_SetColor(DAT_00049318);
  uVar1 = 0;
  uVar2 = 0;
  GRP_FillBox(param_1 + 0xb,param_2 + 0xb,param_3 + -0x16,param_4 + -0x16,0,0,iVar3);
  return CONCAT44(uVar2,uVar1);
}

