// GRP_SetScale @ 00079240

void GRP_SetScale(undefined4 param_1)

{
  undefined4 uVar1;
  
  **(undefined4 **)(DAT_00079264 + 0x79248) = param_1;
  uVar1 = __floatsisf();
  uVar1 = __mulsf3(uVar1,DAT_00079268);
  __addsf3(uVar1,0x3f800000);
  GL_SetScale();
  return;
}

