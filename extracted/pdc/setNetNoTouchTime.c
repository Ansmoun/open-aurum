// setNetNoTouchTime @ 0007b0e4

void setNetNoTouchTime(void)

{
  undefined8 uVar1;
  
  uVar1 = getCurrentMilliseconds();
  **(undefined8 **)(DAT_0007b0f8 + 0x7b0f0) = uVar1;
  return;
}

