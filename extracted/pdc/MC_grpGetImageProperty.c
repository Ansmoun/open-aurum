// MC_grpGetImageProperty @ 0007bff2

undefined4 MC_grpGetImageProperty(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = GL_GetImageWidth();
  }
  else if (param_2 == 1) {
    uVar1 = GL_GetImageHeight();
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

