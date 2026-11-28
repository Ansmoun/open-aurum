// drawRightArrow @ 00070aec

void drawRightArrow(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  if (param_4 == 0) {
    uVar2 = *(undefined4 *)(*(int *)(DAT_00070b30 + 0x70af8) + 0x58);
    uVar1 = 0x10;
    uVar4 = 0x10;
    uVar3 = 0xe;
  }
  else {
    uVar2 = *(undefined4 *)(*(int *)(DAT_00070b30 + 0x70af8) + 0x14);
    uVar1 = 0xe;
    uVar4 = 0xf;
    uVar3 = 0xd;
  }
  GRP_DrawSubImage(param_1,param_2,uVar1,uVar3,uVar2,uVar4,0,param_3,1);
  return;
}

