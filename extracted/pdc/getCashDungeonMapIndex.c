// getCashDungeonMapIndex @ 00035ad0

int getCashDungeonMapIndex(int param_1)

{
  short *psVar1;
  char cVar2;
  
  cVar2 = '\0';
  psVar1 = *(short **)(DAT_00035af8 + 0x35ada);
  do {
    if (*psVar1 == param_1) goto LAB_00035af0;
    cVar2 = cVar2 + '\x01';
    psVar1 = psVar1 + 0xc;
  } while (cVar2 != '\x16');
  cVar2 = -1;
LAB_00035af0:
  return (int)cVar2;
}

