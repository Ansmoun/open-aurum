// drawLeftArrow @ 00070aa8

void drawLeftArrow(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  if (param_4 == 0) {
    uVar2 = *(undefined4 *)(*(int *)(DAT_00070ae8 + 0x70ab2) + 0x58);
    uVar1 = 0x10;
    uVar3 = 0xe;
  }
  else {
    uVar2 = *(undefined4 *)(*(int *)(DAT_00070ae8 + 0x70ab2) + 0x14);
    uVar1 = 0xf;
    uVar3 = 0xd;
  }
  GRP_DrawSubImage(param_1,param_2,uVar1,uVar3,uVar2,0,0,param_3,1);
  return;
}

