// GL_SetColor @ 0007ce00

void GL_SetColor(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = __floatsisf((int)param_1 >> 0x10 & 0xff);
  uVar1 = __divsf3(uVar1,DAT_0007ce4c);
  **(undefined4 **)(DAT_0007ce50 + 0x7ce1a) = uVar1;
  uVar1 = __floatsisf((int)param_1 >> 8 & 0xff);
  uVar1 = __divsf3(uVar1,DAT_0007ce4c);
  **(undefined4 **)(DAT_0007ce54 + 0x7ce30) = uVar1;
  uVar1 = __floatsisf(param_1 & 0xff);
  uVar1 = __divsf3(uVar1,DAT_0007ce4c);
  **(undefined4 **)(DAT_0007ce58 + 0x7ce46) = uVar1;
  return;
}

