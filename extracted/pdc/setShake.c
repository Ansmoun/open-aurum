// setShake @ 00058124

void setShake(int param_1,undefined1 param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(DAT_00058148 + 0x5812c);
  if (-1 < param_1) {
    **(undefined1 **)(DAT_0005814c + 0x58136) = param_2;
    **(undefined1 **)(DAT_00058150 + 0x5813e) = (char)param_1;
  }
  *(bool *)uVar1 = -1 < param_1;
  return;
}

