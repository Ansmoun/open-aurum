// initUsingCrystalSlotInfo @ 00075004

void initUsingCrystalSlotInfo(void)

{
  undefined2 *puVar1;
  
  puVar1 = *(undefined2 **)(DAT_00075014 + 0x7500e);
  *puVar1 = 0xffff;
  puVar1[1] = 0xffff;
  return;
}

