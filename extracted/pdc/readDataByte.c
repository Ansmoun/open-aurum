// readDataByte @ 00059a2c

int readDataByte(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = **(int **)(DAT_00059a48 + 0x59a34);
  cVar1 = *(char *)(**(int **)(DAT_00059a4c + 0x59a36) + iVar2);
  **(int **)(DAT_00059a48 + 0x59a34) = iVar2 + 1;
  return (int)cVar1;
}

