// drawLaser @ 00077260

void drawLaser(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6
              ,undefined4 param_7)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int local_30;
  int local_2c;
  
  uVar2 = param_2 - param_4 >> 0x1f;
  uVar2 = (param_2 - param_4) + uVar2 ^ uVar2;
  iVar4 = param_3 - param_5;
  uVar3 = iVar4 >> 0x1f;
  uVar5 = iVar4 + uVar3 ^ uVar3;
  uVar3 = (int)(uVar3 - iVar4) >> 0x1f | 1;
  GRP_SetColor(param_7);
  if ((int)uVar5 < (int)uVar2) {
    iVar4 = decideRunByRandomRate(100);
    if (iVar4 == 0) {
      local_30 = 0;
      local_2c = 0;
      do {
        iVar4 = __divsi3(local_30,uVar2);
        GRP_DrawSubImage(local_2c + param_2,param_3 + uVar3 * iVar4,1,0xc,param_1,1,2,4,1);
        local_2c = local_2c + 1;
        local_30 = local_30 + uVar5;
      } while (local_2c < (int)uVar2);
    }
    else {
      local_30 = 0;
      local_2c = 0;
      do {
        iVar4 = __divsi3(local_30,uVar2);
        GRP_DrawSubImageEX(local_2c + param_2,param_3 + uVar3 * iVar4,1,0x10,param_1,0,1,3,7,1);
        local_2c = local_2c + 1;
        local_30 = local_30 + uVar5;
      } while (local_2c < (int)uVar2);
    }
  }
  else {
    iVar4 = decideRunByRandomRate(100);
    local_2c = param_3;
    if (iVar4 == 0) {
      iVar4 = 0;
      for (local_30 = 0; local_30 < (int)uVar5; local_30 = local_30 + 1) {
        iVar1 = __divsi3(iVar4,uVar5);
        GRP_DrawSubImage(param_2 + iVar1,local_2c,0xc,1,param_1,1,1,4,1);
        local_2c = local_2c + uVar3;
        iVar4 = iVar4 + uVar2;
      }
    }
    else {
      iVar4 = 0;
      for (local_30 = 0; local_30 < (int)uVar5; local_30 = local_30 + 1) {
        iVar1 = __divsi3(iVar4,uVar5);
        GRP_DrawSubImageEX(param_2 + iVar1,local_2c,0x10,1,param_1,0,0,4,7,1);
        local_2c = local_2c + uVar3;
        iVar4 = iVar4 + uVar2;
      }
    }
  }
  GRP_SetAlpha(100);
  GRP_SetColor(param_6);
  GRP_DrawLine(param_2,param_3,param_4,param_5);
  return;
}

