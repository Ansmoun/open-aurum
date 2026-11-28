// createBackBuffer @ 0007e33c

undefined8
createBackBuffer(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  uVar4 = param_2;
  uVar1 = JNI_CreateBitmapImage(param_2,param_3,param_3,param_4,param_1,param_2,param_3);
  puVar3 = (undefined4 *)(DAT_0007e3c4 + 0x7e356);
  GL_MakeTexture(param_1,uVar1);
  puVar3 = (undefined4 *)*puVar3;
  glGenFramebuffersOES(1,puVar3);
  iVar2 = DAT_0007e3c8;
  glBindFramebufferOES(DAT_0007e3cc,*puVar3);
  puVar3 = *(undefined4 **)(iVar2 + 0x7e370);
  glGenRenderbuffersOES(1,puVar3);
  glBindRenderbufferOES(DAT_0007e3d0,*puVar3);
  uVar1 = 0;
  glFramebufferTexture2DOES(DAT_0007e3cc,DAT_0007e3d4,DAT_0007e3d8,*(undefined4 *)*param_1);
  iVar2 = glCheckFramebufferStatusOES(DAT_0007e3cc);
  if (iVar2 == DAT_0007e3dc) {
    glClear(0x4100);
    GL_SetCurrentBuffer(2,param_2,param_3);
  }
  else {
    __android_log_print(4,DAT_0007e3e0 + 0x7e3a8,DAT_0007e3e4 + 0x7e3aa);
  }
  return CONCAT44(uVar4,uVar1);
}

