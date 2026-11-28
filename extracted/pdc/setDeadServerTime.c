// setDeadServerTime @ 0007b16c

void setDeadServerTime(void)

{
  undefined8 uVar1;
  
  uVar1 = getCurrentMilliseconds();
  **(undefined8 **)(DAT_0007b180 + 0x7b178) = uVar1;
  return;
}

