// setNetDelayTime @ 0007b0a0

void setNetDelayTime(void)

{
  undefined8 uVar1;
  
  uVar1 = getCurrentMilliseconds();
  **(undefined8 **)(DAT_0007b0b4 + 0x7b0ac) = uVar1;
  return;
}

