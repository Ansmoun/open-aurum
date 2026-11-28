// drawMapBoard @ 0004931c

void drawMapBoard(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  GRP_SetColor(0);
  GRP_SetAlpha(0xd8);
  GRP_FillBox(param_1,param_2 + 3,param_3,0xc,0,0);
  GRP_SetAlpha(0xd8);
  iVar3 = param_2 + param_4;
  GRP_FillBox(param_1,iVar3 + -0xf,param_3,0xc,0,0);
  GRP_SetAlpha(0xd8);
  iVar1 = param_2 + 0xf;
  param_4 = param_4 + -0x1e;
  GRP_FillBox(param_1,iVar1,1,param_4,0,0);
  GRP_SetAlpha(0xd8);
  GRP_FillBox(param_1 + param_3 + -1,iVar1,1,param_4,0,0);
  GRP_SetColor(DAT_000494d0);
  iVar5 = param_1 + 4;
  iVar6 = param_3 + -8;
  GRP_FillBox(iVar5,param_2,iVar6,1,0,0);
  GRP_FillBox(iVar5,param_2 + 3,iVar6,1,0,0);
  GRP_SetColor(DAT_000494d4);
  GRP_FillBox(iVar5,param_2 + 1,iVar6,1,0,0);
  GRP_SetColor(DAT_000494d8);
  GRP_FillBox(iVar5,param_2 + 2,iVar6,1,0,0);
  GRP_SetFlipType(1);
  iVar4 = *(int *)(DAT_000494dc + 0x49414);
  GRP_DrawImageEX(*(undefined4 *)(iVar4 + 0x18),param_1 + -3,param_2 + -2,0,0,0);
  iVar2 = param_1 + param_3 + -4;
  GRP_DrawImage(*(undefined4 *)(iVar4 + 0x18),iVar2,param_2 + -2,0,0);
  GRP_SetColor(DAT_000494d0);
  GRP_FillBox(iVar5,iVar3 + -1,iVar6,1,0,0);
  GRP_FillBox(iVar5,iVar3 + -4,iVar6,1,0,0);
  GRP_SetColor(DAT_000494d4);
  GRP_FillBox(iVar5,iVar3 + -3,iVar6,1,0,0);
  GRP_SetColor(DAT_000494d8);
  GRP_FillBox(iVar5,iVar3 + -2,iVar6,1,0,0);
  GRP_SetFlipType(1);
  GRP_DrawImageEX(*(undefined4 *)(iVar4 + 0x18),param_1 + -3,iVar3 + -6,0,0,0);
  GRP_DrawImage(*(undefined4 *)(iVar4 + 0x18),iVar2,iVar3 + -6,0,0);
  drawMapBox(param_1 + 1,iVar1,param_3 + -2,param_4);
  return;
}

