// equipSetItemTypeCount @ 00075d30

undefined8 equipSetItemTypeCount(int param_1)

{
  int iVar1;
  short *psVar2;
  short *psVar3;
  char cVar4;
  
  psVar2 = *(short **)(DAT_00075da0 + 0x75d3c);
  cVar4 = '\0';
  psVar3 = psVar2;
  do {
    if (((char)psVar3[9] == '\x03') && (iVar1 = getSetItemTypeId((int)*psVar3), iVar1 == param_1)) {
      cVar4 = cVar4 + '\x01';
    }
    psVar3 = psVar3 + 0x35;
  } while (psVar3 != psVar2 + 0x1a8);
  if ((((psVar2[0xd4] == psVar2[0x9f]) && (iVar1 = getSetItemTypeId(), iVar1 == param_1)) &&
      (iVar1 = getSetItemTypeId((int)psVar2[0xd4]), iVar1 == param_1)) &&
     ((char)psVar2[0xa8] == '\x03')) {
    cVar4 = cVar4 + -1;
  }
  return CONCAT44(param_1,(int)cVar4);
}

