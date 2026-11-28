// setNetEmptyPacketSendTime @ 0007b128

void setNetEmptyPacketSendTime(void)

{
  undefined8 uVar1;
  
  uVar1 = getCurrentMilliseconds();
  **(undefined8 **)(DAT_0007b13c + 0x7b134) = uVar1;
  return;
}

