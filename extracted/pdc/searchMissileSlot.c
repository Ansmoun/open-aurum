// searchMissileSlot @ 0005b4d0

int searchMissileSlot(void)

{
  char cVar1;
  short *psVar2;
  
  cVar1 = '\0';
  psVar2 = *(short **)(DAT_0005b4f4 + 0x5b4d8);
  do {
    if (*psVar2 == -100) goto LAB_0005b4ee;
    cVar1 = cVar1 + '\x01';
    psVar2 = psVar2 + 10;
  } while (cVar1 != '\x0f');
  cVar1 = -1;
LAB_0005b4ee:
  return (int)cVar1;
}

