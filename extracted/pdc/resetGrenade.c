// resetGrenade @ 0005b9d8

void resetGrenade(void)

{
  undefined1 *puVar1;
  
  puVar1 = *(undefined1 **)(DAT_0005ba00 + 0x5b9e4);
  *puVar1 = 0;
  puVar1[0x24] = 0;
  setUnitStatus(**(undefined4 **)(DAT_0005ba04 + 0x5b9f0),0);
  **(undefined1 **)(DAT_0005ba08 + 0x5b9fc) = 0;
  return;
}

