// createTempBuffer @ 0007e280

undefined8
createTempBuffer(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  uVar1 = JNI_CreateBitmapImage(param_2,param_3,param_3,param_4,param_1,param_2,param_3);
  puVar3 = (undefined4 *)(DAT_0007e310 + 0x7e296);
  GL_MakeTexture(param_1,uVar1);
  puVar3 = (undefined4 *)*puVar3;
  glGenFramebuffersOES(1,puVar3);
  iVar2 = DAT_0007e314;
  glBindFramebufferOES(DAT_0007e318,*puVar3);
  puVar3 = *(undefined4 **)(iVar2 + 0x7e2b0);
  glGenRenderbuffersOES(1,puVar3);
  glBindRenderbufferOES(DAT_0007e31c,*puVar3);
  uVar1 = 0;
  glFramebufferTexture2DOES(DAT_0007e318,DAT_0007e320,DAT_0007e324,*(undefined4 *)*param_1);
  iVar2 = glCheckFramebufferStatusOES(DAT_0007e318);
  if (iVar2 == DAT_0007e328) {
    glClear(0x4100);
    GL_SetCurrentBuffer(0,**(undefined4 **)(DAT_0007e334 + 0x7e2fe),
                        **(undefined4 **)(DAT_0007e338 + 0x7e306));
  }
  else {
    __android_log_print(4,DAT_0007e32c + 0x7e2e8,DAT_0007e330 + 0x7e2ea);
  }
  return CONCAT44(param_2,uVar1);
}

