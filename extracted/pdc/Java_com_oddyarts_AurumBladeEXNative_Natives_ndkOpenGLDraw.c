// Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLDraw @ 0002b398

void Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLDraw(void)

{
  undefined4 in_r3;
  
  glClear(0x4100);
  glClearColor(0,0,0,0x3f800000,in_r3);
  updateGame();
  paintGame();
  return;
}

