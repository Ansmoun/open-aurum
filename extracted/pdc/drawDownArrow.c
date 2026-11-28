// drawDownArrow @ 00070b5c

void drawDownArrow(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  GRP_DrawSubImage(param_1,param_2,0xd,0xb,*(undefined4 *)(*(int *)(DAT_00070b84 + 0x70b68) + 0x5c),
                   0xd,0,param_3,1);
  return;
}

