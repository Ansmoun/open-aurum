// getImageStringLength @ 00071e64

void getImageStringLength(void)

{
  undefined4 uVar1;
  
  uVar1 = getLocalizedString();
  GL_GetStringWidth(uVar1,1,0);
  return;
}

