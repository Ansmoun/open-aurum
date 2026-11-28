// drawAlphaUnit @ 0006ca54

void drawAlphaUnit(int param_1)

{
  *(undefined1 *)(param_1 + 0xc9) = 3;
  *(undefined4 *)(param_1 + 0xcc) = 100;
  drawUnit(param_1,(int)*(short *)(param_1 + 0x92) -
                   (int)*(short *)(*(int *)(DAT_0006ca94 + 0x6ca74) + DAT_0006ca98),
           (int)*(short *)(param_1 + 0x94) -
           (int)*(short *)(*(int *)(DAT_0006ca94 + 0x6ca74) + DAT_0006ca9c),0xffffffff);
  *(undefined1 *)(param_1 + 0xc9) = 0;
  return;
}

