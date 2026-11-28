// GL_SetAlpha @ 0007cda0

void GL_SetAlpha(uint param_1)

{
  undefined4 uVar1;
  
  if ((int)param_1 < 0x100) {
    uVar1 = __floatsisf(param_1 & (int)~param_1 >> 0x1f);
    uVar1 = __divsf3(uVar1,DAT_0007cdc8);
  }
  else {
    uVar1 = 0x3f800000;
  }
  **(undefined4 **)(DAT_0007cdcc + 0x7cdc2) = uVar1;
  return;
}

