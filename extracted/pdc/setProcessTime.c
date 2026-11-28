// setProcessTime @ 00071d9c

void setProcessTime(void)

{
  undefined8 uVar1;
  
  uVar1 = getCurrentMilliseconds();
  **(undefined8 **)(DAT_00071db0 + 0x71da8) = uVar1;
  return;
}

