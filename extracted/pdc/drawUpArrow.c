// drawUpArrow @ 00070b34

void drawUpArrow(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  GRP_DrawSubImage(param_1,param_2,0xd,0xb,*(undefined4 *)(*(int *)(DAT_00070b58 + 0x70b3c) + 0x5c),
                   0,0,param_3,1);
  return;
}

