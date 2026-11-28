// readDataInt @ 00059a94

uint readDataInt(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = **(int **)(DAT_00059ac8 + 0x59aa6);
  iVar5 = **(int **)(DAT_00059ac4 + 0x59a9e) + iVar6;
  cVar4 = *(char *)(iVar5 + 3);
  bVar3 = *(byte *)(**(int **)(DAT_00059ac4 + 0x59a9e) + iVar6);
  bVar1 = *(byte *)(iVar5 + 1);
  bVar2 = *(byte *)(iVar5 + 2);
  **(int **)(DAT_00059ac8 + 0x59aa6) = iVar6 + 4;
  return (int)cVar4 << 0x18 | (uint)bVar3 | (uint)bVar1 << 8 | (uint)bVar2 << 0x10;
}

