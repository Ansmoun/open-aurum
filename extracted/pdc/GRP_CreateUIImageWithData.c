// GRP_CreateUIImageWithData @ 0007cb04

undefined8 GRP_CreateUIImageWithData(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 local_c;
  undefined4 uStack_8;
  
  local_c = param_2;
  uStack_8 = param_3;
  uVar1 = JNI_CreateDataImage();
  local_c = 0;
  GL_MakeTexture(&local_c,uVar1);
  return CONCAT44(param_1,local_c);
}

