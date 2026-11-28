// setQuickSlotSameGroupTypeCooltime @ 0005f318

undefined8 setQuickSlotSameGroupTypeCooltime(int param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)(DAT_0005f364 + 0x5f324);
  iVar2 = 0;
  iVar3 = (int)*(short *)(iVar4 + param_1 * 10 + 2);
  do {
    pcVar1 = (char *)(iVar4 + iVar2);
    if ((*pcVar1 != '\x03') &&
       (*(char *)(iVar3 * 9 + *(int *)(DAT_0005f368 + 0x5f34a)) ==
        *(char *)(*(short *)(pcVar1 + 2) * 9 + *(int *)(DAT_0005f368 + 0x5f34a)))) {
      pcVar1[6] = '<';
      pcVar1[7] = '\0';
      pcVar1[8] = '<';
      pcVar1[9] = '\0';
    }
    iVar2 = iVar2 + 10;
  } while (iVar2 != 0x50);
  return CONCAT44(iVar3 * 8,param_1);
}

