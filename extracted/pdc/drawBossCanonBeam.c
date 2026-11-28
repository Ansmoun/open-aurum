// drawBossCanonBeam @ 00077628

void drawBossCanonBeam(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar1 = *(int *)(param_1 + 0xc) - **(int **)(DAT_000776b4 + 0x77634);
  iVar3 = *(int *)(param_1 + 0x10) - **(int **)(DAT_000776b8 + 0x77644);
  iVar2 = *(int *)(param_1 + 0x24);
  if ((iVar2 == 1) || (iVar2 == 2)) {
    iVar3 = iVar3 + 6;
    iVar2 = 6;
    uVar5 = 0x12;
  }
  else if (iVar2 == 0) {
    iVar3 = iVar3 + 0xf;
    iVar2 = 0x60;
    uVar5 = 0x52;
  }
  else {
    iVar2 = 0;
    uVar5 = 0;
  }
  GRP_SetAlpha(0xff);
  GRP_DrawImage(param_2,iVar1,iVar3,7,1);
  iVar6 = iVar3 - iVar2;
  for (iVar4 = 0; iVar6 = iVar6 + -1, iVar4 < iVar3 - iVar2; iVar4 = iVar4 + 1) {
    GRP_SetAlpha(0xff);
    GRP_DrawSubImage(iVar1,iVar6,uVar5,1,param_2,0,0,1,1);
  }
  return;
}

