// drawOkPopupBox @ 00038580

void drawOkPopupBox(undefined4 param_1,int param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  
  puVar1 = (undefined4 *)(DAT_000385d4 + 0x38592);
  drawGameUIBox(param_1,param_2,0xf0,0xb4,0,1);
  piVar2 = (int *)*puVar1;
  drawGameUIWidthBox(*piVar2 + -0x28,param_2 + 0x93,0x50,0,0x10);
  GRP_SetScale(0);
  drawImageAlphabet(DAT_000385d8 + 0x385c2,*piVar2,param_2 + 0x97,1,0,1,0,0);
  return;
}

