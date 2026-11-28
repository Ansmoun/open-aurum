// endEvenPlayTime @ 000361c8

void endEvenPlayTime(void)

{
  undefined1 *puVar1;
  
  puVar1 = *(undefined1 **)(DAT_000361d8 + 0x361d0);
  *puVar1 = 0;
  *(undefined4 *)(puVar1 + 4) = 0;
  return;
}

