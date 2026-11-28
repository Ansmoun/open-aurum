// initAllPet @ 0006b87c

void initAllPet(void)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)(DAT_0006b894 + 0x6b884);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  return;
}

