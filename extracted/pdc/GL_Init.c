// GL_Init @ 0007c7b0

void GL_Init(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  glMatrixMode(DAT_0007c810);
  glLoadIdentity();
  uVar1 = __floatsisf(param_1);
  uVar2 = __floatsisf(param_2);
  glOrthof(0,uVar1,0,uVar2,DAT_0007c814,0x3f800000);
  glViewport(0,0,param_3,param_4);
  glMatrixMode(0x1700);
  glLoadIdentity();
  glBlendFunc(DAT_0007c818,DAT_0007c81c);
  return;
}

