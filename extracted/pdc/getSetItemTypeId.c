// getSetItemTypeId @ 000739f0

int getSetItemTypeId(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  short *psVar4;
  
  cVar2 = -1;
  if (*(char *)(*(int *)(DAT_00073a3c + 0x739fc) + param_1 * 9 + 1) == '\x03') {
    iVar1 = 0;
    cVar2 = '\0';
    do {
      psVar4 = (short *)(iVar1 + *(int *)(DAT_00073a40 + 0x73a12));
      iVar3 = (int)*psVar4;
      if ((iVar3 <= param_1) && (param_1 < iVar3 + psVar4[1])) goto LAB_00073a34;
      cVar2 = cVar2 + '\x01';
      iVar1 = iVar1 + 4;
    } while (iVar1 != 0x74);
    cVar2 = '\0';
  }
LAB_00073a34:
  return (int)cVar2;
}

