// drawSimpleBaseBGPopup @ 00037868

void drawSimpleBaseBGPopup(int param_1,undefined4 param_2)

{
  drawGameUIBox(*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                *(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x14),0,1);
  drawGameUIWidthBox(*(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                     *(undefined4 *)(param_1 + 0x30),0,0x10);
  drawImageAlphabet(param_2,(*(int *)(param_1 + 0x30) >> 1) + *(int *)(param_1 + 0x18),
                    (*(int *)(param_1 + 0x34) >> 1) + *(int *)(param_1 + 0x1c),4,0,1,0,0);
  return;
}

