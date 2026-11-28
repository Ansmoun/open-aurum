// getProcessTime @ 00071db4

undefined8 getProcessTime(void)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  
  lVar3 = getCurrentMilliseconds();
  lVar3 = lVar3 - **(longlong **)(DAT_00071ddc + 0x71dc4);
  uVar2 = (uint)((ulonglong)lVar3 >> 0x20);
  uVar1 = ~((int)uVar2 >> 0x1f) >> 0x1f;
  return CONCAT44(uVar1 & uVar2,uVar1 & (uint)lVar3);
}

