// getNetDelayTime @ 0007b0b8

undefined8 getNetDelayTime(void)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  
  lVar3 = getCurrentMilliseconds();
  lVar3 = lVar3 - **(longlong **)(DAT_0007b0e0 + 0x7b0c8);
  uVar2 = (uint)((ulonglong)lVar3 >> 0x20);
  uVar1 = ~((int)uVar2 >> 0x1f) >> 0x1f;
  return CONCAT44(uVar1 & uVar2,uVar1 & (uint)lVar3);
}

